"""Generate the runtime-registered class inventory used by the LuaLS pipeline.

The inventory records evidence established from registration and callback
source: reachable bindings, Lua member names, metatables, inheritance,
constructor registration, source provenance, and conservative argument/return
contracts. Reviewed metadata remains authoritative for richer contracts.

Usage:
    python tools/luals/generate_binding_inventory.py
    python tools/luals/generate_binding_inventory.py --check
"""

import argparse
import json
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import container_contracts  # noqa: E402
import sdk_headers  # noqa: E402
from sdk_headers import (  # noqa: E402,F401
    find_function_body, reachable_body, split_top_level, strip_cpp_comments,
)


PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
REGISTER_BINDINGS_PATH = PROJECT_ROOT / "src" / "Lua" / "RegisterBindings.cpp"
REGISTER_CONTAINERS_PATH = PROJECT_ROOT / "src" / "Lua" / "RegisterContainers.cpp"
VERSION_PATH = PROJECT_ROOT / "src" / "Version.h"
OUTPUT_PATH = PROJECT_ROOT / "luals" / "generated" / "binding_inventory.json"
SCHEMA_VERSION = 5


def relative(path):
    return path.relative_to(PROJECT_ROOT).as_posix()


_PUSH_HOOKS = None


def polymorphic_push_hooks():
    """{push function: base Lua type} from every library's binding.toml polymorphic_push.

    ``MyGUIBindings::pushWidget`` -> ``MyGUI.Widget``, ``OgreBindings::pushMovableObject``
    -> ``Ogre.MovableObject``. A getter or method that pushes through one of these
    returns at least the base type; the most-derived metatable is chosen at runtime.
    """
    global _PUSH_HOOKS
    if _PUSH_HOOKS is None:
        hooks = {}
        for config in sdk_headers.library_registry(PROJECT_ROOT):
            for cpp_type, spec in config.polymorphic_push.items():
                hooks[spec["push"]] = config.lua_type(config.class_lua_name(cpp_type))
        _PUSH_HOOKS = hooks
    return _PUSH_HOOKS


def dynamic_push_type(body):
    """Lua type a body pushes through a polymorphic hook, or None.

    The declared C++ result type names the static type (``MyGUI::Button* result =``
    gives ``MyGUI.Button``); otherwise the hook's base type applies.
    """
    for function, base_type in polymorphic_push_hooks().items():
        if function not in body:
            continue
        table = base_type.split(".")[0] if "." in base_type else ""
        if table:
            match = re.search(r"\b" + re.escape(table) + r"::([A-Za-z_]\w*)\s*\*\s*result\s*=", body)
            if match:
                return table + "." + match.group(1)
        return base_type
    return None


def read_version():
    text = VERSION_PATH.read_text(encoding="utf-8")
    parts = []
    for name in ("MAJOR", "MINOR", "PATCH"):
        match = re.search(r"#define\s+KENSHILUA_VERSION_" + name + r"\s+(\d+)", text)
        if not match:
            raise ValueError("missing KENSHILUA_VERSION_" + name)
        parts.append(match.group(1))
    suffix = re.search(r'#define\s+KENSHILUA_VERSION_SUFFIX\s+"([^"]*)"', text)
    if not suffix:
        raise ValueError("missing KENSHILUA_VERSION_SUFFIX")
    return ".".join(parts) + suffix.group(1)


def find_binding_implementations():
    """Map each class binding to its registration implementation and body."""
    implementations = {}
    pattern = re.compile(
        r"\bvoid\s+([A-Za-z_]\w*Binding)::registerBinding\s*"
        r"\(\s*lua_State\s*\*\s*\w+[^)]*\)"
    )
    for path in (PROJECT_ROOT / "src" / "Bindings").rglob("*.cpp"):
        text = path.read_text(encoding="utf-8", errors="ignore")
        parsed_text = strip_cpp_comments(text)
        for match in pattern.finditer(parsed_text):
            binding = match.group(1)
            body = find_function_body(parsed_text, match.group(0))
            if body:
                implementations[binding] = {
                    "path": relative(path),
                    "text": text,
                    "body": body,
                }
    return implementations


def registration_calls(body):
    body = strip_cpp_comments(body)
    return re.findall(
        r"\b([A-Za-z_]\w*Binding)::registerBinding\s*\(\s*L\s*\)",
        body,
    )


def find_template_definitions():
    """Map generic binding template names to their registerBinding bodies."""
    definitions = {}
    bases = {}
    header_pattern = re.compile(
        r"\b(?:class|struct)\s+([A-Za-z_]\w*)\b"
        r"(?:\s*:\s*public\s+([A-Za-z_]\w*)[^\{]*)?\s*\{"
    )
    register_pattern = re.compile(
        r"static\s+void\s+registerBinding\s*\([^;{}]*\)\s*\{"
    )
    for path in (PROJECT_ROOT / "src" / "Bindings").rglob("*.h"):
        text = strip_cpp_comments(path.read_text(encoding="utf-8", errors="ignore"))
        for match in header_pattern.finditer(text):
            name, base = match.groups()
            class_body = find_function_body(text, match.group(0))
            register_match = register_pattern.search(class_body)
            if register_match:
                definitions[name] = {
                    "body": find_function_body(class_body, register_match.group(0)),
                    "text": class_body,
                    "path": relative(path),
                }
            if base:
                bases[name] = base

    for name in list(bases):
        current = name
        seen = set()
        while current not in definitions and current in bases and current not in seen:
            seen.add(current)
            current = bases[current]
        if current in definitions:
            definitions[name] = definitions[current]
    return definitions


def container_macro_arguments(source):
    """Read catalog macros while respecting quoted names and nested expressions."""
    for match in re.finditer(r"\bKENSHILUA_DEFINE_CONTAINER\s*\(", source):
        depth = 1
        quoted = False
        escaped = False
        start = match.end()
        index = start
        while index < len(source) and depth:
            char = source[index]
            if quoted:
                if escaped:
                    escaped = False
                elif char == "\\":
                    escaped = True
                elif char == '"':
                    quoted = False
            elif char == '"':
                quoted = True
            elif char == "(":
                depth += 1
            elif char == ")":
                depth -= 1
            index += 1
        if depth:
            raise ValueError("unterminated container definition")
        arguments = split_top_level(source[start:index - 1])
        if len(arguments) != 6:
            raise ValueError("expected six container definition arguments")
        yield arguments


def validate_container_registration_location(source, path, templates, aliases):
    """Container installation belongs exclusively to the central catalog."""
    source = strip_cpp_comments(source)
    for template in templates:
        if re.search(r"\b" + re.escape(template) + r"\s*<[^;]*?>\s*::\s*registerBinding\s*\(", source):
            raise ValueError("container registration outside central modules: " + str(path))
    for alias in aliases:
        if re.search(r"\b" + re.escape(alias) + r"\s*::\s*registerBinding\s*\(", source):
            raise ValueError("container alias registration outside central modules: " + str(path))


def validate_container_metatable_references(source, path, metatables):
    """Catch literal container names that bypass the fixed wrapper metadata."""
    source = strip_cpp_comments(source)
    calls = re.finditer(
        r'\b(?:pushObject|pushValue|checkObject|testObject)\s*(?:<[^;]+?>)?\s*\([^;]*?,\s*"([^"]+)"\s*\)',
        source,
    )
    for match in calls:
        name = match[1]
        if re.match(r"(?:lektor<|std::(?:map|set|deque)<|(?:boost|ogre)_unordered_|ogre_vector<|Ogre::FastArray<|KenshiLua\.(?:Array2d<|TagsClass<|OgreVector)|FitnessSelector<)", name):
            if name not in metatables:
                raise ValueError("unregistered container metatable " + name + " in " + str(path))


def container_factory_contract(expression, source, metatable, expected_binding=None):
    if expression == "ContainerFactoryDefinition()":
        return None
    match = re.fullmatch(
        r'\(ContainerFactoryDefinition\("([^"]+)",\s*Containers::(\w+)::createNew(?:,\s*(\w+))?\)\)',
        expression,
    )
    if not match:
        raise ValueError("unrecognized factory definition for " + metatable)
    if expected_binding is not None and match[2] != expected_binding:
        raise ValueError("factory constructor does not match container " + metatable)
    aliases = []
    if match[3]:
        declaration = re.search(r"\b" + re.escape(match[3]) + r"\[\]\s*=\s*\{([^}]+)\}", source)
        if not declaration:
            raise ValueError("missing factory aliases for " + metatable)
        aliases = [json.loads(value) for value in re.findall(r'"[^"\\]*(?:\\.[^"\\]*)*"', declaration[1])]
    return {"family": match[1], "aliases": sorted(set([metatable] + aliases))}


def container_registration_sources():
    """Follow explicit startup calls across compiled Lua registration modules."""
    functions = {}
    for path in sorted((PROJECT_ROOT / "src" / "Lua").rglob("*.cpp")):
        source = strip_cpp_comments(path.read_text(encoding="utf-8"))
        for match in re.finditer(r"void\s+LuaBindings::((?:register|collect)\w+)\s*\((?:lua_State\* L|ContainerBindingList& definitions)\)", source):
            functions[match[1]] = {
                "path": relative(path), "text": source,
                "body": find_function_body(source, match[0]),
            }
    reached = []
    seen = set()

    def visit(name):
        if name in seen:
            return
        if name not in functions:
            if name.startswith("collect"):
                raise ValueError("missing container collection function: " + name)
            return
        seen.add(name)
        implementation = functions[name]
        reached.append(implementation)
        for called in re.findall(r"\b((?:register|collect)\w+)\((?:L|definitions)\)", implementation["body"]):
            visit(called)

    visit("registerAll")
    if not reached:
        raise ValueError("could not discover LuaBindings::registerAll")
    return reached


def canonical_container_id(template, args):
    """Normalize explicit default policies while retaining nondefault allocators."""
    parts = [re.sub(r"\s+", "", arg) for arg in split_top_level(args)]
    if template == "StdSetBinding" and parts:
        defaults = ["std::less<" + parts[0] + ">",
                    "Ogre::STLAllocator<" + parts[0] + ",Ogre::GeneralAllocPolicy>"]
        while len(parts) > 1 and parts[-1] == defaults[len(parts) - 2]:
            parts.pop()
    return template + "<" + ",".join(parts) + ">"


