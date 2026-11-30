"""Unit tests for transactional staging and journal rollback in tools/testing/staging.py."""

import json
import os
import pathlib
import shutil
import sys
import tempfile
import unittest
from unittest import mock

PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
TESTING_TOOLS_DIR = PROJECT_ROOT / "tools" / "testing"
if str(TESTING_TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TESTING_TOOLS_DIR))

from kenshi_install import (  # noqa: E402
    CONSUMER_MOD_FILE,
    PROVIDER_MOD_FILE,
    KenshiInstallation,
    sha256_file,
)
import staging  # noqa: E402


class LuaRunConfigTests(unittest.TestCase):
    def test_lua_quote_escapes_special_characters(self):
        quoted = staging._lua_quote('C:\\Games\\Kenshi\\"test"\r\nline2')
        self.assertEqual(quoted, '"C:\\\\Games\\\\Kenshi\\\\\\"test\\"\\r\\nline2"')

    def test_generate_lua_run_config_includes_expected_fields(self):
        artifact_dir = pathlib.Path(r"C:\tmp\artifacts\run-1")
        cfg = staging.generate_lua_run_config(
            run_id="run-1",
            artifact_dir=artifact_dir,
            suites=["harness-self-test", "bindings/MyGUI"],
            provider_mod="KenshiLua.mod",
            save_name="kltest_vanilla_1065",
            request_exit=True,
            filter_pattern="MyGUI.Widget.",
            test_timeout_s=12.5,
            world_timeout_s=60.0,
            save_snapshot_as=None,
            menu_only=True,
        )
        self.assertIn('run_id = "run-1"', cfg)
        self.assertIn('suites = { "harness-self-test", "bindings/MyGUI" }', cfg)
        self.assertIn('save_name = "kltest_vanilla_1065"', cfg)
        self.assertIn('filter = "MyGUI.Widget."', cfg)
        self.assertIn("save_snapshot_as = nil", cfg)
        self.assertIn("test_timeout_s = 12.500", cfg)
        self.assertIn("world_timeout_s = 60.000", cfg)
        self.assertIn("request_exit = true", cfg)
        self.assertIn("menu_only = true", cfg)

    def test_generate_lua_run_config_defaults_none_values(self):
        cfg = staging.generate_lua_run_config(
            run_id="run-2",
            artifact_dir=pathlib.Path("/tmp/run-2"),
            suites=["harness-self-test"],
            provider_mod="KenshiLua.mod",
            save_name=None,
            request_exit=False,
        )
        self.assertIn("save_name = nil", cfg)
        self.assertIn('filter = ""', cfg)
        self.assertIn("request_exit = false", cfg)
        self.assertIn("menu_only = false", cfg)

    def test_get_user_kenshi_save_root_uses_localappdata(self):
        with mock.patch.dict(os.environ, {"LOCALAPPDATA": r"C:\FakeLocalAppData"}):
            save_root = staging.get_user_kenshi_save_root()
        self.assertEqual(save_root, pathlib.Path(r"C:\FakeLocalAppData") / "kenshi" / "save")


