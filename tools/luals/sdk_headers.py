"""Shared SDK header parsing, C++-to-Lua type mapping and managed-file parsers.

Used by the binding inventory (to take member types from the declaration a
binding wraps), by the type audit (to check them) and by the docs tools. The
header index covers every SDK root under extern/KenshiLib/Include; the binding
libraries themselves come from src/Bindings/*/binding.toml through
tools/bindings/bindgen. Generated (managed) binding files carry exact
provenance lines, parsed here instead of inferring from stack reads.
``kenshilib_headers`` is a one-release compatibility shim for this module.
"""

import pathlib
import re


PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
INCLUDE_ROOT = PROJECT_ROOT / "extern" / "KenshiLib" / "Include"
BINDINGS_ROOT = PROJECT_ROOT / "src" / "Bindings"

CPP_TOKEN = re.compile(
    r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|//[^\r\n]*|/\*.*?\*/',
    re.DOTALL,
)


def strip_cpp_comments(text):
    """Blank C/C++ comments while preserving strings, newlines, and offsets."""
    def replace(match):
        token = match.group(0)
        if token.startswith("//") or token.startswith("/*"):
            return "".join(char if char in "\r\n" else " " for char in token)
        return token

    return CPP_TOKEN.sub(replace, text)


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


def local_lua_argument_readers(text, body):
    """Find file-local boolean helpers called with the callback's Lua state."""
    calls = dict.fromkeys(re.findall(r"\b(\w+)\s*\(\s*L\s*,", body))
    for name in calls:
        definition = re.search(
            r"\bstatic\s+bool\s+" + re.escape(name)
            + r"\s*\(\s*lua_State\s*\*\s*L\s*,[^;{}]*?\)\s*\{",
            text,
        )
        if definition:
            yield find_function_body(text, definition.group(0))


INTEGER_TYPES = {
    "int", "unsigned", "unsigned int", "signed", "signed int", "short", "unsigned short",
    "long", "unsigned long", "long long", "unsigned long long", "__int64", "unsigned __int64",
    "char", "signed char", "unsigned char", "size_t", "time_t", "uint8", "uint16", "uint32", "uint64",
    "int8", "int16", "int32", "int64", "uint8_t", "uint16_t", "uint32_t", "uint64_t",
    "int8_t", "int16_t", "int32_t", "int64_t", "DWORD", "UINT", "BYTE", "WORD", "uint",
    "Ogre::uint", "Ogre::uint8", "Ogre::uint16", "Ogre::uint32", "Ogre::ushort",
    "MyGUI::uint8", "MyGUI::uint16", "MyGUI::uint32", "MyGUI::uint", "MyGUI::Char",
}


NUMBER_TYPES = {"float", "double", "Ogre::Real", "Real", "long double"}


STRING_TYPES = {
    "std::string", "Ogre::String", "String", "MyGUI::UString", "UString", "Ogre::UTFString",
    "UTFString", "char*", "wchar_t*", "std::basic_string<char>",
}


TABLE_TYPES = {
    "Ogre::Vector2", "Ogre::Vector3", "Ogre::Vector4", "Ogre::Quaternion", "Ogre::ColourValue",
    "Vector2", "Vector3", "Vector4", "Quaternion", "ColourValue",
}


CPP_KEYWORDS = {"return", "if", "else", "while", "for", "switch", "case", "goto", "throw", "delete", "new"}


def split_top_level(text, separator=","):
    parts, depth, current = [], 0, []
    for char in text:
        if char in "<([{":
            depth += 1
        elif char in ">)]}":
            depth -= 1
        if char == separator and depth == 0:
            parts.append("".join(current).strip())
            current = []
        else:
            current.append(char)
    tail = "".join(current).strip()
    if tail:
        parts.append(tail)
    return parts


def normalize_type(raw):
    text = re.sub(r"\s+", " ", raw).strip()
    text = re.sub(r"\s*([*&<>,])\s*", r"\1", text)
    return text.replace(">>", ">>")


def parse_param(raw):
    has_default = "=" in raw
    raw = raw.split("=", 1)[0].strip()
    if not raw or raw == "void" or raw == "...":
        return None
    match = re.match(r"^(.*?[\s*&>])(\w+)(\s*\[[^\]]*\])?$", raw)
    if match and match.group(1).strip() and match.group(1).strip() not in {"const", "unsigned", "signed"}:
        return {"type": normalize_type(match.group(1)), "name": match.group(2), "default": has_default}
    return {"type": normalize_type(raw), "name": "", "default": has_default}


DECL_PREFIX = re.compile(r"^(?:(?:virtual|static|inline|explicit|__forceinline|constexpr|extern|mutable)\s+)+")


METHOD_DECL = re.compile(
    r"^(?P<ret>.*?)\b(?P<name>~?\w+|operator\s*\S+?)\s*\((?P<params>.*)\)"
    r"\s*(?P<const>const)?\s*(?:override|final|noexcept|throw\s*\([^)]*\)|=\s*0|=\s*default|=\s*delete|\s)*$",
    re.DOTALL,
)


