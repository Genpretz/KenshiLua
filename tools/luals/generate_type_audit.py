"""Audit generated LuaLS member types against bindings and KenshiLib headers.

The binding defines the Lua API, so every generated method must take the
arguments its callback reads from the stack and return the values it pushes.
Types are then compared with the C++ declaration the binding wraps, mapping
C++ types to the Lua values bindings push and treating non-const
primitive/pointer references as extra return values.

A disagreement is blocking when the definitions differ from the binding or
are ``any`` where a type is known.  Where the definitions match the binding
but the binding differs from the declaration (it converts a value, pushes a
raw pointer, or defines its own argument shape) the entry is reported but not
blocking.  Members whose binding is broken in C++ are listed in
luals/metadata/known_binding_bugs.json.

Usage:
    python tools/luals/generate_type_audit.py
    python tools/luals/generate_type_audit.py --check
    python tools/luals/generate_type_audit.py --check --require-correct
"""

import argparse
import json
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import container_contracts  # noqa: E402
import generate_definitions  # noqa: E402
import sdk_headers  # noqa: E402
from sdk_headers import (  # noqa: E402
    HeaderIndex, TypeMapper, build_header_index, callback_body, cpp_target,
    expected_signature, instance_type, load_binding_sources, normalize_dual_index, reachable_body,
    split_top_level,
)


PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
INVENTORY_PATH = PROJECT_ROOT / "luals" / "generated" / "binding_inventory.json"
METADATA_PATH = PROJECT_ROOT / "luals" / "metadata" / "runtime.json"
INCLUDE_ROOT = PROJECT_ROOT / "extern" / "KenshiLib" / "Include"
BINDINGS_ROOT = PROJECT_ROOT / "src" / "Bindings"
OUTPUT_PATH = PROJECT_ROOT / "luals" / "generated" / "type_audit.json"
KNOWN_BUGS_PATH = PROJECT_ROOT / "luals" / "metadata" / "known_binding_bugs.json"


# ---------------------------------------------------------------------------
# Lua signature parsing and comparison


def strip_outer_parentheses(text):
    text = text.strip()
    while text.startswith("(") and text.endswith(")"):
        depth = 0
        for index, char in enumerate(text):
            if char == "(":
                depth += 1
            elif char == ")":
                depth -= 1
                if depth == 0 and index != len(text) - 1:
                    return text
        text = text[1:-1].strip()
    return text


def parse_lua_functions(type_text):
    """Parse one function type or a LuaCATS union of overloaded function types."""
    parsed = []
    text = type_text.strip()
    # A single function may itself return a union. Overloaded function unions
    # are parenthesized, so only split those at the outer pipe characters.
    alternatives = split_top_level(text, "|") if text.startswith("(") else [text]
    for alternative in alternatives:
        match = re.match(
            r"^fun\((.*?)\)\s*(?::\s*(.*))?$",
            strip_outer_parentheses(alternative),
        )
        if not match:
            return []
        params = []
        for item in split_top_level(match.group(1)):
            name, _, lua_type = item.partition(":")
            params.append({
                "name": name.strip().rstrip("?"),
                "optional": name.strip().endswith("?"),
                "type": lua_type.strip(),
            })
        returns = split_top_level(match.group(2)) if match.group(2) else []
        parsed.append({"params": params, "returns": returns})
    return parsed


def parse_lua_function(type_text):
    parsed = parse_lua_functions(type_text)
    return parsed[0] if parsed else None


def type_set(lua_type):
    return {part.strip() for part in lua_type.split("|") if part.strip()} - {"nil"}