def parse_template_instances(reached, implementations):
    """Find concrete generic-container registrations nested in reached bindings."""
    definitions = find_template_definitions()
    instances = {}
    alias_metatables = {}
    typedef_pattern = re.compile(
        r"typedef\s+([A-Za-z_]\w*)\s*<([^;]+)>\s+([A-Za-z_]\w*Binding)\s*;"
    )
    # Containers registered without a typedef alias, for example
    # LektorPtrBinding<Character*>::registerBinding(L, "lektor<Character*>", ...).
    direct_pattern = re.compile(
        r"\b([A-Za-z_]\w*Binding)\s*<([^;]*?)>\s*::registerBinding\s*\(\s*L\s*,\s*"
        r"\"([^\"]+)\"([^;]*)\)\s*;"
    )

    def element_refs(rest):
        refs = []
        for argument in split_top_level(rest.lstrip(",").strip()) if rest.strip() else []:
            binding_match = re.match(r"^([A-Za-z_]\w*Binding)::getMetatableName\s*\(\s*\)$", argument)
            literal = re.match(r'^"([^"]+)"$', argument)
            refs.append(
                "binding:" + binding_match.group(1) if binding_match
                else "metatable:" + literal.group(1) if literal
                else None
            )
        return refs

    def record(key, alias, metatable, template, args, rest, owner, implementation):
        definition = definitions.get(template)
        if not definition:
            raise ValueError("missing generic binding definition for " + template)
        entry = instances.setdefault(key, {
            "alias": alias,
            "metatable": metatable,
            "template": template,
            "template_args": split_top_level(args),
            "element_refs": element_refs(rest),
            "definition": definition,
            "owners": set(),
            "registered_from": set(),
        })
        if entry["template"] != template:
            raise ValueError("conflicting generic templates for " + alias)
        entry["owners"].add(owner)
        entry["registered_from"].add(implementation["path"])
        alias_metatables.setdefault(alias, set()).add(metatable)

    direct_ids = {}
    canonical = {}
    shared_aliases = {}
    catalog_directory = PROJECT_ROOT / "src" / "Lua" / "Containers"
    for path in sorted(catalog_directory.glob("*Types.h")):
        source = strip_cpp_comments(path.read_text(encoding="utf-8"))
        for template, args, alias in typedef_pattern.findall(source):
            if alias in shared_aliases:
                raise ValueError("duplicate shared container alias: " + alias)
            shared_aliases[alias] = (template, args)

    descriptions = {}
    for path in sorted(catalog_directory.glob("*.cpp")):
        source = strip_cpp_comments(path.read_text(encoding="utf-8"))
        for arguments in container_macro_arguments(source):
            alias, name, *rest = arguments
            alias = alias.removeprefix("Containers::")
            if alias not in shared_aliases:
                raise ValueError("unknown shared container alias: " + alias)
            metatable = json.loads(name)
            if alias in descriptions:
                raise ValueError("duplicate container definition: " + alias)
            descriptions[alias] = (metatable, rest, relative(path), source)

    collected = set()
    factory_owners = {}
    for implementation in container_registration_sources():
        for alias in re.findall(r"containerBindingDefinition<Containers::(\w+)::MetadataType>\(\)", implementation["body"]):
            if alias in collected:
                raise ValueError("duplicate container registration for " + alias)
            collected.add(alias)
            if alias not in descriptions:
                raise ValueError("missing container definition: " + alias)
            metatable, rest, source_path, source = descriptions[alias]
            template, args = shared_aliases[alias]
            identity = canonical_container_id(template, args)
            if metatable in canonical:
                raise ValueError("duplicate container metatable: " + metatable)
            if identity in canonical:
                raise ValueError("multiple metatables for container " + identity)
            canonical[metatable] = identity
            canonical[identity] = metatable
            binding_id = template_binding_id(template, args)
            direct_ids[metatable] = {binding_id, alias, "Containers::" + alias}
            # Only the first three fields are element/component metadata.
            refs = rest[:3]
            while refs and refs[-1] in {"NULL", "nullptr"}:
                refs.pop()
            record_alias = alias if template == "TagsClassBinding" else binding_id
            record((binding_id, metatable), record_alias, metatable, template, args,
                   ", " + ", ".join(refs) if refs else "", "LuaBindings", {"path": source_path})
            factory = container_factory_contract(rest[3], source, metatable, alias)
            instances[(binding_id, metatable)]["factory"] = factory
            if factory:
                for factory_alias in factory["aliases"]:
                    key = (factory["family"], factory_alias)
                    if key in factory_owners:
                        raise ValueError("conflicting factory alias " + factory_alias + ": " +
                                         factory_owners[key] + " and " + metatable)
                    factory_owners[key] = metatable
    unused = set(descriptions) - collected
    if unused:
        raise ValueError("unreachable container definitions: " + ", ".join(sorted(unused)))

    # Local typedefs remain useful for consumers, but never own registration.
    for path in sorted((PROJECT_ROOT / "src" / "Bindings").rglob("*.cpp")):
        source = strip_cpp_comments(path.read_text(encoding="utf-8"))
        validate_container_metatable_references(source, relative(path), {key[1] for key in instances})
        aliases = {
            alias: (template, args)
            for template, args, alias in typedef_pattern.findall(source)
            if template in definitions
        }
        for shared, alias in re.findall(r"typedef\s+Containers::(\w+)\s+(\w+Binding)\s*;", source):
            if shared not in shared_aliases:
                raise ValueError("unknown shared container type: " + shared)
            aliases[alias] = shared_aliases[shared]
        validate_container_registration_location(source, relative(path), definitions, set(aliases) | set(shared_aliases))
        for alias, (template, args) in aliases.items():
            metatable = canonical.get(canonical_container_id(template, args))
            if metatable:
                direct_ids[metatable].add(alias)
                direct_ids[metatable].add(template_binding_id(template, args))

    result = []
    for (_key, metatable), entry in sorted(instances.items()):
        alias = entry["alias"]
        short_name = alias.removesuffix("Binding")
        if "<" in alias:
            # Named after its element types by name_container_instances().
            binding = alias
            lua_type = ""
        elif len(alias_metatables[alias]) == 1:
            binding = alias
            lua_type = short_name
        else:
            owner = sorted(entry["owners"])[0]
            owner_name = owner.removesuffix("Binding")
            binding = owner + "::" + alias
            lua_type = owner_name + "." + short_name
        definition = entry["definition"]
        methods = parse_methods(definition["body"])
        for method in methods:
            signature = infer_method_signature(method, definition, alias)
            if signature is None and method["callback"] == "Base::size":
                signature = {"params": [], "returns": ["integer"]}
            if signature is None and method["callback"] == "Base::toTable":
                signature = {"params": [], "returns": ["table"]}
            if signature is not None:
                method["signature"] = signature
        result.append({
            "binding": binding,
            "kind": "template_instance",
            "lua_type": lua_type,
            "metatable": metatable,
            "source": definition["path"],
            "registered_from": sorted(entry["registered_from"]),
            "parent_binding": None,
            "parent_metatable": "",
            "global_names": [],
            "has_constructor": False,
            "methods": methods,
            "properties": parse_properties(definition["body"], definition["text"]),
            "template": entry["template"],
            "template_args": entry["template_args"],
            "element_refs": entry["element_refs"],
            "owners": sorted(entry["owners"]),
            "factories": [dict(entry["factory"], metatable=metatable)] if entry.get("factory") else [],
        })
        other_ids = sorted(direct_ids.get(metatable, set()) - {binding})
        if other_ids:
            result[-1]["binding_aliases"] = other_ids
    return result


def lua_bindings_functions(registry_text):
    """Bodies of every ``LuaBindings::<name>(lua_State* L)`` in RegisterBindings.cpp."""
    functions = {}
    for match in re.finditer(r"void\s+LuaBindings::(\w+)\s*\(\s*lua_State\s*\*\s*L\s*\)", registry_text):
        functions[match.group(1)] = find_function_body(registry_text, match.group(0))
    return functions


def registration_roots():
    """Each library's registration root (binding.toml [library] registration_root).

    Returns ([(library, root, body, path)], registry_text). Every root must be
    reached from LuaBindings::registerAll: ``LuaBindings::`` roots are its own
    helpers, ``<Namespace>::<function>`` roots (OgreBindings::registerAll) are
    looked up in the library's sources, and ``<Class>Binding::registerBinding``
    roots (MyGUI) are class registrations that registerClasses already calls.
    """
    registry_text = strip_cpp_comments(REGISTER_BINDINGS_PATH.read_text(encoding="utf-8"))
    functions = lua_bindings_functions(registry_text)
    if "registerAll" not in functions or "registerClasses" not in functions:
        raise ValueError("could not find LuaBindings::registerAll and LuaBindings::registerClasses")
    reachable = []
    pending = ["registerAll"]
    seen = set()
    while pending:
        name = pending.pop()
        if name in seen or name not in functions:
            continue
        seen.add(name)
        reachable.append(functions[name])
        pending.extend(re.findall(r"\b(\w+)\s*\(\s*L\s*\)", functions[name]))
    reachable_text = "\n".join(reachable)

    roots = []
    for config in sdk_headers.library_registry(PROJECT_ROOT):
        root = config.registration_root
        if not root:
            continue
        namespace, _, function = root.rpartition("::")
        if not re.search(r"(?<![\w:])(?:" + re.escape(namespace) + r"::)?" + re.escape(function) + r"\s*\(\s*L\s*\)", reachable_text):
            raise ValueError("registration root %s of library %s is not reached from LuaBindings::registerAll" % (root, config.name))
        if namespace == "LuaBindings":
            roots.append((config.name, root, functions[function], relative(REGISTER_BINDINGS_PATH)))
            continue
        if root.endswith("Binding::registerBinding"):
            continue
        definition = re.compile(r"void\s+" + re.escape(namespace) + r"::" + re.escape(function) + r"\s*\(\s*lua_State\s*\*\s*L\s*\)")
        found = None
        candidates = sorted(config.source_dir.rglob("*.cpp")) + sorted((PROJECT_ROOT / "src" / "Lua").rglob("*.cpp"))
        for path in candidates:
            text = strip_cpp_comments(path.read_text(encoding="utf-8", errors="ignore"))
            match = definition.search(text)
            if match:
                found = (find_function_body(text, match.group(0)), relative(path), text)
                break
        if found is None:
            raise ValueError("registration root %s of library %s is not defined under %s" % (root, config.name, config.source_dir_relative))
        roots.append((config.name, root, found[0], found[1]))
    return roots, registry_text


def parse_runtime_reachability(implementations):
    """Return bindings reached from every registration root (plan 3.3)."""
    roots, registry_text = registration_roots()
    pending = []
    for _library, _root, body, path in roots:
        pending.extend((binding, path) for binding in registration_calls(body))
    reached = {}
    unresolved = set()
    while pending:
        binding, registered_from = pending.pop()
        paths = reached.setdefault(binding, set())
        if registered_from in paths:
            continue
        paths.add(registered_from)
        implementation = implementations.get(binding)
        if not implementation:
            unresolved.add(binding)
            continue
        for nested in registration_calls(implementation["body"]):
            pending.append((nested, implementation["path"]))
    return reached, sorted(unresolved), registry_text


def parse_root_inheritance(roots):
    """setMetatableParent links from each generated Register.cpp's registerInheritance."""
    result = {}
    for _library, _root, _body, path in roots:
        if path == relative(REGISTER_BINDINGS_PATH):
            continue
        text = strip_cpp_comments((PROJECT_ROOT / path).read_text(encoding="utf-8", errors="ignore"))
        result.update(parse_inheritance(text))
    return result


MANUAL_DEFINITION = re.compile(r"\bvoid\s+registerManual_(\w+)\s*\(\s*lua_State\s*\*\s*\w+\s*\)\s*\{")
REG_TABLE_ENTRY = re.compile(r'\{\s*"([^"]+)"\s*,\s*([A-Za-z_][\w:]*)\s*\}')


def contract_from_lua_comment(contract):
    """``// lua: name(a: number, b?: string) -> string`` -> an inventory signature."""
    params = []
    for item in split_top_level(contract.get("args", "")):
        item = item.strip()
        if not item or item == "...":
            continue
        name, _, lua_type = item.partition(":")
        name = name.strip()
        params.append({
            "name": name.rstrip("?") or "arg%d" % (len(params) + 1),
            "type": lua_type.strip() or "any",
            "optional": name.endswith("?"),
        })
    returns = [item.strip() for item in split_top_level(contract.get("returns", "")) if item.strip()]
    return {"params": params, "returns": returns, "type_source": "lua_comment"}


def manual_registrations(config):
    """Members registered by ``registerManual_<Class>`` companions (plan 6.4).

    Returns {class lua name: {"methods": [(lua name, callback, static)], "getters": [...],
    "setters": [...], "contracts": {name: contract}, "path": relative path}}.
    """
    result = {}
    for path in sorted(config.source_dir.rglob("*.cpp")):
        text = path.read_text(encoding="utf-8", errors="ignore")
        stripped = strip_cpp_comments(text)
        contracts = sdk_headers.parse_lua_contracts(text)
        for match in MANUAL_DEFINITION.finditer(stripped):
            name = match.group(1)
            body = find_function_body(stripped, match.group(0))
            entry = result.setdefault(name, {"methods": [], "getters": [], "setters": [], "statics": [],
                                             "contracts": {}, "path": relative(path)})
            entry["contracts"].update(contracts)
            for table in re.findall(r"luaL_setfuncs\s*\(\s*L\s*,\s*(\w+)\s*,", body):
                declaration = re.search(r"\b" + re.escape(table) + r"\s*\[\]\s*=\s*\{(.*?)\}\s*;", body, re.DOTALL)
                if declaration is None:
                    declaration = re.search(r"\b" + re.escape(table) + r"\s*\[\]\s*=\s*\{(.*?)\}\s*;", stripped, re.DOTALL)
                if declaration is None:
                    continue
                for lua_name, callback in REG_TABLE_ENTRY.findall(declaration.group(1)):
                    if not lua_name.startswith("__"):
                        entry["methods"].append((lua_name, callback))
            entry["getters"].extend(re.findall(r'registerGetter\s*\(\s*L\s*,\s*"([^"]+)"\s*,\s*([A-Za-z_][\w:]*)', body))
            entry["setters"].extend(re.findall(r'registerSetter\s*\(\s*L\s*,\s*"([^"]+)"\s*,\s*([A-Za-z_][\w:]*)', body))
            entry["statics"].extend(re.findall(r'registerStaticMethod\s*\(\s*L\s*,\s*"([^"]+)"\s*,\s*([A-Za-z_][\w:]*)', body))
    return result


