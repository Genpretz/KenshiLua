# generate_bindings_reference.py

"""Generate the markdown references of the Lua bindings, one per binding library.

The Kenshi reference (`docs/BindingsReference.md`) scans the hand-written
sources under `src/Bindings/Kenshi` for field and method bindings, extracts
the C++ class names, header locations, read/write flags, and creates usage
examples. Arguments and results its body matching misses come from the
committed binding inventory (`luals/generated/binding_inventory.json`), the
source of the LuaLS signatures, so regenerate the inventory first. A managed library (a `src/Bindings/<Library>/binding.toml` with
`mode = "managed"`, such as Ogre and MyGUI) is documented from its generated
sources instead: the SDK header from the file banner, signatures from the
provenance lines, properties from the `__getters`/`__setters` registration,
constants from the class-table index, and ignored members from the skip blocks.
Members of a `registerManual_<Class>` companion and of a hand-written class in
the library take their signatures from `// lua:` contract comments, an enum
struct (`MyGUI.Align`) is documented as the functions on its constant table, and
a library's `events.json` beside its binding.toml becomes an Events section. Its
output is the `docs_reference` named in its binding.toml (`docs/OgreReference.md`),
with an optional hand-written overview from `tools/docs/preambles/<output name>`.

Both follow the setMetatableParent links installed at startup (the Kenshi
registry and each managed `Register.cpp`) to list parent classes and inherited
members, and link to the reference that documents a class from another
library.

Usage:
    python tools/docs/generate_bindings_reference.py
"""

import json
import os
import re
import pathlib
import sys

PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(PROJECT_ROOT / "tools" / "luals"))
from sdk_headers import local_lua_argument_readers
from generate_binding_inventory import infer_return_contract

BINDINGS_DIR = PROJECT_ROOT / "src" / "Bindings"
HEADERS_DIR = PROJECT_ROOT / "extern" / "KenshiLib" / "Include" / "kenshi"
REGISTER_BINDINGS_PATH = PROJECT_ROOT / "src" / "Lua" / "RegisterBindings.cpp"
MODELS_DIR = PROJECT_ROOT / "tools" / "bindings" / "models"
INVENTORY_PATH = PROJECT_ROOT / "luals" / "generated" / "binding_inventory.json"
PREAMBLES_DIR = PROJECT_ROOT / "tools" / "docs" / "preambles"
DOCS_DIR = PROJECT_ROOT / "docs"
DOCS_DIR.mkdir(parents=True, exist_ok=True)

sys.path.insert(0, str(PROJECT_ROOT / "tools" / "luals"))
import sdk_headers  # noqa: E402

KENSHI_REFERENCE = "BindingsReference.md"
REFERENCE_TITLES = {KENSHI_REFERENCE: "Bindings Reference"}

# An enum struct binding (MyGUI.Align) puts its functions on a constant table, with no metatable.
ENUM_STRUCT_MARKER = "// structure: no metatable (enum struct"
GET_METATABLE_NAME = re.compile(r'getMetatableName\(\)\s*\{?\s*return\s*\"([^\"]+)\"')
METATABLE_ARGUMENT = r'\s*(\w+Binding::getMetatableName\s*\(\s*\)|getMetatableName\s*\(\s*\)|"[^"]+")\s*'
SET_METATABLE_PARENT = re.compile(
    r"setMetatableParent\s*\(\s*L\s*," + METATABLE_ARGUMENT + "," + METATABLE_ARGUMENT + r"\)"
)

def strip_cpp_comments(text: str) -> str:
    """Strip C/C++ comments from text while preserving line structure."""
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.DOTALL)
    text = re.sub(r"//.*", "", text)
    return text

def defines_class_or_struct(text: str, target_name: str) -> bool:
    """Check if stripped C++ text contains a full definition of class or struct target_name (not a forward decl or enum)."""
    pattern = re.compile(
        r"(?:template\s*<[^>]*>\s*)?(?<!\benum\s)(?<!\benum\s\s)\b(?:class|struct)\s+(?:[A-Za-z_]\w*\s+)*"
        + re.escape(target_name)
        + r"(?:\s+final)?\s*(?::\s*[^{;]+)?\{",
        re.MULTILINE
    )
    return bool(pattern.search(text))

_HEADERS_CACHE = None
_REGISTERED_ENUM_TYPES_CACHE = None

# Some SDK fields store a set of enum flags in an integer rather than one enum
# value. Preserve that distinction in the generated Lua type description.
FIELD_TYPE_OVERRIDES = {
    ("Bounty", "crimes"): "integer (CrimeEnum bitmask)",
}

def get_headers_cache():
    global _HEADERS_CACHE
    if _HEADERS_CACHE is None:
        _HEADERS_CACHE = []
        if HEADERS_DIR.is_dir():
            for root, _, files in os.walk(HEADERS_DIR):
                for f in files:
                    if f.endswith(('.h', '.hpp')):
                        path = pathlib.Path(root) / f
                        try:
                            raw = path.read_text(encoding='utf-8', errors='ignore')
                            stripped = strip_cpp_comments(raw)
                            rel_path = os.path.relpath(path, PROJECT_ROOT).replace('\\', '/')
                            _HEADERS_CACHE.append((rel_path, stripped, f, raw))
                        except Exception:
                            continue
    return _HEADERS_CACHE

def get_registered_enum_types():
    """Return C++ enum types whose values are registered with Lua."""
    global _REGISTERED_ENUM_TYPES_CACHE
    if _REGISTERED_ENUM_TYPES_CACHE is None:
        enum_types = set()
        for path in BINDINGS_DIR.rglob('*EnumBinding.cpp'):
            content = path.read_text(encoding='utf-8', errors='ignore')
            for match in re.finditer(
                r'\bsetEnum\s*\(\s*L\s*,\s*"[^"]+"\s*,\s*([\w:]+)::\w+\s*\)',
                content,
            ):
                enum_types.add(match.group(1))
        _REGISTERED_ENUM_TYPES_CACHE = enum_types
    return _REGISTERED_ENUM_TYPES_CACHE

def header_matches_class(header_rel: str, class_name: str) -> bool:
    """Check if header_rel (e.g. kenshi/Building/FarmBuilding.h) defines class_name or its outer class."""
    full_path = PROJECT_ROOT / "extern" / "KenshiLib" / "Include" / header_rel
    if not full_path.is_file():
        full_path = PROJECT_ROOT / header_rel
    if not full_path.is_file():
        return False
    try:
        raw = full_path.read_text(encoding='utf-8', errors='ignore')
        stripped = strip_cpp_comments(raw)
    except Exception:
        return False

    if defines_class_or_struct(stripped, class_name):
        return True

    if "_" in class_name or "::" in class_name:
        parts = class_name.replace("::", "_").split("_")
        outer = parts[0]
        inner = parts[-1]
        if defines_class_or_struct(stripped, outer) and (defines_class_or_struct(stripped, inner) or defines_class_or_struct(stripped, f"{outer}::{inner}")):
            return True
        if defines_class_or_struct(stripped, outer):
            return True
    return False

def find_header_for_class(class_name: str) -> str:
    """Return relative path (extern/KenshiLib/Include/...) to the header declaring the given class/struct, or '???' if not found."""
    cache = get_headers_cache()

    # 1. Exact class/struct definition match
    exact_filename = f"{class_name}.h"
    for rel_path, stripped, fname, *_ in cache:
        if fname.lower() == exact_filename.lower():
            if defines_class_or_struct(stripped, class_name):
                return rel_path

    for rel_path, stripped, _, *_ in cache:
        if defines_class_or_struct(stripped, class_name):
            return rel_path

    # 2. Nested class resolution (e.g. FarmBuilding_Plant, Character_CarryMsg, CombatClass_AttackSlotManager_SlotData)
    candidates = []
    if "::" in class_name:
        parts = class_name.split("::")
        for i in range(1, len(parts)):
            outer = parts[i - 1]
            inner = parts[-1]
            candidates.append((outer, inner))
    if "_" in class_name:
        parts = class_name.split("_")
        for i in range(1, len(parts)):
            outer = "_".join(parts[:i])
            inner = "_".join(parts[i:])
            candidates.append((outer, inner))
            candidates.append((parts[0], parts[-1]))

    for outer, inner in candidates:
        outer_filename = f"{outer}.h"
        for rel_path, stripped, fname, *_ in cache:
            if fname.lower() == outer_filename.lower():
                if defines_class_or_struct(stripped, outer) and (defines_class_or_struct(stripped, inner) or defines_class_or_struct(stripped, f"{outer}::{inner}")):
                    return rel_path
        for rel_path, stripped, _, *_ in cache:
            if defines_class_or_struct(stripped, outer) and (defines_class_or_struct(stripped, inner) or defines_class_or_struct(stripped, f"{outer}::{inner}")):
                return rel_path

    for outer, inner in candidates:
        outer_filename = f"{outer}.h"
        for rel_path, stripped, fname, *_ in cache:
            if fname.lower() == outer_filename.lower() and defines_class_or_struct(stripped, outer):
                return rel_path

    for outer, inner in candidates:
        for rel_path, stripped, _, *_ in cache:
            if defines_class_or_struct(stripped, inner):
                return rel_path

    return "???"

def find_function_body(content, marker):
    """Find function body enclosed in braces starting from marker."""
    idx = 0
    while True:
        idx = content.find(marker, idx)
        if idx == -1:
            return ""
        # Check that it's not a substring of a longer identifier
        end_idx = idx + len(marker)
        if end_idx < len(content) and (content[end_idx].isalnum() or content[end_idx] == '_'):
            idx = end_idx
            continue
        if idx > 0 and (content[idx-1].isalnum() or content[idx-1] == '_'):
            idx = end_idx
            continue
        break
        
    brace_start = content.find('{', idx)
    if brace_start == -1:
        return ""
    brace_count = 1
    i = brace_start + 1
    while i < len(content) and brace_count > 0:
        if content[i] == '{':
            brace_count += 1
        elif content[i] == '}':
            brace_count -= 1
        i += 1
    return content[brace_start:i]

def extract_args_from_body(body: str, instance_type=None):
    """Extract argument names and types from a C++ function body by analyzing stack index checks.
    Returns list of dicts: [{'name': 'var', 'type': 'type'}] in stack order.
    """
    indexed = extract_indexed_args(body, instance_type)
    return [indexed[index] for index in sorted(indexed)]


