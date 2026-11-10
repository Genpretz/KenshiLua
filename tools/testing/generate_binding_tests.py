"""Generate the per-class in-game binding test layout.

Reads luals/generated/binding_inventory.json, the enum binding sources under
src/Bindings and the hand-maintained provider maps under
tests/in_game/harness/providers/<Library>.json, and writes:

- tests/in_game/harness/scripts/kltest/suites/bindings/<Library>/<Class>.baseline.lua
- tests/in_game/harness/scripts/kltest/suites/bindings/manifest.lua
- tests/in_game/harness/scripts/kltest/providers/<Library>.lua and providers/init.lua
- tests/in_game/coverage/binding_test_coverage.json
- docs/BindingTestCoverage.md

A library joins the layout when its provider map file exists. Hand-written
cases live beside the baselines as <Class>.lua and are validated, not written.

Usage:
    python tools/testing/generate_binding_tests.py [--library Ogre]
    python tools/testing/generate_binding_tests.py --check
    python tools/testing/generate_binding_tests.py --suggest-providers Ogre
"""

import argparse
import difflib
import json
import pathlib
import re
import sys
from dataclasses import dataclass

PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
TOOL_RELATIVE = "tools/testing/generate_binding_tests.py"
METATABLE_PREFIX = "KenshiLua."
LIBRARY_TABLES = {"Ogre": "Ogre", "MyGUI": "MyGUI", "Kenshi": ""}
RESERVED_MEMBERS = ("metatable", "tostring", "methods", "inherited", "enums")
PHASES = ("menu", "game")
ENTRY_KINDS = ("steps", "lua", "construct", "unreachable")
PRIMITIVE_TYPES = {
    "number": "number",
    "integer": "number",
    "string": "string",
    "boolean": "boolean",
    "table": "table",
    "function": "function",
    "lightuserdata": "lightuserdata",
    "userdata": "userdata",
}
COVERAGE_SCHEMA_VERSION = 1


class GenerationError(Exception):
    """Raised for input problems that must stop generation."""


@dataclass
class Paths:
    root: pathlib.Path
    inventory: pathlib.Path
    providers_dir: pathlib.Path
    kltest_dir: pathlib.Path
    coverage_json: pathlib.Path
    coverage_md: pathlib.Path
    enum_bindings_dir: pathlib.Path
    enum_tables_json: pathlib.Path = None

    @classmethod
    def default(cls, root=PROJECT_ROOT):
        return cls(
            root=root,
            inventory=root / "luals" / "generated" / "binding_inventory.json",
            providers_dir=root / "tests" / "in_game" / "harness" / "providers",
            kltest_dir=root / "tests" / "in_game" / "harness" / "scripts" / "kltest",
            coverage_json=root / "tests" / "in_game" / "coverage" / "binding_test_coverage.json",
            coverage_md=root / "docs" / "BindingTestCoverage.md",
            enum_bindings_dir=root / "src" / "Bindings",
        )

    @property
    def suites_dir(self):
        return self.kltest_dir / "suites" / "bindings"

    @property
    def manifest_path(self):
        return self.suites_dir / "manifest.lua"

    @property
    def runtime_providers_dir(self):
        return self.kltest_dir / "providers"

    def relative(self, path):
        try:
            return path.resolve().relative_to(self.root.resolve()).as_posix()
        except ValueError:
            return path.as_posix()


def library_table(library):
    return LIBRARY_TABLES.get(library, library)


def library_of(entry):
    """Library of an inventory entry: its library field, else its metatable prefix."""
    declared = entry.get("library")
    if declared:
        return declared
    metatable = entry.get("metatable", "")
    for library, table in LIBRARY_TABLES.items():
        if table and metatable.startswith(METATABLE_PREFIX + table + "."):
            return library
    return "Kenshi"


def class_name(entry, library):
    """Lua type without the library table: SceneNode for Ogre.SceneNode."""
    lua_type = entry["lua_type"]
    table = library_table(library)
    if table and lua_type.startswith(table + "."):
        return lua_type[len(table) + 1:]
    return lua_type


def class_file_stem(entry, library):
    name = class_name(entry, library).replace(".", "_")
    if not re.match(r"^[A-Za-z_][A-Za-z0-9_]*$", name):
        raise GenerationError(
            "class {0} has no file-safe name ({1})".format(entry["lua_type"], name)
        )
    return name


def short_name(entry, library):
    return class_name(entry, library).split(".")[-1]


def split_union(declared):
    parts = []
    depth = 0
    current = ""
    for char in declared:
        if char in "{<[(":
            depth += 1
        elif char in "}>])":
            depth -= 1
        if char == "|" and depth == 0:
            parts.append(current.strip())
            current = ""
        else:
            current += char
    if current.strip():
        parts.append(current.strip())
    return parts


def strip_nil(declared):
    return [part for part in split_union(declared or "") if part and part != "nil"]