class HeaderIndex:
    def __init__(self):
        self.classes = {}
        self.enums = set()

    def entry(self, name):
        return self.classes.setdefault(name, {"bases": [], "methods": {}, "members": {}, "scope": ""})

    def parse_file(self, path):
        text = strip_cpp_comments(path.read_text(encoding="utf-8", errors="ignore"))
        text = re.sub(r"^\s*#.*?(?<!\\)$", "", text, flags=re.MULTILINE)
        text = re.sub(r'"(?:\\.|[^"\\])*"', '""', text)
        if path.name == "MyGUI_ItemBox.h":
            text = re.sub(r",\s*bool\s+update\s*=\s*true", "", text)
            text = re.sub(r"\bbool\s+update\s*=\s*true", "", text)
        stack = []  # (kind, qualified name)
        buffer = []
        for char in text:
            if char == ";":
                self.statement("".join(buffer), stack, inline=False)
                buffer = []
            elif char == "{":
                statement = re.sub(r"\s+", " ", "".join(buffer)).strip()
                statement = re.sub(r"^(?:(?:public|private|protected)\s*:\s*)+", "", statement)
                buffer = []
                scope = self.open_scope(statement, stack)
                stack.append(scope)
            elif char == "}":
                if stack:
                    stack.pop()
                buffer = []
            else:
                buffer.append(char)

    def qualify(self, stack, name):
        prefix = [scope[1] for scope in stack if scope[0] in {"class", "namespace"}]
        return (prefix[-1] + "::" + name) if prefix and prefix[-1] else name

    def open_scope(self, statement, stack):
        in_body = not stack or stack[-1][0] in {"class", "namespace"}
        if not in_body:
            return ("block", "")
        statement = re.sub(r"^template\s*<.*?>\s*", "", statement)
        match = re.match(r"^namespace\s*(\w*)$", statement)
        if match:
            return ("namespace", self.qualify(stack, match.group(1)) if match.group(1) else self.qualify(stack, "").rstrip(":"))
        match = re.match(r"^(?:typedef\s+)?enum(?:\s+class|\s+struct)?\s*(\w*)\s*(?::\s*[\w\s:]+)?$", statement)
        if match:
            if match.group(1):
                self.enums.add(self.qualify(stack, match.group(1)))
            return ("enum", "")
        match = re.match(
            r"^(?:__declspec\([^)]*\)\s+)?(?:typedef\s+)?(class|struct|union)\s+(?:__declspec\([^)]*\)\s+|[A-Z][A-Z0-9_]+\s+|alignas\([^)]*\)\s+)*(\w+)"
            r"(?:\s+final)?(?:\s*:\s*(.+))?$",
            statement,
        )
        if match:
            name = self.qualify(stack, match.group(2))
            entry = self.entry(name)
            entry["scope"] = self.qualify(stack, "").rstrip(":")
            if match.group(3):
                for base in split_top_level(match.group(3)):
                    base = re.sub(r"^(?:(?:public|private|protected|virtual)\s+)+", "", base).strip()
                    if base:
                        entry["bases"].append(normalize_type(base))
            return ("class", name)
        if stack and stack[-1][0] == "class":
            self.statement(statement, stack, inline=True)
        return ("block", "")

    def statement(self, raw, stack, inline):
        if not stack or stack[-1][0] != "class":
            return
        owner = stack[-1][1]
        text = re.sub(r"\s+", " ", raw).strip()
        text = re.sub(r"^(?:(?:public|private|protected)\s*:\s*)+", "", text)
        if not text or re.match(r"^(?:typedef|using|friend|template|class|struct|enum|union)\b", text):
            return
        text = re.sub(r"\s*:\s*[^:()]*\([^)]*\)(?:\s*,\s*\w+\s*\([^)]*\))*\s*$", "", text) if inline else text
        is_static = bool(re.match(r"^(?:\w+\s+)*?static\s", text))
        text = DECL_PREFIX.sub("", text)
        match = METHOD_DECL.match(text)
        if match and "(" in text:
            ret = normalize_type(DECL_PREFIX.sub("", match.group("ret")))
            name = re.sub(r"\s+", "", match.group("name"))
            if not ret or name.startswith("~") or ret in CPP_KEYWORDS:
                return
            params = [p for p in (parse_param(item) for item in split_top_level(match.group("params"))) if p]
            self.entry(owner)["methods"].setdefault(name, []).append({
                "returns": ret,
                "params": params,
                "static": is_static,
                "const": bool(match.group("const")),
                "decl": text,
            })
            return
        if "(" in text:
            return
        text = re.sub(r"\s*=.*$", "", text)
        declarators = split_top_level(text)
        first = re.match(r"^(.*?[\s*&>])(\w+)\s*(\[[^\]]*\])?(?:\s*:\s*\d+)?$", declarators[0]) if declarators else None
        if not first:
            return
        base_type = normalize_type(first.group(1))
        self.entry(owner)["members"][first.group(2)] = base_type + ("[]" if first.group(3) else "")
        bare_type = base_type.rstrip("*&")
        for extra in declarators[1:]:
            extra_match = re.match(r"^([*&]*)\s*(\w+)", extra)
            if extra_match:
                self.entry(owner)["members"][extra_match.group(2)] = bare_type + extra_match.group(1)

    def resolve_class(self, name, scope=""):
        name = normalize_type(name).replace("const ", "")
        candidates = []
        parts = scope.split("::") if scope else []
        while parts:
            candidates.append("::".join(parts) + "::" + name)
            parts.pop()
        candidates.append(name)
        for candidate in candidates:
            if candidate in self.classes:
                return candidate
        suffix = [key for key in self.classes if key.endswith("::" + name)]
        return suffix[0] if len(suffix) == 1 else None

    def lineage(self, name):
        order, queue, seen = [], [name], set()
        while queue:
            current = queue.pop(0)
            if not current or current in seen:
                continue
            seen.add(current)
            order.append(current)
            entry = self.classes.get(current, {})
            for base in entry.get("bases", []):
                queue.append(self.resolve_class(re.sub(r"<.*$", "", base), entry.get("scope", "")))
        return order

    def find_methods(self, cls, name):
        for owner in self.lineage(cls):
            found = self.classes[owner]["methods"].get(name)
            if found:
                return owner, found
        return None, []

    def find_member(self, cls, name):
        for owner in self.lineage(cls):
            found = self.classes[owner]["members"].get(name)
            if found:
                return owner, found
        return None, None


def build_header_index():
    index = HeaderIndex()
    for path in sorted(INCLUDE_ROOT.rglob("*.h")):
        index.parse_file(path)
    return index


CALLBACK_DEF = re.compile(r"\bint\s+([A-Za-z_][\w:]*)\s*\(\s*lua_State\s*\*\s*\w+\s*\)\s*\{")


TYPE_EVIDENCE = re.compile(
    r"\b(?:checkObject|testObject|pushObject|pushObjectOwned|pushValue|getObject)\s*<\s*([^;]*?)\s*>\s*\("
    r"[^;]*?(?:([A-Za-z_]\w*Binding)::getMetatableName\s*\(|\"([^\"]+)\"\s*\))"
)


