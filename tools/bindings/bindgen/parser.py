"""libclang front-end (OgreBindingsPlan.md section 6.1).

Builds one umbrella translation unit per library from the configured headers,
parses it the way MSVC2010 sees it (C++03, MS compatibility, the VS2010 and
Windows SDK 7.1 headers as system include dirs, function bodies parsed so
inline definitions resolve) and turns the cursor tree into the binding model.
KenshiLib's RVA, offset and vtable comments are harvested from the header text
by line after parsing.

libclang is imported lazily so that every other command works without it.
"""

import collections
import fnmatch
import os
import pathlib
import re
import time

from . import PROJECT_ROOT, BindgenError
from . import model as model_module
from .linkcheck import LinkIndex

LIBCLANG_INSTALL_HINT = (
    "libclang is required for 'parse' only. Install it with:\n"
    "    python -m pip install -r tools/bindings/requirements.txt\n"
    "or point KENSHILUA_LIBCLANG (or --libclang) at a libclang.dll."
)

DEFAULT_VC10_INCLUDE = r"C:\Program Files (x86)\Microsoft Visual Studio 10.0\VC\include"
DEFAULT_SDK71_INCLUDE = r"C:\Program Files\Microsoft SDKs\Windows\v7.1\Include"
DEFAULT_BOOST_ROOT = r"C:\boost\boost_1_60_0"

# Defines MSVC2010 sets for a /MD Unicode build plus KenshiLua.vcxproj's own.
PROJECT_DEFINES = [
    "NDEBUG", "_WINDOWS", "_USRDLL", "_CRT_SECURE_NO_WARNINGS",
    "_MT", "_DLL", "UNICODE", "_UNICODE", "BOOST_USE_WINDOWS_H",
    # src/framework.h sets these before <windows.h>.
    "WIN32_LEAN_AND_MEAN", "NOMINMAX",
    # Boost 1.60's clang intrinsics branch references std::is_assignable, which the
    # VS2010 STL lacks; MSVC never takes that branch. Declarations are unaffected.
    "BOOST_TT_DISABLE_INTRINSICS",
]

SDK_INCLUDE_RELATIVE = "extern/KenshiLib/Include"

RVA_RE = re.compile(r"RVA\s*=\s*(0x[0-9A-Fa-f]+)")
VTABLE_RE = re.compile(r"vtable offset\s*=\s*(0x[0-9A-Fa-f]+)")
MEMBER_OFFSET_RE = re.compile(r"//\s*(0x[0-9A-Fa-f]+)\s+Member")
STATIC_MEMBER_RE = re.compile(r"RVA\s*=\s*(0x[0-9A-Fa-f]+)\s+Static Member")
BASE_OFFSET_RE = re.compile(r"//\s*([A-Za-z_][\w:]*)\s+offset\s*=\s*(0x[0-9A-Fa-f]+),\s*length\s*=\s*(0x[0-9A-Fa-f]+)")
MACRO_CALL_RE = re.compile(r"\b([A-Z_][A-Z0-9_]{2,})\s*\(")
# Leading identifiers only (not the ones after "::"), so "HardwareBuffer::Usage" qualifies its first
# component to "Ogre::HardwareBuffer::Usage" while "std::string" stays untouched because "std" is in
# no scope map.
IDENT_RE = re.compile(r"(?<![\w:])([A-Za-z_]\w*)")


PRUNE_KEEP = {"inputs", "classes", "enums", "typedefs", "types", "free_functions", "diagnostics", "parser",
              "fields", "methods", "params", "values", "bases"}


def prune(value):
    """Drop empty, false and null entries so the committed model stays compact.

    Readers use ``.get(key, default)``. Integer zeros are kept (``value is False``
    is an identity test), as are the structural keys in PRUNE_KEEP.
    """
    if isinstance(value, dict):
        result = {}
        for key, item in value.items():
            item = prune(item)
            if key in PRUNE_KEEP or not (item is None or item is False or item == "" or item == [] or item == {}):
                result[key] = item
        return result
    if isinstance(value, list):
        return [prune(item) for item in value]
    return value


def qualify_spelling(spelling, *scopes):
    """Qualify bare identifiers in a libclang type spelling using scope name maps.

    libclang prints types as written (``const Degree &``); the emitter needs them
    fully qualified (``const Ogre::Degree &``). ``scopes`` are dicts from bare name
    to qualified name, innermost first.
    """
    def replace(match):
        name = match.group(1)
        for scope in scopes:
            if scope and name in scope:
                return scope[name]
        return name

    return IDENT_RE.sub(replace, spelling)


class ParseError(BindgenError):
    pass


def load_cindex(libclang_path=None):
    try:
        from clang import cindex
    except ImportError:
        raise ParseError("the Python package 'libclang' is not installed.\n" + LIBCLANG_INSTALL_HINT)
    path = libclang_path or os.environ.get("KENSHILUA_LIBCLANG")
    if path:
        try:
            cindex.Config.set_library_file(path)
        except Exception as error:  # already configured, or bad path
            raise ParseError("cannot use libclang at %s: %s" % (path, error))
    return cindex