class Inventory:
    def __init__(self, data):
        self.data = data
        self.entries = [entry for entry in data.get("classes", []) if entry.get("lua_type")]
        self.by_type = {}
        self.by_metatable = {}
        for entry in self.entries:
            self.by_type.setdefault(entry["lua_type"], entry)
        # A global table entry can share a class's metatable (MyGUI shares
        # KenshiLua.MyGUI.Widget), so classes claim their metatable first.
        ordered = sorted(self.entries, key=lambda entry: 0 if entry.get("kind") == "class" else 1)
        for entry in ordered:
            if entry.get("metatable"):
                self.by_metatable.setdefault(entry["metatable"], entry)
        for entry in ordered:
            for alias in entry.get("metatable_aliases", []):
                self.by_metatable.setdefault(alias, entry)

    @classmethod
    def load(cls, path):
        return cls(json.loads(path.read_text(encoding="utf-8")))

    @staticmethod
    def is_function_table(entry):
        """A generated table of functions without a metatable (MyGUI.Align's enum struct functions)."""
        return entry.get("kind") == "global_table" and bool(entry.get("generated"))

    def classes(self, library=None):
        result = [entry for entry in self.entries if entry.get("kind") == "class" or self.is_function_table(entry)]
        if library is not None:
            result = [entry for entry in result if library_of(entry) == library]
        return sorted(result, key=lambda entry: entry["lua_type"])

    def class_type(self, lua_type):
        entry = self.by_type.get(lua_type)
        if entry is not None and (entry.get("kind") == "class" or self.is_function_table(entry)):
            return entry
        return None

    def parent(self, entry):
        parent_metatable = entry.get("parent_metatable") or ""
        if not parent_metatable:
            return None
        return self.by_metatable.get(parent_metatable)

    def chain(self, entry):
        ancestors = []
        seen = {entry.get("metatable")}
        current = self.parent(entry)
        while current is not None and current.get("metatable") not in seen:
            ancestors.append(current)
            seen.add(current.get("metatable"))
            current = self.parent(current)
        return ancestors

    @staticmethod
    def own_members(entry):
        members = {}
        for method in entry.get("methods", []):
            name = method.get("name")
            if not name or name in members:
                continue
            signature = method.get("signature") or {}
            params = signature.get("params") or []
            members[name] = {
                "kind": "method",
                "static": bool(method.get("static")),
                "required_params": sum(1 for param in params if not param.get("optional")),
                "returns": list(signature.get("returns") or []),
            }
        for prop in entry.get("properties", []):
            name = prop.get("name")
            if not name or name in members:
                continue
            access = prop.get("access", "readwrite")
            members[name] = {
                "kind": "property",
                "readable": access in ("readonly", "readwrite", "read"),
                "writable": access in ("readwrite", "write", "writeonly"),
                "type": prop.get("type"),
            }
        return members

    def all_members(self, entry):
        members = {}
        for ancestor in reversed(self.chain(entry)):
            for name, member in self.own_members(ancestor).items():
                members[name] = dict(member, declared_in=ancestor["lua_type"])
        for name, member in self.own_members(entry).items():
            members[name] = dict(member, declared_in=entry["lua_type"])
        return members

    def is_related(self, first, second):
        if first is None or second is None:
            return False
        if first["lua_type"] == second["lua_type"]:
            return True
        chain_first = {ancestor["lua_type"] for ancestor in self.chain(first)}
        chain_second = {ancestor["lua_type"] for ancestor in self.chain(second)}
        return second["lua_type"] in chain_first or first["lua_type"] in chain_second


def resolve_enum_value(cxx_symbol, key, header_values):
    if cxx_symbol in header_values:
        return header_values[cxx_symbol]
    parts = cxx_symbol.split("::")
    for start in range(1, len(parts) - 1):
        candidate = "::".join(parts[start:])
        if candidate in header_values:
            return header_values[candidate]
    if key in header_values:
        return header_values[key]
    try:
        return int(cxx_symbol, 0)
    except ValueError:
        return None


def signed_enum_value(value):
    # MSVC treats 32-bit hex enumerators with the top bit set as signed, and they
    # sign-extend into lua_Integer.
    if value >= 0x80000000:
        return value - 0x100000000
    return value


ENUM_FUNCTION_RE = re.compile(r"void\s+(register\w+)\s*\(\s*lua_State\s*\*\s*L\s*\)\s*\{([^}]+)\}")
SET_ENUM_RE = re.compile(r'setEnum\(\s*L\s*,\s*"([^"]+)"\s*,\s*([^)]+)\);')
SET_GLOBAL_RE = re.compile(r'lua_setglobal\(\s*L\s*,\s*"([^"]+)"\s*\);')
NESTED_TABLE_RE = re.compile(r'setNestedClassTable\(\s*L\s*,\s*"([^"]+)"\s*,\s*"([^"]+)"\s*\);')


def load_enum_tables(paths):
    """Enum tables as [{"name": "AI.AIAggressionOrders", "constants": [["AGGRESSIVE", 0], ...]}]."""
    if paths.enum_tables_json is not None:
        data = json.loads(paths.enum_tables_json.read_text(encoding="utf-8"))
        tables = [
            {"name": item["name"], "constants": [list(pair) for pair in item["constants"]]}
            for item in data
        ]
        return sorted(tables, key=lambda table: table["name"])

    sys.path.insert(0, str(PROJECT_ROOT / "tools" / "luals"))
    import extract_enum_values  # noqa: E402

    header_values = extract_enum_values.parse_header_enums()
    tables = {}
    unresolved = []
    for path in sorted(paths.enum_bindings_dir.rglob("*EnumBinding.cpp")):
        content = path.read_text(encoding="utf-8", errors="ignore")
        for _function, body in ENUM_FUNCTION_RE.findall(content):
            names = SET_GLOBAL_RE.findall(body)
            names.extend(parent + "." + field for parent, field in NESTED_TABLE_RE.findall(body))
            constants = []
            for key, symbol in SET_ENUM_RE.findall(body):
                value = resolve_enum_value(symbol.strip(), key, header_values)
                if value is None:
                    unresolved.append("{0} ({1}) in {2}".format(key, symbol.strip(), path.name))
                    continue
                constants.append([key, signed_enum_value(value)])
            if not constants:
                continue
            for name in names:
                tables.setdefault(name, {"name": name, "constants": constants})
    if unresolved:
        raise GenerationError(
            "unresolved enum values: " + ", ".join(unresolved[:10])
            + (" ..." if len(unresolved) > 10 else "")
        )
    return sorted(tables.values(), key=lambda table: table["name"])


def enum_owners(tables, inventory):
    """Map class lua_type to the enum tables nested under it; unowned tables by library."""
    owned = {}
    unowned = {}
    for table in tables:
        parts = table["name"].split(".")
        owner = None
        for end in range(len(parts) - 1, 0, -1):
            candidate = inventory.class_type(".".join(parts[:end]))
            if candidate is not None:
                owner = candidate
                break
        if owner is not None:
            owned.setdefault(owner["lua_type"], []).append(table)
            continue
        library = "Kenshi"
        for name, lua_table in LIBRARY_TABLES.items():
            if lua_table and parts[0] == lua_table:
                library = name
        unowned.setdefault(library, []).append(table["name"])
    return owned, unowned


STEP_RE = re.compile(r"^([A-Za-z_]\w*)(\(\))?$")


def load_provider_map(path):
    data = json.loads(path.read_text(encoding="utf-8"))
    if not isinstance(data, dict):
        raise GenerationError("{0}: provider map must be a JSON object".format(path.as_posix()))
    return data


