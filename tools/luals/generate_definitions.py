"""Generate the versioned KenshiLua definition library for Lua Language Server.

The reviewed contracts live in luals/metadata/runtime.json. Enum names and event
names are extracted from the C++ registrations so a changed registration makes
the generated output drift until it is reviewed and regenerated.

Usage:
    python tools/luals/generate_definitions.py
    python tools/luals/generate_definitions.py --check
"""

import argparse
import json
import pathlib
import re
import sys

PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
METADATA_PATH = PROJECT_ROOT / "luals" / "metadata" / "runtime.json"
BINDINGS_DIR = PROJECT_ROOT / "src" / "Bindings"
HOOK_REGISTRY_PATH = PROJECT_ROOT / "src" / "Hooks" / "Hooks_Registry.cpp"
VERSION_PATH = PROJECT_ROOT / "src" / "Version.h"
OUTPUT_PATH = PROJECT_ROOT / "luals" / "generated" / "kenshilua.lua"
ADDON_LIBRARY_PATH = PROJECT_ROOT / "luals" / "addon" / "kenshilua" / "library" / "kenshilua.lua"
ADDON_CONFIG_PATH = PROJECT_ROOT / "luals" / "addon" / "kenshilua" / "config.json"
INVENTORY_PATH = PROJECT_ROOT / "luals" / "generated" / "binding_inventory.json"
DESCRIPTION_PATH = PROJECT_ROOT / "luals" / "metadata" / "kenshilib_descriptions.json"
MYGUI_DESCRIPTION_PATH = PROJECT_ROOT / "luals" / "metadata" / "mygui_descriptions.json"

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from extract_enum_values import parse_header_enums
import container_contracts  # noqa: E402


class RecordingMap(dict):
    """Description map that records the key path of each description read from it."""

    def __init__(self, data, used, path=()):
        dict.__init__(self)
        self.used = used
        self.path = path
        for key, value in data.items():
            if isinstance(value, dict):
                value = RecordingMap(value, used, path + (key,))
            dict.__setitem__(self, key, value)

    def __getitem__(self, key):
        value = dict.__getitem__(self, key)
        if isinstance(value, str):
            self.used.add(self.path + (key,))
        return value

    def get(self, key, default=None):
        return self[key] if key in self else default


def resolve_catalog_path(configured):
    """A binding.toml description catalog path, falling back to luals/metadata/<name>.

    The catalogs live under luals/metadata; a config that names another directory
    (for example an out-of-tree copy) is honoured when that file exists.
    """
    if not configured:
        return None
    path = PROJECT_ROOT / configured
    if path.exists():
        return path
    fallback = PROJECT_ROOT / "luals" / "metadata" / pathlib.Path(configured).name
    return fallback if fallback.exists() else path


def description_paths():
    """Description catalogs: one per library from the registry, in library order.

    Tests patch DESCRIPTION_PATH to isolate the Kenshi catalog; the registry is
    consulted only while the default catalog is in place.
    """
    default_kenshi = PROJECT_ROOT / "luals" / "metadata" / "kenshilib_descriptions.json"
    if DESCRIPTION_PATH != default_kenshi:
        return [DESCRIPTION_PATH]
    paths = []
    try:
        import sdk_headers
        for config in sdk_headers.library_registry(PROJECT_ROOT):
            path = resolve_catalog_path(config.luals_descriptions_file or config.luals_descriptions)
            if path is not None and path not in paths:
                paths.append(path)
    except Exception:
        paths = []
    for default in (DESCRIPTION_PATH, MYGUI_DESCRIPTION_PATH):
        if default.exists() and default not in paths:
            paths.append(default)
    return paths


def check_duplicate_descriptions(paths):
    """A key described by two catalogs is an error: each name has one owner."""
    owners = {}
    for path in paths:
        if not path.exists():
            continue
        try:
            data = json.loads(path.read_text(encoding="utf-8"))
        except Exception:
            continue
        keys = []
        for section in ("aliases", "enums", "functions", "globals"):
            keys.extend((section, name) for name in data.get(section, {}))
        for class_name, entry in data.get("classes", {}).items():
            if entry.get("description"):
                keys.append(("classes", class_name, "description"))
            for kind in ("methods", "properties"):
                keys.extend(("classes", class_name, kind, name) for name in entry.get(kind, {}))
        for key in keys:
            if key in owners and owners[key] != path:
                raise ValueError("description %s appears in both %s and %s" % (
                    format_description_key(key), owners[key].name, path.name))
            owners[key] = path


