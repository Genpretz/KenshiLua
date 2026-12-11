# Development Tools Guide

Run these commands from the repository root with a modern Python 3 installation. In the examples, `python` must resolve to that installation.

## Binding libraries

One generator produces the C++ Lua bindings for every library in one house style
(see the [Ogre bindings plan](../docs/in_progress/OgreBindingsPlan.md), section 6).
Each binding tree carries a `src/Bindings/<Library>/binding.toml` that the registry
(`tools/bindings/bindgen/registry.py`) discovers: Ogre and MyGUI are `managed` (files
regenerated in place and checked for drift), and Kenshi is `scaffold` (files written to
`tools/generated/` and moved in by hand, as before).

| Script | Purpose | Output |
| --- | --- | --- |
| `bindings/generate.py parse` | Parses the configured SDK headers with libclang into the binding model. The only command that needs libclang (`tools/bindings/requirements.txt`). | `tools/bindings/models/<Library>.json` (committed) |
| `bindings/generate.py emit` | Emits binding files from the committed model: `--class` for single classes, `--all` for the library plus `Register.cpp` and `<Library>EnumBinding.cpp`. | `src/Bindings/<Library>/` for managed libraries, `tools/generated/` for scaffolds, or `--out DIR` |
| `bindings/generate.py check` | Verifies that managed files match a fresh emit and are listed in the project. | exit code |
| `bindings/generate.py explain` | Prints each member's decision, skip reason, link evidence and near-miss exports. | console |
| `bindings/check_binding_structure.py` | Classifies binding sources as managed, manual or legacy and checks the structure rules (plan section 6.5); legacy files are report-only. | `path:line: rule message` |

```powershell
python -m pip install -r tools/bindings/requirements.txt
python tools/bindings/generate.py parse  --library Ogre [--lenient] [--libclang PATH]
python tools/bindings/generate.py emit   --library Ogre --class SceneNode [--class Node ...] | --all
python tools/bindings/generate.py emit   --library Kenshi --class FarmBuilding [--out tools/generated/]
python tools/bindings/generate.py check  --library Ogre | --all
python tools/bindings/generate.py explain --library Ogre --class SceneNode [--method translate]
python tools/bindings/check_binding_structure.py [--library ...]
```

`parse` runs on developer machines only and records the SHA-256 of its inputs, read with
CRLF as LF so a Linux checkout gives the same hash; `emit`, `check` and `explain` refuse a
stale model. The parser needs the VS2010 and Windows SDK
7.1 headers (`KENSHILUA_VC10_INCLUDE`, `KENSHILUA_SDK71_INCLUDE`) and `BOOST_ROOT`, so it
sees the STL the build uses; `KENSHILUA_LIBCLANG` points at a `libclang.dll` other than
the wheel's. Member decisions follow `binding.toml`: allowlists, `deny = { name = "reason" }`
entries, the out-argument rules (`out_params`, `out_scalars`, and `single_value_pointers` for
pointers confirmed to hold one value), the unknown-pointer rule, table math types, owned value types
(a template instance such as `"MyGUI::types::TPoint<int>" = { lua = "IntPoint" }` binds that instance),
`SharedPtr` types and polymorphic push hooks. A `[[classes]]` entry with `legacy = true` keeps
that class hand-written while its library migrates (no class uses it today), and `binding = "<Name>Binding"` renames the C++ class and
files when another library already has `<LuaName>Binding`; `emit` refuses such a clash. A pure
virtual member is bound without an export, because the call goes through the object's vtable.
`[types] enum_structs` makes a struct wrapping an enum (`MyGUI::Align`) the integer of that enum,
with its member functions on the constant table; `[types.lua_arrays]` makes a `std::vector` passed
or returned by value a Lua array; `[rules] read_only_references` lists members whose non-const
reference argument the callee only reads; and `after_call = { member = "statement;" }` on a
`[[classes]]` entry runs a statement after that member's call (MyGUI widget tracking), and
`before_call` runs one after the arguments are read, before the call (the Ogre index checks that
raise an error for an index the engine would use unchecked). A
`[types.tables]` entry's `luals_literal` gives the plain Lua tables its reader also accepts, so the
LuaLS definitions take `{x = 1, y = 2, z = 3}` where an `Ogre.Vector3` is expected; arguments of a
value type also list the types C++ converts to it implicitly (`Ogre.Radian|Ogre.Degree`).
A polymorphic push hook with `derived = true` also pushes every class derived from its type (MyGUI
widgets), and `[rules] bind_macros` names macros whose members bind like any other (MyGUI's RTTI
macros). A defaulted argument Lua cannot pass ends the Lua call there; the provenance line then ends
in `, args N`, which the docs and LuaLS tools read. Overloads Lua cannot tell apart lose only the
argument count where they collide.
A `<Class>Binding.manual.cpp` companion next
to a generated file is picked up by `emit --all`, which makes `Register.cpp` call its
`registerManual_<Class>`. Each member a companion registers needs a
`// lua: name(arg: type) -> type` comment, from which the inventory, the LuaLS definitions and the
reference take its signature; a hand-written class inside a managed library (the MyGUI enumerator
snapshots) is documented the same way.

