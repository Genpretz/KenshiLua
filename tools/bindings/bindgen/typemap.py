"""Type classification shared by the emitter and explain (OgreBindingsPlan.md 4.2, 6.4).

A ``TypeRef`` describes one C++ type as the model records it and decides the Lua
representation: scalar, string, table math type, owned value, borrowed object,
SharedPtr, special, unbound library type or unknown.
"""

import pathlib
import re

INTEGER_CANONICALS = {
    "int", "unsigned int", "short", "unsigned short", "long", "unsigned long", "long long",
    "unsigned long long", "char", "signed char", "unsigned char", "__int64", "unsigned __int64",
    "wchar_t", "char16_t", "char32_t",
}
NUMBER_CANONICALS = {"float", "double", "long double"}

# Lua name for a bound operator (kenshilib_headers.OPERATOR_NAMES reversed) and the
# Lua 5.1 metamethod that aliases it, when one exists.
OPERATOR_LUA_NAMES = {
    "+": "add", "-": "sub", "*": "mul", "/": "div", "%": "mod", "==": "eq", "!=": "ne",
    "<": "lt", "<=": "le", ">": "gt", ">=": "ge", "=": "assign", "+=": "add_assign",
    "-=": "sub_assign", "*=": "mul_assign", "/=": "div_assign", "[]": "index", "()": "call",
    "!": "not", "&&": "and", "||": "or", "++": "inc", "--": "dec", "->": "arrow",
    "|": "bor", "&": "band", "^": "bxor", "|=": "bor_assign", "&=": "band_assign", "^=": "bxor_assign",
}
UNARY_LUA_NAMES = {"-": "unm", "+": "plus", "*": "deref"}
METAMETHOD_ALIASES = {"add": "__add", "sub": "__sub", "mul": "__mul", "div": "__div", "mod": "__mod",
                      "unm": "__unm", "eq": "__eq", "lt": "__lt", "le": "__le"}
# Operators Lua derives from the metamethods above, or that have no Lua meaning.
REDUNDANT_OPERATORS = {"ne", "gt", "ge", "plus", "assign", "call", "not", "and", "or", "inc", "dec", "deref", "arrow"}


def cpp03(spelling):
    """Close nested template brackets the way MSVC2010 requires."""
    while ">>" in spelling:
        spelling = spelling.replace(">>", "> >")
    return spelling


def strip_cv_ref(spelling):
    text = spelling.strip()
    text = re.sub(r"\bconst\b", "", text)
    text = re.sub(r"\bvolatile\b", "", text)
    text = text.replace("&", "").replace("*", "")
    return re.sub(r"\s+", " ", text).strip()


def template_instance(config, base, template_args):
    """MyGUI::types::TPoint with ["int"] -> "MyGUI::types::TPoint<int>" when that instance is configured."""
    if not base or not template_args:
        return ""
    name = "%s<%s>" % (base, ", ".join(arg.strip() for arg in template_args))
    if name in config.values or name in config.tables or name in config.class_rules:
        return name
    return ""


def value_spelling(spelling):
    """Type spelling usable for a local variable: no references, no top-level const."""
    text = spelling.strip()
    text = text.replace("&", "").strip()
    text = re.sub(r"^const\s+", "", text)
    text = re.sub(r"\s+const$", "", text)
    text = re.sub(r"\s+\*", "*", text)
    return cpp03(re.sub(r"\s+", " ", text).strip())


class KnownBinding:
    def __init__(self, cpp_type, binding, header, metatable, library=""):
        self.cpp_type = cpp_type
        self.binding = binding
        self.header = header
        self.metatable = metatable
        self.library = library


BANNER_SOURCE_RE = re.compile(r"^//\s*Source:\s+(\S+)\s+(?:class|struct|template)\s+(\S+)", re.MULTILINE)
METATABLE_RE = re.compile(r'getMetatableName\s*\(\)\s*\{?\s*return\s*"([^"]+)"')
BINDING_CLASS_RE = re.compile(r"\b(?:class|struct)\s+(\w+Binding)\b")