def load_all_descriptions(used=None):
    """Load and merge the description catalogs, the only source of hover text.

    When ``used`` is a set, it collects the key path of each description that
    generation reads, so unused catalog entries can be reported.
    """
    merged = {
        "classes": {},
        "enums": {},
        "functions": {},
        "globals": {},
        "aliases": {},
    }
    paths = description_paths()
    check_duplicate_descriptions(paths)
    for p in paths:
        if not p.exists():
            continue
        try:
            data = json.loads(p.read_text(encoding="utf-8"))
        except Exception:
            continue
        for section in ("classes", "enums", "functions", "globals", "aliases"):
            if section in data:
                if section == "classes":
                    for cname, cinfo in data["classes"].items():
                        target = merged["classes"].setdefault(cname, {})
                        if cinfo.get("description"):
                            target["description"] = cinfo["description"]
                        target.setdefault("methods", {}).update(cinfo.get("methods", {}))
                        target.setdefault("properties", {}).update(cinfo.get("properties", {}))
                else:
                    merged[section].update(data[section])
    if used is not None:
        return RecordingMap(merged, used)
    return merged


def unused_descriptions(used):
    """Map each catalog path to the description keys generation never read.

    ``_NV_`` dispatch helpers are hidden from the definitions, so their
    descriptions are reported even when the member is bound.
    """
    unused = {}
    for path in description_paths():
        if not path.exists():
            continue
        data = json.loads(path.read_text(encoding="utf-8"))
        keys = []
        for section in ("aliases", "enums", "functions", "globals"):
            keys.extend((section, name) for name in data.get(section, {}))
        for class_name, entry in data.get("classes", {}).items():
            if "description" in entry:
                keys.append(("classes", class_name, "description"))
            for kind in ("methods", "properties"):
                keys.extend(("classes", class_name, kind, name) for name in entry.get(kind, {}))
        missing = [key for key in keys if key not in used or key[-1].startswith("_NV_")]
        if missing:
            unused[path] = missing
    return unused


def format_description_key(key):
    if key[0] != "classes":
        return "{0} {1}".format(key[0], key[1])
    if key[2] == "description":
        return key[1]
    return key[1] + "." + key[3]


def reject_runtime_descriptions(metadata):
    """Keep hover text out of runtime.json, which holds only Lua contracts."""
    found = []

    def visit(value, path):
        if isinstance(value, dict):
            for key, child in value.items():
                if key in ("description", "descriptions"):
                    found.append(path + "." + key)
                else:
                    visit(child, path + "." + key)
        elif isinstance(value, list):
            for index, child in enumerate(value):
                label = child.get("name", index) if isinstance(child, dict) else index
                visit(child, "{0}[{1}]".format(path, label))

    visit(metadata, "runtime.json")
    if found:
        raise ValueError(
            "move descriptions to the description catalogs: " + ", ".join(found)
        )


def find_function_body(text, marker):
    start = text.find(marker)
    if start < 0:
        return ""
    brace = text.find("{", start)
    if brace < 0:
        return ""
    depth = 1
    index = brace + 1
    while index < len(text) and depth:
        if text[index] == "{":
            depth += 1
        elif text[index] == "}":
            depth -= 1
        index += 1
    return text[brace + 1:index - 1]


def read_version():
    text = VERSION_PATH.read_text(encoding="utf-8")
    values = {}
    for name in ("MAJOR", "MINOR", "PATCH"):
        match = re.search(r"#define\s+KENSHILUA_VERSION_" + name + r"\s+(\d+)", text)
        if not match:
            raise ValueError("missing KENSHILUA_VERSION_" + name)
        values[name] = match.group(1)
    suffix_match = re.search(r'#define\s+KENSHILUA_VERSION_SUFFIX\s+"([^"]*)"', text)
    if not suffix_match:
        raise ValueError("missing KENSHILUA_VERSION_SUFFIX")
    values["SUFFIX"] = suffix_match.group(1)
    return "{0}.{1}.{2}{3}".format(values["MAJOR"], values["MINOR"], values["PATCH"], values["SUFFIX"])


def parse_enums():
    header_values = parse_header_enums()
    body_text = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted(BINDINGS_DIR.rglob("*EnumBinding.cpp"))
    )

    global_enums = {}
    nested_enums = {}
    unmatched = []

    for match in re.finditer(r"void\s+(register\w+)\s*\(lua_State\*\s*L\)", body_text):
        body = find_function_body(body_text, match.group(0))
        globals_set = re.findall(r'lua_setglobal\s*\(\s*L\s*,\s*"([A-Za-z_]\w*)"\s*\)', body)
        nested_set = re.findall(r'setNestedClassTable\s*\(\s*L\s*,\s*"([A-Za-z_]\w*(?:\.[A-Za-z_]\w*)*)"\s*,\s*"([A-Za-z_]\w*)"\s*\)', body)
        raw_entries = re.findall(r'setEnum\s*\(\s*L\s*,\s*"([A-Za-z_]\w*)"\s*,\s*([^)]+)\);', body)

        enum_dict = {}
        for key, cxx_sym in raw_entries:
            cxx_sym = cxx_sym.strip()
            val = None
            if cxx_sym in header_values:
                val = header_values[cxx_sym]
            else:
                parts = cxx_sym.split("::")
                for start in range(1, len(parts) - 1):
                    candidate = "::".join(parts[start:])
                    if candidate in header_values:
                        val = header_values[candidate]
                        break
            if val is None and key in header_values:
                val = header_values[key]
            if val is None:
                try:
                    val = int(cxx_sym, 0)
                except ValueError:
                    pass
            if val is None:
                unmatched.append((key, cxx_sym))
                continue
            enum_dict[key] = val

        if enum_dict:
            for name in globals_set:
                global_enums[name] = enum_dict
            for parent, field in nested_set:
                nested_enums.setdefault(parent, {})[field] = enum_dict

    if unmatched:
        sample = ", ".join("{0} ({1})".format(key, symbol) for key, symbol in unmatched[:10])
        raise ValueError(
            "failed to resolve {0} registered enum values from KenshiLib headers; sample: {1}".format(
                len(unmatched), sample
            )
        )

    return (
        dict(sorted(global_enums.items())),
        {p: dict(sorted(fields.items())) for p, fields in sorted(nested_enums.items())}
    )