def validate_provider_map(data, inventory, library, label, errors, warnings):
    """Validate a provider map against the inventory and return its normalized form."""
    roots = {}
    raw_roots = data.get("roots", {})
    if not isinstance(raw_roots, dict):
        errors.append("{0}: roots must be an object".format(label))
        raw_roots = {}
    for name in sorted(raw_roots):
        root = raw_roots[name]
        prefix = "{0}: root {1}".format(label, name)
        if not re.match(r"^[A-Za-z_]\w*$", name):
            errors.append(prefix + ": root names must be identifiers")
            continue
        if not isinstance(root, dict):
            errors.append(prefix + ": must be an object")
            continue
        phase = root.get("phase")
        if phase not in PHASES:
            errors.append(prefix + ": phase must be one of " + ", ".join(PHASES))
        lua = root.get("lua")
        if not isinstance(lua, str) or not lua.strip():
            errors.append(prefix + ": lua chunk is required")
        root_type = root.get("type")
        if not isinstance(root_type, str) or inventory.class_type(root_type) is None:
            errors.append(prefix + ": type {0!r} is not a bound class in the inventory".format(root_type))
        unknown = sorted(set(root) - {"phase", "lua", "type"})
        if unknown:
            errors.append(prefix + ": unknown keys " + ", ".join(unknown))
        roots[name] = {"phase": phase, "lua": lua, "type": root_type}

    types = {}
    raw_types = data.get("types", {})
    if not isinstance(raw_types, dict):
        errors.append("{0}: types must be an object".format(label))
        raw_types = {}
    for lua_type in sorted(raw_types):
        raw = raw_types[lua_type]
        prefix = "{0}: type {1}".format(label, lua_type)
        entry = inventory.class_type(lua_type)
        if entry is None:
            errors.append(prefix + ": not a bound class in the inventory")
            continue
        if library_of(entry) != library:
            errors.append(prefix + ": belongs to library {0}".format(library_of(entry)))
            continue
        if not isinstance(raw, dict):
            errors.append(prefix + ": must be an object")
            continue
        kinds = [kind for kind in ENTRY_KINDS if kind in raw]
        if len(kinds) != 1:
            errors.append(prefix + ": exactly one of " + ", ".join(ENTRY_KINDS) + " is required")
            continue
        kind = kinds[0]
        allowed = {kind}
        if kind == "lua":
            allowed.update({"cleanup", "phase"})
        unknown = sorted(set(raw) - allowed)
        if unknown:
            errors.append(prefix + ": keys not allowed with {0}: {1}".format(kind, ", ".join(unknown)))
        normalized = {"kind": kind, "lua_type": lua_type}
        if kind == "steps":
            normalized.update(validate_steps(raw["steps"], roots, inventory, entry, prefix, errors, warnings))
        elif kind == "lua":
            if not isinstance(raw["lua"], str) or not raw["lua"].strip():
                errors.append(prefix + ": lua chunk must be a non-empty string")
            cleanup = raw.get("cleanup")
            if cleanup is not None and (not isinstance(cleanup, str) or not cleanup.strip()):
                errors.append(prefix + ": cleanup must be a non-empty string")
            phase = raw.get("phase", "menu")
            if phase not in PHASES:
                errors.append(prefix + ": phase must be one of " + ", ".join(PHASES))
            normalized.update({"lua": raw["lua"], "cleanup": cleanup, "phase": phase})
        elif kind == "construct":
            if not isinstance(raw["construct"], str) or not raw["construct"].strip():
                errors.append(prefix + ": construct must be a non-empty expression")
            normalized.update({"construct": raw["construct"], "phase": "menu"})
        else:
            reason = raw["unreachable"]
            if not isinstance(reason, str) or not reason.strip():
                errors.append(prefix + ": unreachable needs a reason")
                reason = ""
            normalized.update({"reason": reason, "phase": None})
        types[lua_type] = normalized

    unknown_top = sorted(set(data) - {"roots", "types"})
    if unknown_top:
        errors.append("{0}: unknown top-level keys {1}".format(label, ", ".join(unknown_top)))
    return {"roots": roots, "types": types}


def validate_steps(path, roots, inventory, entry, prefix, errors, warnings):
    result = {"root": None, "steps": [], "phase": None}
    if not isinstance(path, str) or not path.strip():
        errors.append(prefix + ": steps must be a dotted path from a root")
        return result
    segments = path.split(".")
    root_name = segments[0]
    root = roots.get(root_name)
    if root is None:
        errors.append(prefix + ": steps start at unknown root {0!r}".format(root_name))
        return result
    result["root"] = root_name
    result["phase"] = root["phase"]
    current = inventory.class_type(root["type"]) if root["type"] else None
    walked = root_name
    for segment in segments[1:]:
        match = STEP_RE.match(segment)
        if not match:
            errors.append(prefix + ": step {0!r} is not `name` or `name()`".format(segment))
            return result
        name, call = match.group(1), bool(match.group(2))
        if current is None:
            errors.append(
                prefix + ": cannot resolve {0}.{1}: the preceding value has no bound class type".format(
                    walked, segment
                )
            )
            return result
        members = inventory.all_members(current)
        member = members.get(name)
        if member is None:
            errors.append(
                prefix + ": {0} has no member {1!r} (step {2})".format(current["lua_type"], name, segment)
            )
            return result
        if call:
            if member["kind"] != "method":
                errors.append(prefix + ": {0}.{1} is a property; drop the ()".format(current["lua_type"], name))
                return result
            if member["static"]:
                errors.append(
                    prefix + ": {0}.{1} is static and cannot be a step".format(current["lua_type"], name)
                )
                return result
            if member["required_params"]:
                errors.append(
                    prefix + ": {0}.{1}() takes {2} required argument(s); use a lua chunk".format(
                        current["lua_type"], name, member["required_params"]
                    )
                )
                return result
            next_types = strip_nil(member["returns"][0]) if member["returns"] else []
        else:
            if member["kind"] != "property":
                errors.append(prefix + ": {0}.{1} is a method; add () to call it".format(current["lua_type"], name))
                return result
            if not member["readable"]:
                errors.append(prefix + ": {0}.{1} is write-only".format(current["lua_type"], name))
                return result
            next_types = strip_nil(member.get("type"))
        result["steps"].append({"name": name, "call": call})
        walked = walked + "." + segment
        current = inventory.class_type(next_types[0]) if len(next_types) == 1 else None
    if current is not None and not inventory.is_related(current, entry):
        warnings.append(
            prefix + ": steps {0} yield {1} according to the inventory, not {2}; "
            "the runtime identity check decides".format(path, current["lua_type"], entry["lua_type"])
        )
    return result