def merge_manual_members(entry, manual):
    """Add a companion's members to a class entry, flagged ``manual``."""
    names = {method["name"] for method in entry["methods"]}
    for lua_name, callback in manual["methods"] + manual["statics"]:
        if lua_name in names:
            raise ValueError("%s registers %s both in its generated methods[] and in %s" % (entry["binding"], lua_name, manual["path"]))
        names.add(lua_name)
        method = {"name": lua_name, "callback": callback, "static": (lua_name, callback) in manual["statics"], "manual": True}
        if lua_name in manual["contracts"]:
            method["signature"] = contract_from_lua_comment(manual["contracts"][lua_name])
        entry["methods"].append(method)
    properties = {prop["name"]: prop for prop in entry["properties"]}
    for name, _callback in manual["getters"]:
        prop = properties.setdefault(name, {"name": name, "access": "readonly"})
        prop["manual"] = True
        if name in manual["contracts"]:
            returns = contract_from_lua_comment(manual["contracts"][name])["returns"]
            if returns:
                prop["type"] = "|".join(returns)
                prop["type_source"] = "lua_comment"
    for name, _callback in manual["setters"]:
        prop = properties.setdefault(name, {"name": name, "access": "writeonly"})
        prop["manual"] = True
        if prop.get("access") == "readonly":
            prop["access"] = "readwrite"
    entry["properties"] = [properties[name] for name in sorted(properties)]
    entry["manual_source"] = manual["path"]


def parse_inheritance(registry_text):
    body = find_function_body(registry_text, "static void registerInheritance(lua_State* L)")
    result = {}
    pattern = re.compile(
        r"setMetatableParent\s*\(\s*L\s*,\s*"
        r"([A-Za-z_]\w*Binding)::getMetatableName\(\)\s*,\s*"
        r"([A-Za-z_]\w*Binding)::getMetatableName\(\)"
    )
    for child, parent in pattern.findall(body):
        result[child] = parent
    return result


def parse_local_parent(binding, body):
    """Return inheritance installed inside one binding's registration body."""
    body = strip_cpp_comments(body)
    pattern = re.compile(
        r"setMetatableParent\s*\(\s*L\s*,\s*"
        r"(?:" + re.escape(binding) + r"::)?getMetatableName\s*\(\)\s*,\s*"
        r"([A-Za-z_]\w*Binding)::getMetatableName\s*\(\)"
    )
    match = pattern.search(body)
    return match.group(1) if match else None


def parse_methods(body):
    body = strip_cpp_comments(body)
    match = re.search(r"static\s+const\s+luaL_Reg\s+methods\s*\[\]\s*=\s*\{", body)
    if not match:
        return []
    table = find_function_body(body, match.group(0))
    static_names = set(re.findall(r'registerStaticMethod\s*\(\s*L\s*,\s*"([^"]+)"', body))
    names = []
    seen = set()
    for name, callback in re.findall(
        r'\{\s*"([^"]+)"\s*,\s*([A-Za-z_]\w*(?:::\w+)?)\s*\}', table
    ):
        if not name.startswith("__") and name not in seen:
            seen.add(name)
            names.append({"name": name, "callback": callback, "static": name in static_names})
    return names


def class_table_statics(methods, body):
    """Add the statics a binding registers only on its class table.

    ``registerStaticMethod`` puts them on the global class table and ``methods[]``
    leaves them out, so ``parse_methods`` alone would miss them, and instances
    cannot reach them: ``class_table_only`` keeps them off the instance type.
    Managed bindings emit these for ``static_methods = "class_table"``.
    """
    names = {method["name"] for method in methods}
    for name, callback in re.findall(
        r'registerStaticMethod\s*\(\s*L\s*,\s*"([^"]+)"\s*,\s*([A-Za-z_][\w:]*)', strip_cpp_comments(body)
    ):
        if name not in names:
            names.add(name)
            methods.append({"name": name, "callback": callback, "static": True, "class_table_only": True})
    return methods


CLASS_INDEX_CONSTANT = re.compile(
    r'if\s*\(\s*strcmp\s*\(\s*key\s*,\s*"(\w+)"\s*\)\s*==\s*0\s*\)\s*\{(.*?)\breturn\s+\d+\s*;\s*\}', re.DOTALL
)


def parse_class_constants(text, class_prefix):
    """Static data members a managed binding exposes through ``<Class>_class_index``.

    The emitter writes no provenance line for these, so the C++ expression and the
    push call are recorded; ``apply_provenance_contracts`` maps the push to a Lua type.
    """
    text = strip_cpp_comments(text)
    body = find_function_body(text, "static int %s_class_index(lua_State* L)" % class_prefix)
    if not body:
        return []
    constants = []
    for name, block in CLASS_INDEX_CONSTANT.findall(body):
        lines = [line.strip() for line in block.strip().splitlines() if line.strip()]
        cpp = re.search(r"\(\s*L\s*,\s*(?:\([^)]*\)\s*)?([A-Za-z_][\w:]*::" + re.escape(name) + r")\b", block)
        constants.append({"name": name, "cpp": cpp.group(1) if cpp else "", "push": lines[0] if lines else ""})
    return constants


def constant_lua_type(constant, config, mapper):
    """Lua type of a class-table constant from the push call the emitter chose for it."""
    push = constant.get("push", "")
    match = re.match(r"pushValue\s*<\s*([^>]+?)\s*>", push)
    if match:
        return mapper.lua_type(match.group(1))[0] or "any"
    for prefix, lua_type in (("lua_pushinteger", "integer"), ("lua_pushnumber", "number"),
                             ("lua_pushboolean", "boolean"), ("lua_pushstring", "string"),
                             ("lua_pushlstring", "string")):
        if push.startswith(prefix):
            return lua_type
    helper = re.match(r"([A-Za-z_][\w:]*)\s*\(", push)
    if helper:
        for spec in config.tables.values():
            if spec.get("push") == helper.group(1):
                return config.lua_type(spec["lua"])
        for cpp, spec in config.polymorphic_push.items():
            if spec.get("push") == helper.group(1):
                return mapper.lua_type(cpp + "*")[0] or "any"
    return "any"


def find_lua_callback_body(text, name):
    pattern = re.compile(
        r"(?:static\s+)?int\s+" + re.escape(name) +
        r"\s*\(\s*lua_State\s*\*\s*\w+\s*\)"
    )
    match = pattern.search(text)
    return find_function_body(text, match.group(0)) if match else ""


def find_registered_callback_body(text, callback, binding):
    """Resolve a luaL_Reg callback, including free helper callbacks."""
    candidates = [callback]
    if "::" not in callback:
        candidates.append(binding + "::" + callback)
    else:
        candidates.append(callback.rsplit("::", 1)[1])
    for candidate in candidates:
        if "::" in candidate:
            pattern = re.compile(
                r"(?:static\s+)?int\s+" + re.escape(candidate) +
                r"\s*\(\s*lua_State\s*\*\s*\w+\s*\)"
            )
        else:
            pattern = re.compile(
                r"(?:static\s+)?int\s+" + re.escape(candidate) +
                r"\s*\(\s*lua_State\s*\*\s*\w+\s*\)"
            )
        match = pattern.search(text)
        if match:
            return sdk_headers.inline_index_helpers(find_function_body(text, match.group(0)), text)
    return ""


def infer_multi_return_values(body, count):
    """Infer ordered value slots returned by a fixed multi-return callback.

    Each slot is a sorted list of type references: primitive Lua types, or
    ``binding:<Name>`` / ``metatable:<name>`` entries resolved later by
    ``build_inventory``.  A push in an ``else`` branch is merged into the
    preceding slot as an alternative.  Otherwise this accepts only a single
    output sequence, or identical sequences from alternate branches; any
    unrecognised push leaves the callback untyped rather than guessed.
    """
    push_patterns = (
        (r"\blua_pushboolean\s*\(", ("boolean",)),
        (r"\blua_pushinteger\s*\(", ("integer",)),
        (r"\blua_pushnumber\s*\(", ("number",)),
        (r"\blua_push(?:l)?string\s*\(", ("string",)),
        (r"\blua_pushlightuserdata\s*\(", ("lightuserdata",)),
        (r"\blua_pushnil\s*\(", ("nil",)),
        (r"\blua_(?:new|create)table\s*\(", ("table",)),
        (r"\bpush(?:Vector[234]|Quaternion|ColourValue)\s*\(", ("table",)),
    )
    matches = []
    for pattern, refs in push_patterns:
        matches.extend((match.start(), refs) for match in re.finditer(pattern, body))
    # pushObject pushes nil for a null pointer; pushValue always pushes a copy.
    for match in re.finditer(
        r"\b(pushObject|pushValue)\s*<[^;]*?>\s*\([^;]*?"
        r"(?:([A-Za-z_]\w*Binding)::getMetatableName\s*\(|\"([^\"]+)\"\s*\))",
        body,
    ):
        ref = (
            "binding:" + match.group(2) if match.group(2)
            else "metatable:" + match.group(3)
        )
        refs = (ref, "nil") if match.group(1) == "pushObject" else (ref,)
        matches.append((match.start(), refs))
    # Binding push helpers such as HandBinding::push always push a copy.
    for match in re.finditer(r"\b([A-Za-z_]\w*Binding)::push\s*\(", body):
        matches.append((match.start(), ("binding:" + match.group(1),)))
    all_pushes = re.findall(
        r"\b(?:lua_(?:new|create)table|\w*push(?!_back)\w*)\s*(?:<[^;()]*>)?\s*\(",
        body,
    )
    if len(all_pushes) != len(matches):
        return []
    slots = []
    previous_end = None
    for start, refs in sorted(matches):
        if slots and re.search(r"\belse\b", body[previous_end:start]):
            slots[-1] = tuple(sorted(set(slots[-1]) | set(refs)))
        else:
            slots.append(tuple(sorted(refs)))
        previous_end = body.find(";", start)
    if len(slots) == count:
        return [list(slot) for slot in slots]
    if len(slots) > count and len(slots) % count == 0:
        sequences = [tuple(slots[index:index + count]) for index in range(0, len(slots), count)]
        if len(set(sequences)) == 1:
            return [list(slot) for slot in sequences[0]]
    return []


TEMPLATE_BINDING_REF = re.compile(
    r"([A-Za-z_]\w*Binding)\s*<([^;]*?)>\s*::\s*(?:getMetatableName\s*\(\s*\)|metaName)"
)


def template_binding_id(template, args):
    """Inventory binding id of a directly registered container instance."""
    return template + "<" + re.sub(r"\s+", "", args) + ">"


def template_binding_refs(text, push_only=False):
    """Binding ids for ``Template<Args>::getMetatableName()`` references."""
    refs = set()
    for match in TEMPLATE_BINDING_REF.finditer(text):
        if push_only:
            statement_start = text.rfind(";", 0, match.start()) + 1
            if not re.search(r"\b(?:pushObject|pushValue)\w*\s*<", text[statement_start:match.start()]):
                continue
        refs.add(template_binding_id(match.group(1), match.group(2)))
    return refs


PUSH_CALL = re.compile(
    r"\b(?:lua_push\w+|pushObject\w*|pushValue|push(?:Vector[234]|Quaternion|ColourValue)"
    r"|\w+Binding::push|\w+Bindings::push\w+)\s*(?:<[^;]*?>)?\s*\("
)
PRIMITIVE_PUSHES = (
    (r"\blua_pushboolean\s*\(", "boolean"),
    (r"\blua_pushinteger\s*\(", "integer"),
    (r"\blua_pushnumber\s*\(", "number"),
    (r"\blua_push(?:l)?string\s*\(", "string"),
    (r"\bpush(?:Vector[234]|Quaternion|ColourValue)\s*\(", "table"),
)