def parse_event_names():
    text = HOOK_REGISTRY_PATH.read_text(encoding="utf-8")
    # Commented-out registry entries are not subscribable.
    text = re.sub(r"//[^\n]*", "", text)
    names = re.findall(r'\{\s*"([^"]+)"\s*,\s*InstallHook_', text)
    return sorted(set(names))


def emit_comment(lines, description):
    if description:
        for line in description.splitlines():
            lines.append("--- " + line)


def emit_class(lines, entry):
    parent = entry.get("parent")
    suffix = " : " + parent if parent else ""
    emit_comment(lines, entry.get("description"))
    lines.append("---@class " + entry["name"] + suffix)
    for op in entry.get("operators", []):
        lines.append("---@operator " + op)
    for ov in entry.get("overloads", []):
        lines.append("---@overload " + ov)
    for field in entry.get("fields", []):
        emit_comment(lines, field.get("description"))
        lines.append("---@field {0} {1}".format(field["name"], field["type"]))
    lines.append("")


def emit_global(lines, entry):
    description = entry.get("description")
    if not description and entry.get("type", "").endswith("Statics"):
        description = "Global table of static functions for `{0}`.".format(entry["name"])
    emit_comment(lines, description)
    lines.append("---@type " + entry["type"])
    if entry["initialValue"] == "{}":
        lines.append("---@diagnostic disable-next-line: missing-fields")
    lines.append(entry["name"] + " = " + entry["initialValue"])
    lines.append("")


def emit_function(lines, entry):
    emit_comment(lines, entry.get("description"))
    for ov in entry.get("overloads", []):
        lines.append("---@overload " + ov)
    for param in entry.get("params", []):
        lines.append("---@param {0} {1}".format(param["name"], param["type"]))
    for returned in entry.get("returns", []):
        suffix = " " + returned["name"] if returned.get("name") else ""
        lines.append("---@return " + returned["type"] + suffix)
    lines.append("function " + entry["name"] + "(" + ", ".join(param["name"] for param in entry.get("params", [])) + ") end")
    lines.append("")


def enum_struct_entries():
    """Generated function tables of enum structs (MyGUI.Align), by Lua table name."""
    inventory = json.loads(INVENTORY_PATH.read_text(encoding="utf-8"))
    return {
        entry["lua_type"]: entry
        for entry in inventory.get("classes", [])
        if entry.get("kind") == "global_table" and entry.get("generated")
    }


def emit_enum_struct_functions(lines, table, entry, class_descriptions):
    """Functions of an enum struct on its constant table: a C++ member function takes the
    integer value first (MyGUI.Align.isLeft(value)), a static keeps its arguments."""
    descriptions = class_descriptions.get(table, {}).get("methods", {})
    for method in entry.get("methods", []):
        signature = method.get("signature") or {}
        overloads = signature.get("overloads") or [signature]
        receiver = [] if method.get("static") else [{"name": "value", "optional": False, "type": table}]

        def params_of(overload):
            return receiver + list(overload.get("params", []))

        def returns_of(overload):
            return overload.get("return_values") or overload.get("returns") or []

        emit_comment(lines, descriptions.get(method["name"]))
        for overload in overloads[1:]:
            text = ", ".join(p["name"] + ("?" if p.get("optional") else "") + ": " + p["type"] for p in params_of(overload))
            returns = returns_of(overload)
            lines.append("---@overload fun(" + text + ")" + (": " + ", ".join(returns) if returns else ""))
        first = overloads[0]
        for param in params_of(first):
            lines.append("---@param {0}{1} {2}".format(param["name"], "?" if param.get("optional") else "", param["type"]))
        returns = returns_of(first)
        if returns:
            lines.append("---@return " + ", ".join(returns))
        lines.append("---@diagnostic disable-next-line: inject-field")
        lines.append("function {0}.{1}({2}) end".format(table, method["name"], ", ".join(p["name"] for p in params_of(first))))
        lines.append("")