def type_spec(declared, inventory):
    """Lua check spec for a declared property type; returns (spec, blockers, description)."""
    parts = strip_nil(declared)
    if not parts or any(part == "any" for part in parts):
        return {"kind": "any"}, {"declared type any"}, "readable (declared type any)"
    options = []
    descriptions = []
    blockers = set()
    for part in parts:
        if part in PRIMITIVE_TYPES:
            options.append({"kind": "primitive", "name": PRIMITIVE_TYPES[part]})
            descriptions.append(PRIMITIVE_TYPES[part])
        elif part.endswith("[]"):
            options.append({"kind": "primitive", "name": "table"})
            descriptions.append(part)
        elif part.startswith("{"):
            fields = sorted(set(re.findall(r"(\w+)\s*:", part)))
            options.append({"kind": "record", "fields": fields})
            descriptions.append("table with " + ", ".join(fields))
        elif part in inventory.by_type and inventory.by_type[part].get("metatable"):
            options.append({"kind": "class", "name": part, "metatable": inventory.by_type[part]["metatable"]})
            descriptions.append(part)
        else:
            blockers.add("unknown declared type " + part)
    if not options:
        return {"kind": "any"}, blockers or {"declared type any"}, "readable (declared type {0})".format(declared)
    if len(options) == 1:
        spec = options[0]
    else:
        spec = {"kind": "union", "options": options}
    return spec, blockers, " or ".join(descriptions)


def build_class_model(entry, inventory, owned_enums, provider):
    library = library_of(entry)
    own = inventory.own_members(entry)
    methods = [
        {"name": name, "static": member["static"]}
        for name, member in sorted(own.items())
        if member["kind"] == "method"
    ]
    properties = []
    untyped = []
    for name, member in sorted(own.items()):
        if member["kind"] != "property":
            continue
        spec, blockers, description = type_spec(member.get("type"), inventory)
        if blockers and member["readable"]:
            untyped.append(name)
        properties.append({
            "name": name,
            "readable": member["readable"],
            "writable": member["writable"],
            "spec": spec,
            "description": description,
            "blockers": sorted(blockers),
        })
    chain = []
    for ancestor in inventory.chain(entry):
        ancestor_members = inventory.own_members(ancestor)
        chain.append({
            "lua_type": ancestor["lua_type"],
            "metatable": ancestor["metatable"],
            "custom_indexer": "TypesBinding.cpp" in ancestor.get("source", ""),
            "methods": sorted(
                name for name, member in ancestor_members.items()
                if member["kind"] == "method" and not member["static"]
            ),
            "properties": sorted(
                name for name, member in ancestor_members.items()
                if member["kind"] == "property" and member["readable"]
            ),
        })
    globals_ = entry.get("global_names") or []
    phase = "menu"
    if provider is not None and provider["kind"] != "unreachable":
        phase = provider["phase"]
    return {
        "library": library,
        "lua_type": entry["lua_type"],
        "class_name": class_name(entry, library),
        "file_stem": class_file_stem(entry, library),
        "short_name": short_name(entry, library),
        "metatable": entry["metatable"],
        "parent_metatable": entry.get("parent_metatable") or "",
        "class_table": globals_[0] if globals_ else None,
        "custom_indexer": "TypesBinding.cpp" in entry.get("source", ""),
        "methods": methods,
        "properties": properties,
        "chain": chain,
        "enums": owned_enums.get(entry["lua_type"], []),
        "provider": provider,
        "phase": phase,
        "untyped_properties": untyped,
        "members": sorted(own),
        "function_table": Inventory.is_function_table(entry),
    }


def lua_string(value):
    out = ['"']
    for char in value:
        code = ord(char)
        if char == "\\":
            out.append("\\\\")
        elif char == '"':
            out.append('\\"')
        elif char == "\n":
            out.append("\\n")
        elif char == "\r":
            out.append("\\r")
        elif char == "\t":
            out.append("\\t")
        elif code < 32 or code == 127:
            out.append("\\{0:03d}".format(code))
        else:
            out.append(char)
    out.append('"')
    return "".join(out)


def is_scalar(value):
    return value is None or isinstance(value, (str, int, float, bool))


def lua_key(key):
    return key if re.match(r"^[A-Za-z_]\w*$", key) else "[" + lua_string(key) + "]"


def lua_literal(value, indent=0):
    pad = "    " * indent
    inner = "    " * (indent + 1)
    if value is None:
        return "nil"
    if value is True:
        return "true"
    if value is False:
        return "false"
    if isinstance(value, int):
        return str(value)
    if isinstance(value, float):
        return repr(value)
    if isinstance(value, str):
        return lua_string(value)
    if isinstance(value, (list, tuple)):
        if not value:
            return "{}"
        if all(is_scalar(item) for item in value):
            return "{ " + ", ".join(lua_literal(item) for item in value) + " }"
        if all(isinstance(item, list) and all(is_scalar(x) for x in item) for item in value):
            inline = "{ " + ", ".join(lua_literal(item) for item in value) + " }"
            if len(inline) <= 100:
                return inline
        lines = ["{"]
        for item in value:
            lines.append(inner + lua_literal(item, indent + 1) + ",")
        lines.append(pad + "}")
        return "\n".join(lines)
    if isinstance(value, dict):
        if not value:
            return "{}"
        flat = all(
            is_scalar(item) or (isinstance(item, list) and all(is_scalar(x) for x in item))
            for item in value.values()
        )
        if flat:
            inline = "{ " + ", ".join(lua_key(key) + " = " + lua_literal(item) for key, item in value.items()) + " }"
            if len(inline) <= 100:
                return inline
        lines = ["{"]
        for key in value:
            lines.append(inner + lua_key(key) + " = " + lua_literal(value[key], indent + 1) + ",")
        lines.append(pad + "}")
        return "\n".join(lines)
    raise TypeError("cannot render {0!r} as Lua".format(value))


def indent_chunk(chunk, indent):
    pad = "    " * indent
    lines = chunk.strip("\n").splitlines()
    return "\n".join(pad + line if line.strip() else "" for line in lines)


def chunk_params(chunk, names):
    """Parameter list for a provider chunk; unused names get a leading underscore so LuaLS
    does not report them, while a chunk that uses ctx, providers or instance sees them."""
    return ", ".join(name if re.search(r"\b" + name + r"\b", chunk) else "_" + name for name in names)


