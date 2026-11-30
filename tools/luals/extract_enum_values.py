"""C++ enum value extractor for KenshiLib headers.

Extracts accurate numeric values for enums declared in KenshiLib header files
and extensions declared in assets/config/fcs.def.

An initializer is evaluated as a constant expression: integer and character
literals, earlier enumerators, object-like and one-parameter #define macros
(such as MYGUI_FLAG), and the operators | & ^ << >> + - * ~. An enumerator whose
value cannot be evaluated is left out, and so are the implicit ones after it, so
a registered binding that needs it fails resolution instead of receiving a
guessed value.
"""

import ast
import pathlib
import re

PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
INCLUDE_DIR = PROJECT_ROOT / "extern" / "KenshiLib" / "Include"
FCS_DEF = PROJECT_ROOT / "assets" / "config" / "fcs.def"
BINDINGS_DIR = PROJECT_ROOT / "src" / "Bindings"

DEFINE = re.compile(r'^[ \t]*#[ \t]*define[ \t]+(\w+)(\([ \t]*(\w+)[ \t]*\))?[ \t]+([^\n]+)$', re.MULTILINE)
MACRO_CALL = re.compile(r'\b(\w+)\s*\(([^()]*)\)')
IDENTIFIER = re.compile(r'\b[A-Za-z_]\w*\b')
QUALIFIED_NAME = re.compile(r'\b\w+(?:::\w+)+\b')
INTEGER_SUFFIX = re.compile(r'\b(0[xX][0-9a-fA-F]+|\d+)[uUlL]+\b')
OCTAL_LITERAL = re.compile(r'\b0([0-7]+)\b')
MAX_MACRO_PASSES = 16

BINARY_OPERATORS = {
    ast.BitOr: lambda left, right: left | right,
    ast.BitAnd: lambda left, right: left & right,
    ast.BitXor: lambda left, right: left ^ right,
    ast.LShift: lambda left, right: left << right,
    ast.RShift: lambda left, right: left >> right,
    ast.Add: lambda left, right: left + right,
    ast.Sub: lambda left, right: left - right,
    ast.Mult: lambda left, right: left * right,
}
UNARY_OPERATORS = {
    ast.USub: lambda value: -value,
    ast.UAdd: lambda value: value,
    ast.Invert: lambda value: ~value,
}


def strip_comments(text):
    text = re.sub(r'//[^\n]*', '', text)
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.DOTALL)
    return text


def collect_macros(texts):
    """Maps each #define name to (parameter or None, body); the first definition wins."""
    macros = {}
    for text in texts:
        for match in DEFINE.finditer(text):
            name, _, parameter, body = match.groups()
            macros.setdefault(name, (parameter, body.strip()))
    return macros


def expand_macros(expression, macros):
    for _ in range(MAX_MACRO_PASSES):
        changed = False

        def expand_call(match):
            nonlocal changed
            macro = macros.get(match.group(1))
            if macro is None or macro[0] is None:
                return match.group(0)
            changed = True
            parameter, body = macro
            return "(" + re.sub(r'\b' + re.escape(parameter) + r'\b', "(" + match.group(2) + ")", body) + ")"

        def expand_name(match):
            nonlocal changed
            macro = macros.get(match.group(0))
            if macro is None or macro[0] is not None:
                return match.group(0)
            changed = True
            return "(" + macro[1] + ")"

        expression = MACRO_CALL.sub(expand_call, expression)
        expression = IDENTIFIER.sub(expand_name, expression)
        if not changed:
            break
    return expression