def discover_known_bindings(project_root, registry_namespaces=None):
    """Scan src/Bindings/**/*Binding.h for wrapped types (plan 6.3, discover_known_bindings)."""
    project_root = pathlib.Path(project_root)
    src_root = project_root / "src"
    bindings_dir = src_root / "Bindings"
    known = {}
    namespaces = registry_namespaces or {}
    if not bindings_dir.is_dir():
        return known
    for path in sorted(bindings_dir.rglob("*Binding.h")):
        text = path.read_text(encoding="utf-8", errors="ignore")
        metatable_match = METATABLE_RE.search(text)
        if not metatable_match:
            continue
        metatable = metatable_match.group(1)
        binding_match = BINDING_CLASS_RE.search(text)
        binding = binding_match.group(1) if binding_match else path.stem
        header = path.relative_to(src_root).as_posix()
        library_dir = path.relative_to(bindings_dir).parts[0]
        source = BANNER_SOURCE_RE.search(text)
        candidates = []
        if source:
            candidates.append(source.group(2))
        lua_type = metatable[len("KenshiLua."):] if metatable.startswith("KenshiLua.") else metatable
        if "." in lua_type:
            table, _, rest = lua_type.partition(".")
            namespace = namespaces.get(table, table)
            candidates.append(namespace + "::" + rest.replace("_", "::"))
            candidates.append(namespace + "::" + rest)
        else:
            candidates.append(lua_type)
            if "_" in lua_type:
                candidates.append(lua_type.replace("_", "::"))
        for cpp_type in candidates:
            known.setdefault(cpp_type, KnownBinding(cpp_type, binding, header, metatable, library_dir))
    return known


