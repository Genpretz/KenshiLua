#!/usr/bin/env python3
"""
tools/release/package_mod.py

Packages the built mod and its native debug binaries for a GitHub release.

The zip holds bin/KenshiLua/ as a KenshiLua folder and bin/README.md at its
root, the layout players extract into Kenshi's mods directory. Left out:
- files in KenshiLua/logs/ (the empty folder is kept), so local logs never ship;
- the linker outputs next to the DLL (KenshiLua.pdb, .lib, .exp).
KenshiLua-Debug-v<version>.zip holds KenshiLua.dll and its matching KenshiLua.pdb.
The version comes from src/Version.h.

Every run first checks that bin/KenshiLua/plugin/KenshiLua.dll reports that
same version, and fails without writing a zip if it does not. A DLL left over
from another version therefore cannot end up in a release zip.

The Release post-build step runs this script. An existing mod zip for the
current version is kept with its debug zip, if present. Pass --force to
regenerate both from the current build.

Usage:
    # Write the mod and debug zips in bin/release/ for a new version
    python tools/release/package_mod.py

    # Rebuild both zips for the current version
    python tools/release/package_mod.py --force
"""

import argparse
from contextlib import contextmanager
import os
import pathlib
import re
import shutil
import struct
import sys
import tempfile
import zipfile

if os.name == "nt":
    import msvcrt
else:
    import fcntl

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from pdb_identity import dll_pdb_identity, pdb_identity  # noqa: E402
from sync_version import DEFAULT_VERSION_H, PROJECT_ROOT, parse_version_h  # noqa: E402

DEFAULT_BIN_DIR = PROJECT_ROOT / "bin"
MOD_FOLDER = "KenshiLua"
DLL_FILE = "plugin/KenshiLua.dll"
PDB_FILE = "plugin/KenshiLua.pdb"
REQUIRED_FILES = (DLL_FILE, "KenshiLua.mod")
EXCLUDED_CONTENT_DIRS = ("logs", "assets")
EXCLUDED_FILES = (
    PDB_FILE,
    "plugin/KenshiLua.lib",
    "plugin/KenshiLua.exp",
    "gui/KenshiLua_Alternative_GUI.layout",
)


def zip_name(version: str) -> str:
    return f"KenshiLua v{version}.zip"


def dll_versions(dll_data: bytes, name: str) -> list:
    """Returns every version the DLL reports, sorted.

    The DLL holds KENSHILUA_VERSION_FULL from Version.h as a string constant:
    "<name> <major>.<minor>.<patch><suffix>" followed by a NUL byte. A DLL whose
    sources were all compiled against one Version.h reports exactly one version.
    """
    pattern = re.compile(re.escape(name.encode("ascii")) + rb" (\d+\.\d+\.\d+[\x21-\x7e]*)\x00")
    return sorted({match.group(1).decode("ascii") for match in pattern.finditer(dll_data)})


def mod_entries(mod_dir: pathlib.Path):
    """Yields (path on disk, path in zip) for every folder and file of the mod, sorted."""
    yield mod_dir, MOD_FOLDER + "/"
    for root, dirs, files in os.walk(mod_dir):
        dirs.sort()
        root_path = pathlib.Path(root)
        relative_root = root_path.relative_to(mod_dir)
        for name in dirs:
            yield root_path / name, (MOD_FOLDER / relative_root / name).as_posix() + "/"
        if relative_root.parts and relative_root.parts[0] in EXCLUDED_CONTENT_DIRS:
            continue
        for name in sorted(files):
            if (relative_root / name).as_posix() in EXCLUDED_FILES:
                continue
            yield root_path / name, (MOD_FOLDER / relative_root / name).as_posix()


@contextmanager
def release_lock(output_dir: pathlib.Path):
    """Serialize writers since replacing two archives takes two renames."""
    output_dir.mkdir(parents=True, exist_ok=True)
    with (output_dir / ".kenshilua-package.lock").open("a+b") as lock:
        lock.seek(0)
        if os.name == "nt":
            msvcrt.locking(lock.fileno(), msvcrt.LK_LOCK, 1)
        else:
            fcntl.flock(lock.fileno(), fcntl.LOCK_EX)
        yield