def compare_type(actual, expected, lua_enums):
    """Return None when compatible, else an issue category."""
    if expected.startswith("?"):
        return "unmapped_header_type"
    actual_set, expected_set = type_set(actual), type_set(expected)
    if actual_set == expected_set:
        return None
    # A C array or vector member is a Lua table; an array type is more precise.
    if expected_set == {"table"} and any(
        item.endswith("[]") or item.startswith(("table<", "{")) for item in actual_set
    ):
        return None
    if "any" in actual_set:
        return "any_with_header_type"
    if expected_set == {"integer"} and actual_set == {"number"}:
        return None
    if expected_set <= set(lua_enums) and actual_set == {"integer"}:
        return "enum_typed_as_integer"
    if not expected_set and actual_set == set():
        return None
    # A binding may require a subclass of the declared type, or accept extra
    # overload types alongside it.
    if actual_set and all(any(is_lua_subtype(a, e) for e in expected_set) for a in actual_set):
        return None
    if expected_set and expected_set < actual_set and "any" not in actual_set:
        return None
    return "type_mismatch"


def audit_method(lua_type, method, field_type, decls, mapper, lua_enums):
    actuals = parse_lua_functions(field_type)
    if not actuals:
        return {"category": "unparsed_lua_type"}
    best = None
    variants = [(actual, decl, outs) for actual in actuals for decl in decls for outs in (False, True)]
    for actual, decl, outs in variants:
        actual_params = [p for p in actual["params"] if p["name"] != "self"]
        params, returns = expected_signature(decl, mapper, outs)
        issues = []
        if len(params) != len(actual_params):
            issues.append({"category": "param_count_mismatch", "position": None,
                           "actual": len(actual_params), "expected": len(params)})
        for index, (got, want) in enumerate(zip(actual_params, params)):
            category = compare_type(got["type"], want["type"], lua_enums)
            if category:
                issues.append({"category": category, "position": "param " + str(index + 1),
                               "actual": got["type"], "expected": want["type"]})
        actual_returns = actual["returns"]
        if actual_returns == ["any"] and returns:
            unmapped = any(item.startswith("?") for item in returns)
            issues.append({"category": "unmapped_header_type" if unmapped else "any_with_header_type",
                           "position": "return",
                           "actual": "any", "expected": ", ".join(returns)})
        elif len(actual_returns) != len(returns) and not (returns == [] and actual_returns in ([], ["nil"])):
            issues.append({"category": "return_count_mismatch", "position": "return",
                           "actual": ", ".join(actual_returns) or "(none)",
                           "expected": ", ".join(returns) or "(none)"})
        else:
            for index, (got, want) in enumerate(zip(actual_returns, returns)):
                category = compare_type(got, want, lua_enums)
                if category:
                    issues.append({"category": category, "position": "return " + str(index + 1),
                                   "actual": got, "expected": want})
        score = len(issues)
        if best is None or score < best[0]:
            best = (score, issues, actual, decl, params, returns)
    _, issues, actual, decl, params, returns = best
    return {
        "issues": issues,
        "parsed": actual,
        "decl": decl["decl"],
        "expected": "fun(" + ", ".join(p["type"] for p in params) + ")" + (
            ": " + ", ".join(returns) if returns else ""
        ),
    }


STACK_READER = re.compile(
    r"\b(?:luaL_\w+|lua_to\w+|lua_is\w+|lua_type|read\w*|check\w*|test\w*|get\w*|\w+::read|\w+::get)"
    r"\s*(?:<[^;()]*?>)?\s*\(\s*L\s*,\s*(\d+)\s*[,)]"
)


def binding_arity(body, static):
    """Highest Lua argument position a callback reads (excluding self)."""
    positions = [
        int(index) - (0 if static else 1) for index in STACK_READER.findall(body)
    ]
    return max([position for position in positions if position >= 1], default=0)


def binding_return_count(body):
    numeric = {int(value) for value in re.findall(r"\breturn\s+(\d+)\s*;", body)}
    if re.search(r"\breturn\s+(?:\w+::)*push\w*\s*(?:<[^;]*?>)?\s*\(", body):
        numeric.add(1)
    positive = numeric - {0}
    if not positive:
        return 0 if numeric else None
    return positive.pop() if len(positive) == 1 else None


def slot_types(signature):
    """Binding-evidence types per slot from the inventory signature."""
    params = [param["type"] for param in signature.get("params", [])]
    if signature.get("return_values"):
        returns = list(signature["return_values"])
    elif signature.get("returns"):
        returns = ["|".join(signature["returns"])]
    else:
        returns = []
    return params, returns