def load_binding_sources():
    callbacks = {}
    evidence = []
    for path in sorted(BINDINGS_ROOT.rglob("*.cpp")) + sorted(BINDINGS_ROOT.rglob("*.h")):
        text = strip_cpp_comments(path.read_text(encoding="utf-8", errors="ignore"))
        for match in CALLBACK_DEF.finditer(text):
            name = match.group(1)
            body = inline_index_helpers(find_function_body(text[match.start():], match.group(0)), text)
            callbacks.setdefault(name, body)
            short = name.rsplit("::", 1)[-1]
            callbacks.setdefault("*" + short, body)
        evidence.extend(TYPE_EVIDENCE.findall(text))
    return callbacks, evidence


def callback_body(callbacks, callback, binding):
    # Bare names (``size``) also match helpers in template headers, so try the
    # binding-qualified callback first.
    for candidate in (binding + "::" + callback.rsplit("::", 1)[-1], callback):
        if candidate in callbacks:
            return callbacks[candidate]
    return ""


class TypeMapper:
    def __init__(self, inventory, evidence, headers, lua_enums):
        self.headers = headers
        self.lua_enums = lua_enums
        by_metatable = {
            entry["metatable"]: entry["lua_type"]
            for entry in inventory["classes"]
            if entry.get("metatable") and entry.get("kind") != "global_table"
        }
        # A global-table binding may share an object metatable (MyGUIBinding
        # uses MyGUI.Widget's), so objects pushed with it are that class.
        by_binding = {
            entry["binding"]: (
                by_metatable.get(entry.get("metatable"), entry["lua_type"])
                if entry.get("kind") == "global_table" else entry["lua_type"]
            )
            for entry in inventory["classes"]
        }
        self.by_metatable = by_metatable
        self.cpp_to_lua = {}
        for cpp_type, binding, metatable in evidence:
            lua_type = by_binding.get(binding) if binding else by_metatable.get(metatable)
            key = self.key(cpp_type)
            if lua_type and key and not key.startswith("T"):
                self.cpp_to_lua.setdefault(key, lua_type)
        for entry in inventory["classes"]:
            lua_type = entry["lua_type"]
            self.cpp_to_lua.setdefault(lua_type.replace(".", "::"), lua_type)

    MYGUI_TEMPLATES = {"TPoint": "Point", "TSize": "Size", "TCoord": "Coord", "TRect": "Rect"}

    @classmethod
    def key(cls, cpp_type):
        text = normalize_type(cpp_type)
        text = re.sub(r"\b(?:const|volatile|struct|class|enum|typename)\s*", "", text)
        text = text.rstrip("*& ").strip()
        match = re.match(r"^(?:MyGUI::)?(?:types::)?(T(?:Point|Size|Coord|Rect))<(int|float)>$", text)
        if match:
            prefix = "Int" if match.group(2) == "int" else "Float"
            return "MyGUI::" + prefix + cls.MYGUI_TEMPLATES[match.group(1)]
        return text

    def enum_name(self, base):
        resolved = base if base in self.headers.enums else next(
            (name for name in sorted(self.headers.enums) if name.endswith("::" + base)), None
        )
        if not resolved:
            return None
        parts = resolved.split("::")
        lua_name = parts[-2] if parts[-1] == "Enum" and len(parts) > 1 else parts[-1]
        return lua_name if lua_name in self.lua_enums else "integer"

    def lua_type(self, cpp_type):
        """Map a C++ type to (lua type, nullable)."""
        text = normalize_type(cpp_type)
        # Only pointers outside template arguments: lektor<T*>& is no pointer.
        pointers = re.sub(r"<.*>", "", text).count("*")
        base = self.key(text)
        if base in {"char", "wchar_t"} and pointers == 1:
            return "string", False
        if base == "void":
            return ("lightuserdata", True) if pointers else (None, False)
        if base in {"bool", "BOOL"}:
            primitive = "boolean"
        elif base in INTEGER_TYPES:
            primitive = "integer"
        elif base in NUMBER_TYPES:
            primitive = "number"
        elif base in STRING_TYPES:
            primitive = "string"
        else:
            primitive = None
        if primitive and pointers == 0:
            return primitive, False
        if base not in self.cpp_to_lua and "MyGUI::" + base in self.cpp_to_lua:
            base = "MyGUI::" + base
        if base not in self.cpp_to_lua and "<" in base:
            for candidate in container_key_variants(base):
                if candidate in self.cpp_to_lua:
                    base = candidate
                    break
        if base in self.cpp_to_lua:
            lua_type = self.cpp_to_lua[base]
            return lua_type, pointers > 0
        enum = self.enum_name(base)
        if enum and pointers == 0:
            return enum, False
        if base in TABLE_TYPES and pointers == 0:
            return "table", False
        metatable = self.by_metatable.get(base) or self.by_metatable.get(base.replace("*", " *"))
        if metatable:
            return metatable, pointers > 0
        return "?" + base + ("*" * pointers), False

    def is_out_param(self, cpp_type):
        text = normalize_type(cpp_type)
        if re.search(r"\bconst\b", text):
            return False
        base = self.key(text)
        if text.endswith("**") or text.endswith("*&"):
            return True
        if not text.endswith("&") or text.count("*"):
            return False
        lua_type, _ = self.lua_type(text)
        return lua_type in {"boolean", "integer", "number", "string", "table"} or (
            lua_type in self.lua_enums
        ) or base.startswith("iVector") or base.startswith("MyGUI::") and base.split("::")[-1] in {
            "IntPoint", "IntSize", "IntCoord", "FloatPoint", "FloatSize", "FloatCoord",
        }

    def out_type(self, cpp_type):
        text = normalize_type(cpp_type)
        if text.endswith("**") or text.endswith("*&"):
            inner = text[:-1]
            lua_type, _ = self.lua_type(inner)
            return lua_type, True
        return self.lua_type(text[:-1])