def clang_args(config, project_root=PROJECT_ROOT, vc10=None, sdk71=None, boost_root=None):
    project_root = pathlib.Path(project_root)
    include_root = project_root / SDK_INCLUDE_RELATIVE
    vc10 = vc10 or os.environ.get("KENSHILUA_VC10_INCLUDE", DEFAULT_VC10_INCLUDE)
    sdk71 = sdk71 or os.environ.get("KENSHILUA_SDK71_INCLUDE", DEFAULT_SDK71_INCLUDE)
    boost_root = boost_root or os.environ.get("BOOST_ROOT", DEFAULT_BOOST_ROOT)
    args = [
        "-x", "c++",
        "--target=x86_64-pc-windows-msvc",
        "-fms-compatibility", "-fms-extensions", "-fms-compatibility-version=16.00",
        "-std=c++03", "-fdelayed-template-parsing",
        "-ferror-limit=0",
    ]
    for define in PROJECT_DEFINES + list(config.defines):
        args.append("-D" + define)
    include_dirs = [
        include_root,
        include_root / "ogre",
        include_root / "ogre" / "Overlay",
        include_root / "ois",
        include_root / "mygui",
        pathlib.Path(boost_root),
    ]
    # The library's own header root, as the project lists the ogre and mygui dirs.
    if config.header_root and config.header_root_path not in include_dirs:
        include_dirs.append(config.header_root_path)
    for extra in config.include_dirs:
        include_dirs.append(project_root / extra)
    for directory in include_dirs:
        args += ["-I", str(directory)]
    args += ["-isystem", vc10, "-isystem", sdk71]
    return args


def configured_files(config):
    """Expand [headers] files (globs allowed) relative to the header root, minus exclude."""
    root = config.header_root_path
    result = []
    for pattern in config.files:
        if any(ch in pattern for ch in "*?["):
            matches = sorted(p.relative_to(root).as_posix() for p in root.glob(pattern) if p.is_file())
            if not matches:
                raise ParseError("[headers] files pattern '%s' matches nothing under %s" % (pattern, root))
            result.extend(matches)
        else:
            if not (root / pattern).is_file():
                raise ParseError("[headers] file '%s' not found under %s" % (pattern, root))
            result.append(pattern)
    excluded = []
    for relative in result:
        if any(fnmatch.fnmatchcase(relative, pattern) or relative == pattern for pattern in config.exclude):
            excluded.append(relative)
    return [relative for relative in result if relative not in excluded]


def umbrella_source(config):
    lines = []
    for entry in config.prelude:
        if entry.startswith("#"):
            lines.append(entry)
        elif entry.startswith("<") or entry.startswith('"'):
            lines.append("#include " + entry)
        else:
            lines.append("#include <%s>" % entry)
    for relative in configured_files(config):
        lines.append("#include <%s%s>" % (config.include_prefix, relative))
    return "\n".join(lines) + "\n"


def apply_text_patches(config, cindex):
    """Return unsaved_files entries for headers with configured text patches."""
    unsaved = []
    for patch in config.text_patches:
        path = config.header_root_path / patch["file"]
        if not path.is_file():
            raise ParseError("text patch target missing: %s" % path)
        text = path.read_text(encoding="utf-8", errors="replace")
        patched, count = re.subn(patch["pattern"], patch["replacement"], text)
        if count == 0:
            raise ParseError("text patch for %s matched nothing: %s" % (patch["file"], patch["pattern"]))
        unsaved.append((str(path), patched))
    return unsaved


def _norm(path):
    return str(path).replace("\\", "/")


class HeaderText:
    """Header lines by file, for KenshiLib comment harvesting and macro detection."""

    def __init__(self, overrides=None):
        self.cache = {}
        self.overrides = {_norm(path).lower(): text for path, text in (overrides or [])}

    def lines(self, path):
        key = _norm(path).lower()
        if key not in self.cache:
            if key in self.overrides:
                text = self.overrides[key]
            else:
                try:
                    text = pathlib.Path(path).read_text(encoding="utf-8", errors="replace")
                except OSError:
                    text = ""
            self.cache[key] = text.splitlines()
        return self.cache[key]

    def line(self, path, number):
        lines = self.lines(path)
        if 1 <= number <= len(lines):
            return lines[number - 1]
        return ""


