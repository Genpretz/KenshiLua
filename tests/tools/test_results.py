"""Unit tests for result parsing, partial synthesis, JUnit XML, and suite selection."""

import json
import pathlib
import shutil
import sys
import tempfile
import unittest
from unittest import mock
import xml.etree.ElementTree as ET

PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
TESTING_TOOLS_DIR = PROJECT_ROOT / "tools" / "testing"
if str(TESTING_TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TESTING_TOOLS_DIR))

import results  # noqa: E402
import run_kenshi_tests  # noqa: E402


class ResultsLoaderTests(unittest.TestCase):
    def setUp(self):
        self.tmp_dir = pathlib.Path(tempfile.mkdtemp(prefix="kl_results_test_"))

    def tearDown(self):
        shutil.rmtree(self.tmp_dir, ignore_errors=True)

    def test_load_events_ndjson_handles_missing_blank_and_malformed_lines(self):
        missing = self.tmp_dir / "missing.ndjson"
        self.assertEqual(results.load_events_ndjson(missing), [])

        events_file = self.tmp_dir / "events.ndjson"
        events_file.write_text(
            '\n{"type": "phase", "phase": "MENU"}\n   \nnot-json\n{"type": "test_start", "name": "a"}\n',
            encoding="utf-8",
        )
        loaded = results.load_events_ndjson(events_file)
        self.assertEqual(len(loaded), 3)
        self.assertEqual(loaded[0]["phase"], "MENU")
        self.assertEqual(loaded[1], {"type": "malformed_line", "raw": "not-json"})
        self.assertEqual(loaded[2]["name"], "a")

    def test_load_result_json_handles_missing_valid_and_corrupt(self):
        self.assertIsNone(results.load_result_json(self.tmp_dir / "none.json"))

        valid_path = self.tmp_dir / "valid.json"
        valid_path.write_text(json.dumps({"status": "passed", "passed": 3}), encoding="utf-8")
        self.assertEqual(results.load_result_json(valid_path), {"status": "passed", "passed": 3})

        corrupt_path = self.tmp_dir / "corrupt.json"
        corrupt_path.write_text("{broken", encoding="utf-8")
        self.assertIsNone(results.load_result_json(corrupt_path))


class PartialSynthesisTests(unittest.TestCase):
    def test_synthesizes_completed_and_in_flight_crash_cases(self):
        events = [
            {
                "type": "phase",
                "phase": "MENU",
                "elapsed_s": 1.2,
                "kenshi_version": "Kenshi GOG 1.0.65",
                "kenshilua_version": "0.9.0",
            },
            {"type": "test_start", "suite": "smoke", "name": "case_ok", "phase": "MENU", "elapsed_s": 1.5},
            {
                "type": "test_result",
                "suite": "smoke",
                "name": "case_ok",
                "phase": "MENU",
                "status": "passed",
                "duration_s": 0.3,
                "frames": 2,
                "elapsed_s": 1.8,
            },
            {
                "type": "test_skipped",
                "suite": "smoke",
                "name": "case_skip",
                "phase": "MENU",
                "reason": "no provider",
                "elapsed_s": 1.9,
            },
            {"type": "test_start", "suite": "smoke", "name": "case_crash", "phase": "GAME", "elapsed_s": 2.0},
            {"type": "phase", "phase": "GAME", "elapsed_s": 5.5},
            {"type": "heartbeat", "elapsed_s": "not-a-number"},
        ]

        partial = results.synthesize_partial_result_from_events(
            events=events,
            run_id="gog-001",
            platform="gog",
            reason="Process crashed with exit code -1073741819",
        )
        self.assertEqual(partial["status"], "error")
        self.assertTrue(partial["partial"])
        self.assertEqual(partial["passed"], 1)
        self.assertEqual(partial["failed"], 1)
        self.assertEqual(partial["skipped"], 1)
        self.assertEqual(partial["total"], 2)
        self.assertEqual(partial["last_phase"], "GAME")
        self.assertEqual(partial["kenshi_version"], "Kenshi GOG 1.0.65")
        self.assertEqual(partial["kenshilua_version"], "0.9.0")
        self.assertAlmostEqual(partial["elapsed_s"], 5.5)

        self.assertEqual(len(partial["cases"]), 3)
        crash_case = partial["cases"][2]
        self.assertEqual(crash_case["name"], "case_crash")
        self.assertEqual(crash_case["status"], "error")
        self.assertAlmostEqual(crash_case["duration_s"], 3.5)
        self.assertIn("Process terminated during test execution", crash_case["error"])