def expected_signature(decl, mapper, outs_as_params=False):
    """Map a declaration to Lua params/returns.

    With ``outs_as_params`` an out reference is also read from Lua first, as
    in/out bindings such as ``limitInputsOutputRate(rate)`` do.
    """
    params, returns = [], []
    ret_type, nullable = mapper.lua_type(decl["returns"])
    if ret_type:
        returns.append(ret_type + ("|nil" if nullable else ""))
    for param in decl["params"]:
        if mapper.is_out_param(param["type"]):
            lua_type, nullable = mapper.out_type(param["type"])
            returns.append(lua_type + ("|nil" if nullable else ""))
            if outs_as_params and not nullable:
                params.append({"name": param["name"], "type": lua_type})
        else:
            lua_type, nullable = mapper.lua_type(param["type"])
            params.append({"name": param["name"], "type": lua_type or "?void"})
    return params, returns


INSTANCE_TYPE = re.compile(
    r"([A-Za-z_][\w:]*(?:<[^;]*?>)?)\s*\*\s*\w+\s*=\s*([^;]*?)\(\s*L\s*,\s*1\s*[,)]"
)


OPERATOR_NAMES = {
    "add": "+", "sub": "-", "mul": "*", "div": "/", "mod": "%", "eq": "==", "ne": "!=",
    "lt": "<", "le": "<=", "gt": ">", "ge": ">=", "assign": "=", "add_assign": "+=",
    "sub_assign": "-=", "mul_assign": "*=", "div_assign": "/=", "index": "[]", "call": "()",
    "unm": "-", "not": "!", "and": "&&", "or": "||", "inc": "++", "dec": "--",
}


def instance_type(body):
    """C++ type of the object a callback reads from Lua argument 1."""
    for match in INSTANCE_TYPE.finditer(body):
        cpp_type, source = match.groups()
        if cpp_type == "auto":
            template = re.search(r"<\s*([^<>]+?)\s*>", source)
            if not template:
                continue
            cpp_type = template.group(1)
        if cpp_type not in {"void", "lua_State"}:
            return cpp_type
    return None


def header_member_name(name):
    if name.startswith("operator_"):
        symbol = OPERATOR_NAMES.get(name[len("operator_"):])
        if symbol:
            return "operator" + symbol
    return name


def cpp_target(body, method_name, static, binding_cpp):
    """Return (C++ class, called member name) for a binding callback body."""
    calls = re.findall(r"\b\w+\s*->\s*(\w+)\s*\(", body)
    cls = instance_type(body) or binding_cpp
    method_name = header_member_name(method_name)
    static_calls = re.findall(r"\b([A-Za-z_][\w:]*)::(\w+)\s*\(", body)
    if static:
        for owner, name in static_calls:
            if name == method_name and not owner.endswith("Binding"):
                return owner, name
    if method_name in calls:
        return cls, method_name
    distinct = [call for call in dict.fromkeys(calls) if call not in {"c_str", "size", "get", "empty"}]
    if len(distinct) == 1:
        return cls, distinct[0]
    return cls, method_name


# ---------------------------------------------------------------------------
# Header-derived signatures for wrapper callbacks


STACK_READ = re.compile(r"\(\s*L\s*,\s*([A-Za-z_]\w*|\d+)\s*(?:\+\s*(\d+))?\s*[,)]")
PLACEHOLDER_NAME = re.compile(r"^_?a\d+$")


def call_arguments(body, target):
    """Argument expressions of the first call to ``target`` in a callback."""
    if target.startswith("operator"):
        return None
    match = re.search(r"(?:->|\.|::)\s*" + re.escape(target) + r"\s*\(", body)
    if not match:
        return None
    depth, index = 1, match.end()
    while index < len(body) and depth:
        if body[index] == "(":
            depth += 1
        elif body[index] == ")":
            depth -= 1
        index += 1
    return split_top_level(body[match.end():index - 1])


def stack_position(expr, static):
    """Lua parameter position (1-based, excluding self) an expression reads."""
    match = STACK_READ.search(expr)
    if not match:
        return None
    base, offset = match.group(1), int(match.group(2) or 0)
    if base.isdigit():
        index = int(base) + offset
        position = index if static else index - 1
    else:
        # Dual-call helpers compute ``idx`` as the first argument after an
        # optional self, so ``idx + k`` is argument k + 1.
        position = 1 + offset
    return position if position >= 1 else None


def argument_source(expr, body, static):
    """Classify a call argument as ("lua", position), ("local", name), or None."""
    text = expr.strip()
    position = stack_position(text, static)
    if position:
        return "lua", position
    match = re.fullmatch(
        r"[&*\s]*(?:\([^()]*\)\s*)?[&*\s]*([A-Za-z_]\w*)(?:\s*\.\s*c_str\s*\(\s*\))?", text
    )
    if not match:
        return None
    name = match.group(1)
    for assign in re.finditer(r"\b" + re.escape(name) + r"\s*=(?!=)\s*([^;]+);", body):
        position = stack_position(assign.group(1), static)
        if position:
            return "lua", position
    for fill in re.finditer(
        r"\w+\s*\(\s*L\s*,\s*([^,()]+?)\s*,\s*&?\s*" + re.escape(name) + r"\s*[,)]", body
    ):
        position = stack_position("(L, " + fill.group(1) + ")", static)
        if position:
            return "lua", position
    return "local", name


def header_signature(body, method_name, static, binding_cpp, headers, mapper):
    """Lua types for a callback that forwards Lua arguments to a KenshiLib member.

    Returns ``{"params": {position: {"type", "name"}}, "returns": [...],
    "result": [...], "decl": text}`` or None when the callback does not call a
    uniquely resolvable declaration.  ``returns`` is the declared return value
    followed by out parameters; ``result`` is the declared return value alone.
    """
    if not body:
        return None
    cls, target = cpp_target(body, method_name, static, binding_cpp)
    resolved = headers.resolve_class(re.sub(r"<.*$", "", cls)) if cls else None
    if not resolved:
        return None
    _, decls = headers.find_methods(resolved, target)
    args = call_arguments(body, target)
    if not decls or args is None:
        return None
    candidates = [
        decl for decl in decls
        if sum(not param.get("default") for param in decl["params"]) <= len(args) <= len(decl["params"])
    ]
    shapes = {
        (decl["returns"], tuple(param["type"] for param in decl["params"][:len(args)]))
        for decl in candidates
    }
    if len(shapes) != 1:
        return None
    decl = candidates[0]
    params, outs = {}, []
    for expr, param in zip(args, decl["params"]):
        source = argument_source(expr, body, static)
        out = mapper.is_out_param(param["type"])
        if out:
            lua_type, nullable = mapper.out_type(param["type"])
            # Locals are pure outputs; Lua-read references are in/out values.
            if source:
                outs.append(lua_type + ("|nil" if nullable else ""))
        else:
            lua_type, _ = mapper.lua_type(param["type"])
        if source and source[0] == "lua" and lua_type:
            name = param["name"] if param["name"] and not PLACEHOLDER_NAME.match(param["name"]) else ""
            params[source[1]] = {"type": lua_type, "name": name}
    ret_type, nullable = mapper.lua_type(decl["returns"])
    result = [ret_type + ("|nil" if nullable else "")] if ret_type else []
    return {"params": params, "returns": result + outs, "result": result, "decl": decl["decl"]}