def function_type(signature, lua_type, with_self):
    """LuaCATS ``fun(...)`` type for one inventory signature or overload."""
    params = [
        param["name"] + ("?" if param.get("optional") else "") + ": " + param["type"]
        for param in signature.get("params", [])
    ]
    # Static-style callbacks read argument 1 as a value, so they are called
    # with a dot and take no self.
    if with_self:
        params.insert(0, "self: " + lua_type)
    method_type = "fun(" + ", ".join(params) + ")"
    if "return_values" in signature:
        method_type += ": " + ", ".join(signature["return_values"])
    elif "returns" not in signature:
        method_type += ": any"
    elif signature["returns"]:
        method_type += ": " + "|".join(signature["returns"])
    return method_type


LUA_OPERATORS = ("add", "sub", "mul", "div", "mod", "unm")


def generated_operators(source, lua_type):
    """``---@operator`` lines for the arithmetic metamethods a generated class registers
    (operator_add is __add), one per C++ overload, so ``a + b`` and ``-a`` keep their type."""
    operators = []
    methods = {method["name"]: method for method in source.get("methods", [])}
    for name in LUA_OPERATORS:
        method = methods.get("operator_" + name)
        if not method or method.get("static") or not method.get("signature"):
            continue
        signature = method["signature"]
        for overload in signature.get("overloads") or [signature]:
            returns = overload.get("returns") or []
            params = overload.get("params", [])
            if not returns or len(params) > 1:
                continue
            if name == "unm":
                if not params:
                    operators.append("unm: " + "|".join(returns))
                continue
            if len(params) == 1:
                # Operators take objects; a plain-table form would make LuaLS match the wrong
                # overload (Quaternion * Vector3 resolving as Quaternion * Quaternion).
                argument = "|".join(part for part in params[0]["type"].split("|")
                                    if not part.startswith("{") and not part.endswith("[]"))
                operators.append("%s(%s): %s" % (name, argument, "|".join(returns)))
    # Overloads can widen to the same argument type (Degree + Degree, Degree + Radian).
    unique, seen = [], set()
    for line in operators:
        name, _, rest = line.partition("(")
        argument, _, result = rest.partition("): ")
        key = (name, frozenset(argument.split("|")), result)
        if key not in seen:
            seen.add(key)
            unique.append(line)
    return unique