def extract_indexed_args(body: str, instance_type=None):
    """The arguments extract_args_from_body finds, keyed by literal stack index (2 and up)."""
    if not body:
        return {}
    indices = {}

    def record(idx, name, arg_type, priority):
        if idx < 2:
            return
        current = indices.get(idx)
        if current is None or priority > current["priority"]:
            indices[idx] = {
                "name": name,
                "type": arg_type,
                "priority": priority,
            }

    def lua_type(raw_type):
        normalized = raw_type.lower()
        return {
            "integer": "integer",
            "number": "number",
            "string": "string",
            "boolean": "boolean",
            "userdata": "userdata",
        }.get(normalized, normalized)
    
    # Vector and quaternion helpers write the checked argument into a local.
    for m in re.finditer(
        r"\b(?:read|check)(Vector[234]|Quaternion)\s*\(\s*L\s*,\s*(\d+)\s*,\s*(\w+)\s*\)",
        body,
    ):
        type_name = m.group(1)
        idx = int(m.group(2))
        var = m.group(3)
        record(idx, var, type_name, 4)

    # Pattern B: typed object checks assigned to a local variable.
    for m in re.finditer(
        r"\b([\w_]+)\s*=\s*[^;]*?\b(?:checkObject|testObject|checkWidget|readOgreValueCompat|readOgreObjectCompat)\s*<\s*([\w:*&,\s<>]+)\s*>\s*\(\s*L\s*,\s*(\d+)",
        body,
    ):
        var = m.group(1)
        arg_type = m.group(2).strip()
        idx = int(m.group(3))
        record(idx, var, arg_type, 4)

    # MyGUI widget arguments use a polymorphic converter rather than checkObject.
    for m in re.finditer(
        r"\b([\w_]+)\s*=\s*[^;]*?\bMyGUIBindings::toWidget\s*\(\s*L\s*,\s*(\d+)",
        body,
    ):
        record(int(m.group(2)), m.group(1), "MyGUI::Widget", 4)

    # Pattern C: enum values read from Lua integers. Lua represents these as
    # numbers at runtime, but the C++ declaration identifies the enum table
    # callers should use.
    enum_types = get_registered_enum_types()
    for m in re.finditer(
        r"\b([\w:]+)\s+([\w_]+)\s*=\s*\(\s*([\w:]+)\s*\)\s*luaL_checkinteger\s*\(\s*L\s*,\s*(\d+)",
        body,
    ):
        declared_type = m.group(1)
        cast_type = m.group(3)
        if declared_type in enum_types and cast_type == declared_type:
            record(int(m.group(4)), m.group(2), declared_type, 5)

    # Pattern D: Lua scalar conversion/check helpers assigned to a local variable.
    for m in re.finditer(
        r"\b([\w_]+)\s*=\s*[^;]*?\blua[lL]?_(?:check|to|opt)(\w+)\s*\(\s*L\s*,\s*(\d+)",
        body,
    ):
        var = m.group(1)
        arg_type = lua_type(m.group(2))
        idx = int(m.group(3))
        record(idx, var, arg_type, 3)

    # Pattern E: dedicated hand conversion assigned to a local variable.
    for m in re.finditer(
        r"\b([\w_]+)\s*=\s*[^;]*?\b[Hh]andBinding::read\s*\(\s*L\s*,\s*(\d+)",
        body,
    ):
        record(int(m.group(2)), m.group(1), "hand", 4)

    # Pattern F: container/value Binding::getInstance helpers. Their concrete type is not
    # reliably recoverable from an auto declaration, but the Lua argument is userdata.
    for m in re.finditer(
        r"\b([\w_]+)\s*=\s*[^;]*?\b[\w:]+Binding::(?:getInstance|get)\s*\(\s*L\s*,\s*(\d+)",
        body,
    ):
        record(int(m.group(2)), m.group(1), "userdata", 2)

    # Pattern G: unassigned helper calls still establish an argument position.
    for m in re.finditer(
        r"\b(?:checkObject|testObject|checkWidget|readOgreValueCompat|readOgreObjectCompat)\s*<\s*([\w:*&,\s<>]+)\s*>\s*\(\s*L\s*,\s*(\d+)",
        body,
    ):
        idx = int(m.group(2))
        record(idx, f"arg{idx - 1}", m.group(1).strip(), 1)

    for m in re.finditer(
        r"\blua[lL]?_(?:check|to|opt)(\w+)\s*\(\s*L\s*,\s*(\d+)",
        body,
    ):
        idx = int(m.group(2))
        record(idx, f"arg{idx - 1}", lua_type(m.group(1)), 1)

    for m in re.finditer(r"\b[Hh]andBinding::read\s*\(\s*L\s*,\s*(\d+)", body):
        idx = int(m.group(1))
        record(idx, f"arg{idx - 1}", "hand", 1)

    if instance_type:
        for m in re.finditer(r"\b(\w+)\s*=\s*getInstance\s*\(\s*L\s*,\s*(\d+)\s*\)", body):
            record(int(m.group(2)), m.group(1), instance_type, 1)

    return {idx: {"name": value["name"], "type": value["type"]} for idx, value in indices.items()}

def widget_type(decl_type: str) -> str:
    """Name the MyGUI type in a C++ declaration, such as 'MyGUI::ScrollView' for
    'MyGUI::ScrollView*'. pushWidget gives Lua the widget's runtime type, so the
    declared type is the documented minimum; 'MyGUI::Widget' when it is unknown."""
    m = re.search(r"\bMyGUI::\w+", decl_type or "")
    return m.group(0) if m else "MyGUI::Widget"

def find_member_type(header_rel: str, class_name: str, member: str) -> str:
    """Return the declared C++ type of a data member of class_name, or '' when the
    header does not declare it in that class (an inherited member, for example)."""
    if not header_rel or header_rel == "???":
        return ""
    path = PROJECT_ROOT / header_rel
    if not path.is_file():
        return ""
    try:
        text = strip_cpp_comments(path.read_text(encoding='utf-8', errors='ignore'))
    except Exception:
        return ""
    body = extract_class_body(text, class_name)
    m = re.search(
        r"^[^\S\r\n]*(?:(?:public|protected|private)\s*:)?[^\S\r\n]*(.+?)\b"
        + re.escape(member)
        + r"[^\S\r\n]*(?:\[[^\]]*\])?[^\S\r\n]*;",
        body,
        re.MULTILINE
    )
    return m.group(1).strip() if m else ""

def extract_return_type_from_body(body: str, instance_type=None) -> str:
    """Extract returned type from a C++ function body by analyzing return/push statements."""
    if not body:
        return "void"

    if re.search(r"\breturn\s+(?:[2-9]|[1-9]\d+)\s*;", body):
        _, _, _, slots, _ = infer_return_contract(body)
        scalar_types = {"boolean", "integer", "number", "string", "nil"}
        if slots and all(scalar_types.issuperset(slot) for slot in slots):
            return ", ".join("|".join(slot) for slot in slots)

    # Widgets: return MyGUIBindings::pushWidget(L, result), typed by the local's declaration.
    m = re.search(r"return\s+(?:MyGUIBindings::)?pushWidget\s*\(\s*L\s*,\s*([^;]+?)\s*\)\s*;", body)
    if m:
        expr = m.group(1)
        decl = None
        if re.match(r"^\w+$", expr):
            decl = re.search(r"([\w:<>]+)\s*\*\s*" + re.escape(expr) + r"\s*=", body)
        return widget_type(decl.group(1) if decl else "")

    m = re.search(r"return\s+push(?:Object(?:T)?|Value)\s*<\s*([\w:*&,\s<>]+)\s*>\s*\(", body)
    if m:
        return m.group(1).strip()
        
    if re.search(r"return\s+[Hh]andBinding::push\s*\(", body) or re.search(r"[Hh]andBinding::push\s*\(.*?\);\s*return\s+\d+", body):
        return "hand"
    
    # Check for pattern: hand result = ...; return HandBinding::push(L, result);
    if re.search(r"\bhand\s+\w+\s*=\s*[^;]+;\s*return\s+[Hh]andBinding::push\s*\(", body):
        return "hand"
        
    m = re.search(r"push(?:Object(?:T)?|Value)\s*<\s*([\w:*&,\s<>]+)\s*>\s*\(.*?\);\s*return\s+\d+", body)
    if m:
        return m.group(1).strip()
        
    if re.search(r"pushVector2\s*\(", body):
        return "Vector2"
    if re.search(r"pushVector3\s*\(", body):
        return "Vector3"
    if re.search(r"pushVector4\s*\(", body):
        return "Vector4"
    if re.search(r"pushQuaternion\s*\(", body):
        return "Quaternion"

    if re.search(r"\bMyGUIBindings::pushWidget\s*\(", body):
        return "MyGUI::Widget"
        
    pushes = set()
    for m in re.finditer(r"lua_push(\w+)\s*\(", body):
        ptype = m.group(1).lower()
        if ptype != "nil":
            if ptype == "integer":
                pushes.add("integer")
            elif ptype == "number":
                pushes.add("number")
            elif ptype == "boolean":
                pushes.add("boolean")
            elif ptype == "string":
                pushes.add("string")
            elif ptype == "lightuserdata":
                var_match = re.search(r"lua_pushlightuserdata\s*\(\s*L\s*,\s*([^)]+)\)", body)
                if var_match:
                    var_name = var_match.group(1).strip()
                    decl_match = re.search(r"\b([\w_:]+)\s*\*\s+" + re.escape(var_name) + r"\b", body)
                    if decl_match:
                        pushes.add(decl_match.group(1).strip() + "*")
                    else:
                        pushes.add("lightuserdata")
                else:
                    pushes.add("lightuserdata")
                    
    if "lightuserdata" in pushes and len(pushes) > 1:
        pushes.remove("lightuserdata")
        
    if pushes:
        return "|".join(sorted(list(pushes)))

    if instance_type and re.search(
        r"\blua_(?:pushvalue|settop)\s*\(\s*L\s*,\s*1\s*\)\s*;\s*return\s+1\s*;",
        body,
    ):
        return instance_type
        
    if "return 0;" in body and not pushes:
        return "void"
        
    return "void"

def extract_class_body(header_text: str, target_class: str) -> str:
    """Extract the definition body {...} of target_class from stripped header text."""
    names_to_try = [target_class]
    if '::' in target_class:
        names_to_try.append(target_class.split('::')[-1])
    if '_' in target_class:
        names_to_try.append(target_class.split('_')[-1])
        
    for name in names_to_try:
        pattern = re.compile(
            r'(?:template\s*<[^>]*>\s*)?(?<!\benum\s)(?<!\benum\s\s)\b(?:class|struct)\s+(?:[A-Za-z_]\w*\s+)*'
            + re.escape(name)
            + r'(?:\s+final)?\s*(?::\s*[^{;]+)?\{',
            re.MULTILINE
        )
        for m in pattern.finditer(header_text):
            brace_start = m.end() - 1
            brace_count = 1
            i = brace_start + 1
            while i < len(header_text) and brace_count > 0:
                if header_text[i] == '{':
                    brace_count += 1
                elif header_text[i] == '}':
                    brace_count -= 1
                i += 1
            if brace_count == 0:
                return header_text[brace_start:i]
    return header_text

def clean_type(t: str) -> str:
    t = re.sub(r'^(?:public|protected|private)\s*:\s*', '', t.strip())
    t = re.sub(r'\b(?:virtual|static|inline|explicit)\b', '', t)
    t = re.sub(r'\s+', ' ', t).strip()
    t = re.sub(r'\bconst\s+', '', t)
    t = t.rstrip('&').rstrip('*').strip()
    type_map = {
        'std::string': 'string',
        'string': 'string',
        'int': 'integer',
        'unsigned int': 'integer',
        'unsigned __int64': 'integer',
        'size_t': 'integer',
        'short': 'integer',
        'float': 'number',
        'double': 'number',
        'bool': 'boolean',
        'Ogre::Vector2': 'Vector2',
        'Vector2': 'Vector2',
        'Ogre::Vector3': 'Vector3',
        'Vector3': 'Vector3',
        'Ogre::Vector4': 'Vector4',
        'Vector4': 'Vector4',
        'Ogre::Quaternion': 'Quaternion',
        'Quaternion': 'Quaternion',
        'hand': 'hand',
        'iVector2': 'iVector2',
    }
    return type_map.get(t, t)

def strip_nested_classes(body: str) -> str:
    """Remove nested class and struct bodies from an extracted class body."""
    pattern = re.compile(r'\b(?:class|struct)\s+(?:[A-Za-z_]\w*\s+)*([A-Za-z_]\w*)\s*(?::\s*[^{;]+)?\{')
    while True:
        m = pattern.search(body)
        if not m:
            break
        brace_start = m.end() - 1
        brace_count = 1
        i = brace_start + 1
        while i < len(body) and brace_count > 0:
            if body[i] == '{': brace_count += 1
            elif body[i] == '}': brace_count -= 1
            i += 1
        while i < len(body) and body[i] in ' ;\t\r\n':
            if body[i] == ';':
                i += 1
                break
            i += 1
        body = body[:m.start()] + ' ' + body[i:]
    return body