def binding_difference(evidence):
    """Category for definitions that match a binding differing from its header."""
    if "lightuserdata" in evidence.split("|"):
        return "binding_pushes_raw_pointer"
    return "binding_converts"


def classify_against_binding(issues, parsed, method, body, field_type):
    """Re-rate header issues using what the binding itself reads and pushes.

    The binding defines the Lua API, so the definitions must agree with it:
    a missing parameter or a return count that differs from the binding is
    blocking.  Where the definitions agree with the binding, header
    disagreements (a binding building a ``TPoint`` from two integers, or
    pushing a Lua boolean for ``hkBool``) are reported as non-blocking.
    """
    signature = method.get("signature", {})
    has_self = any(param["name"] == "self" for param in parsed["params"])
    static = (method.get("static", False) or signature.get("no_self", False)) and not has_self
    body = reachable_body(normalize_dual_index(body, static))
    params = [param for param in parsed["params"] if param["name"] != "self"]
    returns = [item for item in parsed["returns"] if item not in ("nil",)]
    evidence_params, evidence_returns = slot_types(signature)
    result = []

    # Each overload in a union may read fewer slots than the binding's highest;
    # a parameter is missing only when no overload accepts that many.
    arity = binding_arity(body, static)
    longest = max(
        len([param for param in arm["params"] if param["name"] != "self"])
        for arm in (parse_lua_functions(field_type) or [parsed])
    )
    if longest < arity:
        result.append({"category": "params_missing", "position": None,
                       "actual": longest, "expected": arity})
    count = binding_return_count(body)
    if count is not None and count != len(returns) and not (count == 1 and parsed["returns"] == ["nil"]):
        if not re.match(r"^\s*return\s+luaL_error\b", body.strip()):
            result.append({"category": "return_count_differs_from_binding", "position": "return",
                           "actual": len(returns), "expected": count})

    shape_differs = any(
        issue["category"] in {"param_count_mismatch", "return_count_mismatch"} for issue in issues
    )
    for issue in issues:
        category = issue["category"]
        if category in {"param_count_mismatch", "return_count_mismatch"}:
            result.append(dict(issue, category="binding_shape_differs"))
            continue
        position = issue.get("position") or ""
        if shape_differs and position.startswith(("param", "return")):
            continue  # positions do not line up with the declaration
        if category in {"type_mismatch", "any_with_header_type"}:
            kind, _, number = position.partition(" ")
            index = int(number) - 1 if number.isdigit() else -1
            evidence_list = evidence_params if kind == "param" else evidence_returns
            evidence = evidence_list[index] if 0 <= index < len(evidence_list) else ""
            weak = not evidence or set(evidence.split("|")) <= {"any", "nil"}
            if category == "type_mismatch" and not weak and type_set(evidence) == type_set(issue["actual"]):
                result.append(dict(issue, category=binding_difference(evidence)))
                continue
        result.append(issue)
    return result


def function_declaration_type(table, params, returns, overloads):
    """fun(...) type of ``function Table.name(...) end``. A first argument typed as the table itself
    is the receiver of an enum struct function (MyGUI.Align.isLeft(value)), so it is named self."""
    if params and params[0][1] == table:
        params = [("self", table)] + params[1:]
    main = "fun(" + ", ".join("%s: %s" % param for param in params) + ")" + (": " + ", ".join(returns) if returns else "")
    if not overloads:
        return main
    return "|".join("(" + item + ")" for item in [main] + overloads)