Kenshi scaffolds keep the earlier conventions: FastArray fields report their required
container specialization and element metadata in comments for review against
`src/Lua/Containers/RegisterArrays.cpp`, and class binding files never register container
specializations. Add or reuse the central definition before integrating the scaffold. See
the [container catalog guide](../src/Lua/Containers/README.md#adding-or-changing-a-specialization).

## Documentation and audits

| Script | Purpose | Output |
| --- | --- | --- |
| `docs/generate_bindings_reference.py` | Generates the Kenshi bindings reference and one reference per managed library (signatures from provenance lines and `// lua:` comments, properties from `__getters`/`__setters`, constants from the class table, enum-struct functions from their constant table, skipped members from the skip blocks, and an Events section from `src/Bindings/<Library>/events.json`). Kenshi arguments and results that its body matching misses come from the committed binding inventory, so run `luals/generate_binding_inventory.py` first. A hand-written overview is read from `tools/docs/preambles/<output name>` when present. | `docs/BindingsReference.md`, `docs/OgreReference.md`, `docs/MyGUIReference.md` |
| `docs/generate_enums_reference.py` | Generates the enum reference from `src/Bindings/**/*EnumBinding.cpp`, one top-level section per library. | `docs/EnumsReference.md` |
| `docs/generate_callbacks_reference.py` | Generates the callbacks reference from callback and hook declarations. | `docs/CallbacksReference.md` |
| `luals/generate_definitions.py` | Generates the versioned LuaLS definitions from reviewed metadata and runtime registries. | `luals/generated/kenshilua.lua`, `luals/addon/kenshilua/library/kenshilua.lua` |
| `luals/generate_binding_inventory.py` | Inventories bindings reachable from the runtime registration graph without inferring signatures. | `luals/generated/binding_inventory.json` |
| `luals/generate_coverage_report.py` | Compares inventoried bindings with reviewed LuaLS metadata and reports remaining coverage gaps. | `luals/generated/coverage_report.json` |
| `luals/check_fixtures.py` | Checks LuaLS regression fixtures against the generated definitions. | LuaLS diagnostic result |
| `audit/generate_unbound_reference.py` | Reports unsupported or unbound types and methods, one section per library, with the generator's skip reasons grouped into buckets. | `docs/UnboundReference.md` |

Each documentation and audit script can be run directly, for example:

```powershell
python tools/luals/generate_binding_inventory.py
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

`release/sync_version.py` checks or updates the version embedded in the mod file from `src/Version.h`: the version string in the mod description, and the header integer `KENSHILUA_MOD_VERSION`. A version bump raises that integer by one. Before 1.0 it does not spell out the version: 0.3.14-alpha is 44 and 0.4.0-alpha is 45.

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
| `testing/generate_binding_suite.py` | Generates the binding inventory test suite verifying runtime registration of the Kenshi library's classes, methods, properties, and enum constants. MyGUI and Ogre are covered by the per-class layout from `testing/generate_binding_tests.py`. | `tests/in_game/harness/scripts/kltest/suites/binding_inventory.lua` |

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

Run the cases for one of KenshiLua's own Lua modules. These suites are named `lib/<module path>`, live in `tests/in_game/harness/scripts/kltest/suites/lib_<module>.lua` and need no save:

```powershell
python tools/testing/run_kenshi_tests.py --platform gog --suite lib/mygui/ui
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

### Per-class binding tests

`testing/generate_binding_tests.py` builds the per-class in-game binding test layout from `luals/generated/binding_inventory.json`, the enum binding sources and the provider maps under `tests/in_game/harness/providers/<Library>.json`. A library joins the layout when its provider map exists; `MyGUI` and `Ogre` are in it today.

| Input or output | Path |
| --- | --- |
| Provider map (hand-maintained) | `tests/in_game/harness/providers/<Library>.json` |
| Shared baseline helpers (hand-written) | `tests/in_game/harness/scripts/kltest/baseline.lua` |
| Generated baseline per class | `tests/in_game/harness/scripts/kltest/suites/bindings/<Library>/<Class>.baseline.lua` |
| Hand-written cases per class (optional) | `tests/in_game/harness/scripts/kltest/suites/bindings/<Library>/<Class>.lua` |
| Generated manifest loaded by the bootstrap | `tests/in_game/harness/scripts/kltest/suites/bindings/manifest.lua` |
| Generated runtime provider tables | `tests/in_game/harness/scripts/kltest/providers/<Library>.lua`, `providers/init.lua` |
| Generated coverage report | `tests/in_game/coverage/binding_test_coverage.json`, `docs/BindingTestCoverage.md` |

```powershell
python tools/testing/generate_binding_tests.py                       # regenerate every joined library
python tools/testing/generate_binding_tests.py --library MyGUI       # regenerate one library's baselines
python tools/testing/generate_binding_tests.py --check               # CI: committed outputs are current
python tools/testing/generate_binding_tests.py --suggest-providers Ogre
```

The baseline for a class is read-only: it checks that the metatable is registered with `__name`, that `tostring` of a provided instance names the class, that every bound method resolves to a function (statics on the class table), that inherited members resolve through the parent chain, that each readable property on a provided instance has its declared Lua type or is nil, and that enum tables nested under the class match the headers. It calls no setters and no methods. A class without a provider skips its instance cases with `t.skip("no provider")`, which `result.json` and the JUnit output record as skipped with that reason. Every baseline passes `exclude_from = { "smoke" }`, so `smoke` stays fast while `all` includes them.

`--check` fails when any committed output differs, when a `*.baseline.lua` exists for a class that left the inventory, when a suite file exists that the manifest does not load, when a provider map key is not a bound class of that library, when a `steps` segment names a member the preceding type does not have (or calls a method that needs arguments), and when a hand-written case name does not start with `<LuaType>.<member>:` for a member of that class. `--suggest-providers <Library>` searches from the roots over readable class-typed properties and zero-argument `get*` methods and prints candidate `steps` entries for classes without one; review them before adding them to the map.

Running the suites: `--suite bindings` selects every per-class suite, `--suite bindings/Ogre` one library, `--suite bindings/Ogre/SceneNode` one class, and `--filter "Ogre.SceneNode."` or `--filter "Ogre.SceneNode.getPosition"` narrows to a class or a member. Any requested `bindings...` suite stages the fixture save because game-phase providers need it; pass `--menu-only` to skip the staging. In a menu-only run the enabled game-phase suites are not executed: their cases are recorded as skipped with the reason `menu-only run: suite needs a loaded world`.

```powershell
python tools/testing/run_kenshi_tests.py --platform gog --suite bindings/MyGUI --menu-only
python tools/testing/run_kenshi_tests.py --platform steam --suite bindings --filter "MyGUI.Widget."
```

#### Provider map schema

```json
{
  "roots": {
    "gui": { "phase": "menu", "type": "MyGUI.Gui", "lua": "return MyGUI.Gui.getInstance()" }
  },
  "types": {
    "MyGUI.Gui": { "steps": "gui" },
    "MyGUI.EnumeratorWidgetPtrSnapshot": { "steps": "gui.getEnumerator()" },
    "MyGUI.Button": { "lua": "return MyGUI.Gui.getInstance():createWidgetT(\"Button\", \"Kenshi_Button1\", 0, 0, 100, 24, MyGUI.Align.Default, \"Window\")", "cleanup": "MyGUI.Gui.getInstance():destroyWidget(instance)" },
    "MyGUI.IntPoint": { "construct": "MyGUI.IntPoint(1, 2)" },
    "MyGUI.Canvas": { "unreachable": "needs a render texture the harness does not create" }
  }
}
```

- `roots`: named starting points. `phase` is `menu` or `game` (game roots need the fixture save), `type` is the bound class the chunk returns, and `lua` is a chunk receiving `ctx` (the test context) and `providers` (the runtime provider tables) that returns the root value.
- `types`: one entry per Lua type of the library, with exactly one of:
  - `steps`: a dotted path from a root; `name` reads a property and `name()` calls a zero-argument method. Each segment is validated against the inventory members of the preceding type; the phase is the root's.
  - `lua`: a chunk receiving `ctx` and `providers` that returns the instance, with an optional `cleanup` chunk that also receives `instance` and runs after every case whether it passed or not, and an optional `phase` (default `menu`).
  - `construct`: an expression for value types, always menu phase.
  - `unreachable`: a reason string; the class is reported in the coverage table and its instance cases skip with that reason.

The runtime identity check in `kltest/baseline.lua` fails a case when a provider returns an instance whose metatable chain does not reach the class, so a wrong path is a failure rather than a silent pass. Generated suites are committed like the LuaLS outputs; `tests/luals/test_binding_tests.py` keeps them, the manifest and the coverage report current.

## Generated files

`tools/generated/` is a scratch area for generated binding scaffolds and is ignored by Git. Move reviewed files into their final source locations deliberately.