def extract_header_methods_for_class(header_rel: str, target_class: str):
    if not header_rel or header_rel == "???":
        return {}
    full_path = PROJECT_ROOT / header_rel
    if not full_path.is_file():
        full_path = PROJECT_ROOT / "extern" / "KenshiLib" / "Include" / header_rel
    if not full_path.is_file():
        return {}
    
    try:
        text = full_path.read_text(encoding='utf-8', errors='ignore')
    except Exception:
        return {}
        
    text = strip_cpp_comments(text)
    class_body = extract_class_body(text, target_class)
    class_body = strip_nested_classes(class_body)
    
    methods = {}
    pattern = re.compile(
        r'^[^\S\r\n]*(?:(?:public|protected|private)\s*:\s*)?(?:virtual[^\S\r\n]+)?(?:static[^\S\r\n]+)?([\w:<>*&]+(?:[^\S\r\n]+[\w:<>*&]+)*)[^\S\r\n]+([~a-zA-Z_]\w*)\s*\(([^)]*)\)\s*(?:const)?\s*(?:=\s*0)?\s*;',
        re.MULTILINE
    )
    for m in pattern.finditer(class_body):
        ret_type = m.group(1).strip()
        method_name = m.group(2).strip()
        args_raw = m.group(3).strip()
        
        if method_name.startswith('~') or method_name in ('_CONSTRUCTOR', '_DESTRUCTOR') or method_name == target_class or '_NV_' in method_name:
            continue
            
        args = []
        if args_raw and args_raw != 'void':
            raw_parts = []
            curr = []
            t_depth = 0
            for c in args_raw:
                if c == '<': t_depth += 1
                elif c == '>': t_depth -= 1
                elif c == ',' and t_depth == 0:
                    raw_parts.append("".join(curr).strip())
                    curr = []
                    continue
                curr.append(c)
            if curr:
                raw_parts.append("".join(curr).strip())
                
            for p in raw_parts:
                p = p.split('=')[0].strip()
                parts = p.split()
                if len(parts) >= 2:
                    arg_name = parts[-1].lstrip('*').lstrip('&')
                    arg_type = clean_type(" ".join(parts[:-1]))
                    args.append({'name': arg_name, 'type': arg_type})
                elif len(parts) == 1:
                    args.append({'name': 'arg', 'type': clean_type(parts[0])})
                    
        clean_ret = clean_type(ret_type)
        if method_name not in methods:
            methods[method_name] = []
        methods[method_name].append({'args': args, 'ret_type': clean_ret})
    return methods

_inventory_signatures = None


def inventory_signature(metatable, lua_name):
    """The committed binding inventory's signature for a method, which the LuaLS definitions also use."""
    global _inventory_signatures
    if _inventory_signatures is None:
        _inventory_signatures = {}
        if INVENTORY_PATH.exists():
            inventory = json.loads(INVENTORY_PATH.read_text(encoding="utf-8"))
            for entry in inventory.get("classes", []):
                for method in entry.get("methods", []):
                    if method.get("signature"):
                        _inventory_signatures.setdefault((entry["metatable"], method["name"]), method["signature"])
    return _inventory_signatures.get((metatable, lua_name))


OGRE_TABLE_TYPES = ("Vector2", "Vector3", "Vector4", "Quaternion", "ColourValue")


def reference_type(lua_type: str) -> str:
    """An inventory type in this reference's spelling: Ogre.Ray|nil becomes Ogre::Ray, Ogre.Vector3 Vector3."""
    parts = [part for part in lua_type.split("|") if part != "nil"] or ["nil"]
    spelled = []
    for part in parts:
        match = re.match(r"^(Ogre|MyGUI)\.(\w+)$", part)
        if match and match.group(1) == "Ogre" and match.group(2) in OGRE_TABLE_TYPES:
            part = match.group(2)
        elif match:
            part = match.group(1) + "::" + match.group(2)
        spelled.append(part)
    return "|".join(spelled)


def merge_inventory_signature(signature, indexed_args, args, ret_type, is_static, header_overloads=()):
    """Fill the arguments and result that body matching missed from the binding inventory.

    Body matching sees only literal stack slots and the readers it knows, so it misses
    arguments of statics that choose their first slot at runtime, readers such as container
    getInstance templates, and results built by helpers. The arguments it did find keep their
    spelling here (Vector3, enum names); the rest come from the inventory, with the SDK
    declaration naming a slot the inventory only knows as a table.
    """
    if not signature or len(signature.get("overloads") or []) > 1:
        return args, ret_type
    params = signature.get("params", [])
    if len(params) > len(args):
        first = 1 if is_static or signature.get("no_self") else 2
        header_args = header_overloads[0]["args"] if len(header_overloads) == 1 else []
        if len(header_args) != len(params):
            header_args = []
        merged = []
        for position, param in enumerate(params):
            if first + position in indexed_args:
                merged.append(dict(indexed_args[first + position]))
                continue
            arg_type = reference_type(param["type"])
            if arg_type in ("table", "any") and header_args:
                arg_type = header_args[position]["type"]
            merged.append({"name": param["name"], "type": arg_type})
        args = merged
    returns = signature.get("returns") or []
    values = signature.get("return_values") or []
    if values and ret_type == "void":
        ret_type = ", ".join(reference_type(value) for value in values)
    elif returns and (ret_type == "void" or any(item.startswith("{") for item in returns)):
        # A record ({ first: boolean, ... }) reads to body matching as its field pushes.
        ret_type = "|".join(reference_type(item) for item in returns)
    return args, ret_type


def apply_header_enum_types(args, ret_type, header_overloads):
    """Use an unambiguous SDK signature to label integer-backed Lua enums."""
    if len(header_overloads) != 1:
        return args, ret_type

    header_signature = header_overloads[0]
    header_args = header_signature['args']
    enum_types = get_registered_enum_types()

    if len(args) == len(header_args):
        args = [dict(arg) for arg in args]
        for index, header_arg in enumerate(header_args):
            if header_arg['type'] in enum_types and args[index]['type'] == 'integer':
                args[index]['type'] = header_arg['type']
    elif not args and header_args and all(arg['type'] in enum_types for arg in header_args):
        # Static wrappers sometimes choose stack index 1 or 2 at runtime, which
        # prevents numeric-index extraction even though the SDK signature is clear.
        args = [dict(arg) for arg in header_args]

    header_ret_type = header_signature['ret_type']
    if ret_type == 'integer' and header_ret_type in enum_types:
        ret_type = header_ret_type

    return args, ret_type

def extract_overloads_from_body(body: str):
    """Extract multiple overload signatures from a method body with branching logic.
    
    Detects branching patterns:
    - lua_gettop(L) >= N  (argument count dispatch)
    - lua_isstring(L, N)  (type dispatch)
    - testObject<T>(L, N, ...) (type dispatch)
    
    Returns a list of overload dicts: [{'args': [...], 'ret_type': str}]
    If no branching is detected, returns an empty list (caller should use flat extraction).
    """
    if not body:
        return []
    
    # Check for branching patterns that indicate overloads
    has_gettop_branch = bool(re.search(r'lua_gettop\s*\(\s*L\s*\)\s*>=\s*\d+', body))
    has_type_branch = bool(re.search(r'(?:testObject\s*<|lua_isstring\s*\(\s*L)', body))
    
    if not has_gettop_branch and not has_type_branch:
        return []
    
    overloads = []
    
    # Strategy: find top-level if/else if/else blocks in the body and extract
    # args + return type from each branch independently.
    # We look for the pattern: if (...) { ... } else if (...) { ... } else { ... }
    # at the top level of the function body (depth 1 relative to function braces).
    
    # Find top-level branching blocks
    # We need to track brace depth. The body starts with '{' at position 0.
    branch_blocks = []
    
    # Search for if/else if/else patterns. We parse the body text to find
    # top-level (depth=1 relative to body) if-statements with overload dispatch conditions.
    inner = body[1:-1] if len(body) > 2 else body  # strip outer braces
    
    # Pattern: find if-blocks that contain overload dispatch conditions
    # We'll use a simpler approach: split by the top-level if/else structure
    
    # Find all top-level if/else-if conditions and their bodies
    pos = 0
    depth = 0
    blocks = []
    current_condition = None
    current_body_start = None
    
    while pos < len(inner):
        c = inner[pos]
        if c == '{':
            if depth == 0 and current_condition is not None:
                current_body_start = pos
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0 and current_body_start is not None:
                block_body = inner[current_body_start:pos+1]
                blocks.append((current_condition, block_body))
                current_condition = None
                current_body_start = None
                # Check for else if / else after this block
                rest = inner[pos+1:].lstrip()
                if rest.startswith('else'):
                    after_else = rest[4:].lstrip()
                    if after_else.startswith('if'):
                        # else if - find condition
                        cond_start = rest.find('if') + 2
                        actual_start = pos + 1 + (len(inner[pos+1:]) - len(rest)) + cond_start
                        # Find the condition in parentheses
                        paren_start = inner.find('(', actual_start)
                        if paren_start >= 0:
                            paren_depth = 0
                            paren_end = paren_start
                            for pi in range(paren_start, len(inner)):
                                if inner[pi] == '(':
                                    paren_depth += 1
                                elif inner[pi] == ')':
                                    paren_depth -= 1
                                    if paren_depth == 0:
                                        paren_end = pi
                                        break
                            current_condition = inner[paren_start+1:paren_end]
                            pos = paren_end + 1
                            continue
                    else:
                        # plain else block
                        current_condition = "else"
                        brace_pos = inner.find('{', pos + 1 + (len(inner[pos+1:]) - len(rest)) + 4)
                        if brace_pos >= 0:
                            pos = brace_pos
                            continue
        elif depth == 0 and current_condition is None:
            # Look for 'if' keyword at depth 0
            if inner[pos:pos+2] == 'if' and (pos == 0 or not inner[pos-1].isalnum()):
                # Check this is an overload-dispatch if
                paren_start = inner.find('(', pos + 2)
                if paren_start >= 0:
                    paren_depth = 0
                    paren_end = paren_start
                    for pi in range(paren_start, len(inner)):
                        if inner[pi] == '(':
                            paren_depth += 1
                        elif inner[pi] == ')':
                            paren_depth -= 1
                            if paren_depth == 0:
                                paren_end = pi
                                break
                    cond = inner[paren_start+1:paren_end]
                    # Only capture branches related to overload dispatch
                    if re.search(r'lua_gettop|testObject|lua_isstring|lua_isuserdata', cond):
                        current_condition = cond
                        pos = paren_end + 1
                        continue
        pos += 1
    
    if not blocks:
        return []
    
    # Now extract args and return type from each branch body
    for condition, block_body in blocks:
        branch_args = extract_args_from_body(block_body)
        branch_ret = extract_return_type_from_body(block_body)
        if branch_args or branch_ret != "void":
            overloads.append({'args': branch_args, 'ret_type': branch_ret})
    
    # If we only found one branch, also check the rest of the body for a fallback/else path
    if len(overloads) == 1 and len(blocks) == 1:
        # There might be code after the if-block that handles the other case
        # Extract args from the full body as a fallback but only if different
        full_args = extract_args_from_body(body)
        full_ret = extract_return_type_from_body(body)
        if full_args != overloads[0]['args']:
            overloads.append({'args': full_args, 'ret_type': full_ret})
    
    # Deduplicate overloads with identical args
    seen = []
    unique = []
    for ov in overloads:
        key = tuple((a['name'], a['type']) for a in ov['args']) + (ov['ret_type'],)
        if key not in seen:
            seen.append(key)
            unique.append(ov)
    
    return unique if len(unique) > 1 else []