def render_baseline(model, paths):
    lua_type = model["lua_type"]
    suite = "bindings/{0}/{1}/baseline".format(model["library"], model["file_stem"])
    register = "register_game_suite" if model["phase"] == "game" else "register_menu_suite"
    provider = model["provider"]
    class_table = {
        "lua_type": lua_type,
        "short_name": model["short_name"],
        "metatable": model["metatable"],
        "class_table": model["class_table"],
        "custom_indexer": model["custom_indexer"],
        "methods": [{"name": method["name"], "static": method["static"]} for method in model["methods"]],
        "properties": [
            {"name": prop["name"], "readable": prop["readable"], "writable": prop["writable"]}
            for prop in model["properties"]
        ],
        "chain": [
            {
                "lua_type": link["lua_type"],
                "metatable": link["metatable"],
                "custom_indexer": link["custom_indexer"],
                "methods": link["methods"],
                "properties": link["properties"],
            }
            for link in model["chain"]
        ],
        "enums": [{"name": enum["name"], "constants": enum["constants"]} for enum in model["enums"]],
    }

    lines = []
    lines.append(
        "-- GENERATED FILE - do not edit. Regenerate with: python {0} --library {1}".format(
            TOOL_RELATIVE, model["library"]
        )
    )
    lines.append(
        "-- Read-only baseline for {0}: inventory {1}, provider map {2}.".format(
            lua_type,
            paths.relative(paths.inventory),
            paths.relative(paths.providers_dir / (model["library"] + ".json")),
        )
    )
    lines.append("")
    lines.append('local runner = require("kltest.runner")')
    lines.append('local baseline = require("kltest.baseline")')
    lines.append("")
    lines.append("local class = " + lua_literal(class_table))
    lines.append("")
    lines.append("runner.{0}({1}, function(ctx)".format(register, lua_string(suite)))

    def case(name, body_lines):
        lines.append("    ctx.test({0}, function(t)".format(lua_string(name)))
        lines.extend("        " + line for line in body_lines)
        lines.append("    end)")
        lines.append("")

    if model["function_table"]:
        # Functions on a constant table: no metatable, no instance.
        case(lua_type + ".functions: every bound function resolves on the table", ["baseline.expect_functions(t, class)"])
        if model["enums"]:
            case(lua_type + ".enums: values match the headers", ["baseline.expect_enum(t, class)"])
        if lines[-1] == "":
            lines.pop()
        lines.append('end, { exclude_from = { "smoke" } })')
        lines.append("")
        return "\n".join(lines)

    case(lua_type + ".metatable: registered with __name", ["baseline.expect_metatable(t, class)"])
    case(lua_type + ".methods: every bound member resolves", ["baseline.expect_methods(t, class)"])
    if model["chain"]:
        case(
            lua_type + ".inherited: parent chain resolves inherited members",
            ["baseline.expect_inherited(t, class)"],
        )
    if model["enums"]:
        case(lua_type + ".enums: values match the headers", ["baseline.expect_enum(t, class)"])

    if provider is None:
        skip_line = 't.skip("no provider")'
    elif provider["kind"] == "unreachable":
        skip_line = "t.skip({0})".format(lua_string("unreachable: " + provider["reason"].strip()))
    else:
        skip_line = None

    def instance_case(name, inner):
        if skip_line is not None:
            case(name, [skip_line])
            return
        case(
            name,
            ["baseline.with_instance(t, class, function(inst)"] + ["    " + line for line in inner] + ["end)"],
        )

    instance_case(lua_type + ".tostring: names the class", ["baseline.expect_tostring(t, inst, class)"])
    for prop in model["properties"]:
        if not prop["readable"]:
            continue
        label = lua_type + "." + prop["name"]
        spec_text = lua_literal(prop["spec"], 3)
        instance_case(
            "{0}: {1} or nil".format(label, prop["description"]),
            [
                "baseline.expect_lua_type(t, inst[{0}], {1}, {2})".format(
                    lua_string(prop["name"]), spec_text, lua_string(label)
                )
            ],
        )

    if lines[-1] == "":
        lines.pop()
    lines.append('end, { exclude_from = { "smoke" } })')
    lines.append("")
    return "\n".join(lines)


def render_provider_lua(library, pmap, paths):
    lines = []
    lines.append(
        "-- GENERATED FILE - do not edit. Regenerate with: python {0} --library {1}".format(TOOL_RELATIVE, library)
    )
    lines.append("-- Runtime form of {0}.".format(paths.relative(paths.providers_dir / (library + ".json"))))
    lines.append("-- Provider chains run in game, where a nil engine object fails the case.")
    lines.append("---@diagnostic disable: need-check-nil")
    lines.append("")
    lines.append("local M = {}")
    lines.append("M.library = {0}".format(lua_string(library)))
    lines.append("")
    lines.append("M.roots = {")
    for name in sorted(pmap["roots"]):
        root = pmap["roots"][name]
        lines.append("    {0} = {{".format(name))
        lines.append("        phase = {0},".format(lua_string(root["phase"])))
        lines.append("        type = {0},".format(lua_string(root["type"])))
        lines.append("        get = function({0})".format(chunk_params(root["lua"], ("ctx", "providers"))))
        lines.append(indent_chunk(root["lua"], 3))
        lines.append("        end,")
        lines.append("    },")
    lines.append("}")
    lines.append("")
    lines.append("M.types = {")
    for lua_type in sorted(pmap["types"]):
        entry = pmap["types"][lua_type]
        lines.append("    [{0}] = {{".format(lua_string(lua_type)))
        lines.append("        kind = {0},".format(lua_string(entry["kind"])))
        if entry["kind"] == "steps":
            # An invalid map (unknown root) leaves these unset; the errors stop the write anyway.
            lines.append("        phase = {0},".format(lua_string(entry.get("phase") or "menu")))
            lines.append("        root = {0},".format(lua_string(entry.get("root") or "")))
            steps = [{"name": step["name"], "call": step["call"]} for step in entry["steps"]]
            lines.append("        steps = " + lua_literal(steps, 2) + ",")
        elif entry["kind"] == "lua":
            lines.append("        phase = {0},".format(lua_string(entry["phase"])))
            lines.append("        get = function({0})".format(chunk_params(entry["lua"], ("ctx", "providers"))))
            lines.append(indent_chunk(entry["lua"], 3))
            lines.append("        end,")
            if entry.get("cleanup"):
                params = chunk_params(entry["cleanup"], ("ctx", "providers", "instance"))
                lines.append("        cleanup = function({0})".format(params))
                lines.append(indent_chunk(entry["cleanup"], 3))
                lines.append("        end,")
        elif entry["kind"] == "construct":
            lines.append("        phase = {0},".format(lua_string(entry["phase"])))
            lines.append("        get = function()")
            lines.append("            return " + entry["construct"].strip())
            lines.append("        end,")
        else:
            lines.append("        reason = {0},".format(lua_string(entry["reason"].strip())))
        lines.append("    },")
    lines.append("}")
    lines.append("")
    lines.append("return M")
    lines.append("")
    return "\n".join(lines)