DUAL_INDEX = re.compile(
    r"\b(?:const\s+)?int\s+([A-Za-z_]\w*)\s*=\s*([^;]*\(\s*L\s*,\s*1\b[^;]*?)\?\s*(\d+)\s*:\s*(\d+)\s*;"
)


DUAL_INDEX_IF = re.compile(
    r"\bint\s+([A-Za-z_]\w*)\s*=\s*(\d+)\s*;\s*if\s*\([^;{}]*\(\s*L\s*,\s*1\b[^;{}]*\)\s*\{?\s*\1\s*=\s*(\d+)\s*;"
)


def has_dual_index(body):
    """True when a callback chooses its first argument slot by testing slot 1 for a receiver."""
    return bool(DUAL_INDEX.search(body) or DUAL_INDEX_IF.search(body))


def normalize_dual_index(body, static):
    """Resolve dual-call index locals to literal stack indexes.

    Helpers callable both as ``obj:m(...)`` and ``Class.m(...)`` compute
    ``idx = isSelf ? 2 : 1`` or ``offset = isSelf ? 1 : 0``.  Substitute the
    value for the calling convention the Lua signature describes (with self
    for instance methods, without for static ones) and fold ``(L, 1 + offset)``
    style arguments to literals.
    """
    found = [(match.group(0), match.group(1), match.group(3), match.group(4)) for match in DUAL_INDEX.finditer(body)]
    # `int idx = 1; if (lua_isuserdata(L, 1)) idx = 2;`
    found += [
        (match.group(0), match.group(1), match.group(3), match.group(2)) for match in DUAL_INDEX_IF.finditer(body)
    ]
    for declaration, name, with_self, without_self in found:
        value = without_self if static else with_self
        # The self test reads slot 1 but is not an argument.
        body = body.replace(declaration, "int " + name + " = " + value + ";")

        def fold(argument):
            expression = re.sub(r"\b" + re.escape(name) + r"\b", value, argument.group(1))
            compact = re.sub(r"\s+", "", expression)
            if re.fullmatch(r"\d+(?:[+-]\d+)*", compact):
                expression = str(sum(int(term) for term in re.findall(r"[+-]?\d+", compact)))
            return "(L, " + expression + argument.group(2)

        body = re.sub(
            r"\(\s*L\s*,\s*([^(),;]*\b" + re.escape(name) + r"\b[^(),;]*)([,)])", fold, body
        )
    return body


INDEX_HELPER_CALL = re.compile(r"\b(int\s+[A-Za-z_]\w*\s*=\s*)([A-Za-z_]\w*)\s*\(\s*L\s*\)\s*;")


def inline_index_helpers(body, source):
    """Expand ``int idx = staticArgumentBase(L);`` into the helper's own expression.

    A file-local helper such as ``static int staticArgumentBase(lua_State* L)
    { return testObject<Building>(L, 1, ...) ? 2 : 1; }`` chooses the first
    argument slot of a static callable with or without a receiver. Inlining it
    gives normalize_dual_index the ``? 2 : 1`` form it resolves.
    """
    def expand(match):
        helper = re.search(
            r"\bstatic\s+int\s+" + re.escape(match.group(2))
            + r"\s*\(\s*lua_State\s*\*\s*\w+\s*\)\s*\{\s*return\s+([^;{}]*\?\s*\d+\s*:\s*\d+)\s*;\s*\}",
            source,
        )
        return match.group(1) + helper.group(1) + ";" if helper else match.group(0)

    return INDEX_HELPER_CALL.sub(expand, body)


def container_key_variants(base):
    """Spellings of a container type to try against registered instances.

    Headers may qualify element types (``ConstructionState::BuildMaterial*``)
    and spell out comparator/allocator arguments (``std::set<hand,
    std::less<hand>, Ogre::STLAllocator<...>>``) that registrations omit.
    """
    match = re.match(r"^([^<]+)<(.*)>(.*)$", base)
    if not match:
        return []
    name, args, suffix = match.groups()
    arguments = split_top_level(args)
    variants = []
    for count in (len(arguments), 2, 1):
        if count > len(arguments):
            continue
        spelling = name + "<" + ",".join(arguments[:count]) + ">" + suffix
        variants.append(spelling)
        variants.append(re.sub(r"\b(?:\w+::)+(?=\w)", "", spelling))
    return variants


def reachable_body(body):
    """Drop statements after the first unconditional top-level ``return``."""
    depth = 0
    for match in re.finditer(r"[{}]|\breturn\b[^;]*;", body):
        token = match.group(0)
        if token == "{":
            depth += 1
        elif token == "}":
            depth -= 1
        elif depth == 0:
            start = max(body.rfind(char, 0, match.start()) for char in ";{}") + 1
            # `if (!instance) return luaL_error(...);` is conditional.
            if re.search(r"\b(?:if|else|for|while|case|default)\b", body[start:match.start()]):
                continue
            return body[:match.end()]
    return body


# ---------------------------------------------------------------------------
# Binding libraries (src/Bindings/*/binding.toml) and managed-file parsers


_REGISTRY = None
MANAGED_BANNER = "GENERATED FILE - do not edit"
DEFAULT_LIBRARY = "Kenshi"