def parse_binding_file(filepath: pathlib.Path):
    """Parse a single binding cpp file and return a list of tuples (class_name, fields, methods)."""
    content = filepath.read_text(encoding='utf-8', errors='ignore')
    
    class_bindings = re.findall(r"\bvoid\s+(\w+Binding)::registerBinding\b", content)
    if not class_bindings:
        class_name_match = re.search(r"class\s+(\w+)Binding", filepath.name)
        class_name = class_name_match.group(1) if class_name_match else filepath.stem.replace('Binding', '')
        class_bindings = [class_name + "Binding"]

    classes = []
    for cb in class_bindings:
        class_name = cb.replace('Binding', '')
        
        # Resolve header for class_name:
        # Step 1: Check corresponding *Binding.h file for #include ["<](kenshi[/\\][^">]+)[">]
        header = None
        candidate_h_files = [
            filepath.with_suffix('.h'),
            filepath.parent / f"{class_name}Binding.h",
            BINDINGS_DIR / f"{class_name}Binding.h",
        ]
        
        h_file = None
        for cand in candidate_h_files:
            if cand.is_file():
                h_file = cand
                break
        if not h_file:
            matching = list(BINDINGS_DIR.rglob(f"{class_name}Binding.h"))
            if matching:
                h_file = matching[0]

        h_text = ""
        if h_file and h_file.is_file():
            h_text = h_file.read_text(encoding='utf-8', errors='ignore')
            h_includes = re.findall(r'#\s*include\s+["<]((?:kenshi|mygui)[/\\][^">]+)[">]', h_text, re.IGNORECASE)
            if h_includes:
                for inc in h_includes:
                    rel_inc = inc.replace('\\', '/')
                    if header_matches_class(rel_inc, class_name):
                        header = f"extern/KenshiLib/Include/{rel_inc}"
                        break
                if not header:
                    rel_inc = h_includes[0].replace('\\', '/')
                    header = f"extern/KenshiLib/Include/{rel_inc}"

        # Step 2: Check .cpp file for #include ["<](kenshi[/\\][^">]+)[">]
        if not header:
            cpp_includes = re.findall(r'#\s*include\s+["<]((?:kenshi|mygui)[/\\][^">]+)[">]', content, re.IGNORECASE)
            if cpp_includes:
                for inc in cpp_includes:
                    rel_inc = inc.replace('\\', '/')
                    if header_matches_class(rel_inc, class_name):
                        header = f"extern/KenshiLib/Include/{rel_inc}"
                        break
                if not header:
                    for inc in cpp_includes:
                        rel_inc = inc.replace('\\', '/')
                        fname = pathlib.Path(rel_inc).name.lower()
                        if fname == f"{class_name.lower()}.h":
                            header = f"extern/KenshiLib/Include/{rel_inc}"
                            break
                        if "_" in class_name:
                            outer = class_name.split("_")[0]
                            if fname == f"{outer.lower()}.h":
                                header = f"extern/KenshiLib/Include/{rel_inc}"
                                break

        # Step 3: Fallback to find_header_for_class(class_name)
        if not header:
            header = find_header_for_class(class_name)

        # Resolve Metatable Name
        meta_m = GET_METATABLE_NAME.search(h_text)
        if not meta_m:
            meta_m = GET_METATABLE_NAME.search(content)
        metatable = meta_m.group(1) if meta_m else f"KenshiLua.{class_name}"

        # Resolve display name and enclosing class for nested types
        display_name = class_name
        enclosing_class = None

        typedefs = re.findall(r'typedef\s+([^;]+)\s+(\w+);', h_text + '\n' + content)
        get_m = re.search(r'static\s+([A-Za-z0-9_:<>\s]+)\s*\*\s*getInstance\s*\([^)]*\)\s*\{([^}]*)\}', content)
        inst_ret_type = get_m.group(1).strip() if get_m else ''
        inst_body = get_m.group(2) if get_m else ''
        chk_m = re.search(r'checkObject\s*<\s*([^>]+)\s*>', inst_body) if inst_body else None
        chk_type = chk_m.group(1).strip() if chk_m else inst_ret_type

        for src, alias in typedefs:
            src = src.strip()
            if '::' in src and not src.startswith('wraps::') and not src.startswith('MyGUI::'):
                if alias == class_name or alias == chk_type or alias == inst_ret_type:
                    display_name = src
                    break

        if display_name == class_name and '::' in chk_type and not chk_type.startswith('wraps::') and not chk_type.startswith('MyGUI::'):
            display_name = chk_type

        if display_name == class_name and '::' in inst_ret_type and not inst_ret_type.startswith('wraps::') and not inst_ret_type.startswith('MyGUI::'):
            display_name = inst_ret_type

        display_name = display_name.lstrip(':')
        display_name = re.sub(r'<[^>]*>', '', display_name)

        if '::' in display_name:
            enclosing_class = display_name.split('::')[0]
        elif '_' in class_name:
            cache = get_headers_cache()
            if not any(defines_class_or_struct(stripped_hdr, class_name) for _, stripped_hdr, _, _ in cache):
                parts = class_name.split("_")
                for i in range(1, len(parts)):
                    outer = "::".join(parts[:i])
                    inner = "::".join(parts[i:])
                    scoped = f"{outer}::{inner}"
                    for _, stripped_hdr, _, raw_hdr in cache:
                        if re.search(r'\b(?:class|struct)\s+' + re.escape(parts[i-1]) + r'\b', raw_hdr) and re.search(r'\b(?:class|struct)\s+' + re.escape(parts[-1]) + r'\b', raw_hdr):
                            display_name = scoped
                            enclosing_class = parts[0]
                            break
                    if enclosing_class:
                        break

        if enclosing_class:
            enclosing_class = enclosing_class.lstrip(':')
            enclosing_class = re.sub(r'<[^>]*>', '', enclosing_class)
            if enclosing_class == class_name or enclosing_class == display_name:
                enclosing_class = None
        
        index_body = find_function_body(content, cb + "::index")
        newindex_body = find_function_body(content, cb + "::newindex")
        register_body = find_function_body(content, cb + "::registerBinding")
        
        fields = []
        # A getter whose name registerBinding also sets on the class table is a
        # static data member, readable as ClassName.name or instance.name.
        class_table_fields = set(re.findall(r'lua_setfield\s*\(\s*L\s*,\s*-2\s*,\s*"(\w+)"\s*\)', register_body))
        # Support the new getter/setter system
        getters = re.findall(r"\bstatic\s+int\s+" + re.escape(class_name) + r"_get_(\w+)\s*\(\s*lua_State\s*\*\s*\w*\s*\)", content)
        for lua_name in getters:
            marker = f"{class_name}_get_{lua_name}"
            body = find_function_body(content, marker)
            
            member = lua_name
            push_type = "unknown"
            
            if body:
                push_match = re.search(
                    r"(?:lua_push(\w+)|(push(?:Object(?:T)?|Value))(?:\s*<\s*[\w:*&,\s<>]+>\s*)?|(pushVector2)|(pushVector3)|(pushVector4)|(pushQuaternion)|([Hh]andBinding::push)|(pushWidget))\s*\(\s*L\s*,\s*([^;)]+)",
                    body
                )
                if push_match:
                    if push_match.group(1):
                        push_type = push_match.group(1).lower()
                    elif push_match.group(2):
                        template_match = re.search(r"push(?:Object(?:T)?|Value)\s*<\s*([\w:*&,\s<>]+)\s*>", body)
                        push_type = template_match.group(1).strip() if template_match else "object"
                        metatable_literal = re.search(
                            r'push(?:Object(?:T)?|Value)\s*<[^;]+>\s*\(\s*L\s*,[^;]*,\s*"([^"]+)"\s*\)',
                            body,
                        )
                        if metatable_literal:
                            push_type = metatable_literal.group(1)
                    elif push_match.group(3):
                        push_type = "Vector2"
                    elif push_match.group(4):
                        push_type = "Vector3"
                    elif push_match.group(5):
                        push_type = "Vector4"
                    elif push_match.group(6):
                        push_type = "Quaternion"
                    elif push_match.group(7):
                        push_type = "hand"
                        
                    expr = push_match.group(9).strip()
                    member_match = re.search(r"\w+\s*->\s*([\w_]+)", expr)
                    if member_match:
                        member = member_match.group(1)
                    else:
                        body_member_match = re.search(
                            r"\b(?:lua_push\w+|push(?:Object(?:T)?|Value))[^;]*?->\s*([\w_]+)",
                            body,
                        )
                        member = body_member_match.group(1) if body_member_match else expr

                    if push_match.group(8):
                        push_type = widget_type(find_member_type(header, class_name, member))

            if push_type == "unknown" and body:
                widget_match = re.search(
                    r"\bMyGUIBindings::pushWidget\s*\(\s*L\s*,\s*([^;)]+)",
                    body,
                )
                if widget_match:
                    push_type = "MyGUI::Widget"
                    expr = widget_match.group(1).strip()
                    member_match = re.search(r"\w+\s*->\s*([\w_]+)", expr)
                    member = member_match.group(1) if member_match else expr

            if push_type == "unknown" and body:
                unsupported_match = re.search(r"Unsupported type for\s+\w+\s+\(([^)]+)\)", body)
                if unsupported_match:
                    push_type = unsupported_match.group(1).strip()
            
            setter_exists = False
            setter_body = ""
            setter_name = f"{class_name}_set_{lua_name}"
            if setter_name in content:
                setter_body = find_function_body(content, setter_name)
                setter_body_lower = setter_body.lower()
                if "read-only" in setter_body_lower or "read only" in setter_body_lower or "unsupported setter" in setter_body_lower:
                    setter_exists = False
                else:
                    setter_exists = True

            if setter_body:
                enum_cast = re.search(
                    r"->\s*" + re.escape(member) + r"\s*=\s*\(\s*([\w:]+)\s*\)\s*luaL_checkinteger",
                    setter_body,
                )
                if enum_cast and enum_cast.group(1) in get_registered_enum_types():
                    push_type = enum_cast.group(1)

            push_type = FIELD_TYPE_OVERRIDES.get((class_name, lua_name), push_type)
            rw = "RW" if setter_exists else "R"
            fields.append({"lua_name": lua_name, "member": member, "type": push_type, "rw": rw, "class": class_name, "header": header,
                           "static": lua_name in class_table_fields})
            
        # Fallback to the old strcmp system if no fields were found
        if not fields:
            index_body = find_function_body(content, cb + "::index")
            newindex_body = find_function_body(content, cb + "::newindex")
            
            for m in re.finditer(r"if\s*\(\s*strcmp\(key,\s*\"([^\"]+)\"\)\s*==\s*0\s*\)\s*{[^}]*?lua_push(\w+)\(L,\s*([^;]+)\);", index_body, re.DOTALL):
                lua_name = m.group(1)
                push_type = m.group(2).lower()
                expr = m.group(3).strip()
                member_match = re.search(r"[a-zA-Z_]\w*->([\w_]+)", expr)
                member = member_match.group(1) if member_match else expr
                fields.append({"lua_name": lua_name, "member": member, "type": push_type, "rw": "R", "class": class_name, "header": header})
            for m in re.finditer(r"if\s*\(\s*strcmp\(key,\s*\"([^\"]+)\"\)\s*==\s*0\s*\)\s*{[^}]*?[a-zA-Z_]\w*->([\w_]+)\s*=\s*[^;]+;", newindex_body, re.DOTALL):
                lua_name = m.group(1)
                member = m.group(2)
                for f in fields:
                    if f["lua_name"] == lua_name and f["member"] == member:
                        f["rw"] = "RW"
                        break
                else:
                    fields.append({"lua_name": lua_name, "member": member, "type": "unknown", "rw": "W", "class": class_name, "header": header})
        
        methods = []
        # Detect static methods by scanning registerStaticMethod calls in registerBinding
        static_method_names = set()
        for sm_match in re.finditer(r'registerStaticMethod\s*\(\s*L\s*,\s*"([^"]+)"', register_body):
            static_method_names.add(sm_match.group(1))

        # Detect constructors by scanning registerConstructor calls in registerBinding
        has_constructor = bool(re.search(r'registerConstructor\s*\(\s*L\s*,', register_body))
        
        # Extract header methods for class to detect overloads
        header_methods = extract_header_methods_for_class(header, class_name)
        
        registered = []
        methods_section = re.search(r"static const luaL_Reg methods\[\]\s*=\s*\{(.*?)\};", register_body, re.DOTALL)
        if methods_section:
            for line in methods_section.group(1).splitlines():
                line = re.sub(r"//.*", "", line).strip()
                m = re.match(r"\{\s*\"([^\"]+)\"\s*,\s*([\w:]+)\s*\}", line.rstrip(','))
                if m:
                    registered.append((m.group(1), m.group(2), False))
        # Statics registered only on the class table, which instances cannot reach.
        listed = {lua_name for lua_name, _, _ in registered}
        for lua_name, func in re.findall(r'registerStaticMethod\s*\(\s*L\s*,\s*"([^"]+)"\s*,\s*([\w:]+)', strip_cpp_comments(register_body)):
            if lua_name not in listed:
                listed.add(lua_name)
                registered.append((lua_name, func, True))
        for lua_name, func, class_table_only in registered:
            if "_NV_" in lua_name or "_NV_" in func:
                continue
            method_name = func.split('::')[-1]

            body = find_function_body(content, func)
            if not body:
                body = find_function_body(content, cb + "::" + method_name)
            if not body:
                body = find_function_body(content, method_name)

            is_static = lua_name in static_method_names

            # Try to extract overload signatures from header first, then body
            hdr_ovs = header_methods.get(lua_name, [])
            body_ovs = extract_overloads_from_body(body)

            # Deduplicate header overloads (e.g. virtual vs non-virtual)
            unique_hdr_ovs = []
            seen_hdr = []
            for ov in hdr_ovs:
                key = tuple((a['name'], a['type']) for a in ov['args']) + (ov['ret_type'],)
                if key not in seen_hdr:
                    seen_hdr.append(key)
                    unique_hdr_ovs.append(ov)

            if len(unique_hdr_ovs) > 1:
                overloads = unique_hdr_ovs
            elif len(body_ovs) > 1:
                overloads = body_ovs
            else:
                overloads = []

            is_operator = lua_name.startswith("operator_")
            instance_type = None
            if is_operator and get_m and not is_static:
                instance_type = chk_type if display_name == class_name else display_name
            args = extract_args_from_body(body)
            if not args and is_operator:
                readers = local_lua_argument_readers(content, body)
                args = extract_args_from_body(
                    "\n".join((body, *readers)), instance_type
                )
            ret_type = extract_return_type_from_body(body, instance_type)
            signature = inventory_signature(metatable, lua_name)
            if not is_operator and len(overloads) <= 1:
                args, ret_type = merge_inventory_signature(
                    signature, extract_indexed_args(body), args, ret_type, is_static, unique_hdr_ovs
                )
            args, ret_type = apply_header_enum_types(args, ret_type, unique_hdr_ovs)
            methods.append({
                "lua_name": lua_name,
                "c_method": method_name,
                "class": class_name,
                "header": header,
                "args": args,
                "ret_type": ret_type,
                "is_static": is_static,
                "accepts_receiver": bool(signature and signature.get("accepts_receiver")),
                "class_table_only": class_table_only,
                "overloads": overloads
            })
        classes.append((class_name, fields, methods, header, display_name, enclosing_class, metatable, has_constructor))
    return classes