def render_providers_init(libraries):
    lines = []
    lines.append("-- GENERATED FILE - do not edit. Regenerate with: python {0}".format(TOOL_RELATIVE))
    lines.append("-- Provider tables of every library in the per-class binding test layout.")
    lines.append("")
    lines.append("local M = {}")
    lines.append("M.order = " + lua_literal(list(libraries)))
    lines.append("M.libraries = {")
    for library in libraries:
        lines.append("    {0} = require({1}),".format(library, lua_string("kltest.providers." + library)))
    lines.append("}")
    lines.append("")
    lines.append("-- Returns the provider entry for a Lua type and the library table that owns it.")
    lines.append("function M.find(lua_type)")
    lines.append("    for i = 1, #M.order do")
    lines.append("        local library = M.libraries[M.order[i]]")
    lines.append("        local entry = library.types[lua_type]")
    lines.append("        if entry ~= nil then")
    lines.append("            return entry, library")
    lines.append("        end")
    lines.append("    end")
    lines.append("    return nil, nil")
    lines.append("end")
    lines.append("")
    lines.append("return M")
    lines.append("")
    return "\n".join(lines)


def render_manifest(entries):
    lines = []
    lines.append("-- GENERATED FILE - do not edit. Regenerate with: python {0}".format(TOOL_RELATIVE))
    lines.append("-- Loads every suite file under kltest/suites/bindings. The generator's --check fails")
    lines.append("-- when a file exists there that this manifest does not load.")
    lines.append("")
    for kind, library, stem in entries:
        if kind == "baseline":
            lines.append(
                "dofile({0})".format(
                    lua_string("kltest/suites/bindings/{0}/{1}.baseline.lua".format(library, stem))
                )
            )
        else:
            lines.append("require({0})".format(lua_string("kltest.suites.bindings.{0}.{1}".format(library, stem))))
    if entries:
        lines.append("")
    lines.append("return true")
    lines.append("")
    return "\n".join(lines)


CASE_RE = re.compile(r"ctx\.test\s*\(\s*(\"((?:[^\"\\]|\\.)*)\"|'((?:[^'\\]|\\.)*)'|[^\s\"'])")
SUITE_RE = re.compile(r"register_(menu|game)_suite\s*\(\s*\"([^\"]+)\"")
CASE_NAME_RE = re.compile(r"^([A-Za-z_][\w.]*?)\.([A-Za-z_]\w*):")


def scan_handwritten(path, model, inventory, entry, label, errors):
    """Case names and covered members of a hand-written suite file."""
    text = path.read_text(encoding="utf-8", errors="replace")
    expected_suite = "bindings/{0}/{1}/cases".format(model["library"], model["file_stem"])
    suites = SUITE_RE.findall(text)
    if not suites:
        errors.append("{0}: registers no suite; expected {1!r}".format(label, expected_suite))
    for _phase, name in suites:
        if name != expected_suite:
            errors.append("{0}: registers suite {1!r}; expected {2!r}".format(label, name, expected_suite))
    members = inventory.all_members(entry)
    cases = []
    covered = set()
    for match in CASE_RE.finditer(text):
        if match.group(2) is None and match.group(3) is None:
            errors.append(
                "{0}: ctx.test case names must be string literals so coverage can attribute them".format(label)
            )
            continue
        name = match.group(2) if match.group(2) is not None else match.group(3)
        cases.append(name)
        parsed = CASE_NAME_RE.match(name)
        if not parsed or parsed.group(1) != model["lua_type"]:
            errors.append(
                "{0}: case {1!r} must start with {2!r}".format(label, name, model["lua_type"] + ".<member>:")
            )
            continue
        member = parsed.group(2)
        if member in RESERVED_MEMBERS:
            errors.append("{0}: case {1!r} uses the reserved baseline member {2!r}".format(label, name, member))
            continue
        if member not in members:
            errors.append(
                "{0}: case {1!r} names {2!r}, which is not a member of {3}".format(
                    label, name, member, model["lua_type"]
                )
            )
            continue
        covered.add(member)
    return cases, sorted(covered)


def baseline_case_count(model):
    if model["function_table"]:
        return 1 + (1 if model["enums"] else 0)
    count = 2 + (1 if model["chain"] else 0) + (1 if model["enums"] else 0) + 1
    count += sum(1 for prop in model["properties"] if prop["readable"])
    return count


def build_coverage(models_by_library, handwritten, unowned_enums, paths):
    classes = []
    libraries = {}
    for library in sorted(models_by_library):
        totals = {
            "classes": 0,
            "with_provider": 0,
            "unreachable": 0,
            "no_provider": 0,
            "members": 0,
            "covered_members": 0,
            "uncovered_members": 0,
            "baseline_cases": 0,
            "handwritten_cases": 0,
            "library_enums": unowned_enums.get(library, []),
        }
        for model in models_by_library[library]:
            provider = model["provider"]
            blockers = []
            covered = set()
            if provider is None:
                provider_json = None
                blockers.append("no provider")
                totals["no_provider"] += 1
            elif provider["kind"] == "unreachable":
                provider_json = {"kind": "unreachable", "reason": provider["reason"].strip()}
                blockers.append("unreachable: " + provider["reason"].strip())
                totals["unreachable"] += 1
            else:
                provider_json = {"kind": provider["kind"], "phase": provider["phase"]}
                totals["with_provider"] += 1
                if provider["phase"] == "game":
                    blockers.append("provider phase game")
                covered.update(
                    prop["name"] for prop in model["properties"] if prop["readable"] and not prop["blockers"]
                )
            if model["untyped_properties"]:
                blockers.append("declared type any")
            hand = handwritten.get(model["lua_type"])
            if hand is not None:
                covered.update(hand["covered_members"])
            uncovered = [member for member in model["members"] if member not in covered]
            cases = baseline_case_count(model)
            record = {
                "library": library,
                "lua_type": model["lua_type"],
                "metatable": model["metatable"],
                "suite_file": "{0}/{1}".format(library, model["file_stem"]),
                "phase": model["phase"],
                "provider": provider_json,
                "baseline": {
                    "cases": cases,
                    "methods": len(model["methods"]),
                    "properties": sum(1 for prop in model["properties"] if prop["readable"]),
                    "enums": len(model["enums"]),
                    "inherited": sum(len(link["methods"]) + len(link["properties"]) for link in model["chain"]),
                },
                "handwritten": {
                    "file": hand["file"] if hand else None,
                    "cases": len(hand["cases"]) if hand else 0,
                    "covered_members": hand["covered_members"] if hand else [],
                },
                "uncovered_members": uncovered,
                "untyped_properties": model["untyped_properties"],
                "blockers": blockers,
            }
            classes.append(record)
            totals["classes"] += 1
            totals["members"] += len(model["members"])
            totals["covered_members"] += len(model["members"]) - len(uncovered)
            totals["uncovered_members"] += len(uncovered)
            totals["baseline_cases"] += cases
            totals["handwritten_cases"] += record["handwritten"]["cases"]
        libraries[library] = totals
    return {
        "schema_version": COVERAGE_SCHEMA_VERSION,
        "generator": TOOL_RELATIVE,
        "inventory": paths.relative(paths.inventory),
        "libraries": libraries,
        "classes": classes,
    }