def library_registry(project_root=PROJECT_ROOT):
    """The binding libraries discovered by tools/bindings/bindgen/registry.py."""
    global _REGISTRY
    if _REGISTRY is None:
        import sys
        sys.path.insert(0, str(pathlib.Path(project_root) / "tools" / "bindings"))
        from bindgen import registry as bindgen_registry
        _REGISTRY = bindgen_registry.discover(project_root)
    return _REGISTRY


def library_for_path(path, project_root=PROJECT_ROOT):
    """The library config whose source directory contains ``path``, or None."""
    path = pathlib.Path(path)
    if not path.is_absolute():
        path = pathlib.Path(project_root) / path
    resolved = path.resolve()
    for config in library_registry(project_root):
        try:
            resolved.relative_to(config.source_dir.resolve())
            return config
        except ValueError:
            continue
    return None


def library_name_for_path(path, project_root=PROJECT_ROOT):
    """Library name for a binding source: its binding.toml, else its src/Bindings/<dir>, else Kenshi."""
    config = library_for_path(path, project_root)
    if config is not None:
        return config.name
    parts = pathlib.Path(path).parts
    if "Bindings" in parts:
        index = parts.index("Bindings")
        if index + 2 < len(parts):
            return parts[index + 1]
    return DEFAULT_LIBRARY


def library_lua_table(name, project_root=PROJECT_ROOT):
    for config in library_registry(project_root):
        if config.name == name:
            return config.lua_table
    return ""


def is_managed_source(text):
    return MANAGED_BANNER in text[:600]


BANNER_SOURCE = re.compile(r"^//\s*Source:\s+(\S+)\s+(class|struct|template)\s+(\S+)", re.MULTILINE)
# The optional ", args N" says Lua passes only the first N C++ arguments: a defaulted argument
# Lua cannot express ends the call there (ListBox::addItem(name), Any data = Any::Null).
PROVENANCE_LINE = re.compile(r"^//\s*(\S.*?)\s+->\s+(.+?)\s+\[([^\]]+?):(\d+),\s*(\w+)(?:,\s*args\s+(\d+))?\]\s*$", re.MULTILINE)
FIELD_PROVENANCE_LINE = re.compile(r"^//\s*([A-Za-z_][\w:]*)::(\w+):\s+(.+?)\s+\[([^\]]+?):(\d+)\]\s*$", re.MULTILINE)
LUA_CONTRACT_LINE = re.compile(r"^\s*//\s*lua:\s*(\w+)\s*\((.*?)\)\s*(?:->\s*(.*?))?\s*$", re.MULTILINE)
FUNCTION_START = re.compile(
    r"^(?:static\s+)?int\s+(?:(\w+Binding)::)?(\w+)\s*\(\s*lua_State\s*\*\s*\w+\b[^)]*\)\s*$", re.MULTILINE
)


def parse_banner(text):
    """``// Source: ogre/OgreNode.h class Ogre::Node`` -> {"header", "kind", "type"} or None."""
    match = BANNER_SOURCE.search(text)
    if not match:
        return None
    return {"header": match.group(1), "kind": match.group(2), "type": match.group(3)}


def parse_provenance_signature(text):
    """``Ogre::Node::yaw(const Ogre::Radian & angle, TransformSpace relativeTo = TS_LOCAL) const``.

    Returns {"owner", "name", "params": [{"type", "name", "default"}], "const"}.
    """
    paren = text.find("(")
    if paren < 0:
        return None
    depth, index = 1, paren + 1
    while index < len(text) and depth:
        if text[index] == "(":
            depth += 1
        elif text[index] == ")":
            depth -= 1
        index += 1
    head = text[:paren].strip()
    params_text = text[paren + 1:index - 1]
    tail = text[index:].strip()
    owner, _, name = head.rpartition("::")
    params = []
    for item in split_top_level(params_text):
        item = item.strip()
        if not item:
            continue
        default = None
        if "=" in item:
            item, default = (part.strip() for part in item.split("=", 1))
        match = re.match(r"^(.*?[\s*&>])\s*(\w+)$", item)
        if match and match.group(1).strip() not in {"const", "unsigned", "signed"}:
            params.append({"type": normalize_type(match.group(1)), "name": match.group(2), "default": default})
        else:
            params.append({"type": normalize_type(item), "name": "", "default": default})
    return {"owner": owner, "name": name, "params": params, "const": tail.startswith("const")}


def lua_name_of_function(binding, function, class_prefix):
    """Lua member a generated callback implements.

    ``int XBinding::yaw(lua_State* L)`` -> ("method", "yaw"); ``static int
    SceneNode_yaw_1(lua_State* L, ...)`` -> ("helper", "yaw"); ``XBinding::construct``
    and ``SceneNode_SceneNode_0`` -> ("constructor", class); ``SceneNode_meta_mul`` ->
    ("metamethod", "mul").
    """
    if binding:
        if function == "construct":
            return "constructor", class_prefix
        # The emitter prefixes a dispatcher whose Lua name clashes with another C++ member of the
        # binding class (a static beside an instance method, or getInstance beside the receiver
        # accessor); the Lua name is the unprefixed one.
        for prefix in ("static_", "method_"):
            if function.startswith(prefix):
                return "method", function[len(prefix):]
        return "method", function
    if class_prefix and function.startswith(class_prefix + "_"):
        rest = function[len(class_prefix) + 1:]
        if rest.startswith("get_") or rest.startswith("set_"):
            return "accessor", rest[4:]
        if rest.startswith("meta_"):
            return "metamethod", rest[5:]
        rest = re.sub(r"_\d+$", "", rest)
        if rest == class_prefix:
            return "constructor", class_prefix
        return "helper", rest
    return "other", function