def split_array_element_pushes(body):
    """Separate pushes stored into a result table from returned pushes.

    A push immediately followed by ``lua_rawseti`` fills an array being
    built, so its type is an element type, not a return type.  Returns the
    body without those statements and the element references
    (primitive types, ``binding:``/``metatable:`` refs).
    """
    statements = body.split(";")
    elements, kept = set(), []
    single_table = len(re.findall(r"\blua_(?:new|create)table\s*\(", body)) == 1
    for index, statement in enumerate(statements):
        following = statements[index + 1] if index + 1 < len(statements) else ""
        field = re.match(r'^\s*lua_setfield\s*\(\s*L\s*,\s*-2\s*,\s*"(\w+)"', following)
        if PUSH_CALL.search(statement) and field and single_table:
            # A record field of the one table being built: `{ width: integer }`.
            field_types = {lua_type for pattern, lua_type in PRIMITIVE_PUSHES if re.search(pattern, statement)}
            if len(field_types) == 1:
                elements.add("field:" + field.group(1) + "=" + field_types.pop())
            else:
                elements.add("field:" + field.group(1) + "=any")
            kept.append(re.sub(r"\S", " ", statement))
            continue
        if PUSH_CALL.search(statement) and re.match(r"^\s*\}?\s*lua_rawseti\s*\(", following):
            for pattern, lua_type in PRIMITIVE_PUSHES:
                if re.search(pattern, statement):
                    elements.add(lua_type)
            elements.update("binding:" + name for name in re.findall(
                r"([A-Za-z_]\w*Binding)::getMetatableName\s*\(", statement
            ))
            elements.update("metatable:" + name for name in re.findall(r'"([^"]+)"\s*\)', statement))
            hook_type = dynamic_push_type(statement)
            if hook_type:
                elements.add(hook_type)
            # Keep the statement's line structure but drop the push.
            kept.append(re.sub(r"\S", " ", statement))
        else:
            kept.append(statement)
    return ";".join(kept), elements


def infer_return_contract(body):
    """Infer Lua return types from callback push calls."""
    numeric_returns = {int(value) for value in re.findall(r"\breturn\s+(\d+)\s*;", body)}
    multi_return_counts = {value for value in numeric_returns if value > 1}
    if multi_return_counts:
        if len(multi_return_counts) != 1 or numeric_returns - multi_return_counts:
            return [], [], [], [], False
        return [], [], [], infer_multi_return_values(body, multi_return_counts.pop()), False

    body, array_elements = split_array_element_pushes(body)
    return_types = set()
    if re.search(r"\blua_settop\s*\(\s*L\s*,\s*1\s*\)\s*;\s*return\s+1\s*;", body):
        return_types.add(SELF_TYPE)
    primitive_return_patterns = (
        (r"\blua_pushboolean\s*\(", "boolean"),
        (r"\blua_pushinteger\s*\(", "integer"),
        (r"\blua_pushnumber\s*\(", "number"),
        (r"\blua_push(?:l)?string\s*\(", "string"),
        (r"\blua_pushlightuserdata\s*\(", "lightuserdata"),
        (r"\blua_pushnil\s*\(", "nil"),
        (r"\blua_(?:new|create)table\s*\(", "table"),
        (r"\bpush(?:Vector[234]|Quaternion|ColourValue)\s*\(", "table"),
    )
    if 1 in numeric_returns:
        for pattern, lua_type in primitive_return_patterns:
            if re.search(pattern, body):
                return_types.add(lua_type)
    hook_type = dynamic_push_type(body)
    if hook_type:
        return_types.add(hook_type)
    if re.search(r"\breturn\s+(?:Base::)?len\s*\(\s*L\s*\)", body):
        return_types.add("integer")
    if not return_types and 1 in numeric_returns and "LuaCodec<" in body:
        return_types.add("any")
    return_bindings = set(re.findall(
        r"\b(?:pushObject|pushValue)\s*<.*?>\s*\([^;]*?"
        r"([A-Za-z_]\w*Binding)::getMetatableName\s*\(",
        body,
        re.DOTALL,
    ))
    return_bindings.update(re.findall(
        r"\breturn\s+([A-Za-z_]\w*Binding)::push\s*\(", body
    ))
    # Container metatables named through the template binding, e.g.
    # OgreUnorderedSetBinding<GameData*>::getMetatableName().
    return_bindings.update(template_binding_refs(body, push_only=True))
    if re.search(
        r"\b(?:pushObject|pushValue)\s*<[^;]*?>\s*\([^;]*?(?<![:\w])getMetatableName\s*\(", body
    ):
        return_types.add(SELF_TYPE)
    return_metatables = set(re.findall(
        r'\b(?:pushObject|pushValue)\s*<.*?>\s*\([^;]*?"([^"]+)"\s*\)',
        body,
        re.DOTALL,
    ))
    record_fields = sorted(item[len("field:"):] for item in array_elements if item.startswith("field:"))
    array_elements = {item for item in array_elements if not item.startswith("field:")}
    if record_fields and not array_elements and "table" in return_types:
        return_types.discard("table")
        return_types.add("{ " + ", ".join(
            name + ": " + lua_type for name, _, lua_type in (field.partition("=") for field in record_fields)
        ) + " }")
    if array_elements and "table" in return_types:
        # Resolved to ``T[]`` once element bindings map to Lua types.
        return_types.discard("table")
        return_types.add("array:" + ",".join(sorted(array_elements)))
    if 0 in numeric_returns and (return_types or return_bindings or return_metatables):
        return_types.add("nil")
    return (
        sorted(return_types),
        sorted(return_bindings),
        sorted(return_metatables),
        [],
        numeric_returns == {0},
    )


def lua_object_type(raw):
    raw = re.sub(r"\bconst\s+", "", raw).replace("&", "").replace("*", "").strip()
    if raw == "std::string":
        return "string"
    if raw in {"T", "V", "BaseType"}:
        return "any"
    if raw.startswith("MyGUI::"):
        return raw.replace("::", ".")
    if "::" in raw:
        return "any"
    return raw


VALUE_READERS = {}
VALUE_READER_DEFINITION = re.compile(
    r"\bbool\s+(\w+Binding)::read\s*\(\s*lua_State\s*\*\s*\w+\s*,\s*int\s+(\w+)\s*,"
)


def reader_forms(body, idx):
    """Lua forms a ``read(L, idx, T& out)`` helper accepts at its ``idx`` slot.

    Each is a placeholder resolved in ``build_inventory``: ``ref:binding:Y`` for
    an object tested against ``YBinding::getMetatableName()``, ``string`` for a
    string test or read, ``number`` for a number test or read (``integer`` when
    the number is cast to an integer type), ``boolean`` and ``table`` likewise.
    """
    slot = re.escape(idx)
    forms = []

    def add(form):
        if form not in forms:
            forms.append(form)

    for match in re.finditer(
        r"(?:testObject|checkObject)\s*<[^;]*?>\s*\(\s*L\s*,\s*" + slot
        + r"\s*,\s*([A-Za-z_]\w*Binding)::getMetatableName", body
    ):
        add("ref:binding:" + match.group(1))
    if re.search(r"\blua_type\s*\(\s*L\s*,\s*" + slot + r"\s*\)\s*==\s*LUA_TSTRING"
                 r"|\blua_(?:is|to|tol)string\s*\(\s*L\s*,\s*" + slot + r"\b"
                 r"|\bluaL_check(?:l)?string\s*\(\s*L\s*,\s*" + slot + r"\b", body):
        add("string")
    if re.search(r"\blua_type\s*\(\s*L\s*,\s*" + slot + r"\s*\)\s*==\s*LUA_TNUMBER"
                 r"|\blua_(?:is|to)number\s*\(\s*L\s*,\s*" + slot + r"\b"
                 r"|\bluaL_checknumber\s*\(\s*L\s*,\s*" + slot + r"\b", body):
        cast = re.search(
            r"\(\s*(?:\w+::)?(?:u?int\w*|size_t|long|short|unsigned\s*\w*)\s*\)\s*lua_tonumber\s*\(\s*L\s*,\s*"
            + slot + r"\b", body
        )
        add("integer" if cast or re.search(r"\blua_tointeger\s*\(\s*L\s*,\s*" + slot + r"\b", body) else "number")
    if re.search(r"\blua_type\s*\(\s*L\s*,\s*" + slot + r"\s*\)\s*==\s*LUA_TBOOLEAN"
                 r"|\blua_toboolean\s*\(\s*L\s*,\s*" + slot + r"\b", body):
        add("boolean")
    if re.search(r"\blua_istable\s*\(\s*L\s*,\s*" + slot + r"\s*\)"
                 r"|\b(?:read|check)(?:Vector[234]|Quaternion|ColourValue)\s*\(\s*L\s*,\s*" + slot + r"\b", body):
        add("table")
    return forms


def index_value_readers(implementations):
    """Record what each ``bool XBinding::read(L, idx, T&)`` helper accepts.

    Generated value types (Ogre.Radian, Ogre.Degree, Ogre.IdString) read their
    own userdata plus the forms their converting constructors take; a caller
    ``XBinding::read(L, n, out)`` in a hand-written binding accepts that union.
    """
    VALUE_READERS.clear()
    for implementation in implementations.values():
        text = strip_cpp_comments(implementation["text"])
        for match in VALUE_READER_DEFINITION.finditer(text):
            body = find_function_body(text, match.group(0))
            if body:
                VALUE_READERS[match.group(1)] = reader_forms(body, match.group(2))


def value_reader_types(binding):
    """Placeholder union for ``XBinding::read(L, idx, out)``; the class itself when unknown."""
    return "|".join(VALUE_READERS.get(binding) or ["ref:binding:" + binding])


def infer_setter_value_types(body):
    """Infer a property's Lua type from stack slot two in its setter.

    Object reads yield ``ref:binding:`` placeholders (resolved in ``build_inventory``)
    when the metatable argument names the binding, so a ``*checkObject<Ogre::Aabb>``
    copy or a ``readOgreObjectCompat<Ogre::SceneNode>`` read is typed by its class.
    """
    value_types = set()
    patterns = (
        (r"checkObject\s*<\s*([^>]+?)\s*>\s*\(\s*L\s*,\s*2", lambda m: lua_object_type(m.group(1))),
        (r"(?:checkObject|testObject)\s*<[^;]*?>\s*\(\s*L\s*,\s*2\s*,\s*([A-Za-z_]\w*Binding)::getMetatableName",
         lambda m: "ref:binding:" + m.group(1)),
        (r"\breadOgreObjectCompat\s*<[^;]*?>\s*\(\s*L\s*,\s*2\s*,\s*([A-Za-z_]\w*Binding)::getMetatableName",
         lambda m: "ref:binding:" + m.group(1) + "|nil"),
        (r"\breadOgreValueCompat\s*<[^;]*?>\s*\(\s*L\s*,\s*2\s*,\s*([A-Za-z_]\w*Binding)::getMetatableName",
         lambda m: "ref:binding:" + m.group(1)),
        (r"\b([A-Za-z_]\w*Binding)::read\s*\(\s*L\s*,\s*2\s*,", lambda m: value_reader_types(m.group(1))),
        (r"luaL_(?:opt)?checkinteger\s*\(\s*L\s*,\s*2", lambda m: "integer"),
        (r"luaL_(?:opt)?checknumber\s*\(\s*L\s*,\s*2", lambda m: "number"),
        (r"luaL_(?:opt)?check(?:l)?string\s*\(\s*L\s*,\s*2", lambda m: "string"),
        (r"lua_toboolean\s*\(\s*L\s*,\s*2", lambda m: "boolean"),
        (r"(?:readVector\d|checkVector\d)\s*\(\s*L\s*,\s*2", lambda m: "table"),
    )
    for pattern, type_for in patterns:
        for match in re.finditer(pattern, body):
            value_types.add(type_for(match))
    if "any" in value_types and len(value_types) > 1:
        # An unparsed C++ type name next to a resolvable reference adds nothing.
        value_types.discard("any")
    if value_types and re.search(r"lua_isnoneornil\s*\(\s*L\s*,\s*2", body):
        value_types.add("nil")
    return sorted(value_types)


SELF_TYPE = "@self"
VALUE_READ_AT_FIRST = re.compile(
    r"\b(?:luaL_(?:check|opt)\w+|lua_to(?:number|integer|boolean|l?string)|read\w+)"
    r"\s*\(\s*L\s*,\s*1\s*[,)]"
)
OBJECT_READ_AT_FIRST = re.compile(
    r"\bcheckObject\s*<[^;]*?>\s*\(\s*L\s*,\s*1\s*,\s*([A-Za-z_]\w*Binding)::getMetatableName"
)