def parse_enum_file(filepath: pathlib.Path):
    """Parse enum binding cpp file to extract enum names and their values."""
    content = filepath.read_text(encoding='utf-8', errors='ignore')
    file_enums = {}
    for block_match in re.finditer(r"lua_newtable\(L\);(.*?)lua_setglobal\(L,\s*\"([^\"]+)\"\);", content, re.DOTALL):
        block_body = block_match.group(1)
        enum_name = block_match.group(2)
        values = []
        for m in re.finditer(r"lua_pushinteger\(L,\s*([^)]+)\);\s*lua_setfield\(L, -2,\s*\"([^\"]+)\"\);", block_body):
            val_expr = m.group(1).strip()
            field_name = m.group(2)
            values.append((field_name, val_expr))
        if values:
            file_enums[enum_name] = values
    return file_enums

def library_configs():
    """Binding libraries by name, from the src/Bindings/*/binding.toml registry."""
    return {config.name: config for config in sdk_headers.library_registry(PROJECT_ROOT)}

def managed_configs():
    """Libraries whose sources the generator emits, in registry order.

    A library still migrating from hand-written bindings (any [[classes]] entry with legacy = true)
    gets no reference until it finishes, since its hand-written classes carry no contracts.
    """
    return [config for config in sdk_headers.library_registry(PROJECT_ROOT)
            if config.mode == "managed" and not any(rule.legacy for rule in config.classes)]

def library_of(path: pathlib.Path) -> str:
    return sdk_headers.library_name_for_path(path, PROJECT_ROOT)

def documented_in_managed_reference(path: pathlib.Path, configs) -> bool:
    """Return whether a binding source is documented by a managed library's own reference."""
    config = configs.get(library_of(path))
    return config is not None and config.mode == "managed"

def reference_output(config) -> str:
    """Output file name of a managed library's reference (`docs_reference` in its binding.toml)."""
    if not config.docs_reference:
        raise ValueError(f"{config.path}: managed library {config.name} names no docs_reference")
    return pathlib.Path(config.docs_reference).name

def reference_title(file: str) -> str:
    return REFERENCE_TITLES.get(file, file)

def find_binding_registrations():
    """Map each binding class under src/Bindings to (metatable, source path, registration body).

    The metatable is resolved as parse_binding_file resolves it: the binding's
    header first, then its source file, then KenshiLua.<Class>. The body has its
    comments stripped."""
    headers = {path.stem: path for path in BINDINGS_DIR.rglob('*.h')}
    registrations = {}
    for path in BINDINGS_DIR.rglob('*.cpp'):
        content = path.read_text(encoding='utf-8', errors='ignore')
        if ENUM_STRUCT_MARKER in content:
            continue  # its functions sit on a constant table; no metatable is registered
        stripped = strip_cpp_comments(content)
        for binding in re.findall(r"\bvoid\s+(\w+Binding)::registerBinding\b", stripped):
            header = headers.get(binding)
            header_text = header.read_text(encoding='utf-8', errors='ignore') if header else ""
            match = GET_METATABLE_NAME.search(header_text) or GET_METATABLE_NAME.search(content)
            metatable = match.group(1) if match else "KenshiLua." + binding.replace('Binding', '')
            body = find_function_body(stripped, binding + "::registerBinding")
            registrations[binding] = (metatable, path, body)
    return registrations

def parse_metatable_parents(inheritance_body, binding_bodies, binding_metatables):
    """Map each child metatable to the parent metatable that setMetatableParent links it to.

    binding_bodies maps a binding to its registration body, where a bare
    getMetatableName() names that binding. inheritance_body is registerInheritance,
    which runs after every class registers, so its links replace earlier ones. A
    string literal argument names a metatable directly."""
    def resolve(argument, owner):
        if argument.startswith('"'):
            return argument[1:-1]
        binding = argument.split('::')[0] if '::' in argument else owner
        return binding_metatables.get(binding)

    calls = []
    for binding, body in binding_bodies.items():
        calls.extend((child, parent, binding) for child, parent in SET_METATABLE_PARENT.findall(body))
    calls.extend((child, parent, None) for child, parent in SET_METATABLE_PARENT.findall(inheritance_body))
    parents = {}
    for child_argument, parent_argument, owner in calls:
        child = resolve(child_argument, owner)
        parent = resolve(parent_argument, owner)
        if child and parent and child != parent:
            parents[child] = parent
    return parents

def inheritance_bodies():
    """The registerInheritance bodies: the Kenshi registry, then each managed library's Register.cpp."""
    registry = strip_cpp_comments(REGISTER_BINDINGS_PATH.read_text(encoding='utf-8', errors='ignore'))
    inheritance_body = find_function_body(registry, "static void registerInheritance(lua_State* L)")
    if not inheritance_body:
        raise ValueError(f"could not find registerInheritance in {REGISTER_BINDINGS_PATH}")
    bodies = [inheritance_body]
    # Every generated register file links its classes at runtime, including one of a library
    # still migrating (MyGUI's widgets parent onto the hand-written Widget there).
    for config in sdk_headers.library_registry(PROJECT_ROOT):
        if config.mode != "managed" or not config.register_file:
            continue
        register_path = config.source_dir / config.register_file
        if not register_path.is_file():
            continue
        text = strip_cpp_comments(register_path.read_text(encoding='utf-8', errors='ignore'))
        body = find_function_body(text, "static void registerInheritance(lua_State* L)")
        if body:
            bodies.append(body)
    return "\n".join(bodies)

def find_metatable_parents(registrations):
    """Read the runtime inheritance links from every registerInheritance and the binding registrations."""
    inheritance_body = inheritance_bodies()
    binding_bodies = {binding: body for binding, (_, _, body) in registrations.items()}
    binding_metatables = {binding: metatable for binding, (metatable, _, _) in registrations.items()}
    return parse_metatable_parents(inheritance_body, binding_bodies, binding_metatables)

def inheritance_chain(metatable, parents):
    """Return the metatables that metatable inherits from, nearest first."""
    chain = []
    current = parents.get(metatable)
    while current and current != metatable and current not in chain:
        chain.append(current)
        current = parents.get(current)
    return chain

def sorted_names(names):
    return sorted(set(names), key=lambda name: (name.lower(), name))

def inherited_members(own_fields, own_methods, ancestors):
    """Group the members a class reaches through its ancestors by the ancestor that registers them.

    ancestors holds (metatable, fields, methods) nearest first, with fields and
    methods set to None for an ancestor documented elsewhere. Runtime lookup
    reaches the nearest registration of a name first, so a name that the class or
    a nearer ancestor registers is left out. Returns (metatable, fields, methods,
    static_methods) name lists per ancestor, or None lists for an ancestor
    documented elsewhere."""
    seen_fields = {f['lua_name'] for f in own_fields}
    seen_methods = {m['lua_name'] for m in own_methods}
    groups = []
    for metatable, fields, methods in ancestors:
        if fields is None:
            groups.append((metatable, None, None, None))
            continue
        visible = [m for m in methods if m['lua_name'] not in seen_methods]
        groups.append((
            metatable,
            sorted_names(f['lua_name'] for f in fields if f['lua_name'] not in seen_fields),
            sorted_names(m['lua_name'] for m in visible if not m.get('is_static', False)),
            sorted_names(m['lua_name'] for m in visible if m.get('is_static', False)),
        ))
        seen_fields.update(f['lua_name'] for f in fields)
        seen_methods.update(m['lua_name'] for m in methods)
    return groups

def make_anchor(name: str) -> str:
    slug = name.lower().replace(" ", "-")
    slug = re.sub(r'[^a-z0-9\-_]', '', slug)
    return slug

def escape_table_cell(text: str) -> str:
    """Escape pipe characters and collapse newlines for markdown table cells."""
    if not text:
        return ""
    cleaned = re.sub(r'[\r\n]+', ' ', str(text)).strip()
    return re.sub(r'(?<!\\)\|', r'\|', cleaned)