def parse_provenance(text, class_prefix=""):
    """Exact signatures recorded by the emitter's provenance lines (plan 6.4 item 5).

    Returns {"methods": {lua_name: [signature, ...]}, "constructors": [signature, ...],
    "fields": {name: {"type", "header", "line"}}} where a signature holds
    ``owner``, ``name``, ``params``, ``const``, ``returns``, ``header``, ``line``,
    ``link`` and ``lua_name``. Provenance lines precede the callback they describe,
    so each is attached to the next generated function.
    """
    result = {"methods": {}, "constructors": [], "fields": {}}
    functions = [(m.start(), m.group(1), m.group(2)) for m in FUNCTION_START.finditer(text)]
    for match in PROVENANCE_LINE.finditer(text):
        parsed = parse_provenance_signature(match.group(1))
        if not parsed:
            continue
        signature = dict(parsed, returns=normalize_type(match.group(2)), header=match.group(3),
                         line=int(match.group(4)), link=match.group(5))
        if match.group(6) is not None:
            signature["params"] = signature["params"][:int(match.group(6))]
        following = next(((binding, function) for start, binding, function in functions if start > match.end()), None)
        if following is None:
            continue
        kind, lua_name = lua_name_of_function(following[0], following[1], class_prefix)
        signature["lua_name"] = lua_name
        if kind == "constructor":
            result["constructors"].append(signature)
        elif kind in ("method", "helper"):
            result["methods"].setdefault(lua_name, []).append(signature)
    for match in FIELD_PROVENANCE_LINE.finditer(text):
        result["fields"][match.group(2)] = {
            "owner": match.group(1), "type": normalize_type(match.group(3)),
            "header": match.group(4), "line": int(match.group(5)),
        }
    return result


def parse_lua_contracts(text):
    """``// lua: name(args) -> rets`` comments of a hand-written companion."""
    contracts = {}
    for match in LUA_CONTRACT_LINE.finditer(text):
        contracts[match.group(1)] = {"args": match.group(2).strip(), "returns": (match.group(3) or "").strip()}
    return contracts


SKIP_LINE = re.compile(r"^\s*line\s+(\d+):\s+(.+?)\s+(\w+)\(\.\.\.\)\s+-\s+(.+)$", re.MULTILINE)
SKIP_PROPERTY_LINE = re.compile(r"^\s*line\s+(\d+):\s+(\w+)\s+\((.+)\)\s+-\s+(.+)$", re.MULTILINE)


def parse_skip_blocks(text):
    """Skipped members from a binding source: ({"methods": [...], "properties": [...]})."""
    methods, properties = [], []
    for block in re.finditer(r"/\*\s*Skipped methods needing manual binding:\s*(.*?)\*/", text, re.DOTALL):
        for match in SKIP_LINE.finditer(block.group(1)):
            methods.append({"line": int(match.group(1)), "returns": match.group(2).strip(),
                            "name": match.group(3), "reason": match.group(4).strip()})
    for block in re.finditer(r"/\*\s*Skipped properties needing manual binding:\s*(.*?)\*/", text, re.DOTALL):
        for match in SKIP_PROPERTY_LINE.finditer(block.group(1)):
            properties.append({"line": int(match.group(1)), "name": match.group(2),
                               "type": match.group(3).strip(), "reason": match.group(4).strip()})
    return {"methods": methods, "properties": properties}