ELEMENT_READERS = (
    (r"(?:checkObject|testObject)\s*<[^;]*?>\s*\(\s*L\s*,\s*-1\s*,\s*([A-Za-z_]\w*Binding)::getMetatableName",
     lambda m: "binding:" + m.group(1)),
    (r"(?:luaL_check|lua_to)l?string\s*\(\s*L\s*,\s*-1", lambda m: "string"),
    (r"(?:luaL_checknumber|lua_tonumber)\s*\(\s*L\s*,\s*-1", lambda m: "number"),
    (r"(?:luaL_checkinteger|lua_tointeger)\s*\(\s*L\s*,\s*-1", lambda m: "integer"),
    (r"lua_toboolean\s*\(\s*L\s*,\s*-1", lambda m: "boolean"),
)


def object_reads(body):
    """Stack reads typed by a binding reference rather than a C++ type name.

    Yields ``(index, placeholder)`` pairs resolved in ``build_inventory``:
    objects checked against ``XBinding::getMetatableName()``, containers read
    through ``Template<Args>::get``, and Lua tables whose elements are read
    with ``lua_rawgeti`` (``Faction[]``).
    """
    for match in re.finditer(
        r"(?:checkObject|testObject)\s*<[^;]*?>\s*\(\s*L\s*,\s*(\d+)\s*,\s*"
        r"([A-Za-z_]\w*Binding)::getMetatableName",
        body,
    ):
        yield int(match.group(1)), "ref:binding:" + match.group(2)
    for match in re.finditer(r"([A-Za-z_]\w*Binding)\s*<([^;]*?)>\s*::\s*(?:getInstance|get)\s*\(\s*L\s*,\s*(\d+)", body):
        yield int(match.group(3)), "ref:binding:" + template_binding_id(match.group(1), match.group(2))
    for match in re.finditer(r"\blua_rawgeti\s*\(\s*L\s*,\s*(\d+)\s*,", body):
        window = body[match.end():match.end() + 300]
        for pattern, ref_for in ELEMENT_READERS:
            element = re.search(pattern, window)
            if element:
                yield int(match.group(1)), "array:" + ref_for(element)
                break


def is_static_style(body, binding):
    """True when an instance-registered callback reads argument 1 as a value.

    Such callbacks (``FarmBuilding.getFertilityMultiplier`` reads its first
    number from stack slot 1) only work when called with a dot, so their Lua
    signature has no ``self``.
    """
    if re.search(r"\b(?:getInstance|get[A-Z]\w*)\s*\(\s*L\s*,\s*1\s*[,)]", body):
        return False
    if VALUE_READ_AT_FIRST.search(body):
        return True
    match = OBJECT_READ_AT_FIRST.search(body)
    return bool(match and match.group(1) != binding)


STACK_READ_PATTERNS = (
    # The C++ type only names the Lua type when the call does not pass a binding's
    # metatable. With one, the binding decides (see object_reads): Kenshi's
    # MyGUI::Slider is the Lua class Slider, not MyGUI.Slider.
    (r"checkObject\s*<\s*([^>]+?)\s*>\s*\(\s*L\s*,\s*(\d+)(?!\s*,\s*[A-Za-z_]\w*Binding::getMetatableName)",
     lambda m: lua_object_type(m.group(1))),
    # A second object of the binding's own class (operator_assign, compare).
    (r"(?<![:\w])getInstance\s*\(\s*L\s*,\s*(\d+)", lambda m: SELF_TYPE),
    (r"\b([A-Za-z_]\w*Binding)::getInstance\s*\(\s*L\s*,\s*(\d+)", lambda m: "ref:binding:" + m.group(1)),
    (r"luaL_(?:check|opt)integer\s*\(\s*L\s*,\s*(\d+)", lambda m: "integer"),
    (r"luaL_(?:check|opt)number\s*\(\s*L\s*,\s*(\d+)", lambda m: "number"),
    (r"luaL_(?:check|opt)l?string\s*\(\s*L\s*,\s*(\d+)", lambda m: "string"),
    (r"lua_toboolean\s*\(\s*L\s*,\s*(\d+)", lambda m: "boolean"),
    (r"lua_tointeger\s*\(\s*L\s*,\s*(\d+)", lambda m: "integer"),
    (r"lua_tonumber\s*\(\s*L\s*,\s*(\d+)", lambda m: "number"),
    (r"lua_to(?:l)?string\s*\(\s*L\s*,\s*(\d+)", lambda m: "string"),
    (r"testObject\s*<\s*([^>]+?)\s*>\s*\(\s*L\s*,\s*(\d+)", lambda m: lua_object_type(m.group(1))),
    (r"(?:readVector\d|checkVector\d)\s*\(\s*L\s*,\s*(\d+)", lambda m: "table"),
    (r"lua_touserdata\s*\(\s*L\s*,\s*(\d+)", lambda m: "lightuserdata"),
    (r"LuaCodec\s*<\s*[^>]+>\s*::read\s*\(\s*L\s*,\s*(\d+)", lambda m: "any"),
    # Typed Ogre userdata (or a registered derived type), nil, or the deprecated
    # lightuserdata form (src/Compatibility/OgreLightuserdataCompat.h).
    (r"\breadOgreObjectCompat\s*<\s*([^>]+?)\s*>\s*\(\s*L\s*,\s*(\d+)\s*,\s*([A-Za-z_]\w*Binding)::getMetatableName",
     lambda m: "ref:binding:" + m.group(3) + "|nil"),
    # An Ogre value the call copies, or the deprecated lightuserdata that pointed at one.
    (r"\breadOgreValueCompat\s*<\s*([^>]+?)\s*>\s*\(\s*L\s*,\s*(\d+)\s*,\s*([A-Za-z_]\w*Binding)::getMetatableName",
     lambda m: "ref:binding:" + m.group(3)),
    # A generated value type's read helper accepts its own userdata and the
    # forms its converting constructors take (see index_value_readers).
    (r"\b([A-Za-z_]\w*Binding)::read\s*\(\s*L\s*,\s*(\d+)\s*,", lambda m: value_reader_types(m.group(1))),
)
COMPAT_READ = re.compile(r"\breadOgreObjectCompat\s*<[^;]*?>\s*\(\s*L\s*,\s*(\d+)\s*,")
COMPAT_READ_ASSIGNED = re.compile(r"\b([A-Za-z_]\w*)\s*=\s*readOgreObjectCompat\s*<[^;]*?>\s*\(\s*L\s*,\s*(\d+)\s*,")
ERROR_RETURN = re.compile(r"\breturn\s+luaL_(?:error|argerror|typerror)\b")


def compat_optional_slots(body):
    """Slots read with readOgreObjectCompat, which returns null for nil, that the callback accepts as nil.

    A callback that rejects the null result (``if (!obj) return luaL_argerror(...)``)
    requires the argument.
    """
    slots = {int(index) for index in COMPAT_READ.findall(body)}
    for name, index in COMPAT_READ_ASSIGNED.findall(body):
        rejected = r"\bif\s*\(\s*!\s*" + re.escape(name) + r"\s*\)\s*return\s+luaL_(?:error|argerror|typerror)\b"
        if re.search(rejected, body):
            slots.discard(int(index))
    return slots


def stack_reads(text):
    """Yield ``(index, match, type_for)`` for every typed stack read in ``text``."""
    for pattern, type_for in STACK_READ_PATTERNS:
        for match in re.finditer(pattern, text):
            index = int(match.group(2) if match.lastindex and match.lastindex > 1 else match.group(1))
            yield index, match, type_for


def read_slots(text):
    return {index for index, _, _ in stack_reads(text)} | {index for index, _ in object_reads(text)}


def final_return(text):
    """The ``return`` statement that ends ``text`` at its top level, or None."""
    depth, last = 0, None
    for match in re.finditer(r"[{}]|\breturn\b[^;]*;", text):
        token = match.group(0)
        if token == "{":
            depth += 1
        elif token == "}":
            depth -= 1
        elif depth == 0:
            last = match
    if last is None or text[last.end():].strip():
        return None
    return last.group(0)


def ends_in_success_return(text):
    statement = final_return(text)
    return statement is not None and not ERROR_RETURN.match(statement)


def exiting_branches(body):
    """Top-level ``if``/``else`` blocks of ``body`` that end in a ``return``.

    Yields ``(header_start, block_end, succeeds)``: the branch spans
    ``body[header_start:block_end]``, and ``succeeds`` is False when it
    returns an error.
    """
    depth, start = 0, None
    for index, char in enumerate(body):
        if char == "{":
            if depth == 0:
                start = index
            depth += 1
        elif char == "}":
            depth -= 1
            if depth == 0 and start is not None:
                header_start = max(body.rfind(c, 0, start) for c in ";{}") + 1
                statement = final_return(body[start + 1:index])
                if statement and re.search(r"\b(?:if|else)\b", body[header_start:start]):
                    yield header_start, index + 1, not ERROR_RETURN.match(statement)
                start = None


def dispatch_optional_slots(body, first_index):
    """Slots that some successful path through a type-dispatched callback never reads.

    An overload such as ``AI.isEnemy`` returns from an early branch for one
    form (``if (subject) { ... return 1; }``) and handles the other after it,
    so a slot read only in one branch is optional for the call as a whole.
    """
    branches = list(exiting_branches(body))
    if not branches:
        return set()
    paths = []
    removed_until = 0
    prefix = ""
    for header_start, block_end, succeeds in branches:
        prefix += body[removed_until:header_start]
        if succeeds:
            paths.append(prefix + body[header_start:block_end])
        removed_until = block_end
    rest = prefix + body[removed_until:]
    if ends_in_success_return(rest):
        paths.append(rest)
    if len(paths) < 2:
        return set()
    arities = []
    for path in paths:
        slots = [slot for slot in read_slots(path) if slot >= first_index]
        arities.append(max(slots) if slots else first_index - 1)
    shortest = min(arities)
    return {slot for slot in read_slots(body) if slot > shortest}


def infer_method_signature(method, implementation, binding):
    """Infer Lua argument contracts from the callback's checked stack slots."""
    callback = method.get("callback", method["name"])
    body = reachable_body(find_registered_callback_body(implementation["text"], callback, binding))
    if not body:
        return None
    static = method.get("static", False)
    no_self = not static and is_static_style(body, binding)
    # A static that tests slot 1 for a receiver also works as obj:m(...).
    accepts_receiver = static and sdk_headers.has_dual_index(body)
    body = sdk_headers.normalize_dual_index(body, static or no_self)
    first_index = 1 if static or no_self else 2

    argument_body = body
    if method["name"].startswith("operator_") and not any(
        index >= first_index for index in read_slots(body)
    ):
        readers = sdk_headers.local_lua_argument_readers(implementation["text"], body)
        argument_body = "\n".join((body, *readers))

    args = {}
    checked = set()
    for index, match, type_for in stack_reads(argument_body):
        if index < first_index:
            continue
        args.setdefault(index, set()).add(type_for(match))
        checked.add(index)
    for index, ref in object_reads(argument_body):
        if index >= first_index:
            args.setdefault(index, set()).add(ref)
            checked.add(index)
    for index, values in args.items():
        # An unparsed C++ type name next to a resolvable reference adds nothing.
        if "any" in values and len(values) > 1:
            values.discard("any")

    # A few wrappers use an index local (notably static CharStats helpers).
    if not args and re.search(r"luaL_checkinteger\s*\(\s*L\s*,\s*\w+\s*\)", body):
        args[2] = {"integer"}
        checked.add(2)
    if not args:
        max_index = first_index - 1
    else:
        max_index = max(args)

    dispatch_optional = dispatch_optional_slots(body, first_index)
    # readOgreObjectCompat returns null for a nil or absent slot.
    compat_optional = compat_optional_slots(body)
    compat_required = {int(index) for index in COMPAT_READ.findall(body)} - compat_optional
    params = []
    for index in range(first_index, max_index + 1):
        values = args.get(index, {"any"})
        # Several readers on one slot are type dispatch (testObject<Item>
        # then lua_isstring): the slot accepts their union.
        value_type = "any" if "any" in values else "|".join(sorted(values))
        if index in compat_required:
            value_type = "|".join(part for part in value_type.split("|") if part != "nil")
        optional = (
            index in dispatch_optional
            or index in compat_optional
            or re.search(r"lua_gettop\s*\(\s*L\s*\)\s*>=\s*" + str(index), body)
            or re.search(r"luaL_opt\w+\s*\(\s*L\s*,\s*" + str(index) + r"\s*,", body)
            or re.search(r"lua_is(?:noneor)?nil\s*\(\s*L\s*,\s*" + str(index) + r"\s*\)", body)
            # `lua_isnumber(L, n) ? lua_tonumber(L, n) : default`
            or re.search(r"lua_is\w+\s*\(\s*L\s*,\s*" + str(index) + r"\s*\)\s*\?", body)
            or (index in checked and "boolean" in values and not re.search(
                r"luaL_\w*check\w*\s*\(\s*L\s*,\s*" + str(index), body
            ))
        )
        params.append({
            "name": "arg" + str(index - first_index + 1), "type": value_type, "optional": bool(optional),
        })
    signature = {"params": params}
    if no_self:
        signature["no_self"] = True
    if accepts_receiver:
        signature["accepts_receiver"] = True
    return_types, return_bindings, return_metatables, return_values, returns_void = infer_return_contract(body)
    if return_types or returns_void:
        signature["returns"] = return_types
    if return_values:
        signature["return_value_refs"] = return_values
    if return_bindings:
        signature["return_bindings"] = return_bindings
    if return_metatables:
        signature["return_metatables"] = return_metatables
    return signature