class JUnitAndReportTests(unittest.TestCase):
    def setUp(self):
        self.tmp_dir = pathlib.Path(tempfile.mkdtemp(prefix="kl_junit_test_"))

    def tearDown(self):
        shutil.rmtree(self.tmp_dir, ignore_errors=True)

    def test_write_junit_xml_emits_properties_failures_skips_and_fatal_error(self):
        result = {
            "run_id": "steam-42",
            "status": "error",
            "passed": 1,
            "failed": 1,
            "skipped": 2,
            "total": 2,
            "elapsed_s": 4.25,
            "kenshi_version": "Kenshi Steam 1.0.65",
            "kenshilua_version": "0.9.0",
            "fatal_error": "Watchdog timeout",
            "cases": [
                {"suite": "smoke", "name": "ok_case", "status": "passed", "duration_s": 0.1},
                {
                    "suite": "smoke",
                    "name": "bad_case",
                    "status": "failed",
                    "duration_s": 0.2,
                    "error": "Assertion failed\nexpected 1, got 2",
                },
                {"suite": "smoke", "name": "skip_reason", "status": "skipped", "reason": "menu-only"},
                {"suite": "smoke", "name": "skip_bare", "status": "skipped"},
            ],
        }
        junit_path = self.tmp_dir / "nested" / "junit.xml"
        results.write_junit_xml(result, junit_path, platform="steam", exe_hash="ABC123")

        root = ET.parse(junit_path).getroot()
        self.assertEqual(root.tag, "testsuite")
        self.assertEqual(root.attrib["name"], "KenshiLua.steam")
        self.assertEqual(root.attrib["tests"], "4")
        self.assertEqual(root.attrib["failures"], "1")
        self.assertEqual(root.attrib["skipped"], "2")
        self.assertEqual(root.attrib["errors"], "1")

        props = {p.attrib["name"]: p.attrib["value"] for p in root.findall("./properties/property")}
        self.assertEqual(props["platform"], "steam")
        self.assertEqual(props["executable_sha256"], "ABC123")
        self.assertEqual(props["run_id"], "steam-42")

        testcases = root.findall("./testcase")
        self.assertEqual(len(testcases), 5)

        fail_el = testcases[1].find("failure")
        self.assertIsNotNone(fail_el)
        self.assertEqual(fail_el.attrib["message"], "Assertion failed")
        self.assertIn("expected 1, got 2", fail_el.text)

        skip_reason = testcases[2].find("skipped")
        self.assertIsNotNone(skip_reason)
        self.assertEqual(skip_reason.attrib["message"], "menu-only")

        skip_bare = testcases[3].find("skipped")
        self.assertIsNotNone(skip_bare)
        self.assertNotIn("message", skip_bare.attrib)

        fatal_err = testcases[4].find("error")
        self.assertIsNotNone(fatal_err)
        self.assertEqual(fatal_err.attrib["message"], "Watchdog timeout")

    def test_format_run_report_handles_missing_and_detailed_results(self):
        missing_report = results.format_run_report(
            platform="gog",
            exe_path=pathlib.Path(r"C:\Kenshi\kenshi_GOG_x64.exe"),
            exe_hash="HASH",
            hash_supported=False,
            provider_root=pathlib.Path(r"C:\Kenshi\mods\KenshiLua"),
            consumer_root=pathlib.Path(r"C:\Kenshi\mods\KenshiLua Tests"),
            artifact_dir=self.tmp_dir,
            result=None,
            launcher_mode="external",
        )
        self.assertIn("UNSUPPORTED_HASH", missing_report)
        self.assertIn("Result     : MISSING", missing_report)

        detailed_report = results.format_run_report(
            platform="gog",
            exe_path=pathlib.Path(r"C:\Kenshi\kenshi_GOG_x64.exe"),
            exe_hash="HASH",
            hash_supported=True,
            provider_root=pathlib.Path(r"C:\Kenshi\mods\KenshiLua"),
            consumer_root=pathlib.Path(r"C:\Kenshi\mods\KenshiLua Tests"),
            artifact_dir=self.tmp_dir,
            result={
                "status": "failed",
                "passed": 1,
                "failed": 2,
                "skipped": 1,
                "total": 3,
                "elapsed_s": 2.5,
                "kenshi_version": "1.0.65",
                "kenshilua_version": "0.9.0",
                "cases": [
                    {"suite": "s", "name": "p", "status": "passed", "duration_s": 0.1, "frames": 3},
                    {"suite": "s", "name": "sk", "status": "skipped", "duration_s": 0.0},
                    {"suite": "s", "name": "to", "status": "timeout", "duration_s": 10.0, "error": "timed out"},
                    {"suite": "s", "name": "fl", "status": "failed", "duration_s": 0.2, "error": "line1\nline2"},
                ],
            },
            launcher_mode="preload",
        )
        self.assertIn("SUPPORTED", detailed_report)
        self.assertIn("[PASS] s: p (0.1s, 3f)", detailed_report)
        self.assertIn("[SKIP] s: sk", detailed_report)
        self.assertIn("[TIME] s: to", detailed_report)
        self.assertIn("[FAIL] s: fl", detailed_report)
        self.assertIn("         line2", detailed_report)