class LibraryTypeMapper:
    """Map the C++ spellings in a managed library's provenance lines to Lua types.

    Uses the library's binding.toml type rules (tables, values, shared_ptr, strings,
    scalar aliases), the inventory's C++-to-Lua class map and the registered enum
    tables. Returns (lua_type, nullable); unmapped types come back as ``?<type>``.
    """

    def __init__(self, config, cpp_to_lua, lua_enums, model=None):
        self.config = config
        self.cpp_to_lua = dict(cpp_to_lua)
        self.lua_enums = set(lua_enums)
        # The committed model resolves scalar typedefs (Ogre::ResourceHandle) and names
        # every enum, so an enum without a registered Lua table maps to integer.
        self.model_typedefs = (model or {}).get("typedefs", {})
        self.model_enums = set((model or {}).get("enums", {}))
        self.model_classes = (model or {}).get("classes", {})
        self.number_aliases = {name for name in config.scalar_aliases if name.endswith("Real")}
        self.integer_aliases = set(config.scalar_aliases) - self.number_aliases
        self.string_types = set(STRING_TYPES) | set(config.strings)
        self.table_types = {cpp: config.lua_type(spec["lua"]) for cpp, spec in config.tables.items()}
        self.value_types = {cpp: config.lua_type(spec["lua"]) for cpp, spec in config.values.items()}
        self.shared_types = {}
        for cpp, spec in config.shared_ptr.items():
            lua = config.lua_type(spec["lua"])
            self.shared_types[cpp] = lua
            self.shared_types[cpp.split("::")[-1]] = lua
            self.shared_types["SharedPtr<" + spec["element"] + ">"] = lua
            if config.namespace:
                self.shared_types[config.namespace + "::SharedPtr<" + spec["element"] + ">"] = lua

    def qualify(self, name):
        if "::" not in name and self.config.namespace:
            return self.config.namespace + "::" + name
        return name

    def accepted_type(self, cpp_type, lua_type):
        """An argument's Lua type widened by what its reader also accepts: the types C++ converts
        to it implicitly (a Degree where a Radian is expected, plan 4.2) and, for a table math
        type, the plain tables configured as its luals_literal."""
        text = normalize_type(cpp_type)
        if "*" in text or (text.endswith("&") and not re.search(r"\bconst\b", text)):
            return lua_type
        base = re.sub(r"\b(?:const|volatile|struct|class)\s*", "", text).rstrip("& ").strip()
        qualified = next((name for name in (base, self.qualify(base)) if name in self.model_classes), None)
        parts = lua_type.split("|")
        extra = []
        if qualified in self.value_types:
            for method in self.model_classes[qualified].get("methods", []):
                if (not method.get("ctor") or method.get("explicit") or method.get("template")
                        or method.get("access", "public") != "public" or len(method.get("params", [])) != 1):
                    continue
                source, _ = self.lua_type(method["params"][0]["type"])
                # The same sources the emitter's converting_sources reads: value and table types,
                # strings and numbers; an enum or a borrowed object is not converted.
                readable = set(self.value_types.values()) | set(self.table_types.values()) | {"string", "integer", "number"}
                if source in readable:
                    extra.append(source)
        if qualified in self.table_types:
            literal = self.config.tables[qualified].get("luals_literal", "")
            if literal:
                extra.append(literal)
        for item in extra:
            if item not in parts:
                parts.append(item)
        return "|".join(parts)

    def is_scalar(self, lua_type):
        """Lua types a call cannot change in place: number, boolean and enum values."""
        return lua_type in ("boolean", "integer", "number") or lua_type in self.lua_enums

    def fillable(self, lua_type):
        """Lua types a call can fill in place: table math types, value types and shared pointers."""
        return lua_type in set(self.table_types.values()) | set(self.value_types.values()) | set(self.shared_types.values())

    def enum_table(self, base):
        """Lua enum table for a C++ enum: Ogre::Node::TransformSpace -> Ogre.Node.TransformSpace."""
        candidates = [base, self.qualify(base)]
        # An enum struct's nested Enum (MyGUI::TextureUsage::Enum) is the struct's own table.
        candidates += [name[:-len("::Enum")] for name in list(candidates)
                       if name.endswith("::Enum") and name[:-len("::Enum")] in getattr(self.config, "enum_structs", ())]
        for candidate in candidates:
            parts = candidate.split("::")
            if self.config.namespace and parts and parts[0] == self.config.namespace:
                lua = ".".join([self.config.lua_table] + parts[1:]) if self.config.lua_table else ".".join(parts[1:])
            else:
                lua = ".".join(parts)
            if lua in self.lua_enums:
                return lua
        return None

    def lua_type(self, cpp_type):
        text = normalize_type(cpp_type)
        pair = re.match(r"^(?:const\s+)?std::pair<(.*)>\s*&?$", text)
        if pair:
            # std::pair keeps its C++ shape in Lua: a table with first and second.
            parts = split_top_level(pair.group(1))
            if len(parts) == 2:
                first, _ = self.lua_type(parts[0])
                second, _ = self.lua_type(parts[1])
                return "{first: %s, second: %s}" % (first, second), False
        pointers = re.sub(r"<.*>", "", text).count("*")
        base = re.sub(r"\b(?:const|volatile|struct|class|enum)\s*", "", text).rstrip("*& ").strip()
        if base in {"char", "wchar_t"} and pointers == 1:
            return "string", False
        if base == "void":
            return ("lightuserdata", True) if pointers else (None, False)
        if base in {"bool", "BOOL"}:
            return "boolean", False
        if base in INTEGER_TYPES or base in self.integer_aliases or base.endswith("size_t"):
            return "integer", False
        if base in NUMBER_TYPES or base in self.number_aliases:
            return "number", False
        for candidate in (base, self.qualify(base)):
            typedef = self.model_typedefs.get(candidate)
            if typedef and not typedef.get("base"):
                canonical = typedef.get("canonical", "")
                if canonical == "bool":
                    return "boolean", False
                if canonical in NUMBER_TYPES:
                    return "number", False
                if canonical in INTEGER_TYPES:
                    return "integer", False
        if base in self.string_types or self.qualify(base) in self.string_types:
            return "string", False
        arrays = getattr(self.config, "lua_arrays", {})
        for candidate in (base, self.qualify(base)):
            if candidate in arrays and pointers == 0:
                # A std::vector passed by value is a Lua array of its elements (binding.toml lua_arrays).
                element, _ = self.lua_type(arrays[candidate]["element"])
                return element + "[]", False
        for mapping in (self.table_types, self.value_types):
            for candidate in (base, self.qualify(base)):
                if candidate in mapping:
                    return mapping[candidate], pointers > 0
        for candidate in (base, self.qualify(base)):
            if candidate in self.shared_types:
                return self.shared_types[candidate], False
        for candidate in (base, self.qualify(base)):
            if candidate in self.cpp_to_lua:
                return self.cpp_to_lua[candidate], pointers > 0
        enum = self.enum_table(base)
        if enum and pointers == 0:
            return enum, False
        if pointers == 0 and (base in self.model_enums or self.qualify(base) in self.model_enums):
            # The emitter reads and pushes enums as integers; no Lua table is registered for this one.
            return "integer", False
        return "?" + base + ("*" * pointers), False


def provenance_signature(signature, mapper, static=False, out_params="skip", out_scalars="skip"):
    """Lua contract {"params": [...], "returns": [...]} for a provenance signature.

    With out_params = "fill" (OgreBindingsPlan.md 4.7) an argument the call fills keeps its
    position and type, as in C++. A number, boolean or enum the call fills is not a Lua
    argument under out_scalars = "return"; its value follows the result instead.
    """
    params = []
    extra_returns = []
    for index, param in enumerate(signature.get("params", [])):
        lua_type, nullable = mapper.lua_type(param["type"])
        if lua_type is None:
            lua_type = "any"
        text = param["type"]
        mutable = (text.endswith("&") or text.endswith("*")) and not re.search(r"\bconst\b", text)
        if out_params == "fill" and mutable:
            inner, _ = mapper.lua_type(re.sub(r"[\s*&]+$", "", text))
            if mapper.is_scalar(inner):
                if out_scalars == "return":
                    extra_returns.append(inner)
                    continue
            elif mapper.fillable(inner):
                params.append({
                    "name": param["name"] or "arg%d" % (index + 1),
                    "type": inner,
                    "optional": param.get("default") is not None,
                })
                continue
        lua_type = mapper.accepted_type(param["type"], lua_type)
        if nullable and param.get("default") in ("0", "NULL", "nullptr"):
            lua_type = lua_type + "|nil"
        params.append({
            "name": param["name"] or "arg%d" % (index + 1),
            "type": lua_type,
            "optional": param.get("default") is not None,
        })
    returns = []
    if signature.get("returns") and signature["returns"] != "void":
        lua_type, nullable = mapper.lua_type(signature["returns"])
        if lua_type:
            returns.append(lua_type + ("|nil" if nullable else ""))
    contract = {"params": params, "returns": returns, "type_source": "provenance"}
    if extra_returns:
        # Ordered results: the call's own result, then each number slot in C++ order.
        contract["return_values"] = returns + extra_returns
    if static:
        contract["static"] = True
    return contract