class TypeRef:
    """One classified C++ type."""

    def __init__(self, record, env, owner=None):
        self.record = record
        self.env = env
        self.spelling = record.get("type", "")
        self.canonical = record.get("canonical", "")
        self.base = record.get("base", "")
        self.base_kind = record.get("base_kind", "")
        self.pointer = record.get("pointer", 0)
        self.reference = record.get("reference", "")
        self.const = record.get("const", False)
        self.array = record.get("array")
        self.template_args = record.get("template_args", [])
        instance = template_instance(env.config, self.base, self.template_args)
        if instance:
            # const IntPoint & and TPoint<int> & both name the configured instance; generated
            # code spells it out in full.
            bare = strip_cv_ref(self.spelling)
            self.spelling = self.spelling.replace(bare, instance, 1) if bare else instance
            self.base = instance
            self.template_args = []
        self.owner = owner
        self.category, self.detail = self.classify()

    # Derived properties

    @property
    def bare(self):
        return strip_cv_ref(self.spelling)

    @property
    def is_void(self):
        return self.category == "void"

    @property
    def is_pointer(self):
        return self.pointer > 0

    @property
    def is_reference(self):
        return bool(self.reference)

    @property
    def is_indirect(self):
        return self.is_pointer or self.is_reference

    @property
    def mutable_indirect(self):
        return self.is_indirect and not self.const

    def shared_ptr_spelling(self):
        spec = self.env.config.shared_ptr[self.detail]
        return cpp03("%s<%s>" % (self.env.shared_ptr_template, spec["element"]))

    def value_type(self):
        """Spelling for a by-value local of this type."""
        if self.category == "string":
            return "const char*"
        if self.category == "shared_ptr":
            return self.shared_ptr_spelling()
        text = value_spelling(self.spelling)
        if self.pointer and not text.endswith("*"):
            text = text + "*" * self.pointer
        return text

    def pointee_spelling(self):
        """Qualified class name for templates: checkObject<T>."""
        if self.category == "shared_ptr":
            return self.shared_ptr_spelling()
        return cpp03(self.base or self.bare)

    def lua_name(self):
        """Lua-facing type name for comments and error messages."""
        env = self.env
        cat = self.category
        if cat in ("bool",):
            return "boolean"
        if cat in ("integer", "number", "enum"):
            return "number" if cat == "number" else ("integer" if cat == "integer" else self.detail.split("::")[-1])
        if cat == "string":
            return "string"
        if cat == "table":
            return env.config.tables[self.detail]["lua"]
        if cat == "value":
            return env.config.values[self.detail]["lua"]
        if cat == "shared_ptr":
            return env.config.shared_ptr[self.detail]["lua"]
        if cat == "bound":
            return env.lua_type_of(self.detail)
        if cat == "special":
            return self.detail
        if cat == "lightuserdata":
            return "lightuserdata"
        return self.bare

    # Classification

    def classify(self):
        env = self.env
        config = env.config
        canonical = self.canonical.strip()
        if canonical == "void" or (not canonical and self.spelling.strip() == "void"):
            return "void", ""
        pointee_canonical = self.record.get("pointee_canonical", "")
        bare = self.bare
        # char pointers are strings
        if self.pointer == 1 and self.base_kind == "" and re.sub(r"\bconst\b", "", pointee_canonical or canonical).replace("*", "").strip() == "char":
            return "string", "const char*"
        if not self.array and self.pointer <= 1:
            # Scalars by value or reference; a single non-const pointer to a scalar is an
            # out parameter candidate (plan 4.7) and keeps its scalar category.
            scalar = self.scalar_canonical() if not self.pointer else re.sub(r"\s+", " ", re.sub(r"\bconst\b", "", pointee_canonical)).strip()
            char_like = scalar in ("char", "signed char", "unsigned char", "wchar_t")
            if (not self.pointer or (not self.const and not char_like)) and scalar:
                if scalar == "bool":
                    return "bool", "bool"
                if scalar in INTEGER_CANONICALS and scalar != "char":
                    return "integer", scalar
                if scalar in NUMBER_CANONICALS:
                    return "number", scalar
        # strings by name or canonical std::basic_string<char>
        if not self.pointer:
            for name in config.strings:
                if bare == name or bare == name.split("::")[-1] and self.base_kind == "typedef":
                    return "string", name
            pointee = pointee_canonical or canonical
            if re.sub(r"\bconst\b", "", pointee).replace("&", "").strip().startswith("std::basic_string<char"):
                return "string", "std::string"
        base = self.base
        if self.base_kind == "enum" and base:
            return "enum", base
        if base in config.enum_structs and not self.pointer:
            return "enum", base
        if not self.pointer and bare in config.lua_arrays:
            return "array", bare
        # Pointers to table and value types keep their category (the pointer flag makes them a
        # raw-pointer return or an out parameter) instead of falling through to "bound".
        if base in config.tables:
            return "table", base
        if base in config.values:
            return "value", base
        if base and base in config.special:
            return "special", base
        if base == env.shared_ptr_template and self.template_args:
            element = self.template_args[0].strip()
            for name, spec in config.shared_ptr.items():
                if spec["element"] == element:
                    return "shared_ptr", name
            return "unknown", bare
        if base == "std::pair" and len(self.template_args) == 2 and not self.pointer:
            return "pair", bare
        if base and env.is_bound(base) and self.pointer <= 1:
            return "bound", base
        if base and env.known.get(base) and self.pointer <= 1:
            return "bound", base
        if self.pointer == 1 and config.unknown_pointer == "lightuserdata" and self.base_kind in ("class", "struct", "union", "template", ""):
            return "lightuserdata", bare
        if base and env.is_library_type(base) and self.base_kind in ("class", "struct") and config.unknown_pointer == "skip":
            return "library_unbound", base
        return "unknown", bare

    def pair_elements(self):
        """TypeRefs for the canonical first and second types of a std::pair."""
        refs = []
        for arg in self.template_args:
            text = arg.strip()
            refs.append(TypeRef({"type": text, "canonical": text, "pointer": 0}, self.env, self.owner))
        return refs

    def scalar_canonical(self):
        text = self.canonical.replace("&", "").strip()
        text = re.sub(r"\bconst\b", "", text).strip()
        return re.sub(r"\s+", " ", text)

    def is_raw_scalar_pointer(self):
        """Real*, const Real*, void*, unsigned char*: raw memory, never bindable."""
        if not self.pointer and not self.array:
            return False
        pointee = re.sub(r"\bconst\b", "", self.record.get("pointee_canonical", "")).strip()
        return pointee in INTEGER_CANONICALS | NUMBER_CANONICALS | {"void", "bool"} and not (
            self.pointer == 1 and pointee == "char")

    def is_iterator(self):
        return "Iterator" in self.bare or "iterator" in self.canonical