def expand_inventory_fields(metadata, all_descriptions):
    """Expand inventory-backed classes into conservative LuaLS fields.

    Large engine classes are registered through hundreds of repetitive
    ``class_function``/property calls.  Metadata can opt into exposing every
    registered name while source-audited signatures are added incrementally.
    Existing fields always win, so reviewed contracts remain precise.
    """
    requested = {
        entry["name"]: entry.get("inventory_fields")
        for entry in metadata.get("classes", [])
        if entry.get("inventory_fields")
    }
    overrides = metadata.get("inventoryFieldOverrides", [])
    if not requested and not overrides:
        return metadata
    inventory = json.loads(INVENTORY_PATH.read_text(encoding="utf-8"))
    by_type = {entry["lua_type"]: entry for entry in inventory.get("classes", [])}
    by_binding = {entry["binding"]: entry for entry in inventory.get("classes", [])}
    descriptions = all_descriptions.get("classes", {})
    expanded = json.loads(json.dumps(metadata))
    override_by_inventory = {entry["inventory"]: entry for entry in overrides}
    for class_entry in expanded.get("classes", []):
        lua_type = class_entry["name"]
        inventory_name = class_entry.get("inventory_fields") or lua_type
        static_only = class_entry.pop("static_only", False)
        doc_entry = descriptions.get(lua_type) or descriptions.get(inventory_name, {})
        if not static_only and not class_entry.get("description") and doc_entry.get("description"):
            class_entry["description"] = doc_entry["description"]

        if inventory_name not in by_type:
            methods_desc = doc_entry.get("methods", {})
            props_desc = doc_entry.get("properties", {})
            for field in class_entry.get("fields", []):
                if not field.get("description"):
                    field["description"] = methods_desc.get(field["name"]) or props_desc.get(field["name"])
            continue

        source = by_type.get(inventory_name)
        if not source:
            raise ValueError("inventory-backed class not found: " + inventory_name)
        documentation_sources = [(lua_type, doc_entry.get("methods", {}))]
        property_descriptions = doc_entry.get("properties", {})
        parent_binding = source.get("parent_binding")
        seen_bindings = set()
        while parent_binding and parent_binding not in seen_bindings:
            seen_bindings.add(parent_binding)
            parent_source = by_binding.get(parent_binding)
            if not parent_source:
                break
            parent_type = parent_source["lua_type"]
            parent_entry = descriptions.get(parent_type, {})
            if parent_entry.get("methods"):
                documentation_sources.append((parent_type, parent_entry["methods"]))
            parent_binding = parent_source.get("parent_binding")

        def method_description(name):
            for source_index, (owner_type, method_descriptions) in enumerate(documentation_sources):
                description = method_descriptions.get(name)
                if description:
                    if source_index:
                        return "Inherited API from `{0}`. ".format(owner_type) + description
                    return description
            return None

        fields = class_entry.setdefault("fields", [])
        if source.get("generated") and not static_only and "operators" not in class_entry:
            operators = generated_operators(source, lua_type)
            if operators:
                class_entry["operators"] = operators
        override = override_by_inventory.get(inventory_name, {})
        override_fields = override.get("staticFields" if static_only else "fields", [])
        existing_names = {field["name"] for field in fields}
        for field in override_fields:
            if field["name"] in existing_names:
                raise ValueError(
                    "duplicate inventory field override for {0}.{1}".format(
                        class_entry["name"], field["name"]
                    )
                )
            fields.append(field)
            existing_names.add(field["name"])
        names = {field["name"] for field in fields}
        indexer = None if static_only else source.get("indexer")
        if indexer and "[" + indexer["key"] + "]" not in names:
            fields.append({
                "name": "[" + indexer["key"] + "]",
                "type": indexer["type"],
                "description": "Element access through the container's `__index` metamethod.",
            })
            names.add("[" + indexer["key"] + "]")
        for method in source.get("methods", []):
            name = method["name"]
            if static_only and not method.get("static"):
                continue
            # Instances cannot reach a static registered only on the class table.
            if not static_only and method.get("class_table_only") and source.get("kind") == "class":
                continue
            if name not in names:
                signature = method.get("signature")
                if signature is not None:
                    with_self = not method.get("static") and not signature.get("no_self")
                    overloads = signature.get("overloads") or []
                    if len(overloads) > 1:
                        # Generated dispatchers record each C++ overload; declare them
                        # as a union of function types rather than one merged slot list.
                        method_type = "|".join(
                            "(" + function_type(overload, lua_type, with_self) + ")" for overload in overloads
                        )
                    elif not static_only and method.get("static") and signature.get("accepts_receiver"):
                        # A static that tests slot 1 for a receiver takes obj:m(...) and obj.m(...).
                        method_type = "({0})|({1})".format(
                            function_type(signature, lua_type, True), function_type(signature, lua_type, False)
                        )
                    else:
                        method_type = function_type(signature, lua_type, with_self)
                else:
                    method_type = "fun(...: any): any" if method.get("static") else "fun(self: " + lua_type + ", ...: any): any"
                # How a signature was inferred is generator provenance, not
                # API documentation, so undocumented members get no comment.
                fields.append({
                    "name": name,
                    "type": method_type,
                    "description": method_description(name) or doc_entry.get("methods", {}).get(name) or property_descriptions.get(name),
                })
                names.add(name)
        # Class-table constants (Ogre.Vector3.ZERO) live on the static table only.
        for constant in source.get("constants", []) if static_only else []:
            name = constant["name"]
            if name not in names:
                fields.append({
                    "name": name,
                    "type": constant.get("type", "any"),
                    "description": property_descriptions.get(name),
                })
                names.add(name)
        for prop in [] if static_only else source.get("properties", []):
            name = prop["name"]
            if name not in names:
                fields.append({
                    "name": name,
                    "type": prop.get("type", "any"),
                    "description": property_descriptions.get(name) or doc_entry.get("methods", {}).get(name),
                })
                names.add(name)
        for field in fields:
            if field.get("description"):
                continue
            description = (
                method_description(field["name"])
                or property_descriptions.get(field["name"])
                or doc_entry.get("methods", {}).get(field["name"])
            )
            if description:
                field["description"] = description
    return expanded


def hide_internal_dispatch_methods(metadata):
    """Keep KenshiLib's direct-dispatch helpers out of LuaLS completion.

    ``_NV_*`` methods remain registered at runtime for compatibility and stay
    in the binding inventory for auditing. They are an implementation detail
    for addressing non-virtual function bodies, rather than the public Lua
    call path. Event names are emitted separately and are not affected.
    """
    for class_entry in metadata.get("classes", []):
        class_entry["fields"] = [
            field
            for field in class_entry.get("fields", [])
            if not field["name"].startswith("_NV_")
        ]
    return metadata