def evaluate(expression, lookup, macros):
    """The value of an enumerator initializer, or None when it is not a constant expression
    this parser can read. lookup(name) returns a known enumerator's value or None."""
    unresolved = []

    def substitute_qualified(match):
        value = lookup(match.group(0))
        if value is None:
            unresolved.append(match.group(0))
            return match.group(0)
        return "(" + str(value) + ")"

    text = expand_macros(expression, macros)
    text = QUALIFIED_NAME.sub(substitute_qualified, text)
    if unresolved:
        return None
    text = INTEGER_SUFFIX.sub(r'\1', text)
    text = OCTAL_LITERAL.sub(r'0o\1', text)
    try:
        tree = ast.parse(text.strip(), mode="eval")
    except SyntaxError:
        return None

    def walk(node):
        if isinstance(node, ast.Expression):
            return walk(node.body)
        if isinstance(node, ast.Constant):
            if isinstance(node.value, bool):
                return None
            if isinstance(node.value, int):
                return node.value
            if isinstance(node.value, str) and len(node.value) == 1:
                return ord(node.value)
            return None
        if isinstance(node, ast.Name):
            return lookup(node.id)
        if isinstance(node, ast.BinOp) and type(node.op) in BINARY_OPERATORS:
            left, right = walk(node.left), walk(node.right)
            if left is None or right is None:
                return None
            return BINARY_OPERATORS[type(node.op)](left, right)
        if isinstance(node, ast.UnaryOp) and type(node.op) in UNARY_OPERATORS:
            value = walk(node.operand)
            return None if value is None else UNARY_OPERATORS[type(node.op)](value)
        return None

    try:
        return walk(tree)
    except (ValueError, OverflowError):
        return None


def enum_owner_paths(content):
    """Track lexical namespace/class owners, allowing class export macros."""
    token = re.compile(
        r'\bnamespace\s+(\w+)\s*\{'
        r'|\b(?:class|struct)\s+(?:\w+\s+)?(\w+)[^;{}]*\{'
        r'|\benum\s+(?:class\s+)?\w*\s*\{'
        r'|[{}]'
    )
    stack = []
    owners = {}
    for match in token.finditer(content):
        text = match.group(0)
        if text == '}':
            if stack:
                stack.pop()
        elif text.startswith('enum'):
            owners[match.start()] = '::'.join(name for name in stack if name)
            stack.append('')
        else:
            stack.append(match.group(1) or match.group(2) or '')
    return owners


