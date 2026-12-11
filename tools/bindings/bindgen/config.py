"""binding.toml schema (OgreBindingsPlan.md section 6.3) and validation."""

import fnmatch
import pathlib
import re
import tomllib

from . import BindgenError


class ConfigError(BindgenError):
    pass


OUTPUT_MODES = ("managed", "scaffold", "legacy")
INCLUDE_STYLES = ("angle", "quote_prefixed")
UNKNOWN_POINTER = ("skip", "lightuserdata")
OUT_PARAMS = ("skip", "fill")
OUT_SCALARS = ("skip", "return")
STATIC_METHODS = ("class_table",)
CONSTRUCTORS = ("value_types_only", "none")
LAYOUT_CHECKS = ("none", "first_last")
ENUM_NESTING = ("owner",)
MEMBER_POLICY = ("skip",)

RULE_DEFAULTS = {
    "unknown_pointer": "skip",
    "out_params": "skip",
    "out_scalars": "skip",
    "single_value_pointers": [],
    "read_only_references": [],
    "static_methods": "class_table",
    "constructors": "value_types_only",
    "layout_checks": "none",
    "enum_nesting": "owner",
    "macro_members": "skip",
    "bind_macros": [],
    "deprecated_members": "skip",
    "deny_patterns": ["_*"],
    "exceptions": "",
    "ignore_bases": [],
}

DEFAULT_STRING_TYPES = {
    "std::string": {
        "push": "lua_pushlstring(L, {expr}.c_str(), {expr}.size());",
        "read": "luaL_checkstring(L, {idx})",
    },
}


def _expect(table, key, types, where, default=None, required=False):
    if key not in table:
        if required:
            raise ConfigError("%s: missing required key '%s'" % (where, key))
        return default
    value = table[key]
    if not isinstance(value, types):
        names = " or ".join(t.__name__ for t in (types if isinstance(types, tuple) else (types,)))
        raise ConfigError("%s: key '%s' must be %s" % (where, key, names))
    return value


def _expect_choice(table, key, choices, where, default):
    value = _expect(table, key, str, where, default=default)
    if value not in choices:
        raise ConfigError("%s: key '%s' must be one of %s" % (where, key, ", ".join(choices)))
    return value


def _string_list(table, key, where, default=None):
    value = _expect(table, key, list, where, default=default if default is not None else [])
    for item in value:
        if not isinstance(item, str):
            raise ConfigError("%s: key '%s' must be a list of strings" % (where, key))
    return list(value)


def _unknown_keys(table, allowed, where):
    extra = sorted(set(table) - set(allowed))
    if extra:
        raise ConfigError("%s: unknown key(s) %s" % (where, ", ".join(extra)))


def _statements(entry, key, where):
    """A [[classes]] table of member name to one C++ statement (before_call, after_call)."""
    statements = _expect(entry, key, dict, where, default={})
    for member, statement in statements.items():
        if not isinstance(statement, str) or not statement.strip().endswith(";"):
            raise ConfigError("%s: %s entry '%s' must be a C++ statement ending in ';'" % (where, key, member))
    return dict(statements)