def generate_markdown(data_by_class, enums, parents, documented, other_references=()):
    """Render the Kenshi reference. parents maps child metatables to parent metatables;
    documented maps metatables documented in another reference to (file, link text,
    anchor); other_references lists (title, file, description) of the managed
    libraries' references."""
    lines = [
        "# Bindings Reference",
        "",
        "> This document is automatically generated by `tools/docs/generate_bindings_reference.py`. Do not edit directly.",
        "",
        "## Overview & Calling Conventions",
        "",
        "### Method Invocations",
        "- **Instance Methods**: Called on userdata instances using colon syntax: `instance:methodName(args)`.",
        "- **Static Methods**: Functions called on the class table, `ClassName.methodName(args)`, or through an instance: `instance:methodName(args)` when the function accepts the instance as a receiver, `instance.methodName(args)` otherwise. A static whose example shows only the class table form is registered on the class table alone.",
        "- **Static Fields**: Static data members, listed under Fields with both forms in the example: read through the class table `ClassName.fieldName` or on an instance `instance.fieldName`.",
        "- **Overloaded Methods**: Methods supporting multiple argument counts or polymorphic parameter types are documented with explicit overload indexes (e.g. `[1]`, `[2]`), indicating each signature's parameter types and return type.",
        "- **Return values.** Commas list the values returned in order. A vertical bar marks alternative types for one value.",
        "- **Enums**: Enum values are Lua integers. Enum type names identify the constant table documented in the [Enums Reference](EnumsReference.md); types marked as bitmasks may combine multiple enum flags.",
        "- **Ogre Values Returned by Reference**: When C++ returns an Ogre value by reference, such as the box from `Character:getAABB()`, Lua receives a copy taken at the time of the call. Unlike the C++ reference, the copy does not follow later changes; see [Values and Lifetimes](OgreReference.md#values-and-lifetimes) in the Ogre Reference.",
    ]
    for title, file, description in other_references:
        lines.append(f"- **{title.replace(' Reference', '')}**: For {description}, see the dedicated [{title}]({file}).")
    lines += [
        "",
        "### Inheritance",
        "- **Inherits from** lists a class's parent class, then that class's parent, and so on. An object can use the fields and methods of every class in the list.",
        "- A class's Fields and Methods tables list only the members its own binding registers. **Inherited Members** lists the rest, grouped by the class that registers them. Types and signatures are in that class's section.",
        "- When a class and its parent classes register the same name, the nearest registration is used, so only that one is listed.",
        "- Inherited static methods can be called on an instance. Through a class table, call them on the class that registers them.",
        "- **Subclasses** lists the classes that inherit directly from a class.",
        "- **Enclosing Class** names the class a nested type is declared in. It is not a parent class.",
        "",
        "## Table of Contents",
    ]
    for title, file, _ in other_references:
        lines.append(f"- [{title}]({file})")

    # Separate top-level classes and nested classes
    top_level = []
    nested_by_enclosing = {}

    for cls, (fields, methods, header, display_name, enclosing_class, metatable, has_constructor) in data_by_class.items():
        if enclosing_class and enclosing_class in data_by_class and enclosing_class != cls:
            nested_by_enclosing.setdefault(enclosing_class, []).append(cls)
        else:
            top_level.append(cls)

    class_by_metatable = {val[5]: cls for cls, val in data_by_class.items()}
    subclasses = {}
    for child, parent in parents.items():
        if child in class_by_metatable and parent in class_by_metatable:
            subclasses.setdefault(parent, []).append(class_by_metatable[child])

    def class_link(metatable):
        cls = class_by_metatable.get(metatable)
        if cls:
            display = data_by_class[cls][3]
            return f"[`{display}`](#{make_anchor(display)})"
        name = metatable[len("KenshiLua."):] if metatable.startswith("KenshiLua.") else metatable
        elsewhere = documented.get(metatable)
        if elsewhere:
            file, text, anchor = elsewhere
            return f"[`{text}`]({file}#{anchor})"
        return f"`{name}`"

    # Generate TOC
    for outer in sorted(top_level, key=lambda c: data_by_class[c][3].lower()):
        o_disp = data_by_class[outer][3]
        lines.append(f"- [`{o_disp}`](#{make_anchor(o_disp)})")

        if outer in nested_by_enclosing:
            for nested in sorted(nested_by_enclosing[outer], key=lambda c: data_by_class[c][3].lower()):
                n_disp = data_by_class[nested][3]
                lines.append(f"  - [`{n_disp}`](#{make_anchor(n_disp)})")

    if enums:
        lines.append("- [Enums](#enums)")
    lines.append("")

    # Generate Sections (order matches TOC)
    for outer in sorted(top_level, key=lambda c: data_by_class[c][3].lower()):
        items_to_render = [outer]
        if outer in nested_by_enclosing:
            items_to_render.extend(sorted(nested_by_enclosing[outer], key=lambda c: data_by_class[c][3].lower()))

        for item in items_to_render:
            fields, methods, header, display_name, enclosing_class, metatable, has_constructor = data_by_class[item]
            lines.append(f"## {display_name}")
            lines.append(f"**Header:** `{header}`")
            if enclosing_class and enclosing_class in data_by_class and enclosing_class != item:
                e_disp = data_by_class[enclosing_class][3]
                lines.append(f"**Enclosing Class:** [`{e_disp}`](#{make_anchor(e_disp)})")
            if metatable:
                lines.append(f"**Metatable:** `{metatable}`")
            lines.append("")

            ancestors = inheritance_chain(metatable, parents)
            if ancestors:
                lines.append("**Inherits from:** " + " > ".join(class_link(a) for a in ancestors))
                lines.append("")
            direct_subclasses = sorted(subclasses.get(metatable, []), key=lambda c: data_by_class[c][3].lower())
            if direct_subclasses:
                lines.append("**Subclasses:** " + ", ".join(class_link(data_by_class[c][5]) for c in direct_subclasses))
                lines.append("")

            if fields:
                lines.append("### Fields")
                lines.append("| Lua Name | Type | R/W | Example |")
                lines.append("|---|---|---|---|")
                for f in fields:
                    example = f"`obj.{f['lua_name']}`" if f['rw'] == 'R' else f"`obj.{f['lua_name']} = <value>`"
                    if f.get('static'):
                        example = f"`{display_name}.{f['lua_name']}`<br>{example}"
                    fname = escape_table_cell(f['lua_name'])
                    ftype = escape_table_cell(f['type'])
                    lines.append(f"| {fname} | `{ftype}` | {f['rw']} | {example} |")
                lines.append("")

            if methods:
                instance_methods = [m for m in methods if not m.get('is_static', False)]
                static_methods = [m for m in methods if m.get('is_static', False)]

                if instance_methods:
                    lines.append("### Methods")
                    lines.append("| Lua Name | Arguments | Return Type | Example |")
                    lines.append("|---|---|---|---|")
                    for m in instance_methods:
                        overloads = m.get('overloads', [])
                        if len(overloads) > 1:
                            for idx, ov in enumerate(overloads, 1):
                                name_display = f"{m['lua_name']} [{idx}]"
                                args_str = ", ".join([f"{a['name']}: {a['type']}" for a in ov['args']])
                                example_args = ", ".join([a['name'] for a in ov['args']])
                                example = f"`obj:{m['lua_name']}({example_args})`"
                                mname = escape_table_cell(name_display)
                                margs = escape_table_cell(args_str)
                                mret = escape_table_cell(ov['ret_type'])
                                lines.append(f"| {mname} | `{margs}` | `{mret}` | {example} |")
                        else:
                            args_str = ", ".join([f"{a['name']}: {a['type']}" for a in m['args']])
                            example_args = ", ".join([a['name'] for a in m['args']])
                            example = f"`obj:{m['lua_name']}({example_args})`"
                            mname = escape_table_cell(m['lua_name'])
                            margs = escape_table_cell(args_str)
                            mret = escape_table_cell(m['ret_type'])
                            lines.append(f"| {mname} | `{margs}` | `{mret}` | {example} |")
                    lines.append("")

                if static_methods:
                    lines.append("### Static Methods")
                    lines.append("| Lua Name | Arguments | Return Type | Example |")
                    lines.append("|---|---|---|---|")
                    for m in static_methods:
                        overloads = m.get('overloads', [])
                        # Only a static that tests slot 1 for a receiver takes obj:m(...); one
                        # registered only on the class table cannot be reached from an instance.
                        forms = [display_name + "."]
                        if not m.get('class_table_only'):
                            forms.append("obj:" if m.get('accepts_receiver') else "obj.")
                        if len(overloads) > 1:
                            for idx, ov in enumerate(overloads, 1):
                                name_display = f"{m['lua_name']} [{idx}]"
                                args_str = ", ".join([f"{a['name']}: {a['type']}" for a in ov['args']])
                                example_args = ", ".join([a['name'] for a in ov['args']])
                                example = "<br>".join(f"`{form}{m['lua_name']}({example_args})`" for form in forms)
                                mname = escape_table_cell(name_display)
                                margs = escape_table_cell(args_str)
                                mret = escape_table_cell(ov['ret_type'])
                                lines.append(f"| {mname} | `{margs}` | `{mret}` | {example} |")
                        else:
                            args_str = ", ".join([f"{a['name']}: {a['type']}" for a in m['args']])
                            example_args = ", ".join([a['name'] for a in m['args']])
                            example = "<br>".join(f"`{form}{m['lua_name']}({example_args})`" for form in forms)
                            mname = escape_table_cell(m['lua_name'])
                            margs = escape_table_cell(args_str)
                            mret = escape_table_cell(m['ret_type'])
                            lines.append(f"| {mname} | `{margs}` | `{mret}` | {example} |")
                    lines.append("")

            if has_constructor:
                lines.append("### Constructors")
                lines.append("| Lua Name | Arguments | Return Type | Example |")
                lines.append("|---|---|---|---|")
                if display_name == "NxVec3":
                    lines.append(f"| {display_name} | `[x: number, y: number, z: number]` | `{display_name}` | `local v = {display_name}(1, 2, 3)` |")
                elif display_name == "NxMat33":
                    lines.append(f"| {display_name} | `[other: NxMat33]` | `{display_name}` | `local m = {display_name}()` |")
                elif display_name == "hkVector4f":
                    lines.append(f"| {display_name} | `[x: number, y: number, z: number, w: number]` | `{display_name}` | `local v = {display_name}(1, 2, 3, 4)` |")
                elif display_name == "hkVector4fComparison":
                    lines.append(f"| {display_name} | `[mask: integer]` | `{display_name}` | `local comp = {display_name}()` |")
                else:
                    lines.append(f"| {display_name} | `` | `{display_name}` | `local obj = {display_name}()` |")
                lines.append("")

            inherited_lines = []
            ancestor_members = []
            for ancestor in ancestors:
                ancestor_cls = class_by_metatable.get(ancestor)
                if ancestor_cls:
                    ancestor_members.append((ancestor, data_by_class[ancestor_cls][0], data_by_class[ancestor_cls][1]))
                else:
                    ancestor_members.append((ancestor, None, None))
            for ancestor, a_fields, a_methods, a_static in inherited_members(fields, methods, ancestor_members):
                if a_fields is None:
                    if ancestor in documented:
                        note = f"its fields and methods are listed in the {reference_title(documented[ancestor][0])}."
                    else:
                        note = "its fields and methods are not listed in this reference."
                    inherited_lines.append(f"**From {class_link(ancestor)}:** {note}")
                    inherited_lines.append("")
                    continue
                groups = [("Fields", a_fields), ("Methods", a_methods), ("Static methods", a_static)]
                if not any(names for _, names in groups):
                    continue
                inherited_lines.append(f"**From {class_link(ancestor)}:**")
                inherited_lines.append("")
                for label, names in groups:
                    if names:
                        inherited_lines.append(f"- {label}: " + ", ".join(f"`{n}`" for n in names))
                inherited_lines.append("")
            if inherited_lines:
                lines.append("### Inherited Members")
                lines.extend(inherited_lines)

    if enums:
        lines.append("## Enums")
        lines.append("")
        for enum_name, values in enums.items():
            lines.append(f"### {enum_name}")
            lines.append("| Name | Value |")
            lines.append("|---|---|")
            for name, val in values:
                lines.append(f"| {name} | {val} |")
            lines.append("")

    return "\n".join(lines)

REG_TABLE = re.compile(r"static\s+const\s+luaL_Reg\s+(\w+)\s*\[\]\s*=\s*\{(.*?)\}\s*;", re.DOTALL)
REG_ENTRY = re.compile(r'\{\s*"([^"]+)"\s*,\s*([A-Za-z_][\w:]*)\s*\}')
REGISTER_CALL = r'register%s\s*\(\s*L\s*,\s*"([^"]+)"\s*,\s*([A-Za-z_][\w:]*)'

def load_model(library: str):
    """The committed binding model of a managed library (typedefs and enums for type mapping)."""
    path = MODELS_DIR / (library + ".json")
    return json.loads(path.read_text(encoding="utf-8")) if path.is_file() else {}

def registered_lua_enums():
    """Lua enum tables registered by every *EnumBinding.cpp (Ogre.Node.TransformSpace, CrimeEnum)."""
    import generate_definitions  # noqa: E402  (tools/luals, on sys.path)
    global_enums, nested_enums = generate_definitions.parse_enums()
    return set(global_enums) | {
        parent + "." + field for parent, fields in nested_enums.items() for field in fields
    }

def cpp_to_lua_map(registrations):
    """C++ type -> Lua class name for every registered binding (banner types for managed files)."""
    mapping = {}
    for metatable, path, _ in registrations.values():
        lua_type = metatable[len("KenshiLua."):] if metatable.startswith("KenshiLua.") else metatable
        text = path.read_text(encoding="utf-8", errors="ignore")
        banner = sdk_headers.parse_banner(text) if sdk_headers.is_managed_source(text) else None
        if banner:
            mapping[banner["type"]] = lua_type
        mapping.setdefault(lua_type.replace(".", "::"), lua_type)
    return mapping

def sdk_header_path(config, banner_header: str) -> str:
    """Repository path of the SDK header a managed banner names (`ogre/OgreNode.h`)."""
    relative = banner_header.replace("\\", "/")
    if config.include_prefix and relative.startswith(config.include_prefix):
        relative = relative[len(config.include_prefix):]
    return (pathlib.Path(config.header_root) / relative).as_posix()

def format_cpp_signature(signature) -> str:
    params = ", ".join(
        param["type"] + (" " + param["name"] if param["name"] else "") for param in signature["params"]
    )
    return f"{signature['owner']}::{signature['name']}({params}){' const' if signature['const'] else ''}"

def without_table_literals(lua_type: str) -> str:
    """The plain-table forms a table math type also accepts ({x: number, ...}|number[]) are in the
    preamble once; the tables name the class only."""
    return "|".join(part for part in lua_type.split("|") if not part.startswith("{") and not part.endswith("[]"))

def provenance_overload(signature, mapper, config, static: bool):
    """One documented overload from a provenance line, typed as the LuaLS definitions type it."""
    contract = sdk_headers.provenance_signature(signature, mapper, static=static, out_params=config.out_params, out_scalars=config.out_scalars)
    return {
        "args": [
            {"name": param["name"] + ("?" if param.get("optional") else ""), "type": without_table_literals(param["type"])}
            for param in contract["params"]
        ],
        "ret_type": ", ".join(contract.get("return_values") or contract["returns"]) or "void",
        "source": f"{signature['header']}:{signature['line']}",
        "cpp": format_cpp_signature(signature),
    }