def parse_header_enums(include_dir=INCLUDE_DIR):
    """Parse all enum definitions from KenshiLib header files and fcs.def."""
    if not include_dir.is_dir():
        raise FileNotFoundError(
            "KenshiLib include directory not found: {0}. "
            "Initialize submodules with: git submodule update --init --recursive".format(include_dir)
        )

    headers = sorted(include_dir.rglob("*.h"))
    if not headers:
        raise ValueError(
            "KenshiLib include directory contains no headers: {0}. "
            "Initialize submodules with: git submodule update --init --recursive".format(include_dir)
        )

    enum_values = {}  # key -> int or (scope, key) -> int

    # Macros may be defined in a different header from the enum that uses them.
    contents = [strip_comments(header.read_text(encoding="utf-8", errors="ignore")) for header in headers]
    macros = collect_macros(contents)

    for content in contents:
        owner_paths = enum_owner_paths(content)

        # Tokenize by class/struct/enum to track current class scope
        # Find all enum blocks, capturing preceding class name if nested
        class_pos = [(m.start(), m.group(1)) for m in re.finditer(r'\b(?:class|struct)\s+(\w+)', content)]

        enum_matches = re.finditer(
            r'\benum\s+(?:class\s+)?(\w+)?\s*\{([^}]+)\}',
            content,
            re.MULTILINE
        )

        for match in enum_matches:
            pos = match.start()
            enum_name = match.group(1) or ""
            body = match.group(2)

            # Find closest preceding class
            parent_class = ""
            for cp, cname in reversed(class_pos):
                if cp < pos:
                    parent_class = cname
                    break

            # None after an initializer that cannot be evaluated: that enumerator and the
            # implicit ones after it have no known value.
            current_val = 0
            local_values = {}

            def lookup(name):
                if name in local_values:
                    return local_values[name]
                return enum_values.get(name)

            items = body.split(',')
            for item in items:
                item = item.strip()
                if not item:
                    continue
                if '=' in item:
                    parts = item.split('=', 1)
                    key = parts[0].strip()
                    current_val = evaluate(parts[1].strip(), lookup, macros)
                else:
                    key = item.strip()

                key = key.split()[0] if key else ""
                if current_val is None:
                    continue
                if key and re.match(r'^\w+$', key):
                    local_values[key] = current_val
                    # Complete paths disambiguate library enums such as
                    # OIS::Type from identically named enums in other headers.
                    owner = owner_paths.get(pos, '')
                    if owner:
                        enum_values[f"{owner}::{key}"] = current_val
                        if enum_name:
                            enum_values[f"{owner}::{enum_name}::{key}"] = current_val
                    if key not in enum_values:
                        enum_values[key] = current_val
                    if enum_name:
                        enum_values[f"{enum_name}::{key}"] = current_val
                    if parent_class and enum_name:
                        enum_values[f"{parent_class}::{enum_name}::{key}"] = current_val
                    if parent_class:
                        enum_values[f"{parent_class}::{key}"] = current_val
                    current_val += 1

    # Ingest custom enum extensions defined in assets/config/fcs.def
    if FCS_DEF.is_file():
        content = FCS_DEF.read_text(encoding="utf-8", errors="ignore")
        content = strip_comments(content)
        for match in re.finditer(r'\benum\s+(?:class\s+)?(\w+)?\s*\{([^}]+)\}', content, re.MULTILINE):
            enum_name = match.group(1) or ""
            for item in match.group(2).split(','):
                item = item.strip()
                if not item:
                    continue
                if '=' in item:
                    parts = item.split('=', 1)
                    key = parts[0].strip()
                    val_str = parts[1].strip()
                    try:
                        val_str_clean = re.sub(r'[uUlL]', '', val_str).strip()
                        current_val = int(val_str_clean, 0)
                        if key not in enum_values:
                            enum_values[key] = current_val
                        if enum_name:
                            enum_values[f"{enum_name}::{key}"] = current_val
                    except Exception:
                        pass

    return enum_values


def match_enum_bindings():
    try:
        values = parse_header_enums()
    except (FileNotFoundError, ValueError) as exc:
        print("Enum extraction failed: " + str(exc))
        return 1
    content = "\n".join(
        path.read_text(encoding="utf-8", errors="ignore")
        for path in sorted(BINDINGS_DIR.rglob("*EnumBinding.cpp"))
    )
    set_enums = re.findall(r'setEnum\(\s*L\s*,\s*"([^"]+)"\s*,\s*([^)]+)\);', content)

    matched = 0
    unmatched = []

    for key, cxx_sym in set_enums:
        cxx_sym = cxx_sym.strip()
        val = None
        if cxx_sym in values:
            val = values[cxx_sym]
        else:
            parts = cxx_sym.split("::")
            # Try progressively shorter scopes while retaining the longest
            # available owner path, avoiding collisions between common enum
            # names such as Enum::None.
            for start in range(1, len(parts) - 1):
                candidate = "::".join(parts[start:])
                if candidate in values:
                    val = values[candidate]
                    break

        if val is None and key in values:
            val = values[key]

        if val is None:
            try:
                val = int(cxx_sym, 0)
            except ValueError:
                pass

        if val is not None:
            matched += 1
        else:
            unmatched.append((key, cxx_sym))

    print(f"Total in enum binding sources: {len(set_enums)}")
    print(f"Matched with exact header values: {matched} / {len(set_enums)} ({matched * 100 // len(set_enums)}%)")
    if unmatched:
        print(f"Unmatched count: {len(unmatched)}")
        print(f"Sample unmatched (first 10): {unmatched[:10]}")
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(match_enum_bindings())