class ClassRule:
    """One [[classes]] entry."""

    def __init__(self, entry, where):
        _unknown_keys(entry, ("name", "allow", "deny", "overloads", "kind", "legacy", "binding", "before_call", "after_call"), where)
        self.name = _expect(entry, "name", str, where, required=True)
        # The C++ binding class and file stem when <LuaName>Binding is taken by another library
        # (MyGUI::ResourceManager beside Ogre's ResourceManagerBinding).
        self.binding = _expect(entry, "binding", str, where, default="")
        # A C++ statement run after a member's arguments are read, before its call: it can use
        # `self` and the arguments by their header names, and may return luaL_error to refuse a
        # value the engine would use unchecked (an array index).
        self.before_call = _statements(entry, "before_call", where)
        # A C++ statement run after a member's call, before its result is pushed: it can use the
        # result as `result` and the arguments by their header names (MyGUI widget tracking).
        self.after_call = _statements(entry, "after_call", where)
        if self.binding and not re.match(r"^[A-Za-z_]\w*Binding$", self.binding):
            raise ConfigError("%s: binding '%s' must be an identifier ending in Binding" % (where, self.binding))
        # A class still bound by hand while its library migrates to generated bindings: parsed so
        # its type is known, never emitted, registered or checked by the generator.
        self.legacy = _expect(entry, "legacy", bool, where, default=False)
        self.allow = _string_list(entry, "allow", where, default=None) if "allow" in entry else None
        deny = _expect(entry, "deny", dict, where, default={})
        for key, reason in deny.items():
            if not isinstance(reason, str) or not reason.strip():
                raise ConfigError("%s: deny entry '%s' needs a reason string" % (where, key))
        self.deny = dict(deny)
        overloads = _expect(entry, "overloads", dict, where, default={})
        for key, value in overloads.items():
            if value != "manual":
                raise ConfigError("%s: overloads entry '%s' must be \"manual\"" % (where, key))
        self.overloads = dict(overloads)
        self.kind = _expect(entry, "kind", str, where, default="")

    @property
    def lua_name(self):
        return self.name.split("::", 1)[1].replace("::", "_") if "::" in self.name else self.name

    def is_allowed(self, member):
        return self.allow is None or member in self.allow

    def deny_reason(self, member):
        if member in self.deny:
            return self.deny[member]
        for pattern, reason in self.deny.items():
            # Operator names ("operator*") are literal keys, never globs.
            if pattern.startswith("operator"):
                continue
            if any(ch in pattern for ch in "*?[") and fnmatch.fnmatchcase(member, pattern):
                return reason
        return None