def add_inventory_forward_declarations(metadata, global_enums, nested_enums, all_descriptions):
    """Declare referenced engine object types even before their full API audit."""
    inventory = json.loads(INVENTORY_PATH.read_text(encoding="utf-8"))
    declared = {entry["name"] for entry in metadata.get("classes", [])}
    declared.update(alias["name"] for alias in metadata.get("aliases", []))
    declared.update(global_enums)
    metatable_types = {
        entry["metatable"]: entry["lua_type"]
        for entry in inventory.get("classes", [])
        if entry.get("metatable")
    }
    descriptions_map = all_descriptions.get("classes", {})
    for entry in inventory.get("classes", []):
        lua_type = entry["lua_type"]
        if entry.get("kind") == "global_table" and entry.get("generated"):
            # An enum struct's functions are written after its enum table, not as a class.
            continue
        if lua_type not in declared and re.match(r"^[A-Za-z_]\w*(?:\.[A-Za-z_]\w*)*$", lua_type):
            desc = None
            if entry.get("kind") == "template_instance":
                desc = "Lua view of the `{0}` container.".format(entry["metatable"])
            elif lua_type in descriptions_map and descriptions_map[lua_type].get("description"):
                desc = descriptions_map[lua_type]["description"]
            if not desc:
                desc = "Engine class `{0}`.".format(lua_type)
            metadata.setdefault("classes", []).append({
                "name": lua_type,
                "description": desc,
                "fields": [],
            })
            declared.add(lua_type)
    # Declare the runtime parent linked by setMetatableParent, as the coverage
    # report expects, unless reviewed metadata already names one.
    classes = {entry["name"]: entry for entry in metadata.get("classes", [])}
    for entry in inventory.get("classes", []):
        parent = metatable_types.get(entry.get("parent_metatable", ""), "")
        class_entry = classes.get(entry["lua_type"])
        if parent and class_entry is not None and not class_entry.get("parent"):
            class_entry["parent"] = parent
    add_container_generics(metadata, inventory, declared)
    add_static_tables(metadata, inventory)
    return metadata


def add_static_tables(metadata, inventory):
    """Declare global tables of static functions (``CombatClass.setup``).

    Each such global gets a ``<Type>Statics`` class holding only the static
    methods, so the global table does not offer the instance API.
    """
    declared_globals = {entry["name"] for entry in metadata.get("globals", [])}
    declared_classes = {entry["name"] for entry in metadata.get("classes", [])}
    for entry in inventory.get("classes", []):
        if entry.get("kind") != "class":
            continue
        for global_name in entry.get("global_names", []):
            if global_name in declared_globals:
                continue
            class_name = entry["lua_type"] + "Statics"
            if class_name not in declared_classes:
                statics_entry = {
                    "name": class_name,
                    "description": "Static functions registered on the `{0}` global table.".format(global_name),
                    "inventory_fields": entry["lua_type"],
                    "static_only": True,
                    "fields": [],
                }
                # Generated value types record their constructor forms (plan 4.3); the
                # class table is callable with each of them.
                if entry.get("has_constructor"):
                    forms = entry.get("constructors") or [[{"name": "...", "type": "any", "optional": False}]]
                    statics_entry["overloads"] = [
                        "fun(" + ", ".join(
                            param["name"] + ("?" if param.get("optional") else "") + ": " + param["type"]
                            for param in params
                        ) + "): " + entry["lua_type"]
                        for params in forms
                    ]
                metadata.setdefault("classes", []).append(statics_entry)
                declared_classes.add(class_name)
            metadata.setdefault("globals", []).append({
                "name": global_name, "type": class_name, "initialValue": "{}",
            })
            declared_globals.add(global_name)


def emit_container_factories(lines, inventory):
    """Declare ``lektor``, ``ogre_unordered_set`` and ``ogre_unordered_map``.

    Each accepted type-name spelling is an overload returning its instance
    type; the declared signature covers class tables and other spellings.
    """
    overloads = container_contracts.factory_overloads(inventory.get("classes", []))
    for global_name, spec in container_contracts.FACTORIES.items():
        rendered = [
            "fun(" + ", ".join('{0}: "{1}"'.format(name, value) for name, value in params) + "): " + lua_type
            for params, lua_type in overloads.get(global_name, [])
        ]
        if global_name == "ogre_unordered_map":
            fallback_params = [("keyType", "string|table"), ("valueType", "string|table")]
        else:
            fallback_params = [("typeName", "string|table")]
        fallback = "fun(" + ", ".join(n + ": " + t for n, t in fallback_params) + "): " + spec["fallback"]
        emit_comment(lines, spec["description"])
        lines.append("---@class " + spec["class"])
        for overload in rendered + [fallback]:
            lines.append("---@overload " + overload)
        lines.append(global_name + " = {}")
        lines.append("")
        emit_comment(lines, "Creates an empty Lua-owned container; raises for an unknown type name.")
        for overload in rendered:
            lines.append("---@overload " + overload)
        for name, type_ in fallback_params:
            lines.append("---@param {0} {1}".format(name, type_))
        lines.append("---@return " + spec["fallback"])
        lines.append("function {0}.new({1}) end".format(global_name, ", ".join(n for n, _ in fallback_params)))
        lines.append("")