def relative_path(path: pathlib.Path) -> str:
    return path.resolve().relative_to(PROJECT_ROOT).as_posix()

def contract_member(lua_name, contract, is_static, source):
    """One documented member from a ``// lua:`` contract comment."""
    import generate_binding_inventory  # noqa: E402  (tools/luals, on sys.path)

    signature = generate_binding_inventory.contract_from_lua_comment(contract)
    return {
        "lua_name": lua_name,
        "is_static": is_static,
        "args": [{"name": p["name"] + ("?" if p["optional"] else ""), "type": p["type"]} for p in signature["params"]],
        "ret_type": ", ".join(signature["returns"]) or "void",
        "source": source,
        "overloads": [],
    }

def contract_members(names, contracts, source):
    """Members registered by hand, [(lua name, is_static)], each typed by its ``// lua:`` contract."""
    members = []
    for lua_name, is_static in names:
        if lua_name not in contracts:
            raise ValueError(f"{source}: {lua_name} has no '// lua:' contract to document it by")
        members.append(contract_member(lua_name, contracts[lua_name], is_static, source))
    return members

def empty_entry(binding, metatable, display_name, path):
    return {
        "binding": binding,
        "display_name": display_name,
        "metatable": metatable,
        "kind": "class",
        "cpp_type": "",
        "enclosing_cpp": None,
        "header": "",
        "source_file": relative_path(path),
        "class_table": display_name,
        "fields": [],
        "methods": [],
        "metamethods": [],
        "constructors": [],
        "has_constructor": False,
        "constants": [],
        "skipped": {"methods": [], "properties": []},
    }

def registered_names(tables, register_body):
    """(lua name, is_static) of every method a registration installs, methods[] first."""
    names = [(name, False) for name, _ in tables.get("methods", []) if not name.startswith("__")]
    listed = {name for name, _ in names}
    names.extend((name, True) for name, _ in re.findall(REGISTER_CALL % "StaticMethod", register_body)
                 if name not in listed)
    return names

def parse_hand_written_binding_file(path, text, binding, register_body, header_text):
    """A hand-written class in a managed library, typed by its ``// lua:`` contracts.

    Returns None for a registration that installs no class of its own (MyGUIBinding
    registers the enum tables and the callback manager)."""
    tables = {name: REG_ENTRY.findall(body) for name, body in REG_TABLE.findall(register_body)}
    meta_match = GET_METATABLE_NAME.search(header_text) or GET_METATABLE_NAME.search(text)
    if not meta_match:
        if tables.get("methods"):
            raise ValueError(f"{path}: hand-written binding {binding} registers methods but has no metatable literal")
        return None
    metatable = meta_match.group(1)
    display_name = metatable[len("KenshiLua."):] if metatable.startswith("KenshiLua.") else metatable
    entry = empty_entry(binding, metatable, display_name, path)
    entry["methods"] = contract_members(registered_names(tables, register_body),
                                        sdk_headers.parse_lua_contracts(text), entry["source_file"])
    entry["metamethods"] = [name for name, _ in tables.get("meta", []) if name not in ("__gc", "__tostring")]
    return entry

def provenance_methods(names, provenance, mapper, config, receiver=None):
    """Documented methods from provenance lines; receiver is prepended to an enum struct's
    instance functions, which take the value first."""
    methods = []
    for lua_name, is_static in names:
        overloads = [
            provenance_overload(signature, mapper, config, is_static)
            for signature in provenance["methods"].get(lua_name, [])
        ]
        if receiver and not is_static:
            for overload in overloads:
                overload["args"] = [receiver] + overload["args"]
        first = overloads[0] if overloads else {"args": [], "ret_type": "", "source": "", "cpp": ""}
        methods.append({
            "lua_name": lua_name,
            "is_static": is_static,
            "args": first["args"],
            "ret_type": first["ret_type"],
            "source": first["source"],
            "overloads": overloads if len(overloads) > 1 else [],
        })
    return methods

def parse_managed_binding_file(path: pathlib.Path, config, mapper):
    """Document one binding source of a managed library.

    A generated class is documented from its registration and provenance lines, an enum
    struct as the functions on its constant table, and a hand-written class from its
    ``// lua:`` contracts. Returns None for sources without a registerBinding (the
    library's Register.cpp, enum file, companions and helpers)."""
    import generate_binding_inventory  # noqa: E402  (tools/luals, on sys.path)

    text = path.read_text(encoding="utf-8", errors="ignore")
    stripped = strip_cpp_comments(text)
    match = re.search(r"\bvoid\s+(\w+Binding)::registerBinding\b", stripped)
    if not match:
        return None
    binding = match.group(1)
    class_prefix = binding[:-len("Binding")]
    register_body = find_function_body(stripped, binding + "::registerBinding")
    header_file = path.with_suffix(".h")
    header_text = header_file.read_text(encoding="utf-8", errors="ignore") if header_file.is_file() else ""
    if not sdk_headers.is_managed_source(text):
        return parse_hand_written_binding_file(path, text, binding, register_body, header_text)
    banner = sdk_headers.parse_banner(text)
    if banner is None:
        raise ValueError(f"{path}: managed binding {binding} has no '// Source:' banner")
    provenance = sdk_headers.parse_provenance(text, class_prefix)
    tables = {name: REG_ENTRY.findall(body) for name, body in REG_TABLE.findall(register_body)}
    names = registered_names(tables, register_body)
    class_tables = re.findall(r'pushGlobalTablePath\s*\(\s*L\s*,\s*"([^"]+)"\s*\)', register_body)

    if ENUM_STRUCT_MARKER in text:
        if not class_tables:
            raise ValueError(f"{path}: enum struct {binding} pushes no constant table")
        entry = empty_entry(binding, class_tables[0], class_tables[0], path)
        entry.update({
            "kind": "enum_struct",
            "cpp_type": banner["type"],
            "header": sdk_header_path(config, banner["header"]),
            "source_file": "",
            "methods": provenance_methods(names, provenance, mapper, config,
                                          receiver={"name": "value", "type": class_tables[0]}),
            "skipped": sdk_headers.parse_skip_blocks(text),
        })
        return entry

    meta_match = GET_METATABLE_NAME.search(header_text) or GET_METATABLE_NAME.search(text)
    if not meta_match:
        raise ValueError(f"{path}: managed binding {binding} has no metatable literal")
    metatable = meta_match.group(1)
    display_name = metatable[len("KenshiLua."):] if metatable.startswith("KenshiLua.") else metatable

    getters = [name for name, _ in re.findall(REGISTER_CALL % "Getter", register_body)]
    setters = {name for name, _ in re.findall(REGISTER_CALL % "Setter", register_body)}
    fields = []
    for name in getters + sorted(setters - set(getters)):
        field = provenance["fields"].get(name)
        lua_type, nullable = mapper.lua_type(field["type"]) if field else (None, False)
        fields.append({
            "lua_name": name,
            "type": (lua_type + ("|nil" if nullable else "")) if lua_type else "unknown",
            "rw": ("RW" if name in setters else "R") if name in getters else "W",
            "source": f"{field['header']}:{field['line']}" if field else "",
        })

    constructors = [
        provenance_overload(signature, mapper, config, True) for signature in provenance["constructors"]
    ]
    constants = generate_binding_inventory.parse_class_constants(text, class_prefix)
    for constant in constants:
        constant["type"] = generate_binding_inventory.constant_lua_type(constant, config, mapper)
    cpp_type = banner["type"]
    type_parts = cpp_type.split("::")
    entry = empty_entry(binding, metatable, display_name, path)
    entry.update({
        "cpp_type": cpp_type,
        "enclosing_cpp": "::".join(type_parts[:-1]) if len(type_parts) > 2 and "<" not in cpp_type else None,
        "header": sdk_header_path(config, banner["header"]),
        "source_file": "",
        "class_table": class_tables[0] if class_tables else display_name,
        "fields": fields,
        "methods": provenance_methods(names, provenance, mapper, config),
        "metamethods": [name for name, _ in tables.get("meta", []) if name not in ("__gc", "__tostring")],
        "constructors": constructors,
        "has_constructor": bool(re.search(r"registerConstructor\s*\(\s*L\s*,", register_body)),
        "constants": constants,
        "skipped": sdk_headers.parse_skip_blocks(text),
    })
    return entry

def merge_manual_companion(entry, manual):
    """Add the members a registerManual_<Class> companion registers, typed by its contracts."""
    source = manual["path"]
    registered = {m["lua_name"] for m in entry["methods"]} | {f["lua_name"] for f in entry["fields"]}
    names = [(name, False) for name, _ in manual["methods"]] + [(name, True) for name, _ in manual["statics"]]
    getters = [name for name, _ in manual["getters"]]
    setters = {name for name, _ in manual["setters"]}
    for name in [n for n, _ in names] + getters + sorted(setters):
        if name in registered:
            raise ValueError(f"{entry['binding']} registers {name} both in its generated source and in {source}")
    entry["methods"].extend(contract_members(names, manual["contracts"], source))
    for name in getters + sorted(setters - set(getters)):
        member = contract_members([(name, False)], manual["contracts"], source)[0]
        entry["fields"].append({
            "lua_name": name,
            "type": member["ret_type"],
            "rw": ("RW" if name in setters else "R") if name in getters else "W",
            "source": source,
        })

def parse_managed_library(config, mapper):
    """Every documented class of a managed library, keyed by metatable (an enum struct by its table)."""
    import generate_binding_inventory  # noqa: E402  (tools/luals, on sys.path)

    classes = {}
    for path in sorted(config.source_dir.glob("*.cpp")):
        if path.name.endswith("EnumBinding.cpp"):
            continue
        entry = parse_managed_binding_file(path, config, mapper)
        if entry:
            classes[entry["metatable"]] = entry
    by_prefix = {entry["binding"][:-len("Binding")]: entry for entry in classes.values()}
    for name, manual in generate_binding_inventory.manual_registrations(config).items():
        members = manual["methods"] + manual["statics"] + manual["getters"] + manual["setters"]
        if name == config.name and not members:
            continue  # the library-wide hook Register.cpp calls (registerManual_Ogre)
        if name not in by_prefix:
            raise ValueError(f"{manual['path']}: registerManual_{name} names no binding of the {config.name} library")
        merge_manual_companion(by_prefix[name], manual)
    return classes

def library_events(config):
    """The events a library documents (`events.json` beside its binding.toml), or []."""
    path = config.source_dir / "events.json"
    if not path.is_file():
        return []
    return json.loads(path.read_text(encoding="utf-8"))["events"]

def default_library_preamble(config):
    """Overview used when tools/docs/preambles/<output> does not exist."""
    return [
        "## Overview & Calling Conventions",
        "",
        f"- **Class tables**: every class is reachable through the `{config.lua_table}` table (`{config.lua_table}.Vector3`); constructors, static methods and constants live on the class table.",
        "- **Instance Methods**: Called on instances using colon syntax: `instance:methodName(args)`.",
        "- **Static Methods**: Called on the class table only: `ClassName.methodName(args)`.",
        "- **Overloaded Methods**: Each C++ overload the binding dispatches is listed with an overload index (`[1]`, `[2]`).",
        "- **Optional arguments** carry a `?` suffix; they take the C++ default when omitted.",
        "- **Enums**: Enum values are Lua integers. Enum type names identify the constant table documented in the [Enums Reference](EnumsReference.md).",
        "- **Skipped Members** lists the SDK members the generator left out of a class and why; the [Unbound Reference](UnboundReference.md) collects them for every class.",
        "",
    ]