def lua_field_types():
    """Read field types from the generated definitions users actually load."""
    classes, parents, current = {}, {}, None
    params, returns, overloads = [], [], []
    text = generate_definitions.OUTPUT_PATH.read_text(encoding="utf-8")
    for line in text.splitlines():
        annotation = re.match(r"^---@param\s+(\w+\??)\s+(.+)$", line)
        if annotation:
            params.append((annotation.group(1), annotation.group(2).strip()))
            continue
        annotation = re.match(r"^---@return\s+(.+)$", line)
        if annotation:
            returns.append(annotation.group(1).strip())
            continue
        annotation = re.match(r"^---@overload\s+(fun\(.*)$", line)
        if annotation:
            overloads.append(annotation.group(1).strip())
            continue
        declaration = re.match(r"^function\s+([\w.]+)\.(\w+)\(.*\)\s*end$", line)
        if declaration:
            table, name = declaration.group(1), declaration.group(2)
            classes.setdefault(table, {}).setdefault(name, function_declaration_type(table, params, returns, overloads))
        if not line.startswith("---") or declaration:
            params, returns, overloads = [], [], []
        match = re.match(r"^---@class\s+([\w.]+)(?:\s*:\s*([\w.]+))?", line)
        if match:
            current = classes.setdefault(match.group(1), {})
            if match.group(2):
                parents[match.group(1)] = match.group(2)
            continue
        match = re.match(r"^---@field\s+(\w+)\s+(.+)$", line)
        if match and current is not None:
            current.setdefault(match.group(1), match.group(2).strip())
        elif not line.startswith("---"):
            current = None
    resolved = {}
    for name in classes:
        fields, seen, owner = {}, set(), name
        while owner and owner not in seen:
            seen.add(owner)
            for field, field_type in classes.get(owner, {}).items():
                fields.setdefault(field, field_type)
            owner = parents.get(owner)
        resolved[name] = fields
    LUA_PARENTS.clear()
    LUA_PARENTS.update(parents)
    return resolved


LUA_PARENTS = {}


def is_lua_subtype(child, parent):
    seen = set()
    while child and child not in seen:
        if child == parent:
            return True
        seen.add(child)
        child = LUA_PARENTS.get(child)
    return False


def signature_variants(signature, lua_type, static):
    """(param types, return types) per overload of an inventory signature, self excluded."""
    variants = []
    for overload in signature.get("overloads") or [signature]:
        params = tuple(param["type"] for param in overload.get("params", []))
        if "return_values" in overload:
            returns = tuple(overload["return_values"])
        elif overload.get("returns"):
            returns = ("|".join(overload["returns"]),)
        else:
            returns = ()
        variants.append((params, returns))
    return variants


def parsed_variants(field_type):
    variants = []
    for parsed in parse_lua_functions(field_type):
        params = tuple(param["type"] for param in parsed["params"] if param["name"] != "self")
        returns = tuple(item for item in parsed["returns"])
        variants.append((params, returns))
    return variants