class Environment:
    """Config, model and discovered bindings shared by one emit run."""

    def __init__(self, config, model, project_root, known=None):
        self.config = config
        self.model = model
        self.project_root = pathlib.Path(project_root)
        self.known = known if known is not None else {}
        self.library_classes = {rule.name for rule in config.classes}
        if not config.classes:
            # Scaffold mode without an allowlist: the classes defined in the configured
            # headers are the library's own; bases and templates pulled in from other
            # headers are known only through the bindings already in the tree.
            import fnmatch
            self.library_classes = {
                name for name, record in model["classes"].items()
                if any(fnmatch.fnmatchcase(record.get("header", ""), pattern) or record.get("header", "") == pattern
                       for pattern in config.files)
            }
        self.shared_ptr_template = ""
        for spec_name in config.shared_ptr:
            typedef = model.get("typedefs", {}).get(spec_name)
            if typedef and typedef.get("base"):
                self.shared_ptr_template = typedef["base"]
                break
        if not self.shared_ptr_template and config.shared_ptr:
            self.shared_ptr_template = (config.namespace + "::" if config.namespace else "") + "SharedPtr"
        # The SharedPtr template is configured for its deny list; it is not a class binding.
        self.library_classes.discard(self.shared_ptr_template)

    def is_bound(self, qualified):
        return qualified in self.library_classes

    def is_library_type(self, qualified):
        info = self.model.get("types", {}).get(qualified)
        if info and info.get("in_library"):
            return True
        if self.config.namespace and qualified.startswith(self.config.namespace + "::"):
            return True
        return False

    def lua_name_of(self, qualified):
        """Lua class name (file stem without Binding) for a class of this library or a known binding."""
        if qualified in self.library_classes:
            return self.config.class_lua_name(qualified)
        known = self.known.get(qualified)
        if known:
            lua = known.metatable[len("KenshiLua."):] if known.metatable.startswith("KenshiLua.") else known.metatable
            return lua.split(".")[-1]
        return qualified.split("::")[-1]

    def lua_type_of(self, qualified):
        """Lua-visible type name, e.g. Ogre.SceneNode."""
        if qualified in self.library_classes:
            return self.config.lua_type(self.config.class_lua_name(qualified))
        known = self.known.get(qualified)
        if known:
            return known.metatable[len("KenshiLua."):] if known.metatable.startswith("KenshiLua.") else known.metatable
        return qualified

    def binding_of(self, qualified):
        """(binding class, header relative to src/, metatable expression) for a bound class."""
        if qualified in self.library_classes:
            binding = self.config.binding_name(qualified)
            return binding, "%s/%s.h" % (self.config.source_dir_relative[len("src/"):], binding), binding + "::getMetatableName()"
        known = self.known.get(qualified)
        if known:
            return known.binding, known.header, known.binding + "::getMetatableName()"
        return None

    def shared_ptr_binding(self, typedef_name):
        spec = self.config.shared_ptr[typedef_name]
        binding = spec["lua"] + "Binding"
        return binding, "%s/%s.h" % (self.config.source_dir_relative[len("src/"):], binding), binding + "::getMetatableName()"

    def value_binding(self, qualified):
        return self.binding_of(qualified)

    def class_record(self, qualified):
        return self.model["classes"].get(qualified)

    def derives_from(self, qualified, base, seen=None):
        """True when class ``qualified`` has ``base`` anywhere in its base closure."""
        seen = seen if seen is not None else set()
        if qualified == base:
            return True
        if qualified in seen:
            return False
        seen.add(qualified)
        record = self.class_record(qualified)
        if not record:
            return False
        for entry in record.get("bases", []):
            if self.derives_from(entry.get("name", ""), base, seen):
                return True
        return False

    def depth(self, qualified):
        record = self.class_record(qualified)
        if not record:
            return 0
        return 1 + max([self.depth(b.get("name", "")) for b in record.get("bases", [])] or [0])