class LibraryConfig:
    """A validated binding.toml."""

    def __init__(self, path, data, project_root):
        self.path = pathlib.Path(path)
        self.project_root = pathlib.Path(project_root)
        where = str(self.path)
        _unknown_keys(data, ("library", "headers", "link", "output", "rules", "types", "classes",
                             "enums", "validate", "luals", "tests"), where)

        library = _expect(data, "library", dict, where, required=True)
        _unknown_keys(library, ("name", "lua_table", "metatable_prefix", "registration_root",
                                "namespace", "description"), where + " [library]")
        self.name = _expect(library, "name", str, where + " [library]", required=True)
        if not self.name.isidentifier():
            raise ConfigError("%s: library name '%s' must be an identifier" % (where, self.name))
        self.lua_table = _expect(library, "lua_table", str, where + " [library]", default="")
        default_prefix = "KenshiLua." + (self.lua_table + "." if self.lua_table else "")
        self.metatable_prefix = _expect(library, "metatable_prefix", str, where + " [library]",
                                        default=default_prefix)
        if not self.metatable_prefix.startswith("KenshiLua."):
            raise ConfigError("%s: metatable_prefix must start with 'KenshiLua.'" % where)
        self.registration_root = _expect(library, "registration_root", str, where + " [library]", default="")
        self.namespace = _expect(library, "namespace", str, where + " [library]", default="")
        self.description = _expect(library, "description", str, where + " [library]", default="")

        output = _expect(data, "output", dict, where, default={})
        _unknown_keys(output, ("mode", "scaffold_dir", "register_file", "enum_file", "luals_descriptions",
                               "docs_reference", "unbound_reference"), where + " [output]")
        self.mode = _expect_choice(output, "mode", OUTPUT_MODES, where + " [output]", "legacy")
        self.scaffold_dir = _expect(output, "scaffold_dir", str, where + " [output]", default="tools/generated")
        self.register_file = _expect(output, "register_file", str, where + " [output]", default="Register.cpp")
        self.enum_file = _expect(output, "enum_file", str, where + " [output]",
                                 default=self.name + "EnumBinding.cpp")
        self.luals_descriptions = _expect(output, "luals_descriptions", str, where + " [output]", default="")
        self.docs_reference = _expect(output, "docs_reference", str, where + " [output]", default="")
        self.unbound_reference = _expect(output, "unbound_reference", str, where + " [output]", default="")

        headers = _expect(data, "headers", dict, where, default={})
        _unknown_keys(headers, ("root", "include_style", "include_prefix", "prelude", "exclude", "files",
                                "text_patches", "defines", "include_dirs"), where + " [headers]")
        self.header_root = _expect(headers, "root", str, where + " [headers]",
                                   required=self.mode != "legacy", default="")
        self.include_style = _expect_choice(headers, "include_style", INCLUDE_STYLES, where + " [headers]", "angle")
        self.include_prefix = _expect(headers, "include_prefix", str, where + " [headers]", default="")
        self.prelude = _string_list(headers, "prelude", where + " [headers]")
        self.exclude = _string_list(headers, "exclude", where + " [headers]")
        self.files = _string_list(headers, "files", where + " [headers]")
        self.defines = _string_list(headers, "defines", where + " [headers]")
        self.include_dirs = _string_list(headers, "include_dirs", where + " [headers]")
        patches = _expect(headers, "text_patches", list, where + " [headers]", default=[])
        self.text_patches = []
        for index, patch in enumerate(patches):
            pwhere = "%s [headers] text_patches[%d]" % (where, index)
            if not isinstance(patch, dict):
                raise ConfigError(pwhere + ": must be a table")
            _unknown_keys(patch, ("file", "pattern", "replacement"), pwhere)
            self.text_patches.append({
                "file": _expect(patch, "file", str, pwhere, required=True),
                "pattern": _expect(patch, "pattern", str, pwhere, required=True),
                "replacement": _expect(patch, "replacement", str, pwhere, default=""),
            })
        if self.mode != "legacy" and not self.files:
            raise ConfigError("%s: [headers] files must list at least one header" % where)

        link = _expect(data, "link", dict, where, default={})
        _unknown_keys(link, ("def", "lib", "library_name", "fallback"), where + " [link]")
        self.link_defs = _string_list(link, "def", where + " [link]")
        self.link_lib = _expect(link, "lib", str, where + " [link]", default="")
        self.library_name = _expect(link, "library_name", str, where + " [link]", default="")
        self.link_fallback = _expect(link, "fallback", str, where + " [link]", default="")
        if self.link_fallback not in ("", "rva_comment"):
            raise ConfigError("%s: [link] fallback must be \"rva_comment\" when present" % where)
        if self.mode != "legacy" and not (self.link_defs or self.link_lib):
            raise ConfigError("%s: [link] needs a def list or a lib" % where)
        if (self.link_defs or self.link_lib) and not self.library_name:
            raise ConfigError("%s: [link] library_name is required with def or lib" % where)

        rules = _expect(data, "rules", dict, where, default={})
        _unknown_keys(rules, tuple(RULE_DEFAULTS), where + " [rules]")
        rwhere = where + " [rules]"
        self.unknown_pointer = _expect_choice(rules, "unknown_pointer", UNKNOWN_POINTER, rwhere,
                                              RULE_DEFAULTS["unknown_pointer"])
        self.out_params = _expect_choice(rules, "out_params", OUT_PARAMS, rwhere, RULE_DEFAULTS["out_params"])
        self.out_scalars = _expect_choice(rules, "out_scalars", OUT_SCALARS, rwhere, RULE_DEFAULTS["out_scalars"])
        if self.out_scalars != "skip" and self.out_params != "fill":
            raise ConfigError("%s: out_scalars = \"%s\" needs out_params = \"fill\"" % (rwhere, self.out_scalars))
        self.single_value_pointers = set(_string_list(rules, "single_value_pointers", rwhere))
        # Members whose non-const reference arguments the callee only reads, confirmed in its
        # source (MyGUI::LayoutManager::unloadLayout passes its vector on as a const reference).
        self.read_only_references = set(_string_list(rules, "read_only_references", rwhere))
        self.static_methods = _expect_choice(rules, "static_methods", STATIC_METHODS, rwhere,
                                             RULE_DEFAULTS["static_methods"])
        self.constructors = _expect_choice(rules, "constructors", CONSTRUCTORS, rwhere,
                                           RULE_DEFAULTS["constructors"])
        self.layout_checks = _expect_choice(rules, "layout_checks", LAYOUT_CHECKS, rwhere,
                                            RULE_DEFAULTS["layout_checks"])
        self.enum_nesting = _expect_choice(rules, "enum_nesting", ENUM_NESTING, rwhere,
                                           RULE_DEFAULTS["enum_nesting"])
        self.macro_members = _expect_choice(rules, "macro_members", MEMBER_POLICY, rwhere, "skip")
        # Macros whose members are ordinary public API and bind like any other member
        # (MyGUI's MYGUI_RTTI_DERIVED declares getClassTypeName and getTypeName).
        self.bind_macros = set(_string_list(rules, "bind_macros", rwhere))
        self.deprecated_members = _expect_choice(rules, "deprecated_members", MEMBER_POLICY, rwhere, "skip")
        self.deny_patterns = _string_list(rules, "deny_patterns", rwhere, default=list(RULE_DEFAULTS["deny_patterns"]))
        self.exceptions = _expect(rules, "exceptions", str, rwhere, default="")
        self.ignore_bases = _string_list(rules, "ignore_bases", rwhere)

        types = _expect(data, "types", dict, where, default={})
        _unknown_keys(types, ("strings", "scalar_aliases", "tables", "values", "shared_ptr",
                              "polymorphic_push", "singletons", "special", "enum_structs", "lua_arrays"),
                      where + " [types]")
        twhere = where + " [types]"
        strings = _expect(types, "strings", dict, twhere, default=None)
        self.strings = {}
        for cpp, spec in (strings if strings is not None else DEFAULT_STRING_TYPES).items():
            if not isinstance(spec, dict):
                raise ConfigError("%s strings.'%s' must be a table" % (twhere, cpp))
            _unknown_keys(spec, ("push", "read"), "%s strings.'%s'" % (twhere, cpp))
            self.strings[cpp] = {
                "push": _expect(spec, "push", str, twhere, required=True),
                "read": _expect(spec, "read", str, twhere, required=True),
            }
        self.scalar_aliases = _string_list(types, "scalar_aliases", twhere)
        self.tables = {}
        for cpp, spec in _expect(types, "tables", dict, twhere, default={}).items():
            swhere = "%s tables.'%s'" % (twhere, cpp)
            if not isinstance(spec, dict):
                raise ConfigError(swhere + " must be a table")
            _unknown_keys(spec, ("lua", "push", "read", "check", "store", "fields", "luals_literal"), swhere)
            self.tables[cpp] = {
                "lua": _expect(spec, "lua", str, swhere, required=True),
                "push": _expect(spec, "push", str, swhere, required=True),
                "read": _expect(spec, "read", str, swhere, required=True),
                "check": _expect(spec, "check", str, swhere, required=True),
                # Writes a value back into the table at an index; needed by out_params = "fill".
                "store": _expect(spec, "store", str, swhere, default=""),
                "fields": _string_list(spec, "fields", swhere),
                # The plain Lua tables the reader also accepts, as a LuaLS type, so the definitions
                # take {x = 1, y = 2, z = 3} where the class is expected.
                "luals_literal": _expect(spec, "luals_literal", str, swhere, default=""),
            }
        self.values = {}
        for cpp, spec in _expect(types, "values", dict, twhere, default={}).items():
            swhere = "%s values.'%s'" % (twhere, cpp)
            if not isinstance(spec, dict):
                raise ConfigError(swhere + " must be a table")
            _unknown_keys(spec, ("lua", "static_assert_size"), swhere)
            if "<" in cpp and "lua" not in spec:
                raise ConfigError(swhere + " is a template instance and needs a lua name")
            self.values[cpp] = {
                "lua": _expect(spec, "lua", str, swhere, default=cpp.split("::")[-1]),
                "static_assert_size": _expect(spec, "static_assert_size", int, swhere, default=0),
            }
        self.shared_ptr = {}
        for cpp, spec in _expect(types, "shared_ptr", dict, twhere, default={}).items():
            swhere = "%s shared_ptr.'%s'" % (twhere, cpp)
            if not isinstance(spec, dict):
                raise ConfigError(swhere + " must be a table")
            _unknown_keys(spec, ("element", "lua"), swhere)
            self.shared_ptr[cpp] = {
                "element": _expect(spec, "element", str, swhere, required=True),
                "lua": _expect(spec, "lua", str, swhere, default=cpp.split("::")[-1]),
            }
        self.polymorphic_push = {}
        for cpp, spec in _expect(types, "polymorphic_push", dict, twhere, default={}).items():
            swhere = "%s polymorphic_push.'%s'" % (twhere, cpp)
            if not isinstance(spec, dict):
                raise ConfigError(swhere + " must be a table")
            _unknown_keys(spec, ("push", "check", "header", "derived"), swhere)
            self.polymorphic_push[cpp] = {
                "push": _expect(spec, "push", str, swhere, required=True),
                "check": _expect(spec, "check", str, swhere, default=""),
                "header": _expect(spec, "header", str, swhere, default=""),
                # The push also serves every derived class (a MenuControl* may be a PopupMenu).
                "derived": _expect(spec, "derived", bool, swhere, default=False),
            }
        self.singletons = _string_list(types, "singletons", twhere)
        # Structs wrapping a nested `enum Enum` (MyGUI::Align): integers in Lua, read through the
        # struct's constructor from Enum and pushed with getValue().
        self.enum_structs = _string_list(types, "enum_structs", twhere)
        # A std::vector passed or returned by value is a 1-based Lua array of its elements
        # (MyGUI::VectorWidgetPtr); the call works on a copy.
        self.lua_arrays = {}
        for cpp, spec in _expect(types, "lua_arrays", dict, twhere, default={}).items():
            swhere = "%s lua_arrays.'%s'" % (twhere, cpp)
            if not isinstance(spec, dict):
                raise ConfigError(swhere + " must be a table")
            _unknown_keys(spec, ("element",), swhere)
            self.lua_arrays[cpp] = {"element": _expect(spec, "element", str, swhere, required=True)}
        self.special = {}
        for cpp, spec in _expect(types, "special", dict, twhere, default={}).items():
            swhere = "%s special.'%s'" % (twhere, cpp)
            if not isinstance(spec, dict):
                raise ConfigError(swhere + " must be a table")
            _unknown_keys(spec, ("push", "binding", "header"), swhere)
            self.special[cpp] = {
                "push": _expect(spec, "push", str, swhere, required=True),
                "binding": _expect(spec, "binding", str, swhere, required=True),
                "header": _expect(spec, "header", str, swhere, default=""),
            }

        classes = _expect(data, "classes", list, where, default=[])
        self.classes = []
        seen = set()
        for index, entry in enumerate(classes):
            cwhere = "%s [[classes]][%d]" % (where, index)
            if not isinstance(entry, dict):
                raise ConfigError(cwhere + ": must be a table")
            rule = ClassRule(entry, cwhere)
            if rule.name in seen:
                raise ConfigError("%s: class '%s' listed twice" % (where, rule.name))
            seen.add(rule.name)
            self.classes.append(rule)
        self.class_rules = {rule.name: rule for rule in self.classes}

        # The enum file is generated only when the library has an [enums] section; a library that
        # keeps a hand-written enum file omits it.
        self.generate_enums = "enums" in data
        enums = _expect(data, "enums", dict, where, default={})
        _unknown_keys(enums, ("include",), where + " [enums]")
        self.enum_include = _string_list(enums, "include", where + " [enums]")

        validate = _expect(data, "validate", dict, where, default={})
        _unknown_keys(validate, ("required_classes", "required_globals"), where + " [validate]")
        self.required_classes = _string_list(validate, "required_classes", where + " [validate]")
        self.required_globals = _string_list(validate, "required_globals", where + " [validate]")

        luals = _expect(data, "luals", dict, where, default={})
        _unknown_keys(luals, ("descriptions", "known_bugs", "coverage_require_complete"), where + " [luals]")
        self.luals_descriptions_file = _expect(luals, "descriptions", str, where + " [luals]", default="")
        self.luals_known_bugs = _expect(luals, "known_bugs", str, where + " [luals]", default="")
        self.coverage_require_complete = _expect(luals, "coverage_require_complete", bool, where + " [luals]",
                                                 default=False)

        tests = _expect(data, "tests", dict, where, default={})
        _unknown_keys(tests, ("providers", "suites_dir"), where + " [tests]")
        self.test_providers = _expect(tests, "providers", str, where + " [tests]", default="")
        self.test_suites_dir = _expect(tests, "suites_dir", str, where + " [tests]", default="")

        if self.mode == "managed" and not self.registration_root:
            raise ConfigError("%s: managed libraries need [library] registration_root" % where)

    # Paths

    @property
    def source_dir(self):
        return self.path.parent

    @property
    def source_dir_relative(self):
        return self.path.parent.relative_to(self.project_root).as_posix()

    @property
    def header_root_path(self):
        return self.project_root / self.header_root

    def resolve(self, relative):
        return self.project_root / relative

    # Naming

    def metatable(self, lua_name):
        return self.metatable_prefix + lua_name

    def lua_type(self, lua_name):
        """The Lua-visible type name, with the KenshiLua. prefix stripped."""
        return self.metatable(lua_name)[len("KenshiLua."):]

    def class_lua_name(self, qualified):
        """Ogre::ManualObject::ManualObjectSection -> ManualObject_ManualObjectSection.

        A configured value or table type uses its lua name, which is how a template instance
        (MyGUI::types::TPoint<int>) gets the name of its C++ typedef (IntPoint)."""
        spec = self.values.get(qualified) or self.tables.get(qualified)
        if spec:
            return spec["lua"]
        parts = qualified.split("::")
        if self.namespace and parts and parts[0] == self.namespace:
            parts = parts[1:]
        return "_".join(parts)

    def binding_name(self, qualified):
        """C++ binding class and file stem of a configured class."""
        rule = self.class_rules.get(qualified)
        if rule is not None and rule.binding:
            return rule.binding
        return self.class_lua_name(qualified) + "Binding"

    def include_line(self, header_relative):
        header_relative = header_relative.replace("\\", "/")
        if self.include_style == "angle":
            return "#include <%s%s>" % (self.include_prefix, header_relative)
        return '#include "%s%s"' % (self.include_prefix, header_relative)

    def is_ignored_base(self, qualified):
        return any(fnmatch.fnmatchcase(qualified, pattern) for pattern in self.ignore_bases)

    def is_denied_by_pattern(self, member):
        return any(fnmatch.fnmatchcase(member, pattern) for pattern in self.deny_patterns)

    def all_lua_class_names(self):
        names = [rule.lua_name if not self.namespace else self.class_lua_name(rule.name) for rule in self.classes]
        names.extend(spec["lua"] for spec in self.shared_ptr.values())
        return names


def load_config(path, project_root):
    path = pathlib.Path(path)
    try:
        with open(path, "rb") as handle:
            data = tomllib.load(handle)
    except tomllib.TOMLDecodeError as error:
        raise ConfigError("%s: %s" % (path, error))
    return LibraryConfig(path, data, project_root)