def add_container_generics(metadata, inventory, declared):
    """Declare one generic class per container template (``Lektor<T>``).

    Instances are typed as instantiations (``Lektor<Character>``) in the
    inventory, so their own classes are never emitted.
    """
    generics = {}
    for entry in inventory.get("classes", []):
        family = container_contracts.family(entry.get("template", ""))
        if entry.get("kind") != "template_instance" or not family:
            continue
        template, names = generics.setdefault(family[1], (entry["template"], []))
        for method in entry.get("methods", []):
            if method["name"] not in names:
                names.append(method["name"])
    if not generics:
        return
    if container_contracts.ITERATOR_ALIAS["name"] not in declared:
        metadata.setdefault("aliases", []).append(dict(container_contracts.ITERATOR_ALIAS))
    for name in sorted(generics):
        template, names = generics[name]
        metadata.setdefault("classes", []).append(container_contracts.generic_class(template, names))


def generate(metadata, version, global_enums, nested_enums, event_names):
    reject_runtime_descriptions(metadata)
    # Forward declarations must not mutate the caller's contracts.
    metadata = json.loads(json.dumps(metadata))
    used = set()
    all_descriptions = load_all_descriptions(used)
    metadata = add_inventory_forward_declarations(metadata, global_enums, nested_enums, all_descriptions)
    metadata = expand_inventory_fields(metadata, all_descriptions)
    metadata = hide_internal_dispatch_methods(metadata)

    nested_table_fields = {
        parent: {field: parent + "." + field for field in fields}
        for parent, fields in nested_enums.items()
    }
    for parent in nested_enums:
        parts = parent.split(".")
        for index in range(1, len(parts)):
            ancestor = ".".join(parts[:index])
            child = parts[index]
            nested_table_fields.setdefault(ancestor, {})[child] = ancestor + "." + child

    lines = [
        "---@meta",
        "",
        "-- Generated by tools/luals/generate_definitions.py; DO NOT EDIT.",
        "-- KenshiLua runtime version: " + version,
        "-- Reviewed contracts: luals/metadata/runtime.json",
        # Catalogs outside the repository (tests point at temporary files) are named only.
        "-- Persistent descriptions: " + ", ".join(
            path.relative_to(PROJECT_ROOT).as_posix() if path.is_absolute() and PROJECT_ROOT in path.parents else path.name
            for path in description_paths()
        ),
        "",
    ]
    for alias in metadata.get("aliases", []):
        desc = alias.get("description") or all_descriptions.get("aliases", {}).get(alias["name"])
        emit_comment(lines, desc)
        lines.append("---@alias {0} {1}".format(alias["name"], alias["definition"]))
    lines.append("")
    emit_comment(lines, "Engine event names supported by `Events.on`.")
    lines.append("---@alias KenshiLua.EventName")
    for event_name in event_names:
        lines.append('---| "' + event_name + '"')
    lines.append("")

    enum_descriptions = all_descriptions.get("enums", {})
    enum_structs = enum_struct_entries()
    class_descriptions = all_descriptions.get("classes", {})

    # Global enums
    for name, entries in global_enums.items():
        desc = enum_descriptions.get(name, "Engine enum `{0}`.".format(name))
        emit_comment(lines, desc)
        lines.append("---@enum " + name)
        lines.append(name + " = {")
        for key, val in entries.items():
            lines.append("    {0} = {1},".format(key, val))
        lines.append("}")
        if name in enum_structs:
            lines.append("")
            emit_enum_struct_functions(lines, name, enum_structs[name], class_descriptions)
        lines.append("")

    classes_by_name = {c["name"]: c for c in metadata.get("classes", [])}
    globals_by_name = {g["name"]: g for g in metadata.get("globals", [])}

    # Reviewed classes (injecting nested enum fields)
    for entry in metadata.get("classes", []):
        class_entry = dict(entry)
        fields = list(entry.get("fields", []))
        existing_names = {f["name"] for f in fields}
        class_name = entry["name"]
        if class_name in nested_table_fields:
            for f in sorted(nested_table_fields[class_name].keys()):
                if f not in existing_names:
                    target_type = nested_table_fields[class_name][f]
                    fields.append({
                        "name": f,
                        "type": target_type,
                        "description": "Nested enum table `{0}`.".format(target_type),
                    })
                    existing_names.add(f)
        for g in metadata.get("globals", []):
            if g.get("type") == class_name and g.get("name") in nested_table_fields and g.get("name") != class_name:
                parent_name = g["name"]
                for f in sorted(nested_table_fields[parent_name].keys()):
                    if f not in existing_names:
                        target_type = nested_table_fields[parent_name][f]
                        fields.append({
                            "name": f,
                            "type": target_type,
                            "description": "Nested enum table `{0}`.".format(target_type),
                        })
                        existing_names.add(f)
        class_entry["fields"] = fields
        emit_class(lines, class_entry)

    # Standalone parent classes for nested enums
    for parent, fields in nested_table_fields.items():
        if parent not in classes_by_name and parent not in globals_by_name:
            parent_fields = [
                {
                    "name": f,
                    "type": fields[f],
                    "description": "Nested enum table `{0}`.".format(fields[f]),
                }
                for f in sorted(fields.keys())
            ]
            # Class tables assigned under the namespace (Ogre.Aabb = {}) are its fields too, or
            # LuaLS reports the assignment as a field injected into the namespace.
            for name in sorted(globals_by_name):
                owner, _, field = name.rpartition(".")
                if owner == parent and field not in fields:
                    parent_fields.append({
                        "name": field,
                        "type": globals_by_name[name]["type"],
                        "description": "Class table `{0}`.".format(name),
                    })
            parent_entry = {
                "name": parent,
                "description": "Namespace table enclosing nested `{0}` enums.".format(parent),
                "fields": parent_fields,
            }
            emit_class(lines, parent_entry)

    # Reviewed globals
    for entry in metadata.get("globals", []):
        if not entry.get("description"):
            entry = dict(entry)
            entry["description"] = all_descriptions.get("globals", {}).get(entry["name"])
        emit_global(lines, entry)

    # Global tables for nested enum parents
    for parent in sorted(nested_table_fields, key=lambda value: (value.count("."), value)):
        if parent not in globals_by_name:
            emit_comment(lines, "Namespace table enclosing nested `{0}` enums.".format(parent))
            lines.append("---@type " + parent)
            lines.append("---@diagnostic disable-next-line: missing-fields")
            lines.append(parent + " = {}")
            lines.append("")

    # Nested enums
    for parent, fields in nested_enums.items():
        for field, entries in fields.items():
            full_name = parent + "." + field
            desc = (
                enum_descriptions.get(full_name)
                or enum_descriptions.get(field)
                or "Engine enum `{0}`.".format(full_name)
            )
            emit_comment(lines, desc)
            lines.append("---@enum " + full_name)
            lines.append(full_name + " = {")
            for key, val in entries.items():
                lines.append("    {0} = {1},".format(key, val))
            lines.append("}")
            lines.append("")
            if full_name in enum_structs:
                emit_enum_struct_functions(lines, full_name, enum_structs[full_name], class_descriptions)

    emit_container_factories(lines, json.loads(INVENTORY_PATH.read_text(encoding="utf-8")))

    # Reviewed functions
    for entry in metadata.get("functions", []):
        if not entry.get("description"):
            entry = dict(entry)
            entry["description"] = all_descriptions.get("functions", {}).get(entry["name"])
        emit_function(lines, entry)

    unused = unused_descriptions(used)
    if unused:
        raise ValueError("; ".join(
            "{0} has {1} descriptions the definitions never show: {2}".format(
                path.name, len(keys), ", ".join(format_description_key(key) for key in keys)
            )
            for path, keys in unused.items()
        ))
    return "\n".join(lines).rstrip() + "\n"