def parse_custom_property_accessors(body, implementation_text):
    """Find properties implemented by custom registerClass index callbacks."""
    body = strip_cpp_comments(body)
    implementation_text = strip_cpp_comments(implementation_text)
    match = re.search(
        r"registerClass\s*\(\s*L\s*,\s*"
        r"(?:[A-Za-z_]\w*Binding::)?getMetatableName\s*\(\s*\)\s*,\s*"
        r"meta\s*,\s*methods\s*,\s*"
        r"([A-Za-z_]\w*)\s*,\s*([A-Za-z_]\w*)\s*\)",
        body,
        re.DOTALL,
    )
    if not match:
        return set(), set()

    index_name, newindex_name = match.groups()
    generic_names = {"genericPropertyIndex", "genericPropertyNewIndex"}
    index_body = "" if index_name in generic_names else find_lua_callback_body(
        implementation_text, index_name
    )
    newindex_body = "" if newindex_name in generic_names else find_lua_callback_body(
        implementation_text, newindex_name
    )
    pattern = r'strcmp\s*\(\s*key\s*,\s*"([^"]+)"\s*\)'
    return set(re.findall(pattern, index_body)), set(re.findall(pattern, newindex_body))


def parse_properties(body, implementation_text):
    body = strip_cpp_comments(body)
    implementation_text = strip_cpp_comments(implementation_text)
    getter_callbacks = dict(re.findall(
        r'registerGetter\s*\(\s*L\s*,\s*"([^"]+)"\s*,\s*([A-Za-z_][\w:]*)',
        body,
    ))
    setter_callbacks = dict(re.findall(
        r'registerSetter\s*\(\s*L\s*,\s*"([^"]+)"\s*,\s*([A-Za-z_][\w:]*)',
        body,
    ))
    getters = set(getter_callbacks)
    setters = set(setter_callbacks)
    custom_getters, custom_setters = parse_custom_property_accessors(body, implementation_text)
    getters.update(custom_getters)
    setters.update(custom_setters)
    properties = []
    for name in sorted(getters | setters):
        if name in getters and name in setters:
            access = "readwrite"
        elif name in getters:
            access = "readonly"
        else:
            access = "writeonly"
        property_entry = {"name": name, "access": access}
        getter_body = reachable_body(find_lua_callback_body(
            implementation_text, getter_callbacks.get(name, "")
        ))
        if getter_body:
            return_types, return_bindings, return_metatables, _, _ = infer_return_contract(getter_body)
            if return_types:
                property_entry["return_types"] = return_types
            if return_bindings:
                property_entry["return_bindings"] = return_bindings
            if return_metatables:
                property_entry["return_metatables"] = return_metatables
            if dynamic_push_type(getter_body):
                # Pushed with the object's dynamic metatable; see apply_header_types.
                property_entry["_dynamic_widget"] = True
        setter_body = find_lua_callback_body(
            implementation_text, setter_callbacks.get(name, "")
        )
        setter_types = infer_setter_value_types(setter_body) if setter_body else []
        if setter_types:
            property_entry["setter_types"] = setter_types
        properties.append(property_entry)
    return properties


def find_metatable(binding, implementation):
    candidates = [PROJECT_ROOT / implementation["path"].replace(".cpp", ".h")]
    candidates.extend((PROJECT_ROOT / "src" / "Bindings").rglob(binding + ".h"))
    seen = set()
    for path in candidates:
        if path in seen or not path.is_file():
            continue
        seen.add(path)
        text = path.read_text(encoding="utf-8", errors="ignore")
        match = re.search(
            r"\bclass\s+" + re.escape(binding) +
            r"\b.*?getMetatableName\s*\(\)\s*\{?\s*return\s*\"([^\"]+)\"",
            text,
            re.DOTALL,
        )
        if match:
            return match.group(1)

    text = implementation["text"]
    match = re.search(
        re.escape(binding) +
        r"::getMetatableName\s*\(\)\s*\{?\s*return\s*\"([^\"]+)\"",
        text,
    )
    if match:
        return match.group(1)

    matches = set(re.findall(
        r'getMetatableName\s*\(\)\s*\{?\s*return\s*"([^"]+)"',
        text,
    ))
    if len(matches) == 1:
        return matches.pop()
    return ""


def lua_type_from_metatable(metatable, binding):
    prefix = "KenshiLua."
    if metatable.startswith(prefix):
        return metatable[len(prefix):]
    return binding.removesuffix("Binding")


def classify_binding(body):
    """Distinguish a userdata class from a Lua global-table registrar."""
    body = strip_cpp_comments(body)
    # pushGlobalTablePath publishes missing tables inside the helper itself.
    globals_ = set(re.findall(
        r'\b(?:lua_setglobal|pushGlobalTablePath)\s*\(\s*L\s*,\s*"([^"]+)"\s*\)', body
    ))
    globals_.update(
        parent + "." + name
        for parent, name in re.findall(
            r'\bsetNestedClassTable\s*\(\s*L\s*,\s*"([^"]+)"\s*,\s*"([^"]+)"\s*\)', body
        )
    )
    globals_ = sorted(globals_)
    if re.search(r"\bregisterClass\s*\(\s*L\s*,", body):
        return "class", globals_
    if globals_:
        return "global_table", globals_
    return "binding", []


def parse_global_functions():
    """Inventory direct C-function globals installed by the runtime."""
    registrations = {}
    pattern = re.compile(
        r"lua_pushcfunction\s*\(\s*L\s*,\s*([A-Za-z_]\w*)\s*\)\s*;\s*"
        r"lua_setglobal\s*\(\s*L\s*,\s*\"([^\"]+)\"\s*\)"
    )
    for path in (PROJECT_ROOT / "src").rglob("*.cpp"):
        text = path.read_text(encoding="utf-8", errors="ignore")
        text = re.sub(r"//[^\n]*", "", text)
        text = re.sub(r"/\*.*?\*/", "", text, flags=re.DOTALL)
        for callback, name in pattern.findall(text):
            entry = registrations.setdefault(name, {"callbacks": set(), "sources": set()})
            entry["callbacks"].add(callback)
            entry["sources"].add(relative(path))
    return [
        {
            "name": name,
            "callbacks": sorted(entry["callbacks"]),
            "sources": sorted(entry["sources"]),
        }
        for name, entry in sorted(registrations.items())
    ]


def validate_inventory(inventory):
    """Fail early if parser changes silently discard known registration evidence."""
    bindings = {entry["binding"]: entry for entry in inventory["classes"]}
    required = {
        "CharacterBinding": ("class", "Character"),
        "WidgetBinding": ("class", "MyGUI.Widget"),
        "AlignBinding": ("global_table", "MyGUI.Align"),
    }
    for binding, (kind, lua_type) in required.items():
        entry = bindings.get(binding)
        if not entry or entry["kind"] != kind or entry["lua_type"] != lua_type:
            raise ValueError("inventory did not correctly record " + binding)
    character_methods = {method["name"] for method in bindings["CharacterBinding"]["methods"]}
    character_properties = {prop["name"] for prop in bindings["CharacterBinding"]["properties"]}
    if "getStats" not in character_methods or "stats" not in character_properties:
        raise ValueError("inventory did not record Character members")
    widget_methods = {method["name"] for method in bindings["WidgetBinding"]["methods"]}
    if "setPosition" not in widget_methods:
        raise ValueError("inventory did not record Widget members")
    value_types = {
        "IntPointBinding": "MyGUI.IntPoint",
        "IntSizeBinding": "MyGUI.IntSize",
        "IntCoordBinding": "MyGUI.IntCoord",
        "IntRectBinding": "MyGUI.IntRect",
        "FloatPointBinding": "MyGUI.FloatPoint",
        "FloatSizeBinding": "MyGUI.FloatSize",
        "FloatCoordBinding": "MyGUI.FloatCoord",
        "FloatRectBinding": "MyGUI.FloatRect",
        "ColourBinding": "MyGUI.Colour",
    }
    for binding, lua_type in value_types.items():
        entry = bindings.get(binding)
        if not entry or entry["lua_type"] != lua_type:
            raise ValueError("inventory did not correctly record " + binding)
    global_functions = {entry["name"] for entry in inventory["global_functions"]}
    required_functions = {
        "registerHandler",
        "unregisterHandler",
        "getGameWorld",
        "getPlayerInterface",
        "getInputHandler",
        "getSelectedCharacter",
        "getRootObjectFactory",
        "getGlobalConstants",
        "getOptionsHolder",
        "getForgottenGUI",
        "getSharedKing",
        "getKingOfRenderThread",
        "print",
    }
    if not required_functions.issubset(global_functions):
        raise ValueError("inventory did not record all required global functions")


def name_container_instances(classes, mapper):
    """Name container instances and type them from the reviewed contracts.

    Element types come from the element metatables passed at registration,
    or from the template arguments for primitive and untyped elements.  Each
    instance's C++ spellings are registered with ``mapper`` so declarations
    that take or return the container map to its Lua class.
    """
    by_binding = {}
    by_metatable = {}
    for entry in classes:
        if entry["kind"] == "template_instance" or not entry.get("metatable"):
            continue
        if entry["kind"] != "global_table":
            by_metatable.setdefault(entry["metatable"], entry["lua_type"])
    for entry in classes:
        if entry["kind"] != "template_instance":
            by_binding[entry["binding"]] = (
                by_metatable.get(entry.get("metatable"), entry["lua_type"])
                if entry["kind"] == "global_table" else entry["lua_type"]
            )
    def merge_into(keep, other):
        keep["binding_aliases"] = sorted(
            set(keep.get("binding_aliases", [])) | {other["binding"]} | set(other.get("binding_aliases", []))
        )
        if other["metatable"] != keep["metatable"]:
            keep["metatable_aliases"] = sorted(
                set(keep.get("metatable_aliases", [])) | {other["metatable"]}
                | set(other.get("metatable_aliases", []))
            )
        keep["owners"] = sorted(set(keep.get("owners", [])) | set(other.get("owners", [])))
        keep["registered_from"] = sorted(set(keep["registered_from"]) | set(other["registered_from"]))
        factories = keep.get("factories", []) + other.get("factories", [])
        if factories:
            keep["factories"] = sorted(factories, key=lambda factory: (factory["family"], factory["metatable"]))
        classes.remove(other)

    # Typedef aliases in different bindings can register one metatable
    # (ogre_unordered_set<hand> is SquadsListSet and
    # ForgottenInventoryWindowsPermanentSet): one runtime type, one entry.
    groups = {}
    for entry in classes:
        if entry["kind"] == "template_instance":
            groups.setdefault(entry["metatable"], []).append(entry)
    for group in groups.values():
        for other in group[1:]:
            merge_into(group[0], other)
    # Typedef names given at parse time, which the mapper may already hold.
    old_names = {
        id(entry): entry["lua_type"]
        for entry in classes
        if entry["kind"] == "template_instance" and entry["lua_type"]
    }
    taken = {entry["lua_type"] for entry in classes if entry["lua_type"]}

    def element_type(ref, argument):
        if ref:
            kind, _, name = ref.partition(":")
            resolved = (by_binding if kind == "binding" else by_metatable).get(name)
            if resolved:
                return resolved
        mapped, _ = mapper.lua_type(argument)
        if mapped and not mapped.startswith("?"):
            return mapped
        return "lightuserdata" if "*" in argument else "any"

    for entry in sorted(
        (item for item in classes if item["kind"] == "template_instance"),
        key=lambda item: item["metatable"],
    ):
        template, args = entry["template"], entry["template_args"]
        refs = entry["element_refs"] + [None] * 2
        if not container_contracts.family(template):
            # Helpers without a generic contract keep a concrete class.
            if not entry["lua_type"]:
                entry["lua_type"] = container_contracts.instance_name(template, entry["metatable"], args)
                taken.add(entry["lua_type"])
            continue
        if container_contracts.family(template)[0] == "map":
            key_type = element_type(refs[0], args[0])
            value_type = element_type(refs[1], args[1] if len(args) > 1 else "")
        else:
            key_type = "integer"
            value_type = element_type(refs[0], args[0])
        entry["lua_type"] = container_contracts.generic_type(template, key_type, value_type)
        entry["element_types"] = {"key": key_type, "value": value_type}
        entry["indexer"] = container_contracts.indexer(template, key_type, value_type)
        for method in entry["methods"]:
            signature = container_contracts.method_signature(template, method["name"], key_type, value_type)
            if signature:
                method["signature"] = signature
        for spelling in container_contracts.cpp_spellings(template, args):
            mapper.cpp_to_lua[sdk_headers.TypeMapper.key(spelling)] = entry["lua_type"]
        for binding_alias in [entry["binding"]] + entry.get("binding_aliases", []):
            if re.fullmatch(r"[A-Za-z_]\w*Binding", binding_alias):
                cpp_alias = binding_alias.removesuffix("Binding")
                mapper.cpp_to_lua[sdk_headers.TypeMapper.key(cpp_alias)] = entry["lua_type"]
        # The mapper was built from the typedef names; repoint them.
        old_name = old_names.get(id(entry))
        if old_name:
            for key, value in list(mapper.cpp_to_lua.items()):
                if value == old_name:
                    mapper.cpp_to_lua[key] = entry["lua_type"]

    # Different metatables with the same element types (two lektor<hand*>
    # registrations) are one LuaLS type.
    by_type = {}
    for entry in [item for item in classes if item["kind"] == "template_instance"]:
        if entry["lua_type"] in by_type:
            merge_into(by_type[entry["lua_type"]], entry)
        else:
            by_type[entry["lua_type"]] = entry