def generate_library_markdown(config, classes, parents, documented):
    """Render a managed library's reference. classes maps metatables to parsed entries;
    documented maps metatables documented in another reference to (file, link text, anchor)."""
    output = reference_output(config)
    library = config.name
    lines = [
        f"# {library} Reference",
        "",
        f"> This document is automatically generated by `tools/docs/generate_bindings_reference.py` from the generated sources in `src/Bindings/{config.source_dir.name}/`. Do not edit directly; the overview comes from `tools/docs/preambles/{output}`.",
        "",
    ]
    preamble = PREAMBLES_DIR / output
    if preamble.is_file():
        lines.extend(preamble.read_text(encoding="utf-8").rstrip().splitlines())
        lines.append("")
    else:
        lines.extend(default_library_preamble(config))
    lines += [
        "### Inheritance",
        "- **Inherits from** lists a class's parent class, then that class's parent, and so on. An object can use the fields and methods of every class in the list.",
        "- A class's Fields and Methods tables list only the members its own binding registers. **Inherited Members** lists the rest, grouped by the class that registers them.",
        "- When a class and its parent classes register the same name, the nearest registration is used, so only that one is listed.",
        "- **Subclasses** lists the classes that inherit directly from a class. **Enclosing Class** names the class a nested type is declared in; it is not a parent class.",
        "",
        "## Table of Contents",
        f"- [Bindings Reference]({KENSHI_REFERENCE}) (Kenshi engine classes)",
    ]
    for other in managed_configs():
        if other.name != library:
            lines.append(f"- [{other.name} Reference]({reference_output(other)})")

    by_cpp = {entry["cpp_type"]: metatable for metatable, entry in classes.items()}
    nested_by_enclosing = {}
    top_level = []
    for metatable, entry in classes.items():
        enclosing = by_cpp.get(entry["enclosing_cpp"]) if entry["enclosing_cpp"] else None
        if enclosing and enclosing != metatable:
            entry["enclosing"] = enclosing
            nested_by_enclosing.setdefault(enclosing, []).append(metatable)
        else:
            entry["enclosing"] = None
            top_level.append(metatable)
    subclasses = {}
    for child, parent in parents.items():
        if child in classes and parent in classes:
            subclasses.setdefault(parent, []).append(child)

    def display(metatable):
        return classes[metatable]["display_name"]

    def by_display(metatables):
        return sorted(metatables, key=lambda m: display(m).lower())

    def class_link(metatable):
        if metatable in classes:
            return f"[`{display(metatable)}`](#{make_anchor(display(metatable))})"
        elsewhere = documented.get(metatable)
        if elsewhere:
            file, text, anchor = elsewhere
            return f"[`{text}`]({file}#{anchor})"
        name = metatable[len("KenshiLua."):] if metatable.startswith("KenshiLua.") else metatable
        return f"`{name}`"

    def signature_cell(args):
        return escape_table_cell(", ".join(f"{a['name']}: {a['type']}" for a in args))

    def call_args(args):
        return ", ".join(a["name"].rstrip("?") for a in args)

    events = library_events(config)
    for outer in by_display(top_level):
        lines.append(f"- [`{display(outer)}`](#{make_anchor(display(outer))})")
        for nested in by_display(nested_by_enclosing.get(outer, [])):
            lines.append(f"  - [`{display(nested)}`](#{make_anchor(display(nested))})")
    if events:
        lines.append("- [Events](#events)")
    lines.append("")

    for outer in by_display(top_level):
        for metatable in [outer] + by_display(nested_by_enclosing.get(outer, [])):
            entry = classes[metatable]
            name = entry["display_name"]
            lines.append(f"## {name}")
            if entry["header"]:
                lines.append(f"**Header:** `{entry['header']}`")
                lines.append(f"**C++ Type:** `{entry['cpp_type']}`")
            else:
                lines.append(f"**Source:** `{entry['source_file']}` (hand-written; signatures from its `// lua:` comments)")
            if entry["enclosing"]:
                lines.append(f"**Enclosing Class:** {class_link(entry['enclosing'])}")
            if entry["kind"] == "enum_struct":
                anchor = make_anchor("Table: " + name.replace(".", ""))
                lines.append(f"**Values:** [`{name}` in the Enums Reference](EnumsReference.md#{anchor}). A value is the integer of its enum; the functions take it first.")
            else:
                lines.append(f"**Metatable:** `{entry['metatable']}`")
            lines.append("")
            ancestors = inheritance_chain(metatable, parents)
            if ancestors:
                lines.append("**Inherits from:** " + " > ".join(class_link(a) for a in ancestors))
                lines.append("")
            direct = by_display(subclasses.get(metatable, []))
            if direct:
                lines.append("**Subclasses:** " + ", ".join(class_link(c) for c in direct))
                lines.append("")
            if entry["metamethods"]:
                lines.append("**Metamethods:** " + ", ".join(f"`{m}`" for m in entry["metamethods"]))
                lines.append("")

            if entry["fields"]:
                lines.append("### Fields")
                lines.append("| Lua Name | Type | R/W | Source | Example |")
                lines.append("|---|---|---|---|---|")
                for f in entry["fields"]:
                    example = f"obj.{f['lua_name']}" if f["rw"] == "R" else f"obj.{f['lua_name']} = <value>"
                    lines.append(f"| {escape_table_cell(f['lua_name'])} | `{escape_table_cell(f['type'])}` | {f['rw']} | `{f['source']}` | `{example}` |")
                lines.append("")

            def method_rows(items, example_for):
                for m in items:
                    rows = [(m["lua_name"], m)] if not m["overloads"] else [
                        (f"{m['lua_name']} [{index}]", overload) for index, overload in enumerate(m["overloads"], 1)
                    ]
                    for label, signature in rows:
                        lines.append(
                            f"| {escape_table_cell(label)} | `{signature_cell(signature['args'])}` "
                            f"| `{escape_table_cell(signature['ret_type'])}` | `{signature['source']}` "
                            f"| {example_for(m['lua_name'], signature['args'])} |"
                        )

            instance_methods = [m for m in entry["methods"] if not m["is_static"]]
            static_methods = [m for m in entry["methods"] if m["is_static"]]
            if instance_methods and entry["kind"] == "enum_struct":
                lines.append("### Functions")
                lines.append("| Lua Name | Arguments | Return Type | Source | Example |")
                lines.append("|---|---|---|---|---|")
                method_rows(instance_methods, lambda lua_name, args: f"`{entry['class_table']}.{lua_name}({call_args(args)})`")
                lines.append("")
            elif instance_methods:
                lines.append("### Methods")
                lines.append("| Lua Name | Arguments | Return Type | Source | Example |")
                lines.append("|---|---|---|---|---|")
                method_rows(instance_methods, lambda lua_name, args: f"`obj:{lua_name}({call_args(args)})`")
                lines.append("")
            if static_methods:
                lines.append("### Static Methods")
                lines.append("| Lua Name | Arguments | Return Type | Source | Example |")
                lines.append("|---|---|---|---|---|")
                method_rows(static_methods, lambda lua_name, args: f"`{entry['class_table']}.{lua_name}({call_args(args)})`")
                lines.append("")
            if entry["constants"]:
                lines.append("### Constants")
                lines.append("| Lua Name | Type | C++ Member | Example |")
                lines.append("|---|---|---|---|")
                for constant in entry["constants"]:
                    lines.append(f"| {constant['name']} | `{constant['type']}` | `{constant['cpp']}` | `{entry['class_table']}.{constant['name']}` |")
                lines.append("")
            if entry["has_constructor"]:
                lines.append("### Constructors")
                lines.append("| Lua Name | Arguments | Return Type | Source | Example |")
                lines.append("|---|---|---|---|---|")
                forms = entry["constructors"] or [{"args": [], "ret_type": name, "source": ""}]
                for index, form in enumerate(forms, 1):
                    label = name if len(forms) == 1 else f"{name} [{index}]"
                    lines.append(
                        f"| {label} | `{signature_cell(form['args'])}` | `{name}` | `{form['source']}` "
                        f"| `local obj = {entry['class_table']}({call_args(form['args'])})` |"
                    )
                lines.append("")

            ancestor_members = []
            for ancestor in ancestors:
                if ancestor in classes:
                    ancestor_entry = classes[ancestor]
                    ancestor_members.append((ancestor, ancestor_entry["fields"], ancestor_entry["methods"]))
                else:
                    ancestor_members.append((ancestor, None, None))
            inherited_lines = []
            for ancestor, a_fields, a_methods, a_static in inherited_members(entry["fields"], entry["methods"], ancestor_members):
                if a_fields is None:
                    if ancestor in documented:
                        note = f"its fields and methods are listed in the {reference_title(documented[ancestor][0])}."
                    else:
                        note = "its fields and methods are not listed in this reference."
                    inherited_lines.append(f"**From {class_link(ancestor)}:** {note}")
                    inherited_lines.append("")
                    continue
                groups = [("Fields", a_fields), ("Methods", a_methods), ("Static methods", a_static)]
                if not any(names for _, names in groups):
                    continue
                inherited_lines.append(f"**From {class_link(ancestor)}:**")
                inherited_lines.append("")
                for label, names in groups:
                    if names:
                        inherited_lines.append(f"- {label}: " + ", ".join(f"`{n}`" for n in names))
                inherited_lines.append("")
            if inherited_lines:
                lines.append("### Inherited Members")
                lines.extend(inherited_lines)

            skipped = entry["skipped"]
            if skipped["methods"] or skipped["properties"]:
                lines.append("### Skipped Members")
                lines.append("| Header Line | Declaration | Reason |")
                lines.append("|---|---|---|")
                for item in skipped["methods"]:
                    lines.append(f"| {item['line']} | `{escape_table_cell(item['returns'] + ' ' + item['name'] + '(...)')}` | {escape_table_cell(item['reason'])} |")
                for item in skipped["properties"]:
                    lines.append(f"| {item['line']} | `{escape_table_cell(item['type'] + ' ' + item['name'])}` | {escape_table_cell(item['reason'])} |")
                lines.append("")

    if events:
        lines.append("## Events")
        lines.append("| Lua Name | C++ Event | Handler | Description |")
        lines.append("|---|---|---|---|")
        for event in events:
            lines.append(f"| {event['name']} | `{event['cpp']}` | `{escape_table_cell(event['handler'])}` | {escape_table_cell(event['description'])} |")
        lines.append("")

    return "\n".join(lines)

def build_references():
    """Build every reference this generator owns: {output file name: markdown}."""
    configs = library_configs()
    registrations = find_binding_registrations()
    parents = find_metatable_parents(registrations)
    managed = managed_configs()

    data_by_class = {}
    for path in BINDINGS_DIR.rglob('*.cpp'):
        if path.name.endswith('EnumBinding.cpp'):
            continue
        if documented_in_managed_reference(path, configs):
            continue
        parsed_classes = parse_binding_file(path)
        for cls, fields, methods, header, display_name, enclosing_class, metatable, has_constructor in parsed_classes:
            data_by_class[cls] = (fields, methods, header, display_name, enclosing_class, metatable, has_constructor)
    enums = {}
    for path in BINDINGS_DIR.rglob('*EnumBinding.cpp'):
        if not documented_in_managed_reference(path, configs):
            enums.update(parse_enum_file(path))

    cpp_to_lua = cpp_to_lua_map(registrations)
    lua_enums = registered_lua_enums() if managed else set()
    libraries = {}
    for config in managed:
        mapper = sdk_headers.LibraryTypeMapper(config, cpp_to_lua, lua_enums, load_model(config.name))
        libraries[config.name] = parse_managed_library(config, mapper)

    # Where each metatable is documented, for links across the references.
    documented = {}
    for value in data_by_class.values():
        documented[value[5]] = (KENSHI_REFERENCE, value[3], make_anchor(value[3]))
    for config in managed:
        for metatable, entry in libraries[config.name].items():
            documented[metatable] = (reference_output(config), entry["display_name"], make_anchor(entry["display_name"]))
        REFERENCE_TITLES[reference_output(config)] = f"{config.name} Reference"

    outputs = {}
    kenshi_documented = {m: v for m, v in documented.items() if v[0] != KENSHI_REFERENCE}
    other_references = [
        (f"{config.name} Reference", reference_output(config), config.description or f"{config.name} classes")
        for config in managed
    ]
    outputs[KENSHI_REFERENCE] = generate_markdown(data_by_class, enums, parents, kenshi_documented, other_references)
    for config in managed:
        own = libraries[config.name]
        elsewhere = {m: v for m, v in documented.items() if m not in own}
        outputs[reference_output(config)] = generate_library_markdown(config, own, parents, elsewhere)
    return outputs

def build_reference():
    """Build the Kenshi reference text without modifying the committed output."""
    return build_references()[KENSHI_REFERENCE]

def main():
    for file_name, md in build_references().items():
        out_path = DOCS_DIR / file_name
        out_path.write_text(md, encoding='utf-8')
        print(f"Generated {out_path}")

if __name__ == "__main__":
    main()