def validate_addon_config():
    if not ADDON_CONFIG_PATH.exists():
        raise ValueError("missing LuaLS addon config: " + str(ADDON_CONFIG_PATH))
    config = json.loads(ADDON_CONFIG_PATH.read_text(encoding="utf-8"))
    if config.get("settings", {}).get("Lua.runtime.version") != "LuaJIT":
        raise ValueError("LuaLS addon must configure Lua.runtime.version as LuaJIT")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true", help="Fail if the committed definitions are stale.")
    args = parser.parse_args()

    metadata = json.loads(METADATA_PATH.read_text(encoding="utf-8"))
    if metadata.get("schemaVersion") != 1:
        raise ValueError("unsupported LuaLS metadata schema")
    validate_addon_config()

    version = read_version()
    try:
        global_enums, nested_enums = parse_enums()
        event_names = parse_event_names()
        generated = generate(metadata, version, global_enums, nested_enums, event_names)
    except (FileNotFoundError, ValueError) as exc:
        print("LuaLS definition generation failed: " + str(exc))
        return 1

    if args.check:
        if not OUTPUT_PATH.exists():
            print("Missing definitions: " + str(OUTPUT_PATH))
            return 1
        if not ADDON_LIBRARY_PATH.exists():
            print("Missing addon definitions: " + str(ADDON_LIBRARY_PATH))
            return 1
        current = OUTPUT_PATH.read_text(encoding="utf-8")
        addon_current = ADDON_LIBRARY_PATH.read_text(encoding="utf-8")
        if current != generated:
            print("Generated definitions are stale. Run: python tools/luals/generate_definitions.py")
            return 1
        if addon_current != generated:
            print("Generated addon definitions are stale. Run: python tools/luals/generate_definitions.py")
            return 1
        print("LuaLS definitions are up to date.")
        return 0

    OUTPUT_PATH.parent.mkdir(parents=True, exist_ok=True)
    OUTPUT_PATH.write_text(generated, encoding="utf-8")
    print("Generated " + str(OUTPUT_PATH.relative_to(PROJECT_ROOT)))

    ADDON_LIBRARY_PATH.parent.mkdir(parents=True, exist_ok=True)
    ADDON_LIBRARY_PATH.write_text(generated, encoding="utf-8")
    print("Generated " + str(ADDON_LIBRARY_PATH.relative_to(PROJECT_ROOT)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
