"""Register.cpp and the <Library>EnumBinding.cpp/.h for a managed library (plan 6.4, 4.6).

Register.cpp declares ``registerManual_<Class>`` for every companion file that
exists at emit time, ``registerManual_<Library>`` (defined by the hand-written
``<Library>Bindings.cpp``), a static ``registerInheritance`` with one
``setMetatableParent`` per in-library first base, and the registration root.

The enum file has one ``register<Library><Owner><Enum>`` per configured enum under
``// <header>`` section comments, so the enum reference and tests pick them up.
"""

from . import MODELS_DIR, BindgenError
from .emitter import banner_lines


class RegisterError(BindgenError):
    pass


def root_parts(config):
    root = config.registration_root
    if "::" not in root:
        raise RegisterError("[library] registration_root must be Namespace::function, got %r" % root)
    namespace, function = root.rsplit("::", 1)
    return namespace, function


def library_header(config):
    """The hand-written helpers header, e.g. Bindings/Ogre/OgreBindings.h."""
    default = "%s/%sBindings.h" % (config.source_dir_relative[len("src/"):], config.name)
    for spec in config.polymorphic_push.values():
        if spec.get("header", "").endswith("%sBindings.h" % config.name):
            return spec["header"]
    return default


def enum_function_name(config, enum):
    owner = enum.get("owner", "")
    owner_part = config.class_lua_name(owner).replace("_", "") if owner else ""
    return "register%s%s%s" % (config.name, owner_part, enum["name"])


def enum_table_target(config, enum):
    """(parent path, field) for setNestedClassTable, or (None, global name) for a bare global."""
    owner = enum.get("owner", "")
    if owner:
        parent = config.lua_type(config.class_lua_name(owner))
        return parent, enum["name"]
    if config.lua_table:
        return config.lua_table, enum["name"]
    return None, enum["name"]


def selected_enums(env):
    config = env.config
    model = env.model
    enums = []
    for qualified in config.enum_include:
        enum = model.get("enums", {}).get(qualified)
        if enum is None:
            raise RegisterError("[enums] include names %s, which is not in the %s model" % (qualified, config.name))
        enums.append(enum)
    enums.sort(key=lambda e: (e.get("header", ""), e.get("line", 0), e["name"]))
    return enums


def render_enum_files(env, models_dir=MODELS_DIR):
    config = env.config
    enums = selected_enums(env)
    aggregate = "register%sEnumBindings" % config.name
    stem = config.enum_file[:-len(".cpp")] if config.enum_file.endswith(".cpp") else config.enum_file
    header_rel = "%s/%s.h" % (config.source_dir_relative[len("src/"):], stem)

    header = []
    header.append("#pragma once")
    header.extend(banner_lines(config, None, models_dir, all_classes=True))
    header.append("")
    header.append("struct lua_State;")
    header.append("")
    header.append("namespace KenshiLua")
    header.append("{")
    header.append("    void %s(lua_State* L);" % aggregate)
    header.append("}")

    cpp = []
    cpp.extend(banner_lines(config, None, models_dir, all_classes=True))
    cpp.append('#include "pch.h"')
    cpp.append('#include "%s"' % header_rel)
    cpp.append('#include "Lua/BindingHelpers.h"')
    cpp.append("")
    for include in sorted({e.get("header", "") for e in enums if e.get("header")}):
        cpp.append(config.include_line(include))
    cpp.append("")
    cpp.append("namespace KenshiLua")
    cpp.append("{")
    current_header = None
    for enum in enums:
        if enum.get("header") != current_header:
            current_header = enum.get("header")
            cpp.append("    // %s" % current_header)
            cpp.append("")
        name = enum_function_name(config, enum)
        values = enum.get("values", [])
        scope = enum.get("owner") or (config.namespace if config.namespace else "")
        cpp.append("    void %s(lua_State* L)" % name)
        cpp.append("    {")
        cpp.append("        lua_createtable(L, 0, %d);" % len(values))
        cpp.append("")
        for value in values:
            qualified_value = (scope + "::" + value["name"]) if scope else value["name"]
            cpp.append('        setEnum(L, "%s", %s);' % (value["name"], qualified_value))
        parent, field = enum_table_target(config, enum)
        cpp.append("")
        if parent is None:
            cpp.append('        lua_setglobal(L, "%s");' % field)
        else:
            cpp.append('        setNestedClassTable(L, "%s", "%s");' % (parent, field))
            cpp.append("        lua_pop(L, 1);")
        cpp.append("    }")
        cpp.append("")
    cpp.append("    void %s(lua_State* L)" % aggregate)
    cpp.append("    {")
    for enum in enums:
        cpp.append("        %s(L);" % enum_function_name(config, enum))
    cpp.append("    }")
    cpp.append("}")
    return {stem + ".cpp": "\n".join(cpp) + "\n", stem + ".h": "\n".join(header) + "\n"}


def render_register(env, plans, models_dir=MODELS_DIR):
    config = env.config
    namespace, function = root_parts(config)
    stem = config.enum_file[:-len(".cpp")] if config.enum_file.endswith(".cpp") else config.enum_file
    ordered = sorted(plans, key=lambda p: p.lua_name)
    lines = []
    lines.extend(banner_lines(config, None, models_dir, all_classes=True))
    lines.append('#include "pch.h"')
    lines.append('#include "%s"' % library_header(config))
    if config.generate_enums:
        lines.append('#include "%s/%s.h"' % (config.source_dir_relative[len("src/"):], stem))
    generated = set('%s/%s.h' % (config.source_dir_relative[len("src/"):], plan.binding) for plan in ordered)
    for plan in ordered:
        lines.append('#include "%s/%s.h"' % (config.source_dir_relative[len("src/"):], plan.binding))
    # A parent still written by hand (MyGUI's Widget) is registered elsewhere but linked here.
    parent_headers = set()
    for plan in ordered:
        parent = env.binding_of(plan.parent) if plan.parent else None
        if parent and parent[1] not in generated:
            parent_headers.add(parent[1])
    for header in sorted(parent_headers):
        lines.append('#include "%s"' % header)
    lines.append('#include "Lua/BindingHelpers.h"')
    lines.append("")
    lines.append("namespace KenshiLua")
    lines.append("{")
    lines.append("void registerManual_%s(lua_State* L);" % config.name)
    for plan in ordered:
        if plan.manual:
            lines.append("void registerManual_%s(lua_State* L);" % plan.lua_name)
    lines.append("")
    lines.append("static void registerInheritance(lua_State* L)")
    lines.append("{")
    links = []
    for plan in ordered:
        if plan.parent:
            parent = env.binding_of(plan.parent)
            if parent:
                links.append("    setMetatableParent(L, %s::getMetatableName(), %s);" % (plan.binding, parent[2]))
    if not links:
        lines.append("    (void)L;")
    lines.extend(links)
    lines.append("}")
    lines.append("")
    lines.append("void %s::%s(lua_State* L)" % (namespace, function))
    lines.append("{")
    for plan in ordered:
        lines.append("    %s::registerBinding(L);" % plan.binding)
        if plan.manual:
            lines.append("    registerManual_%s(L);" % plan.lua_name)
    if config.generate_enums:
        lines.append("    register%sEnumBindings(L);" % config.name)
    lines.append("    registerInheritance(L);")
    lines.append("    registerManual_%s(L);" % config.name)
    lines.append("}")
    lines.append("} // namespace KenshiLua")
    return {config.register_file: "\n".join(lines) + "\n"}