def audit_generated(binding, class_fields, static_fields, record, counts):
    """Managed files carry exact provenance: the definitions must reproduce it.

    A disagreement here is a generator bug (``provenance_mismatch``), not a
    header-mapping question, so it gets its own blocking category. Companion
    members without a ``// lua:`` contract are reported as ``manual_without_contract``.
    Class-table statics and constants are declared on the ``<Type>Statics`` class.
    """
    lua_type = binding["lua_type"]
    library = binding.get("library", "")
    for method in binding.get("methods", []):
        name = method["name"]
        lookup = static_fields if method.get("static") else class_fields
        field_type = lookup.get(name) or class_fields.get(name, "")
        counts["methods"] = counts.get("methods", 0) + 1
        base = {"class": lua_type, "member": name, "kind": "method", "lua": field_type, "library": library,
                "generated": True}
        if not field_type:
            record(dict(base, category="missing_field"), ["missing_field"])
            continue
        signature = method.get("signature")
        if signature is None:
            record(dict(base, category="manual_without_contract"), ["manual_without_contract"])
            continue
        expected = signature_variants(signature, lua_type, method.get("static", False))
        actual = parsed_variants(field_type)
        if actual and set(actual) == set(expected):
            counts["methods_matching_provenance"] = counts.get("methods_matching_provenance", 0) + 1
            continue
        record(dict(base, category="provenance_mismatch",
                    expected=["fun(" + ", ".join(p) + ")" + (": " + ", ".join(r) if r else "") for p, r in expected],
                    cpp=method.get("cpp", [])), ["provenance_mismatch"])
    for prop in binding.get("properties", []):
        name = prop["name"]
        field_type = class_fields.get(name, "")
        counts["properties"] = counts.get("properties", 0) + 1
        base = {"class": lua_type, "member": name, "kind": "property", "lua": field_type, "library": library,
                "generated": True}
        expected = prop.get("type", "")
        if not field_type:
            record(dict(base, category="missing_field"), ["missing_field"])
        elif not expected:
            record(dict(base, category="manual_without_contract"), ["manual_without_contract"])
        elif type_set(field_type) == type_set(expected):
            counts["properties_matching_provenance"] = counts.get("properties_matching_provenance", 0) + 1
        else:
            record(dict(base, category="provenance_mismatch", expected=expected, cpp=prop.get("cpp_type", "")),
                   ["provenance_mismatch"])
    for constant in binding.get("constants", []):
        name = constant["name"]
        field_type = static_fields.get(name, "")
        counts["constants"] = counts.get("constants", 0) + 1
        base = {"class": lua_type, "member": name, "kind": "constant", "lua": field_type, "library": library,
                "generated": True}
        expected = constant.get("type", "")
        if not field_type:
            record(dict(base, category="missing_field"), ["missing_field"])
        elif type_set(field_type) == type_set(expected):
            counts["constants_matching_class_index"] = counts.get("constants_matching_class_index", 0) + 1
        else:
            record(dict(base, category="provenance_mismatch", expected=expected, cpp=constant.get("cpp", "")),
                   ["provenance_mismatch"])


def library_settings():
    """Per-library header roots and known-bug files from the registry (plan 6.6)."""
    settings = {}
    for config in sdk_headers.library_registry(PROJECT_ROOT):
        known_bugs = generate_definitions.resolve_catalog_path(config.luals_known_bugs) if config.luals_known_bugs else None
        settings[config.name] = {
            "mode": config.mode,
            "header_root": config.header_root,
            "known_bugs": known_bugs.relative_to(PROJECT_ROOT).as_posix() if known_bugs and known_bugs.exists() else KNOWN_BUGS_PATH.relative_to(PROJECT_ROOT).as_posix(),
        }
    return settings


def load_known_bugs(settings):
    paths = [KNOWN_BUGS_PATH]
    for entry in settings.values():
        path = PROJECT_ROOT / entry["known_bugs"]
        if path not in paths and path.exists():
            paths.append(path)
    known_bugs = {}
    for path in paths:
        for item in json.loads(path.read_text(encoding="utf-8"))["members"]:
            known_bugs[(item.get("class") or "metatable:" + item["metatable"], item["member"])] = item["reason"]
    return known_bugs


