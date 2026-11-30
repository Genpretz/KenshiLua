"""Python unittest wrapper exposing KenshiLua's in-game test suites to VS Code's Testing panel.

Each test invokes tools/testing/run_kenshi_tests.py for a platform and suite selection.
Run individual suites from VS Code's Testing sidebar (each test launches Kenshi.exe,
runs the selected Lua harness suites, restores game files, and reports pass/fail).

Optional environment variables:
  KENSHILUA_TEST_FILTER  Passed through as --filter to narrow cases within a suite.
"""

import os
import pathlib
import subprocess
import sys
import unittest
from typing import List

PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
RUNNER_SCRIPT = PROJECT_ROOT / "tools" / "testing" / "run_kenshi_tests.py"

SMOKE_SUITES = "harness-self-test,script-loading,world-smoke,binding-smoke"


class _InGameRunnerBase(unittest.TestCase):
    PLATFORM = "gog"

    def _run_in_game(self, suites: str, menu_only: bool = False) -> None:
        cmd: List[str] = [
            sys.executable,
            str(RUNNER_SCRIPT),
            "--platform",
            self.PLATFORM,
            "--suite",
            suites,
        ]
        if menu_only:
            cmd.append("--menu-only")

        extra_filter = os.environ.get("KENSHILUA_TEST_FILTER", "").strip()
        if extra_filter:
            cmd.extend(["--filter", extra_filter])

        proc = subprocess.run(
            cmd,
            cwd=str(PROJECT_ROOT),
            capture_output=True,
            text=True,
            check=False,
        )
        if proc.stdout:
            print(proc.stdout)
        if proc.stderr:
            print(proc.stderr, file=sys.stderr)

        if proc.returncode != 0:
            details = "\n".join(part for part in (proc.stdout.strip(), proc.stderr.strip()) if part)
            self.fail(
                f"In-game test run failed (platform={self.PLATFORM}, suite={suites}, "
                f"exit={proc.returncode}):\n{details}"
            )


class _PlatformSuitesMixin:
    def test_harness_self_test(self):
        self._run_in_game("harness-self-test")

    def test_smoke(self):
        self._run_in_game(SMOKE_SUITES)

    def test_lib_mygui_ui(self):
        self._run_in_game("lib/mygui/ui")

    def test_bindings_mygui_menu_only(self):
        self._run_in_game("bindings/MyGUI", menu_only=True)

    def test_bindings_mygui(self):
        self._run_in_game("bindings/MyGUI")

    def test_bindings_ogre(self):
        self._run_in_game("bindings/Ogre")

    def test_bindings_all(self):
        self._run_in_game("bindings")

    def test_all(self):
        self._run_in_game("all")


@unittest.skipUnless(sys.platform == "win32", "In-game Kenshi tests require Windows")
class GOGInGameTests(_PlatformSuitesMixin, _InGameRunnerBase):
    PLATFORM = "gog"


@unittest.skipUnless(sys.platform == "win32", "In-game Kenshi tests require Windows")
class SteamInGameTests(_PlatformSuitesMixin, _InGameRunnerBase):
    PLATFORM = "steam"


@unittest.skipUnless(sys.platform == "win32", "In-game Kenshi tests require Windows")
class AllPlatformsInGameTests(_InGameRunnerBase):
    PLATFORM = "all"

    def test_smoke(self):
        self._run_in_game(SMOKE_SUITES)


if __name__ == "__main__":
    unittest.main()