# lightuserdata is not weak: a binding that calls lua_pushlightuserdata hands
# Lua a raw pointer without methods, whatever the declared C++ type.
WEAK_LUA_TYPES = {"any", "nil"}


def is_weak_type(lua_type):
    """True when a source-inferred type carries no useful contract."""
    parts = {part for part in lua_type.split("|") if part} if lua_type else set()
    return not parts or parts <= WEAK_LUA_TYPES


def return_count(body):
    """Number of values a callback returns, or None when it varies."""
    numeric = {int(value) for value in re.findall(r"\breturn\s+(\d+)\s*;", body)}
    if re.search(r"\breturn\s+(?:\w+::)*push\w*\s*(?:<[^;]*?>)?\s*\(", body):
        numeric.add(1)
    positive = numeric - {0}
    if not positive:
        return 0 if numeric else None
    return positive.pop() if len(positive) == 1 else None


def apply_header_types(classes, lua_types_by_metatable, headers, mapper):
    """Fill weak inferred types from the KenshiLib declaration a binding wraps.

    Binding-source evidence stays authoritative where it is concrete; the
    header supplies types only for ``any``/``lightuserdata``/``nil``-only or
    missing slots, a more specific subclass, and parameter names.
    """
    parents = {
        entry["lua_type"]: lua_types_by_metatable.get(entry.get("parent_metatable"))
        for entry in classes
    }

    def is_subtype(child, parent):
        seen = set()
        while child and child not in seen:
            if child == parent:
                return True
            seen.add(child)
            child = parents.get(child)
        return False

    def merge(old, new, narrow):
        """Combine binding evidence ``old`` with the header type ``new``.

        ``narrow`` allows a declared subclass to replace the evidence type:
        right for parameters (a stricter contract) and for objects pushed with
        their dynamic metatable (MyGUIBindings::pushWidget), wrong for objects
        pushed with an explicit base metatable, which only have base methods.
        """
        if not new or new.startswith("?"):
            return old
        if is_weak_type(old):
            return new
        if not narrow:
            return old
        old_set = set(old.split("|")) - {"nil"}
        new_set = set(new.split("|")) - {"nil"}
        if len(old_set) == 1 and len(new_set) == 1:
            old_type, new_type = next(iter(old_set)), next(iter(new_set))
            if old_type != new_type and is_subtype(new_type, old_type):
                return new
        return old

    for entry in classes:
        if entry["kind"] == "template_instance":
            continue
        if entry.get("generated"):
            # Managed files carry exact provenance; see apply_provenance_contracts.
            for method in entry.get("methods", []):
                method.pop("_body", None)
            for prop in entry.get("properties", []):
                prop.pop("_dynamic_widget", None)
            continue
        binding_cpp = None
        for method in entry.get("methods", []):
            body = method.get("_body")
            binding_cpp = binding_cpp or (sdk_headers.instance_type(body) if body else None)
        header_class = headers.resolve_class(re.sub(r"<.*$", "", binding_cpp)) if binding_cpp else None
        if not header_class:
            for candidate in (entry["lua_type"].replace(".", "::"), entry["lua_type"].replace("_", "::")):
                header_class = headers.resolve_class(candidate)
                if header_class:
                    break
        binding_cpp = binding_cpp or header_class or entry["lua_type"].replace(".", "::")

        for method in entry.get("methods", []):
            body = method.pop("_body", "")
            signature = method.get("signature")
            if not signature or not body:
                continue
            static = method.get("static", False) or signature.get("no_self", False)
            body = sdk_headers.normalize_dual_index(body, static)
            derived = sdk_headers.header_signature(
                body, method["name"], static, binding_cpp, headers, mapper
            )
            if not derived:
                continue
            changed = False
            params = signature["params"]
            for position, header_param in sorted(derived["params"].items()):
                while len(params) < position:
                    index = len(params) + (1 if static else 2)
                    params.append({
                        "name": "arg" + str(len(params) + 1),
                        "type": "any",
                        "optional": bool(
                            re.search(r"lua_gettop\s*\(\s*L\s*\)\s*>=\s*" + str(index), body)
                            or re.search(r"lua_is(?:noneor)?nil\s*\(\s*L\s*,\s*" + str(index) + r"\s*\)", body)
                        ),
                    })
                    changed = True
                param = params[position - 1]
                merged = merge(param["type"], header_param["type"], narrow=True)
                if merged != param["type"]:
                    param["type"] = merged
                    changed = True
                if header_param["name"] and re.fullmatch(r"arg\d+", param["name"]):
                    param["name"] = header_param["name"]
                    changed = True

            count = return_count(body)
            dynamic = dynamic_push_type(body) is not None
            header_returns = None
            if count and len(derived["returns"]) == count:
                header_returns = derived["returns"]
            elif count == 1 and derived["result"]:
                header_returns = derived["result"]
            if header_returns and count == 1:
                old = "|".join(signature.get("returns", [])) if "returns" in signature else ""
                merged = merge(old, header_returns[0], dynamic)
                if merged != old:
                    signature["returns"] = sorted(merged.split("|"))
                    changed = True
            elif header_returns and count and count > 1:
                old_values = signature.get("return_values") or [""] * count
                merged_values = [merge(old, new, dynamic) for old, new in zip(old_values, header_returns)]
                if all(value and not is_weak_type(value) for value in merged_values) and merged_values != old_values:
                    signature["return_values"] = merged_values
                    signature.setdefault("returns", [])
                    changed = True
            if changed:
                signature["type_source"] = "header"

        for prop in entry.get("properties", []):
            dynamic = prop.pop("_dynamic_widget", False)
            if not header_class:
                continue
            member_type = headers.find_member(header_class, prop["name"])[1]
            if not member_type:
                continue
            if member_type.endswith("[]"):
                lua_type = "table"
            else:
                mapped, nullable = mapper.lua_type(member_type)
                if not mapped or mapped.startswith("?"):
                    continue
                lua_type = mapped + ("|nil" if nullable else "")
            if is_weak_type(lua_type):
                continue
            merged = merge(prop.get("type", ""), lua_type, dynamic)
            if merged != prop.get("type", ""):
                prop["type"] = merged
                prop["type_source"] = "header"


def merge_contracts(contracts):
    """Fold the per-overload contracts of a managed method into one inventory signature.

    Slots take the union of the overloads' types; a slot some overload lacks is
    optional. The individual contracts stay under ``overloads`` for the docs.
    """
    if len(contracts) == 1:
        merged = {"params": contracts[0]["params"], "returns": contracts[0]["returns"], "type_source": "provenance"}
        if "return_values" in contracts[0]:
            merged["return_values"] = contracts[0]["return_values"]
    else:
        width = max(len(contract["params"]) for contract in contracts)
        params = []
        for index in range(width):
            types, optional, name = set(), False, ""
            for contract in contracts:
                if index < len(contract["params"]):
                    param = contract["params"][index]
                    types.update(param["type"].split("|"))
                    optional = optional or param["optional"]
                    name = name or param["name"]
                else:
                    optional = True
            params.append({"name": name or "arg%d" % (index + 1), "type": "|".join(sorted(types)), "optional": optional})
        returns = sorted({item for contract in contracts for item in contract["returns"]})
        merged = {"params": params, "returns": returns, "type_source": "provenance"}
        values = [contract.get("return_values") for contract in contracts]
        if values[0] and all(value == values[0] for value in values):
            merged["return_values"] = values[0]
    merged["overloads"] = []
    for contract in contracts:
        overload = {"params": contract["params"], "returns": contract["returns"]}
        if "return_values" in contract:
            overload["return_values"] = contract["return_values"]
        merged["overloads"].append(overload)
    return merged


def apply_provenance_contracts(provenance_entries, classes):
    """Contracts for managed classes come from their provenance lines, not stack reads."""
    import generate_definitions  # noqa: E402  (sibling module)

    global_enums, nested_enums = generate_definitions.parse_enums()
    lua_enums = set(global_enums) | {
        parent + "." + field for parent, fields in nested_enums.items() for field in fields
    }
    cpp_to_lua = {}
    for entry in classes:
        if entry.get("kind") == "global_table" or not entry.get("lua_type"):
            continue
        lua_type = entry["lua_type"]
        if entry.get("cpp_type"):
            cpp_to_lua[entry["cpp_type"]] = lua_type
        cpp_to_lua.setdefault(lua_type.replace(".", "::"), lua_type)
        cpp_to_lua.setdefault(lua_type.replace(".", "::").replace("_", "::"), lua_type)
    configs = {config.name: config for config in sdk_headers.library_registry(PROJECT_ROOT)}
    models = {}
    for entry, provenance, library in provenance_entries:
        config = configs[library]
        if library not in models:
            model_path = PROJECT_ROOT / "tools" / "bindings" / "models" / (library + ".json")
            models[library] = json.loads(model_path.read_text(encoding="utf-8")) if model_path.is_file() else {}
        mapper = sdk_headers.LibraryTypeMapper(config, cpp_to_lua, lua_enums, models[library])
        for method in entry["methods"]:
            if method.get("manual"):
                continue
            signatures = provenance["methods"].get(method["name"])
            if not signatures:
                continue
            contracts = [
                sdk_headers.provenance_signature(signature, mapper, static=method.get("static", False),
                                                 out_params=config.out_params, out_scalars=config.out_scalars)
                for signature in signatures
            ]
            method["signature"] = merge_contracts(contracts)
            method["cpp"] = [
                "%s::%s(%s)%s" % (s["owner"], s["name"], ", ".join(p["type"] for p in s["params"]), " const" if s["const"] else "")
                for s in signatures
            ]
        if provenance["constructors"]:
            entry["constructors"] = [
                sdk_headers.provenance_signature(signature, mapper, static=True, out_params=config.out_params, out_scalars=config.out_scalars)["params"]
                for signature in provenance["constructors"]
            ]
        for prop in entry["properties"]:
            field = provenance["fields"].get(prop["name"])
            if not field:
                continue
            lua_type, nullable = mapper.lua_type(field["type"])
            if lua_type:
                prop["type"] = lua_type + ("|nil" if nullable else "")
                prop["type_source"] = "provenance"
                prop["cpp_type"] = field["type"]
        for constant in entry.get("constants", []):
            constant["type"] = constant_lua_type(constant, config, mapper)
            constant["type_source"] = "class_index"
            constant.pop("push", None)