def serialize_coverage(report):
    return json.dumps(report, indent=2, sort_keys=True) + "\n"


def render_coverage_md(report):
    lines = []
    lines.append("# Binding test coverage")
    lines.append("")
    lines.append(
        "Generated by `{0}` from `{1}` and the provider maps under `tests/in_game/harness/providers/`. "
        "Do not edit; regenerate with `python {0}`.".format(report["generator"], report["inventory"])
    )
    lines.append("")
    lines.append(
        "A class is covered by its generated baseline (`bindings/<Library>/<Class>/baseline`) when a provider "
        "yields an instance, and by hand-written cases (`bindings/<Library>/<Class>/cases`) for everything else. "
        "Uncovered members are bound members with neither a property baseline nor a hand-written case."
    )
    lines.append("")
    lines.append("## Summary")
    lines.append("")
    lines.append(
        "| Library | Classes | With provider | Unreachable | No provider | Members | Covered | Uncovered | "
        "Baseline cases | Hand-written cases |"
    )
    lines.append("| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |")
    for library in sorted(report["libraries"]):
        totals = report["libraries"][library]
        lines.append(
            "| {0} | {1} | {2} | {3} | {4} | {5} | {6} | {7} | {8} | {9} |".format(
                library,
                totals["classes"],
                totals["with_provider"],
                totals["unreachable"],
                totals["no_provider"],
                totals["members"],
                totals["covered_members"],
                totals["uncovered_members"],
                totals["baseline_cases"],
                totals["handwritten_cases"],
            )
        )
    for library in sorted(report["libraries"]):
        totals = report["libraries"][library]
        lines.append("")
        lines.append("## {0}".format(library))
        lines.append("")
        if totals["library_enums"]:
            lines.append(
                "Enum tables not nested under a bound class (checked by no per-class baseline): "
                + ", ".join("`{0}`".format(name) for name in totals["library_enums"])
                + "."
            )
            lines.append("")
        lines.append("| Class | Phase | Provider | Baseline cases | Hand-written cases | Uncovered members | Blockers |")
        lines.append("| --- | --- | --- | --- | --- | --- | --- |")
        for record in report["classes"]:
            if record["library"] != library:
                continue
            provider = record["provider"]
            if provider is None:
                provider_text = "none"
            elif provider["kind"] == "unreachable":
                provider_text = "unreachable"
            else:
                provider_text = provider["kind"]
            lines.append(
                "| {0} | {1} | {2} | {3} | {4} | {5} | {6} |".format(
                    record["lua_type"],
                    record["phase"],
                    provider_text,
                    record["baseline"]["cases"],
                    record["handwritten"]["cases"],
                    len(record["uncovered_members"]),
                    ", ".join(record["blockers"]) if record["blockers"] else "none",
                )
            )
    lines.append("")
    return "\n".join(lines)


@dataclass
class Result:
    outputs: dict
    errors: list
    warnings: list
    stale: list
    libraries: list

    @property
    def ok(self):
        return not self.errors


def joined_libraries(paths):
    if not paths.providers_dir.is_dir():
        return []
    return sorted(path.stem for path in paths.providers_dir.glob("*.json"))


def generate(paths, libraries=None):
    """Compute every output of the layout. Nothing is written here."""
    errors = []
    warnings = []
    outputs = {}
    stale = []

    inventory = Inventory.load(paths.inventory)
    enum_tables = load_enum_tables(paths)
    owned_enums, unowned_enums = enum_owners(enum_tables, inventory)
    joined = joined_libraries(paths)
    if libraries:
        missing = [library for library in libraries if library not in joined]
        if missing:
            raise GenerationError(
                "no provider map for {0}; add tests/in_game/harness/providers/<Library>.json first".format(
                    ", ".join(missing)
                )
            )
    selected = set(libraries) if libraries else set(joined)

    models_by_library = {}
    handwritten = {}
    manifest_entries = []
    for library in joined:
        map_path = paths.providers_dir / (library + ".json")
        pmap = validate_provider_map(
            load_provider_map(map_path), inventory, library, paths.relative(map_path), errors, warnings
        )
        models = []
        stems = {}
        for entry in inventory.classes(library):
            model = build_class_model(entry, inventory, owned_enums, pmap["types"].get(entry["lua_type"]))
            if model["file_stem"] in stems:
                errors.append(
                    "{0} and {1} both map to the suite file {2}/{3}".format(
                        stems[model["file_stem"]], entry["lua_type"], library, model["file_stem"]
                    )
                )
            stems[model["file_stem"]] = entry["lua_type"]
            models.append(model)
            manifest_entries.append(("baseline", library, model["file_stem"]))
            if library in selected:
                target = paths.suites_dir / library / (model["file_stem"] + ".baseline.lua")
                outputs[target] = render_baseline(model, paths)
        models_by_library[library] = models
        # providers/init.lua requires every joined library's table, so the tables are
        # always regenerated together even when --library restricts the baselines.
        outputs[paths.runtime_providers_dir / (library + ".lua")] = render_provider_lua(library, pmap, paths)

        library_dir = paths.suites_dir / library
        if library_dir.is_dir():
            for path in sorted(library_dir.glob("*.lua")):
                if path.name.endswith(".baseline.lua"):
                    stem = path.name[: -len(".baseline.lua")]
                    if stem not in stems:
                        stale.append(path)
                    continue
                stem = path.stem
                lua_type = stems.get(stem)
                if lua_type is None:
                    errors.append(
                        "{0}: no class in library {1} has the suite file name {2!r}".format(
                            paths.relative(path), library, stem
                        )
                    )
                    continue
                model = next(model for model in models if model["lua_type"] == lua_type)
                cases, covered = scan_handwritten(
                    path, model, inventory, inventory.class_type(lua_type), paths.relative(path), errors
                )
                handwritten[lua_type] = {"file": paths.relative(path), "cases": cases, "covered_members": covered}
                manifest_entries.append(("cases", library, stem))

    if paths.suites_dir.is_dir():
        for path in sorted(paths.suites_dir.iterdir()):
            if path.is_dir() and path.name not in joined:
                errors.append(
                    "{0}: suite directory has no provider map tests/in_game/harness/providers/{1}.json".format(
                        paths.relative(path), path.name
                    )
                )
            elif path.is_file() and path.suffix == ".lua" and path.name != "manifest.lua":
                errors.append("{0}: suite files belong under a library directory".format(paths.relative(path)))

    manifest_entries.sort(key=lambda item: (item[1], item[2], item[0]))
    outputs[paths.manifest_path] = render_manifest(manifest_entries)
    outputs[paths.runtime_providers_dir / "init.lua"] = render_providers_init(joined)
    report = build_coverage(models_by_library, handwritten, unowned_enums, paths)
    outputs[paths.coverage_json] = serialize_coverage(report)
    outputs[paths.coverage_md] = render_coverage_md(report)
    return Result(outputs=outputs, errors=errors, warnings=warnings, stale=stale, libraries=joined)