class Parser:
    def __init__(self, config, cindex, project_root=PROJECT_ROOT, lenient=False, libclang_path=None):
        self.config = config
        self.cindex = cindex
        self.project_root = pathlib.Path(project_root)
        self.lenient = lenient
        self.libclang_path = libclang_path
        self.include_root = (self.project_root / SDK_INCLUDE_RELATIVE).resolve()
        self.header_root = config.header_root_path.resolve()
        self.model = model_module.new_model(config.name)
        self.link = LinkIndex.from_config(config) if (config.link_defs or config.link_lib) else LinkIndex(config.library_name)
        self.headers = None
        self.types = {}
        self.diagnostics = []
        self.parse_seconds = 0.0

    # Paths

    def relative_to_root(self, path):
        try:
            return pathlib.Path(path).resolve().relative_to(self.header_root).as_posix()
        except ValueError:
            return ""

    def relative_to_include(self, path):
        try:
            return pathlib.Path(path).resolve().relative_to(self.include_root).as_posix()
        except ValueError:
            return ""

    def in_header_root(self, path):
        return bool(path) and bool(self.relative_to_root(path))

    def in_include_root(self, path):
        return bool(path) and bool(self.relative_to_include(path))

    def classify_file(self, path):
        if not path:
            return "cmdline"
        if self.in_header_root(path):
            return "library"
        if self.in_include_root(path):
            return "sdk"
        lowered = _norm(path).lower()
        if "boost" in lowered:
            return "boost"
        if "visual studio 10.0" in lowered:
            return "vc10-stl"
        if "microsoft sdks" in lowered:
            return "sdk71"
        if "/lib/clang/" in lowered or "clang/native" in lowered:
            return "clang-builtin"
        return "other"

    # Entry point

    def parse(self):
        cindex = self.cindex
        args = clang_args(self.config, self.project_root)
        source = umbrella_source(self.config)
        unsaved = [("%s_umbrella.cpp" % self.config.name, source)] + apply_text_patches(self.config, cindex)
        self.headers = HeaderText(unsaved[1:])
        index = cindex.Index.create()
        started = time.time()
        tu = index.parse(unsaved[0][0], args=args, unsaved_files=unsaved, options=0)
        self.parse_seconds = time.time() - started
        self.collect_diagnostics(tu)
        self.walk(tu)
        self.finish(tu, args, source)
        return self.model

    def collect_diagnostics(self, tu):
        counts = collections.Counter()
        library_errors = []
        for diag in tu.diagnostics:
            severity = {2: "warning", 3: "error", 4: "fatal"}.get(diag.severity, "note")
            if severity == "note":
                continue
            path = diag.location.file.name if diag.location.file else ""
            category = self.classify_file(path)
            counts[(severity, category)] += 1
            entry = {"severity": severity, "category": category, "file": _norm(path),
                     "line": diag.location.line, "message": diag.spelling}
            self.diagnostics.append(entry)
            if severity in ("error", "fatal") and category in ("library", "cmdline"):
                library_errors.append(entry)
        self.model["diagnostics"] = {
            "errors": sum(n for (sev, _), n in counts.items() if sev == "error"),
            "fatals": sum(n for (sev, _), n in counts.items() if sev == "fatal"),
            "warnings": sum(n for (sev, _), n in counts.items() if sev == "warning"),
            "by_category": {"%s/%s" % key: n for key, n in sorted(counts.items())},
        }
        if library_errors and not self.lenient:
            lines = ["%s:%d: %s" % (e["file"], e["line"], e["message"]) for e in library_errors[:20]]
            raise ParseError("%d error(s) inside the configured headers (use --lenient to continue):\n  %s"
                             % (len(library_errors), "\n  ".join(lines)))

    # Cursor helpers

    def qualified_name(self, cursor):
        CursorKind = self.cindex.CursorKind
        parts = []
        node = cursor
        while node is not None and node.kind != CursorKind.TRANSLATION_UNIT:
            if node.kind in (CursorKind.NAMESPACE, CursorKind.CLASS_DECL, CursorKind.STRUCT_DECL,
                             CursorKind.CLASS_TEMPLATE, CursorKind.UNION_DECL, CursorKind.ENUM_DECL,
                             CursorKind.CLASS_TEMPLATE_PARTIAL_SPECIALIZATION):
                if node.spelling:
                    parts.append(node.spelling)
            elif node.kind in (CursorKind.CXX_METHOD, CursorKind.FUNCTION_DECL, CursorKind.CONSTRUCTOR,
                               CursorKind.DESTRUCTOR, CursorKind.FIELD_DECL, CursorKind.VAR_DECL,
                               CursorKind.ENUM_CONSTANT_DECL, CursorKind.CONVERSION_FUNCTION,
                               CursorKind.FUNCTION_TEMPLATE, CursorKind.TYPEDEF_DECL):
                parts.append(node.spelling)
            node = node.semantic_parent
        return "::".join(reversed(parts))

    def location_of(self, cursor):
        loc = cursor.location
        path = loc.file.name if loc.file else ""
        return path, loc.line

    def header_of(self, cursor):
        path, line = self.location_of(cursor)
        header = self.relative_to_root(path) or self.relative_to_include(path)
        return header, line, path

    def access_of(self, cursor):
        Access = self.cindex.AccessSpecifier
        return {Access.PUBLIC: "public", Access.PROTECTED: "protected", Access.PRIVATE: "private"}.get(
            cursor.access_specifier, "public")

    def type_info(self, ctype, scope=None):
        """Describe a clang type: spelling, canonical, base declaration, pointer depth, reference, const."""
        TypeKind = self.cindex.TypeKind
        CursorKind = self.cindex.CursorKind
        canonical = ctype.get_canonical()
        info = {
            "type": qualify_spelling(ctype.spelling, scope, self.namespace_names),
            "canonical": canonical.spelling,
            "base": "",
            "base_kind": "",
            "pointer": 0,
            "reference": "",
            "const": False,
            "array": None,
        }
        node = canonical
        if node.kind in (TypeKind.LVALUEREFERENCE, TypeKind.RVALUEREFERENCE):
            info["reference"] = "lvalue" if node.kind == TypeKind.LVALUEREFERENCE else "rvalue"
            node = node.get_pointee()
        if node.kind in (TypeKind.CONSTANTARRAY, TypeKind.INCOMPLETEARRAY):
            info["array"] = node.element_count if node.kind == TypeKind.CONSTANTARRAY else -1
            node = node.element_type
            info["pointer"] += 1
        while node.kind == TypeKind.POINTER:
            info["pointer"] += 1
            node = node.get_pointee()
        info["const"] = node.is_const_qualified()
        info["pointee_canonical"] = node.spelling
        decl = node.get_declaration()
        if decl is not None and decl.kind != CursorKind.NO_DECL_FOUND and decl.spelling:
            qualified = self.qualified_name(decl)
            kinds = {CursorKind.CLASS_DECL: "class", CursorKind.STRUCT_DECL: "struct", CursorKind.ENUM_DECL: "enum",
                     CursorKind.UNION_DECL: "union", CursorKind.CLASS_TEMPLATE: "template",
                     CursorKind.TYPEDEF_DECL: "typedef"}
            info["base"] = qualified
            info["base_kind"] = kinds.get(decl.kind, "other")
            self.remember_type(decl, qualified, info["base_kind"])
            # Template specialisations such as Ogre::SharedPtr<Ogre::Material>
            if node.get_num_template_arguments() > 0:
                args = []
                for index in range(node.get_num_template_arguments()):
                    targ = node.get_template_argument_type(index)
                    args.append(targ.spelling if targ.kind != TypeKind.INVALID else "?")
                info["template_args"] = args
        return info

    def remember_type(self, decl, qualified, kind):
        if qualified in self.types:
            return
        header, line, path = self.header_of(decl)
        self.types[qualified] = {
            "kind": kind,
            "header": header,
            "line": line,
            "in_library": self.in_header_root(path),
            "in_sdk": self.in_include_root(path),
        }

    def default_text(self, param):
        tokens = [t.spelling for t in param.get_tokens()]
        if "=" not in tokens:
            return None
        index = tokens.index("=")
        text = " ".join(tokens[index + 1:])
        text = re.sub(r"\s*([(.:])\s*", r"\1", text)
        text = re.sub(r"\s*([)])", r"\1", text)
        return text.replace("( ", "(").replace(" )", ")").strip()

    def default_symbols(self, param):
        CursorKind = self.cindex.CursorKind
        symbols = []
        seen = set()

        def visit(node):
            for child in node.get_children():
                if child.kind in (CursorKind.DECL_REF_EXPR, CursorKind.MEMBER_REF_EXPR, CursorKind.CALL_EXPR,
                                  CursorKind.UNEXPOSED_EXPR, CursorKind.CXX_FUNCTIONAL_CAST_EXPR):
                    ref = child.referenced
                    if ref is not None and ref.kind in (CursorKind.VAR_DECL, CursorKind.CONSTRUCTOR,
                                                        CursorKind.FUNCTION_DECL, CursorKind.CXX_METHOD):
                        qualified = self.qualified_name(ref)
                        mangled = ref.mangled_name or ""
                        key = (qualified, mangled)
                        if key not in seen and qualified:
                            seen.add(key)
                            definition = ref.get_definition()
                            is_inline = definition is not None or ref.kind == CursorKind.ENUM_CONSTANT_DECL
                            status, evidence = self.link.status(mangled, is_inline=is_inline)
                            symbols.append({"name": qualified, "mangled": mangled, "kind": ref.kind.name.lower(),
                                            "link": status})
                visit(child)

        visit(param)
        return symbols

    def params_of(self, cursor, scope=None):
        params = []
        for index, param in enumerate(cursor.get_arguments()):
            info = self.type_info(param.type, scope)
            info["name"] = param.spelling or ("arg%d" % (index + 1))
            info["default"] = self.default_text(param)
            info["default_symbols"] = self.default_symbols(param) if info["default"] is not None else []
            params.append(info)
        return params

    def macro_of(self, cursor, name):
        path, line = self.location_of(cursor)
        text = self.headers.line(path, line)
        if name and name in text:
            return ""
        match = MACRO_CALL_RE.search(text)
        return match.group(1) if match else ""

    def comment_of(self, cursor):
        path, line = self.location_of(cursor)
        text = self.headers.line(path, line)
        comment = text.split("//", 1)[1] if "//" in text else ""
        rva = RVA_RE.search(comment)
        vtable = VTABLE_RE.search(comment)
        return {
            "rva": rva.group(1) if rva else None,
            "vtable_offset": vtable.group(1) if vtable else None,
            "comment": comment.strip(),
        }

    def field_offset_of(self, cursor):
        path, line = self.location_of(cursor)
        text = self.headers.line(path, line)
        match = STATIC_MEMBER_RE.search(text)
        if match:
            return None, match.group(1)
        match = MEMBER_OFFSET_RE.search(text)
        return (match.group(1) if match else None), None

    def declaration_has_body(self, path, line):
        """True when the declaration starting at ``line`` reaches '{' before ';' past its parameter list."""
        lines = self.headers.lines(path)
        depth = 0
        seen_params = False
        for number in range(line, min(line + 12, len(lines) + 1)):
            code = lines[number - 1].split("//", 1)[0]
            for char in code:
                if char == "(":
                    depth += 1
                elif char == ")":
                    depth -= 1
                    if depth == 0:
                        seen_params = True
                elif seen_params and depth == 0:
                    if char == "{":
                        return True
                    if char == ";":
                        return False
        return False

    def template_member_definitions(self, owner, path):
        key = (owner, _norm(path).lower())
        cache = self.__dict__.setdefault("_template_member_cache", {})
        if key not in cache:
            short = owner.split("::")[-1]
            pattern = re.compile(r"\b" + re.escape(short) + r"\s*<[^<>()]*>\s*::\s*(~?\w+|operator\s*[^\s(]+)\s*\(")
            names = set()
            for line in self.headers.lines(path):
                code = line.split("//", 1)[0]
                for match in pattern.finditer(code):
                    names.add(match.group(1).replace(" ", ""))
            cache[key] = names
        return cache[key]

    def is_deprecated(self, cursor):
        try:
            return cursor.availability == self.cindex.AvailabilityKind.DEPRECATED
        except Exception:
            return False

    # Walk

    def walk(self, tu):
        CursorKind = self.cindex.CursorKind
        self.class_cursors = {}
        self.enum_cursors = []
        self.typedef_cursors = []
        self.free_function_cursors = []
        self.namespace_names = {}
        self.template_definitions = set()
        namespace = self.config.namespace

        def visit(cursor, in_namespace):
            for child in cursor.get_children():
                kind = child.kind
                if kind == CursorKind.NAMESPACE:
                    if child.spelling == namespace or (not namespace and False):
                        visit(child, True)
                    elif in_namespace:
                        visit(child, True)
                    continue
                if kind == CursorKind.LINKAGE_SPEC:
                    visit(child, in_namespace)
                    continue
                path, _ = self.location_of(child)
                if not self.in_include_root(path):
                    continue
                if namespace and not in_namespace:
                    continue
                # Without a namespace (Kenshi) only the library's own headers contribute
                # enums, typedefs and operators; classes are selected by file later.
                library_only = not namespace and not self.in_header_root(path)
                if kind in (CursorKind.CLASS_DECL, CursorKind.STRUCT_DECL, CursorKind.CLASS_TEMPLATE):
                    if child.is_definition() or kind == CursorKind.CLASS_TEMPLATE:
                        self.collect_class(child)
                elif kind in (CursorKind.CXX_METHOD, CursorKind.FUNCTION_TEMPLATE, CursorKind.CONSTRUCTOR,
                              CursorKind.DESTRUCTOR) and child.is_definition():
                    # Out-of-class member definitions of class templates (SharedPtr<T>::unique):
                    # libclang does not link the in-class declaration to them.
                    parent = child.semantic_parent
                    if parent is not None and parent.kind == CursorKind.CLASS_TEMPLATE:
                        self.template_definitions.add((self.qualified_name(parent), child.spelling,
                                                       len(list(child.get_arguments()))))
                elif library_only:
                    continue
                elif kind == CursorKind.ENUM_DECL and child.is_definition():
                    self.enum_cursors.append((child, ""))
                elif kind == CursorKind.TYPEDEF_DECL:
                    self.typedef_cursors.append(child)
                elif kind in (CursorKind.FUNCTION_DECL, CursorKind.FUNCTION_TEMPLATE) and child.spelling.startswith("operator"):
                    self.free_function_cursors.append(child)

        visit(tu.cursor, not namespace)
        # Bare-name map for qualifying spellings: namespace-level classes, typedefs and enums.
        for qualified, cursor in self.class_cursors.items():
            parent = cursor.semantic_parent
            if parent is None or parent.kind not in (CursorKind.CLASS_DECL, CursorKind.STRUCT_DECL, CursorKind.CLASS_TEMPLATE):
                self.namespace_names.setdefault(cursor.spelling, qualified)
        for cursor in self.typedef_cursors:
            qualified = self.qualified_name(cursor)
            if "::" in qualified:
                self.namespace_names.setdefault(cursor.spelling, qualified)
        for cursor, owner in self.enum_cursors:
            if not owner and cursor.spelling:
                qualified = self.qualified_name(cursor)
                if "::" in qualified:
                    self.namespace_names.setdefault(cursor.spelling, qualified)

    def class_scope(self, cursor, seen=None):
        """Bare names visible inside a class body: its nested types and those of its bases."""
        CursorKind = self.cindex.CursorKind
        seen = seen if seen is not None else set()
        qualified = self.qualified_name(cursor)
        if qualified in seen:
            return {}
        seen.add(qualified)
        scope = {}
        for child in cursor.get_children():
            if child.kind in (CursorKind.CLASS_DECL, CursorKind.STRUCT_DECL, CursorKind.ENUM_DECL,
                              CursorKind.TYPEDEF_DECL, CursorKind.CLASS_TEMPLATE) and child.spelling:
                scope.setdefault(child.spelling, self.qualified_name(child))
        for base in self.bases_of(cursor):
            base_cursor = self.class_cursors.get(base["name"])
            if base_cursor is not None:
                for name, value in self.class_scope(base_cursor, seen).items():
                    scope.setdefault(name, value)
        return scope

    def collect_class(self, cursor):
        CursorKind = self.cindex.CursorKind
        qualified = self.qualified_name(cursor)
        if not qualified:
            return
        existing = self.class_cursors.get(qualified)
        if existing is not None:
            # A class template is collected from its forward declaration too; keep the definition.
            if existing.is_definition() or not cursor.is_definition():
                return
        self.class_cursors[qualified] = cursor
        for child in cursor.get_children():
            if child.kind in (CursorKind.CLASS_DECL, CursorKind.STRUCT_DECL, CursorKind.CLASS_TEMPLATE):
                if child.is_definition() and child.spelling:
                    self.collect_class(child)
            elif child.kind == CursorKind.ENUM_DECL and child.is_definition() and child.spelling:
                self.enum_cursors.append((child, qualified))
            elif child.kind == CursorKind.FRIEND_DECL:
                for friend in child.get_children():
                    if friend.kind == CursorKind.FUNCTION_DECL and friend.spelling.startswith("operator"):
                        self.free_function_cursors.append(friend)

    def wanted_classes(self):
        """Allowlisted classes plus their bases, or every class of the configured files."""
        wanted = set()
        configured = [rule.name for rule in self.config.classes]
        configured += list(self.config.polymorphic_push)
        configured += [self.resolve_typedef(name) for name in self.config.shared_ptr]
        configured += list(self.config.values) + list(self.config.tables)
        configured += list(self.config.singletons)
        files = set(configured_files(self.config))
        if not self.config.classes:
            for qualified, cursor in self.class_cursors.items():
                header, _, path = self.header_of(cursor)
                if self.in_header_root(path) and self.relative_to_root(path) in files:
                    wanted.add(qualified)
        for name in configured:
            if name in self.class_cursors:
                wanted.add(name)
            else:
                template = name.split("<", 1)[0]
                if template in self.class_cursors:
                    wanted.add(template)
        pending = list(wanted)
        while pending:
            name = pending.pop()
            cursor = self.class_cursors.get(name)
            if cursor is None:
                continue
            for base in self.bases_of(cursor):
                base_name = base["name"]
                if base_name in self.class_cursors and base_name not in wanted:
                    wanted.add(base_name)
                    pending.append(base_name)
        return wanted

    def resolve_typedef(self, name):
        for cursor in self.typedef_cursors:
            if self.qualified_name(cursor) == name:
                return self.type_info(cursor.underlying_typedef_type)["base"] or name
        return name

    def bases_of(self, cursor):
        CursorKind = self.cindex.CursorKind
        bases = []
        for child in cursor.get_children():
            if child.kind != CursorKind.CXX_BASE_SPECIFIER:
                continue
            tokens = [t.spelling for t in child.get_tokens()]
            decl = child.type.get_declaration()
            name = self.qualified_name(decl) if decl is not None and decl.spelling else child.type.spelling
            bases.append({
                "name": name,
                "type": child.type.spelling,
                "access": self.access_of(child),
                "virtual": "virtual" in tokens,
            })
        return bases

    def finish(self, tu, args, source):
        CursorKind = self.cindex.CursorKind
        wanted = self.wanted_classes()
        missing = [rule.name for rule in self.config.classes if rule.name not in self.class_cursors
                   and rule.name.split("<", 1)[0] not in self.class_cursors]
        if missing:
            raise ParseError("configured classes not found in the parsed headers: %s" % ", ".join(sorted(missing)))
        for qualified in sorted(wanted):
            self.model["classes"][qualified] = self.class_record(self.class_cursors[qualified])
        for cursor, owner in self.enum_cursors:
            record = self.enum_record(cursor, owner)
            if record:
                self.model["enums"][record["qualified"]] = record
        for cursor in self.typedef_cursors:
            name = self.qualified_name(cursor)
            if name:
                info = self.type_info(cursor.underlying_typedef_type)
                self.model["typedefs"][name] = {"type": info["type"], "canonical": info["canonical"],
                                                "base": info["base"]}
        for cursor in self.free_function_cursors:
            _, _, path = self.header_of(cursor)
            if not self.in_header_root(path):
                continue
            record = self.function_record(cursor, owner="", free=True)
            if record:
                self.model["free_functions"].append(record)
        self.model["free_functions"].sort(key=lambda r: (r["name"], r["header"], r["line"]))
        self.model["types"] = {name: info for name, info in sorted(self.types.items())}
        # Deterministic: no timings or machine paths, so a re-parse of unchanged inputs is a no-op commit.
        self.model["parser"] = {
            "libclang": getattr(self.cindex, "__version__", "") or self.libclang_version(),
            "args": [a for a in args if not (len(a) > 1 and a[1] == ":") and not a.startswith("/")],
            "umbrella": source,
        }
        inputs = {self.config.path.relative_to(self.project_root).as_posix()}
        inputs.update(self.link.sources)
        for include in tu.get_includes():
            path = include.include.name if include.include else ""
            relative = self.relative_to_include(path)
            if relative:
                inputs.add(SDK_INCLUDE_RELATIVE + "/" + relative)
        self.model["inputs"] = sorted(inputs)
        self.model["inputs_sha256"] = model_module.hash_inputs(self.project_root, self.model["inputs"])
        self.model = prune(self.model)

    def libclang_version(self):
        try:
            import importlib.metadata
            return importlib.metadata.version("libclang")
        except Exception:
            return ""

    # Records

    def class_record(self, cursor):
        CursorKind = self.cindex.CursorKind
        qualified = self.qualified_name(cursor)
        header, line, path = self.header_of(cursor)
        outer = ""
        parent = cursor.semantic_parent
        if parent is not None and parent.kind in (CursorKind.CLASS_DECL, CursorKind.STRUCT_DECL, CursorKind.CLASS_TEMPLATE):
            outer = self.qualified_name(parent)
        record = {
            "name": cursor.spelling,
            "qualified": qualified,
            "kind": "struct" if cursor.kind == CursorKind.STRUCT_DECL else "class",
            "is_template": cursor.kind == CursorKind.CLASS_TEMPLATE,
            "template_params": [],
            "header": header,
            "line": line,
            "outer": outer,
            "namespace": qualified.rsplit("::", 1)[0] if "::" in qualified and not outer else "",
            "is_abstract": bool(cursor.is_abstract_record()) if cursor.kind != CursorKind.CLASS_TEMPLATE else False,
            "bases": self.bases_of(cursor),
            "base_offsets": {},
            "fields": [],
            "methods": [],
            "nested_classes": [],
            "enums": [],
            "typedefs": {},
        }
        if cursor.kind == CursorKind.CLASS_TEMPLATE:
            for child in cursor.get_children():
                if child.kind in (CursorKind.TEMPLATE_TYPE_PARAMETER, CursorKind.TEMPLATE_NON_TYPE_PARAMETER):
                    record["template_params"].append(child.spelling)
        overload_counts = collections.Counter()
        scope = self.class_scope(cursor)
        for child in cursor.get_children():
            kind = child.kind
            if kind == CursorKind.CXX_ACCESS_SPEC_DECL:
                continue
            if kind in (CursorKind.CLASS_DECL, CursorKind.STRUCT_DECL):
                if child.is_definition() and child.spelling:
                    record["nested_classes"].append(self.qualified_name(child))
                continue
            if kind == CursorKind.ENUM_DECL:
                if child.spelling:
                    record["enums"].append(self.qualified_name(child))
                continue
            if kind == CursorKind.TYPEDEF_DECL:
                info = self.type_info(child.underlying_typedef_type, scope)
                record["typedefs"][child.spelling] = info["canonical"]
                continue
            if kind == CursorKind.FIELD_DECL or (kind == CursorKind.VAR_DECL):
                record["fields"].append(self.field_record(child, kind == CursorKind.VAR_DECL, scope))
                continue
            if kind in (CursorKind.CXX_METHOD, CursorKind.CONSTRUCTOR, CursorKind.DESTRUCTOR,
                        CursorKind.CONVERSION_FUNCTION, CursorKind.FUNCTION_TEMPLATE):
                method = self.function_record(child, owner=qualified, free=False,
                                              is_template_class=record["is_template"], scope=scope)
                if method:
                    overload_counts[method["name"]] += 1
                    method["overload_index"] = overload_counts[method["name"]] - 1
                    record["methods"].append(method)
        for method in record["methods"]:
            method["overload_count"] = overload_counts[method["name"]]
        # Base offsets from KenshiLib comments inside the class body.
        text_lines = self.headers.lines(path)
        extent_end = cursor.extent.end.line
        for number in range(line, min(extent_end, len(text_lines)) + 1):
            match = BASE_OFFSET_RE.search(text_lines[number - 1])
            if match and any(base["name"].split("::")[-1] == match.group(1).split("::")[-1] for base in record["bases"]):
                record["base_offsets"][match.group(1)] = {"offset": match.group(2), "length": match.group(3)}
        return record

    def field_record(self, cursor, is_static, scope=None):
        CursorKind = self.cindex.CursorKind
        info = self.type_info(cursor.type, scope)
        offset, static_rva = self.field_offset_of(cursor)
        _, line = self.location_of(cursor)
        # A static const member with an in-class initialiser needs no definition.
        has_initializer = is_static and any(
            child.kind.is_expression() or child.kind == CursorKind.UNEXPOSED_EXPR for child in cursor.get_children())
        record = {
            "name": cursor.spelling,
            "access": self.access_of(cursor),
            "static": is_static,
            "line": line,
            "offset": offset,
            "mangled": cursor.mangled_name or "" if is_static else "",
            "deprecated": self.is_deprecated(cursor),
            "macro": self.macro_of(cursor, cursor.spelling),
        }
        record.update({k: v for k, v in info.items() if k in ("type", "canonical", "base", "base_kind", "pointer",
                                                                 "reference", "const", "array", "template_args")})
        if is_static:
            status, evidence = self.link.status(record["mangled"], is_inline=has_initializer and info["const"], rva=static_rva)
            record["link"] = {"status": status, "evidence": evidence}
            record["rva"] = static_rva
        return record

    def function_record(self, cursor, owner, free, is_template_class=False, scope=None):
        CursorKind = self.cindex.CursorKind
        name = cursor.spelling
        if not name:
            return None
        header, line, path = self.header_of(cursor)
        is_template = cursor.kind == CursorKind.FUNCTION_TEMPLATE
        inner = cursor
        is_ctor = cursor.kind == CursorKind.CONSTRUCTOR
        is_dtor = cursor.kind == CursorKind.DESTRUCTOR
        is_conversion = cursor.kind == CursorKind.CONVERSION_FUNCTION
        definition = cursor.get_definition()
        is_inline = cursor.is_definition() or definition is not None
        if not is_inline and is_template_class:
            # With -fdelayed-template-parsing libclang reports many class template member
            # bodies as non-definitions and hides out-of-class definitions, so read the
            # header text: a body brace before the terminating semicolon, or an
            # "Owner<T>::name(" definition elsewhere in the file.
            is_inline = (self.declaration_has_body(path, line)
                         or name in self.template_member_definitions(owner, path))
        mangled = "" if (is_template or is_template_class) else (cursor.mangled_name or "")
        comment = self.comment_of(cursor)
        status, evidence = self.link.status(mangled, is_inline=is_inline, rva=comment["rva"])
        if (is_template or is_template_class) and not is_inline:
            status, evidence = "unknown", {"source": "template"}
        if not free and cursor.is_pure_virtual_method() and status in ("missing", "unknown"):
            # A pure virtual has no body to export; a call through the object pointer goes
            # through the vtable of the object's own class (MyGUI::RenderManager::getViewSize).
            status, evidence = "virtual", {"source": "pure virtual, called through the vtable"}
        try:
            variadic = cursor.type.is_function_variadic()
        except Exception:
            variadic = False
        record = {
            "name": name,
            "owner": owner,
            "declared_in": owner,
            "free": free,
            "header": header,
            "line": line,
            "access": self.access_of(cursor) if not free else "public",
            "return": self.type_info(cursor.result_type, scope) if not (is_ctor or is_dtor) else {"type": "void", "canonical": "void", "base": "", "base_kind": "", "pointer": 0, "reference": "", "const": False, "array": None},
            "params": self.params_of(cursor, scope),
            "const": bool(cursor.is_const_method()) if not free else False,
            "static": bool(cursor.is_static_method()) if not free else True,
            "virtual": bool(cursor.is_virtual_method()) if not free else False,
            "pure": bool(cursor.is_pure_virtual_method()) if not free else False,
            "inline": bool(is_inline),
            "template": bool(is_template),
            "variadic": bool(variadic),
            "operator": name.startswith("operator") and not (name[8:9].isalnum() or name[8:9] == "_") or is_conversion,
            "conversion": is_conversion,
            "ctor": is_ctor,
            "dtor": is_dtor,
            "explicit": bool(cursor.is_explicit_method()) if is_ctor else False,
            "converting": bool(cursor.is_converting_constructor()) if is_ctor else False,
            "deprecated": self.is_deprecated(cursor),
            "macro": self.macro_of(cursor, name.split("operator")[-1] if name.startswith("operator") else name),
            "mangled": mangled,
            "link": {"status": status, "evidence": evidence},
            "rva": comment["rva"],
            "vtable_offset": comment["vtable_offset"],
            "overload_index": 0,
            "overload_count": 1,
        }
        if is_conversion:
            record["operator"] = True
        return record

    def enum_record(self, cursor, owner):
        header, line, path = self.header_of(cursor)
        if not self.in_include_root(path):
            return None
        qualified = self.qualified_name(cursor)
        values = []
        for child in cursor.get_children():
            if child.kind == self.cindex.CursorKind.ENUM_CONSTANT_DECL:
                values.append({"name": child.spelling, "value": child.enum_value})
        return {
            "name": cursor.spelling,
            "qualified": qualified,
            "owner": owner,
            "header": header,
            "line": line,
            "in_library": self.in_header_root(path),
            "values": values,
        }


def parse_library(config, project_root=PROJECT_ROOT, lenient=False, libclang_path=None):
    cindex = load_cindex(libclang_path)
    parser = Parser(config, cindex, project_root, lenient=lenient, libclang_path=libclang_path)
    model = parser.parse()
    return model, parser
