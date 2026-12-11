# Development Tools Guide

Run these commands from the repository root with a modern Python 3 installation. In the examples, `python` must resolve to that installation.

## Binding scaffolds

| Script | Purpose | Output |
| --- | --- | --- |
| `bindings/generate_class.py` | Generates Lua class-binding scaffolds from a KenshiLib header. Existing bindings, known classes, and registered enums are discovered automatically. | `tools/generated/` by default |
| `bindings/generate_structs.py` | Generates bindings for standalone and nested structs. Use `--include-classes` to also process class-like layouts. | `tools/generated/struct/` by default |
| `bindings/generate_enums.py` | Generates enum-binding source and header files from a header. | `tools/generated/enum/` |

Generate class bindings from a header:

```powershell
python tools/bindings/generate_class.py extern/KenshiLib/Include/kenshi/Building/FarmBuilding.h
```

Override the destination when needed:

```powershell
python tools/bindings/generate_class.py extern/KenshiLib/Include/kenshi/Building/FarmBuilding.h --write-dir path/to/output
```

The class-binding generator automatically discovers bindings in `src/Bindings`, registered enums in `src/Bindings/**/*EnumBinding.cpp`, and their associated headers. `--bind-map`, `--classes`, and `--enums` remain available for one-off additions or overrides.