def check_outputs(result, paths, max_diff_lines=40):
    """Differences between the computed outputs and the files on disk."""
    problems = []
    for path in sorted(result.outputs):
        content = result.outputs[path]
        if not path.is_file():
            problems.append("{0}: missing".format(paths.relative(path)))
            continue
        existing = path.read_text(encoding="utf-8")
        if existing != content:
            diff = list(difflib.unified_diff(
                existing.splitlines(), content.splitlines(),
                fromfile=paths.relative(path), tofile="generated", lineterm="",
            ))
            shown = "\n".join(diff[:max_diff_lines])
            if len(diff) > max_diff_lines:
                shown += "\n... ({0} more diff lines)".format(len(diff) - max_diff_lines)
            problems.append("{0}: out of date\n{1}".format(paths.relative(path), shown))
    for path in result.stale:
        problems.append(
            "{0}: stale generated baseline (class no longer in the inventory)".format(paths.relative(path))
        )
    return problems


def write_outputs(result, paths):
    written = []
    for path in sorted(result.outputs):
        path.parent.mkdir(parents=True, exist_ok=True)
        content = result.outputs[path]
        if path.is_file() and path.read_text(encoding="utf-8") == content:
            continue
        path.write_text(content, encoding="utf-8", newline="\n")
        written.append(path)
    for path in result.stale:
        path.unlink()
    return written


def suggest_providers(paths, library):
    """Candidate steps entries for classes of a library that have no provider."""
    inventory = Inventory.load(paths.inventory)
    map_path = paths.providers_dir / (library + ".json")
    if not map_path.is_file():
        raise GenerationError("no provider map {0}".format(paths.relative(map_path)))
    errors = []
    warnings = []
    pmap = validate_provider_map(
        load_provider_map(map_path), inventory, library, paths.relative(map_path), errors, warnings
    )
    if errors:
        raise GenerationError("\n".join(errors))

    reached = {}
    # Menu roots are searched to exhaustion first, so a class reachable without the
    # fixture save is suggested with its menu path.
    for phase in PHASES:
        queue = []
        for name in sorted(pmap["roots"]):
            root = pmap["roots"][name]
            if root["phase"] != phase:
                continue
            entry = inventory.class_type(root["type"])
            if entry is None or entry["lua_type"] in reached:
                continue
            reached[entry["lua_type"]] = (name, phase)
            queue.append((entry, name))
        while queue:
            entry, path = queue.pop(0)
            members = inventory.all_members(entry)
            for name in sorted(members):
                member = members[name]
                if member["kind"] == "method":
                    if member["static"] or member["required_params"] or not name.startswith("get"):
                        continue
                    targets = strip_nil(member["returns"][0]) if member["returns"] else []
                    step = name + "()"
                else:
                    if not member["readable"]:
                        continue
                    targets = strip_nil(member.get("type"))
                    step = name
                if len(targets) != 1:
                    continue
                target = inventory.class_type(targets[0])
                if target is None or target["lua_type"] in reached:
                    continue
                reached[target["lua_type"]] = (path + "." + step, phase)
                queue.append((target, path + "." + step))

    suggested = {}
    unreached = []
    for entry in inventory.classes(library):
        if entry["lua_type"] in pmap["types"]:
            continue
        hit = reached.get(entry["lua_type"])
        if hit is None:
            unreached.append(entry["lua_type"])
        else:
            suggested[entry["lua_type"]] = {"steps": hit[0]}
    lines = ["Candidate provider entries for {0} (review before adding):".format(library)]
    lines.append(json.dumps(suggested, indent=2, sort_keys=True))
    if unreached:
        lines.append("")
        lines.append("Not reachable through typed getters from the roots ({0}):".format(len(unreached)))
        lines.extend("  " + lua_type for lua_type in unreached)
    return "\n".join(lines)


def main(argv=None):
    parser = argparse.ArgumentParser(description="Generate the per-class in-game binding test layout.")
    parser.add_argument("--library", action="append", help="Regenerate only this library's baselines and providers")
    parser.add_argument("--check", action="store_true", help="Fail when committed outputs differ or inputs are invalid")
    parser.add_argument("--suggest-providers", metavar="LIBRARY", help="Print candidate provider entries for a library")
    args = parser.parse_args(argv)
    paths = Paths.default()

    try:
        if args.suggest_providers:
            print(suggest_providers(paths, args.suggest_providers))
            return 0
        result = generate(paths, args.library)
    except GenerationError as exc:
        print("Error: {0}".format(exc))
        return 1

    for warning in result.warnings:
        print("Warning: " + warning)
    if result.errors:
        for error in result.errors:
            print("Error: " + error)
        return 1

    if args.check:
        problems = check_outputs(result, paths)
        if problems:
            for problem in problems:
                print("Error: " + problem)
            print("Run: python {0}".format(TOOL_RELATIVE))
            return 1
        print(
            "Check passed: {0} generated files are up to date for {1}.".format(
                len(result.outputs), ", ".join(result.libraries) or "no joined library"
            )
        )
        return 0

    written = write_outputs(result, paths)
    for path in written:
        print("Wrote " + paths.relative(path))
    for path in result.stale:
        print("Removed stale " + paths.relative(path))
    print(
        "Generated {0} files ({1} changed) for {2}.".format(
            len(result.outputs), len(written), ", ".join(result.libraries) or "no joined library"
        )
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