class StagingTransactionTests(unittest.TestCase):
    def setUp(self):
        self.tmp_dir = pathlib.Path(tempfile.mkdtemp(prefix="kl_staging_test_"))
        self.repo_root = self.tmp_dir / "repo"
        self.game_root = self.tmp_dir / "game"
        self.artifact_dir = self.tmp_dir / "artifacts" / "run-001"
        self.user_save_root = self.tmp_dir / "localappdata" / "kenshi" / "save"
        self.user_save_root.mkdir(parents=True)

        # Fake repository structure required by StagingTransaction.apply()
        (self.repo_root / "lib" / "mygui").mkdir(parents=True)
        (self.repo_root / "lib" / "mygui" / "ui.lua").write_text("return {}\n", encoding="utf-8")

        fixtures_root = self.repo_root / "tests" / "in_game"
        (fixtures_root / "fixtures").mkdir(parents=True)
        (fixtures_root / "fixtures" / CONSUMER_MOD_FILE).write_bytes(b"MOD_HEADER")
        (fixtures_root / "harness" / "scripts" / "init").mkdir(parents=True)
        (fixtures_root / "harness" / "scripts" / "init" / "00_test_bootstrap.lua").write_text(
            "-- bootstrap\n", encoding="utf-8"
        )
        (fixtures_root / "script_loading" / "provider" / "scripts").mkdir(parents=True)
        (fixtures_root / "script_loading" / "provider" / "scripts" / "provider_fixture.lua").write_text(
            "-- provider\n", encoding="utf-8"
        )
        (fixtures_root / "script_loading" / "consumer" / "scripts").mkdir(parents=True)
        (fixtures_root / "script_loading" / "consumer" / "scripts" / "consumer_fixture.lua").write_text(
            "-- consumer\n", encoding="utf-8"
        )

        # Fake DLLs under test
        self.dll_under_test = self.tmp_dir / "build" / "KenshiLua.dll"
        self.dll_under_test.parent.mkdir(parents=True)
        self.dll_under_test.write_bytes(b"NEW_KENSHILUA_DLL")

        self.preload_dll = self.tmp_dir / "build" / "KenshiLuaTestPreload.dll"
        self.preload_dll.write_bytes(b"PRELOAD_DLL")

        # Fake Kenshi installation
        (self.game_root / "data").mkdir(parents=True)
        self.mods_cfg = self.game_root / "data" / "mods.cfg"
        self.mods_cfg.write_text("OriginalMod.mod\n", encoding="ascii")
        (self.game_root / "settings.cfg").write_text("volume=50\n", encoding="ascii")

        self.provider_root = self.game_root / "mods" / "KenshiLua"
        (self.provider_root / "plugin").mkdir(parents=True)
        (self.provider_root / "plugin" / "KenshiLua.dll").write_bytes(b"OLD_KENSHILUA_DLL")
        (self.provider_root / "RE_Kenshi.json").write_text(
            json.dumps({"Plugins": ["plugin/KenshiLua.dll"]}, indent=4) + "\n",
            encoding="utf-8",
        )

        # Third-party mod with PreloadPlugins to verify neutralization & restoration
        self.other_mod_json = self.game_root / "mods" / "OtherMod" / "RE_Kenshi.json"
        self.other_mod_json.parent.mkdir(parents=True)
        self.other_mod_json.write_text(
            json.dumps({"PreloadPlugins": ["other_preload.dll"]}, indent=4) + "\n",
            encoding="utf-8",
        )

        # Malformed third-party RE_Kenshi.json should be ignored gracefully
        self.bad_mod_json = self.game_root / "mods" / "BrokenMod" / "RE_Kenshi.json"
        self.bad_mod_json.parent.mkdir(parents=True)
        self.bad_mod_json.write_text("{ not valid json", encoding="utf-8")

        self.consumer_root = self.game_root / "mods" / "KenshiLua Tests"
        self.exe_path = self.game_root / "kenshi_GOG_x64.exe"
        self.exe_path.write_bytes(b"FAKE_EXE")

        self.install = KenshiInstallation(
            platform="gog",
            game_root=self.game_root,
            executable_path=self.exe_path,
            executable_sha256=sha256_file(self.exe_path),
            hash_supported=True,
            provider_root=self.provider_root,
            consumer_root=self.consumer_root,
            mods_cfg_path=self.mods_cfg,
            re_kenshi_log_path=self.game_root / "RE_Kenshi_log.txt",
            kenshi_log_path=self.game_root / "kenshi.log",
        )

        self.save_fixture_dir = self.tmp_dir / "save_fixture"
        self.save_fixture_dir.mkdir(parents=True)
        (self.save_fixture_dir / "quick.save").write_bytes(b"SAVE_DATA")

    def tearDown(self):
        shutil.rmtree(self.tmp_dir, ignore_errors=True)

    def _make_tx(self, suites=None, save_name=None, save_fixture_dir=None, menu_only=False):
        return staging.StagingTransaction(
            repo_root=self.repo_root,
            install=self.install,
            artifact_dir=self.artifact_dir,
            run_id="gog-test-001",
            dll_under_test=self.dll_under_test,
            preload_dll=self.preload_dll,
            suites=suites or ["harness-self-test"],
            save_name=save_name,
            event_name="Local\\KenshiLuaTestEvent",
            filter_pattern="smoke",
            save_fixture_dir=save_fixture_dir,
            menu_only=menu_only,
        )

    def test_apply_and_restore_round_trip(self):
        orig_dll_hash = sha256_file(self.provider_root / "plugin" / "KenshiLua.dll")
        orig_re_json = (self.provider_root / "RE_Kenshi.json").read_text(encoding="utf-8")
        orig_other_json = self.other_mod_json.read_text(encoding="utf-8")
        orig_mods_cfg = self.mods_cfg.read_text(encoding="ascii")

        # Also create local game_root/save to test dual save staging & cleanup
        (self.game_root / "save").mkdir()

        tx = self._make_tx(
            suites=["script-loading"],
            save_name="kltest_vanilla_1065",
            save_fixture_dir=self.save_fixture_dir,
        )
        with mock.patch.object(staging, "get_user_kenshi_save_root", return_value=self.user_save_root):
            tx.apply()

        # Verify staged artifacts are in place
        self.assertEqual((self.provider_root / "plugin" / "KenshiLua.dll").read_bytes(), b"NEW_KENSHILUA_DLL")
        self.assertTrue((self.provider_root / "lib" / "mygui" / "ui.lua").is_file())
        self.assertTrue((self.provider_root / "plugin" / "KenshiLuaTestPreload.dll").is_file())
        preload_cfg = (self.provider_root / "plugin" / "preload.cfg").read_text(encoding="ascii")
        self.assertIn("event_name=Local\\KenshiLuaTestEvent", preload_cfg)

        staged_re_cfg = json.loads((self.provider_root / "RE_Kenshi.json").read_text(encoding="utf-8"))
        self.assertEqual(staged_re_cfg["PreloadPlugins"], ["plugin/KenshiLuaTestPreload.dll"])

        # Third-party PreloadPlugins neutralized; malformed JSON untouched
        staged_other_cfg = json.loads(self.other_mod_json.read_text(encoding="utf-8"))
        self.assertEqual(staged_other_cfg["PreloadPlugins"], [])
        self.assertEqual(self.bad_mod_json.read_text(encoding="utf-8"), "{ not valid json")

        # Script-loading fixtures & consumer mod staged
        self.assertTrue((self.provider_root / "scripts" / "provider_fixture.lua").is_file())
        self.assertTrue((self.consumer_root / "scripts" / "consumer_fixture.lua").is_file())
        self.assertTrue((self.consumer_root / CONSUMER_MOD_FILE).is_file())
        self.assertTrue((self.consumer_root / "scripts" / "kltest" / "run_config.lua").is_file())

        # Save staged in both user and local save directories
        self.assertTrue((self.user_save_root / "kltest_vanilla_1065" / "quick.save").is_file())
        self.assertTrue((self.game_root / "save" / "kltest_vanilla_1065" / "quick.save").is_file())

        # mods.cfg updated deterministically
        self.assertEqual(
            self.mods_cfg.read_text(encoding="ascii"),
            f"{PROVIDER_MOD_FILE}\n{CONSUMER_MOD_FILE}\n",
        )

        # Simulate game mutating settings.cfg during the run
        (self.game_root / "settings.cfg").write_text("volume=99\n", encoding="ascii")

        # Restore and verify complete rollback
        errors = tx.restore()
        self.assertEqual(errors, [])

        self.assertEqual(sha256_file(self.provider_root / "plugin" / "KenshiLua.dll"), orig_dll_hash)
        self.assertEqual((self.provider_root / "RE_Kenshi.json").read_text(encoding="utf-8"), orig_re_json)
        self.assertEqual(self.other_mod_json.read_text(encoding="utf-8"), orig_other_json)
        self.assertEqual(self.mods_cfg.read_text(encoding="ascii"), orig_mods_cfg)
        self.assertEqual((self.game_root / "settings.cfg").read_text(encoding="ascii"), "volume=50\n")

        self.assertFalse((self.provider_root / "plugin" / "KenshiLuaTestPreload.dll").exists())
        self.assertFalse((self.provider_root / "lib").exists())
        self.assertFalse((self.provider_root / "scripts").exists())
        self.assertFalse(self.consumer_root.exists())
        self.assertFalse((self.user_save_root / "kltest_vanilla_1065").exists())
        self.assertFalse((self.game_root / "save" / "kltest_vanilla_1065").exists())

        # Replaying the journal a second time is safe and produces no errors
        self.assertEqual(staging.replay_journal(tx.journal_path), [])

    def test_apply_skips_script_loading_fixtures_and_newgame_save(self):
        tx = self._make_tx(
            suites=["harness-self-test"],
            save_name="@newgame:1",
            save_fixture_dir=self.save_fixture_dir,
        )
        with mock.patch.object(staging, "get_user_kenshi_save_root", return_value=self.user_save_root):
            tx.apply()

        self.assertFalse((self.provider_root / "scripts" / "provider_fixture.lua").exists())
        self.assertFalse((self.consumer_root / "scripts" / "consumer_fixture.lua").exists())
        self.assertEqual(list(self.user_save_root.iterdir()), [])
        self.assertEqual(tx.restore(), [])

    def test_apply_refuses_existing_preload_plugins_and_can_rollback_partial_stage(self):
        (self.provider_root / "RE_Kenshi.json").write_text(
            json.dumps({"PreloadPlugins": ["already_there.dll"]}),
            encoding="utf-8",
        )
        tx = self._make_tx()
        with self.assertRaisesRegex(RuntimeError, "Existing PreloadPlugins"):
            tx.apply()

        # Partial changes staged before the failure should roll back cleanly
        self.assertEqual(tx.restore(), [])
        self.assertEqual((self.provider_root / "plugin" / "KenshiLua.dll").read_bytes(), b"OLD_KENSHILUA_DLL")
        self.assertFalse((self.provider_root / "plugin" / "KenshiLuaTestPreload.dll").exists())

    def test_replay_journal_reports_missing_backup_and_hash_mismatch(self):
        self.assertEqual(staging.replay_journal(self.tmp_dir / "nonexistent.json"), [])

        target_missing_backup = self.game_root / "missing_backup_target.txt"
        target_missing_backup.write_text("modified", encoding="utf-8")

        target_bad_hash = self.game_root / "bad_hash_target.txt"
        target_bad_hash.write_text("modified", encoding="utf-8")
        corrupt_backup = self.tmp_dir / "corrupt_backup.txt"
        corrupt_backup.write_text("corrupted_content", encoding="utf-8")

        journal_path = self.tmp_dir / "journal.json"
        journal_path.write_text(
            json.dumps(
                {
                    "run_id": "test",
                    "entries": [
                        {
                            "kind": "file",
                            "target": str(target_missing_backup),
                            "existed": True,
                            "backup": str(self.tmp_dir / "does_not_exist.bak"),
                            "sha256": "DEADBEEF",
                        },
                        {
                            "kind": "file",
                            "target": str(target_bad_hash),
                            "existed": True,
                            "backup": str(corrupt_backup),
                            "sha256": "0" * 64,
                        },
                    ],
                }
            ),
            encoding="utf-8",
        )

        errors = staging.replay_journal(journal_path)
        self.assertEqual(len(errors), 2)
        self.assertTrue(any("SHA-256 mismatch" in e for e in errors))
        self.assertTrue(any("Missing backup" in e for e in errors))

    def test_record_file_rejects_directory_target(self):
        tx = self._make_tx()
        dir_target = self.tmp_dir / "a_directory"
        dir_target.mkdir()
        with self.assertRaises(IsADirectoryError):
            tx._record_file(dir_target)

    def test_plan_summary_contains_metadata(self):
        tx = self._make_tx(suites=["bindings/Ogre"], save_name="kltest_vanilla_1065")
        summary = tx.plan_summary()
        self.assertEqual(summary["platform"], "gog")
        self.assertEqual(summary["suites"], ["bindings/Ogre"])
        self.assertEqual(summary["filter"], "smoke")
        self.assertEqual(summary["save_name"], "kltest_vanilla_1065")


if __name__ == "__main__":
    unittest.main()