def write_release_zips(output: pathlib.Path, debug_output: pathlib.Path,
                       mod_dir: pathlib.Path, readme: pathlib.Path,
                       dll_data: bytes, pdb_data: bytes, *, force: bool) -> bool:
    """Stage both archives before updating the release files."""
    with release_lock(output.parent), tempfile.TemporaryDirectory(dir=output.parent) as temporary:
        if output.exists() and not force:
            return False
        staging = pathlib.Path(temporary)
        staged_mod = staging / output.name
        staged_debug = staging / debug_output.name
        with zipfile.ZipFile(staged_mod, "w", compression=zipfile.ZIP_DEFLATED) as archive:
            for disk_path, archive_path in mod_entries(mod_dir):
                if archive_path != f"{MOD_FOLDER}/{DLL_FILE}":
                    archive.write(disk_path, archive_path)
            archive.writestr(f"{MOD_FOLDER}/{DLL_FILE}", dll_data)
            archive.write(readme, "README.md")
        with zipfile.ZipFile(staged_debug, "w", compression=zipfile.ZIP_DEFLATED) as archive:
            archive.writestr(pathlib.Path(DLL_FILE).name, dll_data)
            archive.writestr(pathlib.Path(PDB_FILE).name, pdb_data)

        previous_mod = staging / "previous-mod.zip"
        previous_debug = staging / "previous-debug.zip"
        if output.exists():
            shutil.copy2(output, previous_mod)
        # Move the old symbols aside before publishing a different DLL.
        if debug_output.exists():
            debug_output.replace(previous_debug)
        try:
            staged_mod.replace(output)
            staged_debug.replace(debug_output)
        except OSError:
            if not staged_mod.exists():
                if previous_mod.exists():
                    previous_mod.replace(output)
                else:
                    output.unlink()
            if previous_debug.exists():
                previous_debug.replace(debug_output)
            raise
    return True


def main() -> int:
    parser = argparse.ArgumentParser(description="Package the built mod and native debug binaries.")
    parser.add_argument("--version-h", type=pathlib.Path, default=DEFAULT_VERSION_H,
                        help="Path to Version.h (default: src/Version.h)")
    parser.add_argument("--bin-dir", type=pathlib.Path, default=DEFAULT_BIN_DIR,
                        help="Build output directory holding KenshiLua/ and README.md (default: bin)")
    parser.add_argument("--output-dir", type=pathlib.Path, default=None,
                        help="Directory for the zips (default: <bin-dir>/release)")
    parser.add_argument("--force", action="store_true",
                        help="Rebuild both zips even if they exist for this version")
    args = parser.parse_args()

    try:
        version_info = parse_version_h(args.version_h)
    except (OSError, ValueError) as error:
        print(f"Error: {error}", file=sys.stderr)
        return 1
    version = version_info["version_str"]

    mod_dir = args.bin_dir / MOD_FOLDER
    readme = args.bin_dir / "README.md"
    missing = [str(mod_dir / name) for name in REQUIRED_FILES if not (mod_dir / name).is_file()]
    if not readme.is_file():
        missing.append(str(readme))
    if missing:
        print("Error: cannot package the mod; missing " + ", ".join(missing), file=sys.stderr)
        return 1

    dll = mod_dir / DLL_FILE
    try:
        dll_data = dll.read_bytes()
    except OSError as error:
        print(f"Error: {error}", file=sys.stderr)
        return 1
    reported = dll_versions(dll_data, version_info["name"])
    if reported != [version]:
        print(f"Error: {dll} reports {', '.join(reported) or 'no version'}, "
              f"but {args.version_h} says {version}. The DLL was not built from this "
              "Version.h; rebuild it before packaging.", file=sys.stderr)
        return 1

    output = (args.output_dir or args.bin_dir / "release") / zip_name(version)
    if output.exists() and not args.force:
        print(f"{output} already exists for v{version}. Keeping it. "
              "Run python tools/release/package_mod.py --force to rebuild both archives.")
        return 0

    pdb = mod_dir / PDB_FILE
    debug_output = output.with_name(f"KenshiLua-Debug-v{version}.zip")
    try:
        pdb_data = pdb.read_bytes()
        if dll_pdb_identity(dll_data) != pdb_identity(pdb_data):
            raise ValueError(f"{pdb} does not match {dll}. Rebuild the Release x64 DLL and PDB together.")
        if not write_release_zips(output, debug_output, mod_dir, readme, dll_data, pdb_data, force=args.force):
            print(f"Another build packaged {output}. Keeping both archives.")
            return 0
    except (OSError, ValueError, struct.error) as error:
        print(f"Error: cannot package the release: {error}", file=sys.stderr)
        return 1

    print(f"Wrote {output}")
    print(f"Wrote {debug_output}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