Generated FastArray consumers report their required container specialization and element metadata in comments for review against `src/Lua/Containers/RegisterArrays.cpp`. Add or reuse the central definition before integrating the scaffold; class binding files must not register container specializations. See the [container catalog guide](../src/Lua/Containers/README.md#adding-or-changing-a-specialization).

## Documentation and audits

| Script | Purpose | Output |
| --- | --- | --- |
| `docs/generate_bindings_reference.py` | Generates the general Lua bindings reference. | `docs/BindingsReference.md` |
| `docs/generate_mygui_reference.py` | Generates the MyGUI Lua bindings reference. | `docs/MyGUIReference.md` |
| `docs/generate_enums_reference.py` | Generates the enum reference from `src/Bindings/**/*EnumBinding.cpp`. | `docs/EnumsReference.md` |
| `docs/generate_callbacks_reference.py` | Generates the callbacks reference from callback and hook declarations. | `docs/CallbacksReference.md` |
| `luals/generate_definitions.py` | Generates the versioned LuaLS definitions from reviewed metadata and runtime registries. | `luals/generated/kenshilua.lua`, `luals/addon/kenshilua/library/kenshilua.lua` |
| `luals/generate_binding_inventory.py` | Inventories bindings reachable from the runtime registration graph without inferring signatures. | `luals/generated/binding_inventory.json` |
| `luals/generate_coverage_report.py` | Compares inventoried bindings with reviewed LuaLS metadata and reports remaining coverage gaps. | `luals/generated/coverage_report.json` |
| `luals/check_fixtures.py` | Checks LuaLS regression fixtures against the generated definitions. | LuaLS diagnostic result |
| `audit/generate_unbound_reference.py` | Reports unsupported or unbound types and methods. | `docs/UnboundReference.md` |

Each documentation and audit script can be run directly, for example:

```powershell
python tools/docs/generate_bindings_reference.py
python tools/docs/generate_enums_reference.py
python tools/luals/generate_definitions.py --check
python tools/luals/generate_binding_inventory.py --check
python tools/luals/generate_coverage_report.py --check
python tools/luals/check_fixtures.py --luals C:/path/to/lua-language-server.exe
python tools/luals/check_fixtures.py --workspace --luals C:/path/to/lua-language-server.exe
python -m unittest discover -s tests/luals -p "test_*.py"
python tools/audit/generate_unbound_reference.py
```

Review generated documentation before committing it.

The binding inventory follows the container collectors reachable from startup across `src/Lua/Containers/`, reads their shared `*Types.h` aliases and `KENSHILUA_DEFINE_CONTAINER` entries, and records factory aliases from those definitions. It rejects duplicate metatable names, conflicting factory aliases, unreachable definitions, and container registration calls in class binding sources. C++ type identity and runtime registration still require the native build and game checks.

### LuaLS descriptions

Maintain hover text in the checked-in metadata, rather than editing generated Lua files:

- luals/metadata/runtime.json holds reviewed Lua contracts, function signatures, and aliases.
- luals/metadata/kenshilib_descriptions.json holds persistent class, method, property, function, global, and enum summaries for KenshiLib engine bindings.
- luals/metadata/mygui_descriptions.json holds persistent class, method, property, alias, and global summaries for MyGUI bindings. Use runtime Lua names as keys, including dotted names for nested classes.
- `luals/generated/kenshilua.lua` and the addon library are outputs. Regeneration reads the metadata and preserves reviewed descriptions.

These files are the only description sources. A method without an entry on its own class uses the entry from the nearest parent class, prefixed with `Inherited API from`. Generation fails if runtime.json contains a `description` or `descriptions` key, or if a catalog entry is never shown, for example because it names an unbound member, a member registered only on a parent class, or an `_NV_` dispatch helper. After editing descriptions, run `python tools/luals/generate_definitions.py` to update both definition libraries.

## Release utilities

`release/sync_version.py` checks or updates the version embedded in the mod file from `src/Version.h`.

```powershell
python tools/release/sync_version.py --check
python tools/release/sync_version.py --update
```

Use `python tools/release/sync_version.py --help` for input/output overrides.

The Release post-build step writes the GitHub release archives to `bin/release/` using the version in `src/Version.h`. The first Release build after a version bump creates the archives, and later builds keep them.

- `release/package_mod.py` writes `KenshiLua v<version>.zip` from `bin/KenshiLua/` and `bin/README.md` (copied from `assets/package/README.md` by the build). The mod archive excludes linker outputs and log files. The script checks the staged DLL version on every run.
- The same script writes `KenshiLua-Debug-v<version>.zip` with `KenshiLua.dll` and `KenshiLua.pdb` at its root. Before writing either archive, it checks that the DLL and PDB have the same linker GUID and age. Both archives contain the same DLL bytes. If a mod archive already exists, the script keeps it and any accompanying debug archive. Use `--force` to rebuild the pair together.
- `release/package_luals_addon.py` writes `KenshiLua-LuaLS-Addon-v<version>.zip`. It never packages definitions generated for another version; it warns instead, without failing the build.

```powershell
python tools/release/package_mod.py --force
python tools/release/package_luals_addon.py --force
```

Attach the debug archive alongside the mod archive from the same packaging run. For crash dump analysis, extract the debug archive and point Visual Studio or WinDbg at that folder for the binaries and symbols. Check out the matching release tag if the debugger needs source files.

## Standalone C++ and runner unit tests

Fast offline unit tests cover both the Python test runner's staging/rollback logic and engine-free C++ core code (`BindingHelpers`, `EventSystem`, `LuaState`, `LuaLock`, `Config`, `KeyCodes`, `PathUtils`):

```powershell
python -m unittest discover -s tests/tools -p "test_*.py"
msbuild tests/native/KenshiLuaNativeTests.vcxproj -p:Configuration=Release -p:Platform=x64
tests\native\bin\KenshiLuaNativeTests.exe
```

VS Code's **Testing** sidebar discovers all four folders under `tests/` (`luals`, `tools`, `native`, and `in_game`) via `.vscode/settings.json`. Click the play button on a specific folder or suite—in-game tests under `tests/in_game/test_in_game.py` invoke `run_kenshi_tests.py` and launch Kenshi, so avoid running the top-level root when you only want offline unit tests. For filtered in-game runs, use the `In-Game Tests: Run Filtered` task in `.vscode/tasks.json` or set `KENSHILUA_TEST_FILTER`.

## In-game automated testing

`testing/run_kenshi_tests.py` executes automated, non-interactive in-game integration test suites against supported Kenshi v1.0.65 installations (GOG and Steam).

| Script | Purpose | Output |
| --- | --- | --- |
| `testing/run_kenshi_tests.py` | Launches Kenshi, handles launcher dismissal, drives test suites via Lua coroutine harness, and records JUnit XML and event streams. | `scratch/kenshi-tests/<run_id>/` |
| `testing/generate_binding_suite.py` | Generates the comprehensive binding inventory test suite verifying runtime registration of all classes, methods, properties, and enum constants. | `tests/in_game/harness/scripts/kltest/suites/binding_inventory.lua` |

### Basic usage

Run all default suites across both supported installations sequentially:

```powershell
python tools/testing/run_kenshi_tests.py --platform all --suite harness-self-test,script-loading,world-smoke,binding-smoke
```

Run on a specific platform:

```powershell
python tools/testing/run_kenshi_tests.py --platform gog
python tools/testing/run_kenshi_tests.py --platform steam
```

Steam runs need the Steam client signed in; if it is not running, the runner starts Steam and waits up to 120 seconds for sign-in. Steam will not start the game while it counts Kenshi as running, which includes an FCS started through Steam, so the runner stops with an error in that case. The runner stages the DLL and the checkout's `lib/` modules into the copy of the KenshiLua mod that Kenshi loads: a local `mods/KenshiLua` folder takes precedence over the Steam Workshop item.

Filter test cases by name:

```powershell
python tools/testing/run_kenshi_tests.py --platform gog --filter "cross-mod"
```

Preview staging actions without modifying any game files:

```powershell
python tools/testing/run_kenshi_tests.py --platform gog --dry-run
```

Bootstrap or refresh the deterministic vanilla save fixture (`kltest_vanilla_1065`):

```powershell
python tools/testing/run_kenshi_tests.py --platform gog --prepare-save-fixture
```

Recover or replay a staging journal manually if an external process abort occurred:

```powershell
python tools/testing/run_kenshi_tests.py --recover-journal scratch/kenshi-tests/<run_id>/journal.json
```

### Safety and isolation

- **Transactional staging**: Every staged file (`mods.cfg`, `RE_Kenshi.json`, consumer mod scripts) is backed up before modification and tracked in a `journal.json` transaction. On run completion, timeout, or crash, files are verified against their pre-run SHA-256 hashes and restored.
- **Preload plugin neutralization**: Third-party `PreloadPlugins` in `mods/**/RE_Kenshi.json`, and on Steam in Kenshi's Workshop content folder, are temporarily neutralized during the test run to prevent modal dialog crashes and launcher hooks, and restored on exit.
- **Save isolation**: User saves are never modified. Staged save fixtures are copied into isolated paths and cleaned up on teardown.
- **Crash and stall detection**: The runner monitors `RE_Kenshi_log.txt` for crash signatures to terminate failed runs immediately without waiting for timeouts.

## Generated files

`tools/generated/` is a scratch area for generated binding scaffolds and is ignored by Git. Move reviewed files into their final source locations deliberately.