class SuiteSelectionTests(unittest.TestCase):
    def test_suite_needs_save_rules(self):
        self.assertFalse(run_kenshi_tests.suite_needs_save("harness-self-test"))
        self.assertFalse(run_kenshi_tests.suite_needs_save("script-loading"))
        self.assertFalse(run_kenshi_tests.suite_needs_save("lib/mygui/ui"))
        self.assertTrue(run_kenshi_tests.suite_needs_save("world-smoke"))
        self.assertTrue(run_kenshi_tests.suite_needs_save("binding-smoke"))
        self.assertTrue(run_kenshi_tests.suite_needs_save("bindings"))
        self.assertTrue(run_kenshi_tests.suite_needs_save("bindings/Ogre"))
        self.assertTrue(run_kenshi_tests.suite_needs_save("bindings/Ogre/SceneNode"))
        self.assertFalse(run_kenshi_tests.suite_needs_save("bindings_other"))

    def test_suites_need_save_respects_menu_only(self):
        self.assertTrue(run_kenshi_tests.suites_need_save(["harness-self-test", "bindings/MyGUI"], menu_only=False))
        self.assertFalse(run_kenshi_tests.suites_need_save(["harness-self-test", "bindings/MyGUI"], menu_only=True))
        self.assertFalse(run_kenshi_tests.suites_need_save(["harness-self-test", "lib/mygui/ui"], menu_only=False))

    def test_wait_for_steam_app_stopped_handles_transient_and_stuck_states(self):
        with mock.patch.object(run_kenshi_tests, "steam_reports_app_running", side_effect=[True, True, False]):
            with mock.patch.object(run_kenshi_tests.time, "sleep"):
                self.assertTrue(run_kenshi_tests.wait_for_steam_app_stopped(timeout_s=1.0, poll_interval_s=0.01))

        with mock.patch.object(run_kenshi_tests, "steam_reports_app_running", return_value=True):
            with mock.patch.object(run_kenshi_tests.time, "sleep"):
                self.assertFalse(run_kenshi_tests.wait_for_steam_app_stopped(timeout_s=0.0, poll_interval_s=0.01))


if __name__ == "__main__":
    unittest.main()
