"""Python unittest bridge for the standalone C++ unit test executable.

Running these tests from VS Code's Testing panel or `python -m unittest`
invokes `tests/native/bin/KenshiLuaNativeTests.exe` per suite.
Build the binary first with:
    msbuild tests/native/KenshiLuaNativeTests.vcxproj -p:Configuration=Release -p:Platform=x64
"""

import pathlib
import subprocess
import sys
import unittest

PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
NATIVE_TEST_EXE = PROJECT_ROOT / "tests" / "native" / "bin" / "KenshiLuaNativeTests.exe"


@unittest.skipUnless(sys.platform == "win32", "Native C++ unit tests require Windows")
class NativeCppTests(unittest.TestCase):
    def _run_suite(self, suite_prefix: str) -> None:
        if not NATIVE_TEST_EXE.is_file():
            self.fail(
                f"Native test binary not found at {NATIVE_TEST_EXE}. Build it with:\n"
                "  msbuild tests/native/KenshiLuaNativeTests.vcxproj -p:Configuration=Release -p:Platform=x64"
            )
        proc = subprocess.run(
            [str(NATIVE_TEST_EXE), "--filter", f"{suite_prefix}."],
            cwd=str(PROJECT_ROOT),
            capture_output=True,
            text=True,
            check=False,
        )
        if proc.returncode != 0:
            output = "\n".join(part for part in (proc.stdout.strip(), proc.stderr.strip()) if part)
            self.fail(f"Native suite '{suite_prefix}' failed (exit {proc.returncode}):\n{output}")

    def test_binding_helpers(self):
        self._run_suite("BindingHelpers")

    def test_event_system(self):
        self._run_suite("EventSystem")

    def test_lua_state(self):
        self._run_suite("LuaState")

    def test_lua_lock(self):
        self._run_suite("LuaLock")

    def test_config(self):
        self._run_suite("Config")

    def test_key_codes(self):
        self._run_suite("KeyCodes")

    def test_path_utils(self):
        self._run_suite("PathUtils")


if __name__ == "__main__":
    unittest.main()