def build_report():
    inventory = json.loads(INVENTORY_PATH.read_text(encoding="utf-8"))
    metadata = json.loads(METADATA_PATH.read_text(encoding="utf-8"))
    global_enums, nested_enums = generate_definitions.parse_enums()
    lua_enums = set(global_enums) | {field for fields in nested_enums.values() for field in fields}
    headers = build_header_index()
    callbacks, evidence = load_binding_sources()
    mapper = TypeMapper(inventory, evidence, headers, lua_enums)
    for entry in inventory["classes"]:
        if entry.get("kind") == "template_instance" and container_contracts.family(entry.get("template", "")):
            for spelling in container_contracts.cpp_spellings(entry["template"], entry["template_args"]):
                mapper.cpp_to_lua[TypeMapper.key(spelling)] = entry["lua_type"]
    fields = lua_field_types()

    entries = []
    counts = {}
    settings = library_settings()
    known_bugs = load_known_bugs(settings)

    def record(entry, categories):
        owners = [entry["class"]]
        if entry.get("metatable"):
            owners.append("metatable:" + entry["metatable"])
        reason = next((
            known_bugs[key] for owner in owners for key in ((owner, entry["member"]), (owner, "*"))
            if key in known_bugs
        ), None)
        if reason:
            entry = dict(entry, category="known_binding_bug", reason=reason, audited_categories=categories)
            if "issues" in entry:
                entry["audited_issues"] = entry.pop("issues")
            categories = ["known_binding_bug"]
        for category in categories:
            counts[category] = counts.get(category, 0) + 1
        entries.append(entry)

    for binding in sorted(inventory["classes"], key=lambda item: item["lua_type"]):
        lua_type = binding["lua_type"]
        # Container instances (Lektor<Character>) use their generic class.
        class_fields = fields.get(lua_type) or fields.get(lua_type.split("<")[0], {})
        if binding.get("generated"):
            audit_generated(binding, class_fields, fields.get(lua_type + "Statics", {}), record, counts)
            continue
        binding_cpp = None
        for method in binding.get("methods", []):
            body = callback_body(callbacks, method["callback"], binding["binding"])
            binding_cpp = binding_cpp or (instance_type(body) if body else None)
        header_class = headers.resolve_class(re.sub(r"<.*$", "", binding_cpp)) if binding_cpp else None
        if not header_class:
            for candidate in (lua_type.replace(".", "::"), lua_type.replace("_", "::")):
                header_class = headers.resolve_class(candidate)
                if header_class:
                    break
        binding_cpp = binding_cpp or header_class or lua_type.replace(".", "::")

        for method in binding.get("methods", []):
            name = method["name"]
            # Direct-dispatch helpers remain in the runtime inventory but are
            # intentionally hidden from the generated public LuaLS surface.
            if name.startswith("_NV_"):
                continue
            # A static registered only on the class table is declared on <Type>Statics.
            lookup = fields.get(lua_type + "Statics", {}) if method.get("class_table_only") else class_fields
            field_type = lookup.get(name, "")
            base = {"class": lua_type, "member": name, "kind": "method", "lua": field_type}
            if binding.get("kind") == "template_instance":
                base["metatable"] = binding.get("metatable")
            counts["methods"] = counts.get("methods", 0) + 1
            if not field_type:
                record(dict(base, category="missing_field"), ["missing_field"])
                continue
            parsed_variants = parse_lua_functions(field_type)
            parsed = parsed_variants[0] if parsed_variants else None
            nil_only = bool(parsed) and parsed["returns"] == ["nil"]
            if binding.get("kind") == "template_instance":
                element_types = set(binding.get("element_types", {}).values())
                if "any" in element_types or re.search(r"\bany\b", field_type) or nil_only:
                    record(dict(base, category="container_element_untyped",
                                cpp=binding.get("metatable")), ["container_element_untyped"])
                else:
                    counts["container_methods_typed"] = counts.get("container_methods_typed", 0) + 1
                continue
            body = callback_body(callbacks, method["callback"], binding["binding"])
            cls, target = cpp_target(body, name, method.get("static", False), binding_cpp) if body else (binding_cpp, name)
            resolved = headers.resolve_class(re.sub(r"<.*$", "", cls)) or header_class
            decls = headers.find_methods(resolved, target)[1] if resolved else []
            if not decls:
                binding_issues = classify_against_binding([], parsed, method, body, field_type) if (
                    parsed and body
                ) else []
                category = "no_header_declaration"
                if re.search(r"\bany\b", field_type):
                    category = "any_without_header"
                elif nil_only:
                    category = "nil_only_return"
                categories = [category] + sorted({issue["category"] for issue in binding_issues})
                record(dict(base, category=category, cpp=(cls or "") + "::" + target,
                            **({"issues": binding_issues} if binding_issues else {})), categories)
                continue
            result = audit_method(lua_type, method, field_type, decls, mapper, lua_enums)
            parsed = result.get("parsed", parsed)
            issues = classify_against_binding(
                result.get("issues", []), parsed, method, body, field_type
            )
            if not issues:
                counts["methods_matching_header"] = counts.get("methods_matching_header", 0) + 1
                continue
            categories = sorted({issue["category"] for issue in issues})
            record(dict(base, category=categories[0] if len(categories) == 1 else "multiple",
                        issues=issues, header=result["decl"], expected=result["expected"]),
                   categories)

        for prop in binding.get("properties", []):
            name = prop["name"]
            field_type = class_fields.get(name, prop.get("type", "any"))
            counts["properties"] = counts.get("properties", 0) + 1
            base = {"class": lua_type, "member": name, "kind": "property", "lua": field_type}
            member_type = headers.find_member(header_class, name)[1] if header_class else None
            if not member_type:
                # lightuserdata for an unbound pointer is the honest type.
                category = "any_without_header" if re.search(r"\bany\b", field_type) else "no_header_declaration"
                record(dict(base, category=category), [category])
                continue
            expected, nullable = mapper.lua_type(member_type.replace("[]", ""))
            expected = (expected or "?void") + ("|nil" if nullable else "")
            if member_type.endswith("[]"):
                expected = "table"
            category = compare_type(field_type, expected, lua_enums)
            if category is None and "lightuserdata" in type_set(field_type) and expected != "lightuserdata|nil":
                category = "type_mismatch"
            if (
                category == "type_mismatch"
                and prop.get("type_source") != "header"
                # Equal, or a reviewed union that also documents what the
                # setter accepts (reads lightuserdata, assigns MyGUI.Widget).
                and type_set(prop.get("type", "")) <= type_set(field_type)
                and type_set(prop.get("type", ""))
                and not set(field_type.split("|")) <= {"any", "nil"}
            ):
                # The definitions match what the getter pushes; the binding
                # differs from the declaration (DataCategory pushed as its
                # integer value, or a widget pushed as a raw pointer).
                category = binding_difference(field_type)
            if category is None:
                counts["properties_matching_header"] = counts.get("properties_matching_header", 0) + 1
                continue
            record(dict(base, category=category, header=member_type, expected=expected), [category])

    blocking = {
        "type_mismatch", "any_with_header_type", "params_missing",
        "return_count_differs_from_binding", "any_without_header", "nil_only_return",
        "container_element_untyped", "missing_field", "provenance_mismatch", "manual_without_contract",
    }
    summary = dict(sorted(counts.items()))
    summary["blocking_issues"] = sum(
        1 for entry in entries
        if entry["category"] in blocking or any(
            issue["category"] in blocking for issue in entry.get("issues", [])
        )
    )
    return {
        "schema_version": 2,
        "summary": summary,
        "libraries": settings,
        "entries": entries,
    }