def build_inventory():
    implementations = find_binding_implementations()
    reached, unresolved, registry_text = parse_runtime_reachability(implementations)
    roots, _ = registration_roots()
    inheritance = parse_inheritance(registry_text)
    inheritance.update(parse_root_inheritance(roots))
    for binding, implementation in implementations.items():
        parent = parse_local_parent(binding, implementation["body"])
        if parent:
            inheritance[binding] = parent
    library_configs = {config.name: config for config in sdk_headers.library_registry(PROJECT_ROOT)}
    manual_by_library = {
        name: manual_registrations(config) for name, config in library_configs.items() if config.mode == "managed"
    }
    classes = []
    provenance_entries = []
    index_value_readers(implementations)
    for binding in sorted(reached):
        implementation = implementations.get(binding)
        if not implementation:
            continue
        library = sdk_headers.library_name_for_path(implementation["path"], PROJECT_ROOT)
        generated = sdk_headers.is_managed_source(implementation["text"])
        metatable = find_metatable(binding, implementation)
        body = implementation["body"]
        kind, global_names = classify_binding(body)
        if generated and kind == "global_table":
            # An enum struct (MyGUI.Align): functions on its integer constant table, no metatable.
            metatable = ""
        elif generated and not metatable.startswith("KenshiLua."):
            raise ValueError("managed binding %s in %s has no KenshiLua. metatable literal" % (binding, implementation["path"]))
        parent_binding = inheritance.get(binding)
        parent_metatable = ""
        if parent_binding in implementations:
            parent_metatable = find_metatable(parent_binding, implementations[parent_binding])
        lua_type = lua_type_from_metatable(metatable, binding)
        if kind == "global_table" and len(global_names) == 1:
            lua_type = global_names[0]
        methods = class_table_statics(parse_methods(body), body)
        provenance = None
        if generated:
            provenance = sdk_headers.parse_provenance(implementation["text"], binding[:-len("Binding")])
        else:
            for method in methods:
                signature = infer_method_signature(method, implementation, binding)
                if signature is not None:
                    method["signature"] = signature
                    method["_body"] = reachable_body(find_registered_callback_body(
                        implementation["text"], method.get("callback", method["name"]), binding
                    ))
        entry = {
            "binding": binding,
            "kind": kind,
            "library": library,
            "generated": generated,
            "lua_type": lua_type,
            "metatable": metatable,
            "source": implementation["path"],
            "registered_from": sorted(reached[binding]),
            "parent_binding": parent_binding,
            "parent_metatable": parent_metatable,
            "global_names": global_names,
            "has_constructor": bool(re.search(r"registerConstructor\s*\(\s*L\s*,", body)),
            "methods": methods,
            "properties": parse_properties(body, implementation["text"]),
        }
        if generated:
            banner = sdk_headers.parse_banner(implementation["text"])
            entry["cpp_type"] = banner["type"] if banner else lua_type.replace(".", "::")
            entry["header"] = banner["header"] if banner else ""
            constants = parse_class_constants(implementation["text"], binding[:-len("Binding")])
            if constants:
                entry["constants"] = constants
            manual = manual_by_library.get(library, {}).get(binding[:-len("Binding")])
            if manual:
                merge_manual_members(entry, manual)
            provenance_entries.append((entry, provenance, library))
        classes.append(entry)
    classes.extend(parse_template_instances(reached, implementations))
    for entry in classes:
        entry.setdefault("library", sdk_headers.library_name_for_path(entry.get("source", ""), PROJECT_ROOT))
        entry.setdefault("generated", False)
    headers = sdk_headers.build_header_index()
    _, evidence = sdk_headers.load_binding_sources()
    mapper = sdk_headers.TypeMapper(
        {"classes": [entry for entry in classes if entry["lua_type"]]}, evidence, headers, set()
    )
    name_container_instances(classes, mapper)
    # A binding class named like a registered global enum (YesNoMaybe) is a
    # different runtime type from the enum's integer table: name it apart.
    enum_text = "\n".join(
        path.read_text(encoding="utf-8", errors="ignore")
        for path in sorted((PROJECT_ROOT / "src" / "Bindings").rglob("*EnumBinding.cpp"))
    )
    enum_globals = set(re.findall(r'lua_setglobal\s*\(\s*L\s*,\s*"([A-Za-z_]\w*)"', enum_text))
    if re.search(
        r'setNestedClassTable\s*\(\s*L\s*,\s*"YesNoMaybe"\s*,\s*"ynm"\s*\)',
        enum_text,
    ):
        enum_globals.add("YesNoMaybe")
    for entry in classes:
        if entry["kind"] == "class" and entry["lua_type"] in enum_globals:
            renamed = entry["lua_type"] + "Value"
            for key, value in list(mapper.cpp_to_lua.items()):
                if value == entry["lua_type"]:
                    mapper.cpp_to_lua[key] = renamed
            entry["lua_type"] = renamed
    lua_types_by_metatable = {
        entry["metatable"]: entry["lua_type"]
        for entry in classes
        if entry.get("metatable") and entry["kind"] != "global_table"
    }
    # A global-table binding can share an object metatable, so objects pushed with
    # it are instances of that class.
    lua_types_by_binding = {
        entry["binding"]: (
            lua_types_by_metatable.get(entry.get("metatable"), entry["lua_type"])
            if entry["kind"] == "global_table" else entry["lua_type"]
        )
        for entry in classes
    }
    for entry in classes:
        if entry.get("metatable") and entry["metatable"] not in lua_types_by_metatable:
            lua_types_by_metatable[entry["metatable"]] = entry["lua_type"]
        for alias in entry.get("binding_aliases", []):
            lua_types_by_binding.setdefault(alias, entry["lua_type"])
        for alias in entry.get("metatable_aliases", []):
            lua_types_by_metatable.setdefault(alias, entry["lua_type"])

    def resolve_placeholder(lua_type, owner):
        if "|" in lua_type:
            parts = {resolve_placeholder(part, owner) for part in lua_type.split("|")}
            if parts - {"any", "nil"}:
                parts.discard("any")
            return "|".join(sorted(parts))
        if lua_type == SELF_TYPE:
            return owner
        if lua_type.startswith("ref:"):
            kind, _, name = lua_type[len("ref:"):].partition(":")
            lookup = lua_types_by_binding if kind == "binding" else lua_types_by_metatable
            return lookup.get(name, "any")
        if not lua_type.startswith("array:"):
            key = sdk_headers.TypeMapper.key(lua_type)
            return mapper.cpp_to_lua.get(key, lua_type)
        elements = set()
        for ref in lua_type[len("array:"):].split(","):
            kind, _, name = ref.partition(":")
            lookup = {"binding": lua_types_by_binding, "metatable": lua_types_by_metatable}.get(kind)
            resolved = ref if lookup is None else lookup.get(name)
            if not resolved:
                return "table"
            elements.add(resolved)
        joined = "|".join(sorted(elements))
        return ("(" + joined + ")" if len(elements) > 1 else joined) + "[]"

    for entry in classes:
        for method in entry.get("methods", []):
            signature = method.get("signature")
            if not signature:
                continue
            for param in signature.get("params", []):
                param["type"] = resolve_placeholder(param["type"], entry["lua_type"])
            if "returns" in signature:
                signature["returns"] = sorted(
                    resolve_placeholder(item, entry["lua_type"]) for item in signature["returns"]
                )
            return_value_refs = signature.pop("return_value_refs", [])
            return_values = []
            for slot in return_value_refs:
                slot_types = set()
                for ref in slot:
                    kind, _, name = ref.partition(":")
                    lookup = {
                        "binding": lua_types_by_binding,
                        "metatable": lua_types_by_metatable,
                    }.get(kind)
                    if lookup is None:
                        slot_types.add(ref)
                    elif name in lookup:
                        slot_types.add(lookup[name])
                    else:
                        slot_types = None
                        break
                if slot_types is None:
                    return_values = []
                    break
                return_values.append("|".join(sorted(slot_types)))
            if return_values:
                signature["return_values"] = return_values
            has_return_contract = "returns" in signature or "return_values" in signature
            return_bindings = signature.pop("return_bindings", [])
            return_metatables = signature.pop("return_metatables", [])
            return_types = set(signature.get("returns", []))
            return_types.update(
                lua_types_by_binding[binding]
                for binding in return_bindings
                if binding in lua_types_by_binding
            )
            return_types.update(
                lua_types_by_metatable[metatable]
                for metatable in return_metatables
                if metatable in lua_types_by_metatable
            )
            if return_types or has_return_contract:
                signature["returns"] = sorted(return_types)
            elif re.fullmatch(r"operator_(?:[A-Za-z]+_)?assign", method["name"]):
                signature["returns"] = [entry["lua_type"]]
        for prop in entry.get("properties", []):
            has_getter_contract = any(key in prop for key in (
                "return_types", "return_bindings", "return_metatables"
            ))
            return_bindings = prop.pop("return_bindings", [])
            return_metatables = prop.pop("return_metatables", [])
            return_types = {
                resolve_placeholder(item, entry["lua_type"]) for item in prop.pop("return_types", [])
            }
            setter_types = prop.pop("setter_types", [])
            return_types.update(
                lua_types_by_binding[binding]
                for binding in return_bindings
                if binding in lua_types_by_binding
            )
            return_types.update(
                lua_types_by_metatable[metatable]
                for metatable in return_metatables
                if metatable in lua_types_by_metatable
            )
            used_setter_types = bool(setter_types) and (
                not return_types or return_types == {"MyGUI.Widget"}
            )
            if used_setter_types:
                return_types = {resolve_placeholder(item, entry["lua_type"]) for item in setter_types}
            if return_types:
                prop["type"] = "|".join(sorted(return_types))
                if used_setter_types:
                    prop["type_source"] = "setter"
    apply_header_types(classes, lua_types_by_metatable, headers, mapper)
    if provenance_entries:
        apply_provenance_contracts(provenance_entries, classes)
    inventory = {
        "schema_version": SCHEMA_VERSION,
        "runtime_version": read_version(),
        "sources": {
            "class_registration": "src/Lua/RegisterBindings.cpp",
            "binding_sources": "src/Bindings",
            "registration_roots": [
                {"library": library, "root": root, "source": path} for library, root, _body, path in roots
            ],
        },
        "classes": classes,
        "global_functions": parse_global_functions(),
        "unresolved_registration_calls": unresolved,
    }
    validate_inventory(inventory)
    validate_libraries(inventory)
    return inventory


def validate_libraries(inventory):
    """Each binding.toml [validate] section names classes and globals the inventory must hold."""
    lua_types = {entry["lua_type"] for entry in inventory["classes"]}
    globals_ = set()
    for entry in inventory["classes"]:
        for name in entry.get("global_names", []):
            globals_.add(name)
            globals_.add(name.split(".")[0])
    for config in sdk_headers.library_registry(PROJECT_ROOT):
        for required in config.required_classes:
            if required not in lua_types:
                raise ValueError("library %s requires class %s, which the inventory did not record" % (config.name, required))
        library_globals = set(globals_)
        for path in sorted(config.source_dir.rglob("*.cpp")):
            text = strip_cpp_comments(path.read_text(encoding="utf-8", errors="ignore"))
            library_globals.update(re.findall(r'\b(?:lua_setglobal|pushGlobalTablePath)\s*\(\s*L\s*,\s*"([^"]+)"', text))
            library_globals.update(name.split(".")[0] for name in re.findall(r'\bpushGlobalTablePath\s*\(\s*L\s*,\s*"([^"]+)"', text))
            library_globals.update(re.findall(r'\bsetNestedClassTable\s*\(\s*L\s*,\s*"([^".]+)', text))
        for required in config.required_globals:
            if required not in library_globals:
                raise ValueError("library %s requires global %s, which no registration installs" % (config.name, required))


def serialize(inventory):
    return json.dumps(inventory, indent=2, sort_keys=True) + "\n"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true", help="Fail if the committed inventory is stale.")
    args = parser.parse_args()
    generated = serialize(build_inventory())
    if args.check:
        existing = OUTPUT_PATH.read_text(encoding="utf-8") if OUTPUT_PATH.exists() else ""
        if existing != generated:
            print("LuaLS binding inventory is stale. Run: python tools/luals/generate_binding_inventory.py")
            return 1
        print("LuaLS binding inventory is up to date.")
        return 0
    OUTPUT_PATH.parent.mkdir(parents=True, exist_ok=True)
    OUTPUT_PATH.write_text(generated, encoding="utf-8", newline="\n")
    print("Generated " + str(OUTPUT_PATH.relative_to(PROJECT_ROOT)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
