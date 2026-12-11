"""Release packaging checks for MSVC symbol identities and cached archives."""

import pathlib
import struct
import subprocess
import sys
import tempfile
import unittest
import zipfile

PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
PACKAGER = PROJECT_ROOT / "tools" / "release" / "package_mod.py"
GUID = b"\x01" * 16
VERSION = "0.4.0-alpha"


def release_dll(guid):
    dll = bytearray(0x240)
    dll[:2] = b"MZ"
    struct.pack_into("<I", dll, 0x3C, 0x80)
    struct.pack_into("<4sHH12xH", dll, 0x80, b"PE\0\0", 0x8664, 1, 240)
    optional_header = 0x98
    struct.pack_into("<H", dll, optional_header, 0x20B)
    struct.pack_into("<I", dll, optional_header + 108, 16)
    struct.pack_into("<II", dll, optional_header + 112 + 6 * 8, 0x1000, 28)
    struct.pack_into("<III", dll, optional_header + 240 + 12, 0x1000, 0x40, 0x200)
    struct.pack_into("<12xII4xI", dll, 0x200, 2, 24, 0x220)
    struct.pack_into("<4s16sI", dll, 0x220, b"RSDS", guid, 3)
    return dll + f"KenshiLua {VERSION}\0".encode("ascii")


def release_pdb():
    # The stream 1 pointer sits on the last directory page, whose pointer is
    # stored on a second, noncontiguous directory map page.
    block_size = 512
    directory_blocks = list(range(6, 135))
    info_block = 135
    pdb = bytearray(136 * block_size)
    stream_count = 16383
    directory = struct.pack("<IIII", stream_count, 0xFFFFFFFF, 28, 0xFFFFFFFF)
    directory += b"\xff" * (4 * (stream_count - 3)) + struct.pack("<I", info_block)
    struct.pack_into("<32s7I", pdb, 0, b"Microsoft C/C++ MSF 7.00\r\n\x1aDS\0\0\0",
                     block_size, 1, 136, len(directory), 0, 3, 5)
    struct.pack_into("<128I", pdb, 3 * block_size, *directory_blocks[:-1])
    struct.pack_into("<I", pdb, 5 * block_size, directory_blocks[-1])
    pdb[6 * block_size:6 * block_size + len(directory)] = directory
    struct.pack_into("<III16s", pdb, info_block * block_size, 20000404, 0, 3, GUID)
    return pdb


class PackageModTests(unittest.TestCase):
    def setUp(self):
        self.bin_dir = pathlib.Path(self.enterContext(tempfile.TemporaryDirectory()))
        mod = self.bin_dir / "KenshiLua"
        plugin = mod / "plugin"
        plugin.mkdir(parents=True)
        self.dll = plugin / "KenshiLua.dll"
        self.pdb = plugin / "KenshiLua.pdb"
        self.dll.write_bytes(release_dll(GUID))
        self.pdb.write_bytes(release_pdb())
        (mod / "KenshiLua.mod").touch()
        (plugin / "KenshiLua.lib").touch()
        (self.bin_dir / "README.md").touch()
        self.version_h = self.bin_dir / "Version.h"
        self.version_h.write_text('#define KENSHILUA_VERSION_MAJOR 0\n'
                                  '#define KENSHILUA_VERSION_MINOR 4\n'
                                  '#define KENSHILUA_VERSION_PATCH 0\n'
                                  '#define KENSHILUA_VERSION_SUFFIX "-alpha"\n', encoding="utf-8")
        self.mod_zip = self.bin_dir / "release" / f"KenshiLua v{VERSION}.zip"
        self.debug_zip = self.mod_zip.with_name(f"KenshiLua-Debug-v{VERSION}.zip")

    def package(self, *args):
        return subprocess.run([sys.executable, "-B", str(PACKAGER), "--bin-dir", str(self.bin_dir),
                               "--version-h", str(self.version_h), *args], capture_output=True, text=True)

    def test_package_matching_release_and_reject_mismatched_force(self):
        result = self.package()
        self.assertEqual(result.returncode, 0, result.stderr)
        with zipfile.ZipFile(self.mod_zip) as mod, zipfile.ZipFile(self.debug_zip) as debug:
            self.assertEqual(debug.namelist(), ["KenshiLua.dll", "KenshiLua.pdb"])
            self.assertEqual(debug.read("KenshiLua.dll"), mod.read("KenshiLua/plugin/KenshiLua.dll"))
            self.assertEqual(debug.read("KenshiLua.pdb"), self.pdb.read_bytes())
            self.assertNotIn("KenshiLua/plugin/KenshiLua.pdb", mod.namelist())
            self.assertNotIn("KenshiLua/plugin/KenshiLua.lib", mod.namelist())

        existing = (self.mod_zip.read_bytes(), self.debug_zip.read_bytes())
        self.dll.write_bytes(release_dll(b"\x02" * 16))
        result = self.package("--force")
        self.assertEqual(result.returncode, 1)
        self.assertIn("does not match", result.stderr)
        self.assertEqual(existing, (self.mod_zip.read_bytes(), self.debug_zip.read_bytes()))

    def test_cached_mod_does_not_backfill_debug_archive(self):
        self.mod_zip.parent.mkdir()
        self.mod_zip.write_bytes(b"cached release")
        self.pdb.unlink()
        result = self.package()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(self.mod_zip.read_bytes(), b"cached release")
        self.assertFalse(self.debug_zip.exists())