def serialize(report):
    return json.dumps(report, indent=2, sort_keys=True) + "\n"


def print_summary(report):
    summary = report["summary"]
    print("LuaLS type audit: {0} blocking issues; {1}/{2} methods and {3}/{4} properties match KenshiLib headers.".format(
        summary["blocking_issues"],
        summary.get("methods_matching_header", 0), summary.get("methods", 0),
        summary.get("properties_matching_header", 0), summary.get("properties", 0),
    ))
    for key, value in summary.items():
        if key not in {"blocking_issues", "methods", "properties", "methods_matching_header", "properties_matching_header"}:
            print("  {0}: {1}".format(key, value))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true", help="Fail if the committed audit is stale.")
    parser.add_argument(
        "--require-correct",
        action="store_true",
        help="Fail when any generated type disagrees with its binding or declaration.",
    )
    args = parser.parse_args()
    report = build_report()
    generated = serialize(report)
    if args.check:
        existing = OUTPUT_PATH.read_text(encoding="utf-8") if OUTPUT_PATH.exists() else ""
        if existing != generated:
            print("LuaLS type audit is stale. Run: python tools/luals/generate_type_audit.py")
            return 1
        print("LuaLS type audit is up to date.")
    else:
        OUTPUT_PATH.write_text(generated, encoding="utf-8", newline="\n")
        print("Generated " + str(OUTPUT_PATH.relative_to(PROJECT_ROOT)))
    print_summary(report)
    if args.require_correct and report["summary"]["blocking_issues"]:
        print("LuaLS types have blocking issues; inspect luals/generated/type_audit.json.")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
