"""Builds throwaway project roots around the bindgen fixture headers.

Each fixture library mirrors the real layout (extern/KenshiLib/Include/<root>,
extern/KenshiLib/Libraries/<def or lib>, src/Bindings/<Library>/binding.toml) inside
a temporary directory so the registry, parser, emitter and structure check run
unchanged. The fake KenshiLib import library is a minimal COFF archive whose first
linker member lists the symbols the fixture exports.
"""

import pathlib
import shutil
import struct

FIXTURES = pathlib.Path(__file__).resolve().parent / "fixtures"
GOLDEN = pathlib.Path(__file__).resolve().parent / "golden"

OGRE_LIKE_TOML = '''
[library]
name = "OgreLike"
lua_table = "Fx"
metatable_prefix = "KenshiLua.Fx."
registration_root = "FxBindings::registerAll"
namespace = "Fx"

[headers]
root = "extern/KenshiLib/Include/fx"
include_style = "angle"
include_prefix = "fx/"
files = ["Fx.h"]

[link]
def = ["extern/KenshiLib/Libraries/fx/Fx_x64.def"]
library_name = "Fx_x64"

[output]
mode = "managed"
register_file = "Register.cpp"
enum_file = "FxEnumBinding.cpp"

[rules]
unknown_pointer = "skip"
out_params = "%(out_params)s"
%(out_scalars)ssingle_value_pointers = ["Fx::Node::intersects", "Fx::Node::isVisible", "Fx::Node::view", "Fx::Node::hit"]
deny_patterns = ["_*"]
exceptions = "Fx::Exception"
ignore_bases = ["Fx::Alloc"]

[types]
scalar_aliases = ["Fx::Real", "Fx::uint32"]

[types.strings."std::string"]
push = "lua_pushlstring(L, {expr}.c_str(), {expr}.size());"
read = "luaL_checkstring(L, {idx})"

[types.tables."Fx::Vector3f"]
lua = "Vector3f"
push = "pushVector3"
read = "readVector3"
check = "checkVector3"
store = "storeVector3"
fields = ["x", "y", "z"]

[types.values]
"Fx::Angle" = { lua = "Angle" }
"Fx::Turn" = { lua = "Turn" }

[types.polymorphic_push]
"Fx::Node" = { push = "FxBindings::pushNode", header = "Bindings/OgreLike/FxBindings.h" }

[enums]
include = ["Fx::Node::TransformSpace", "Fx::RenderQueueGroup"]

[[classes]]
name = "Fx::Vector3f"

[[classes]]
name = "Fx::Angle"

[[classes]]
name = "Fx::Turn"

[[classes]]
name = "Fx::Node"
deny = { setListener = "requires a C++ listener implementation" }

[[classes]]
name = "Fx::SceneNode"

[[classes]]
name = "Fx::Thing"
allow = []
'''

MYGUI_LIKE_TOML = '''
[library]
name = "MyGUILike"
lua_table = "Mg"
metatable_prefix = "KenshiLua.Mg."
registration_root = "MgBindings::registerAll"
namespace = "Mg"

[headers]
root = "extern/KenshiLib/Include/mg"
include_style = "angle"
files = ["Mg.h"]

[link]
def = ["extern/KenshiLib/Libraries/mg/Mg_x64.def"]
library_name = "Mg_x64"

[output]
mode = "managed"

[rules]
unknown_pointer = "skip"
deny_patterns = ["_*"]

[types]
[types.strings."std::string"]
push = "lua_pushlstring(L, {expr}.c_str(), {expr}.size());"
read = "luaL_checkstring(L, {idx})"
[types.strings."Mg::UString"]
push = "lua_pushstring(L, {expr}.asUTF8_c_str());"
read = "luaL_checkstring(L, {idx})"

[types.polymorphic_push]
"Mg::Widget" = { push = "MgBindings::pushWidget", check = "MgBindings::checkWidget<{type}>", header = "Bindings/MyGUILike/MgTypes.h" }

[[classes]]
name = "Mg::Widget"

[[classes]]
name = "Mg::Button"
'''

KENSHI_LIKE_TOML = '''
[library]
name = "KenshiLike"
lua_table = ""
metatable_prefix = "KenshiLua."
registration_root = "LuaBindings::registerClasses"
namespace = ""

[headers]
root = "extern/KenshiLib/Include/kl"
include_style = "quote_prefixed"
include_prefix = "kl/"
files = ["Farm.h"]

[link]
lib = "extern/KenshiLib/Libraries/KenshiLike.lib"
library_name = "KenshiLike"
fallback = "rva_comment"

[output]
mode = "scaffold"
scaffold_dir = "tools/generated"

[rules]
unknown_pointer = "lightuserdata"
out_params = "skip"
layout_checks = "first_last"
deny_patterns = ["_*"]

[types]
[types.strings."std::string"]
push = "lua_pushlstring(L, {expr}.c_str(), {expr}.size());"
read = "luaL_checkstring(L, {idx})"

[types.tables."Ogre::Vector3"]
lua = "Vector3"
push = "pushVector3"
read = "readVector3"
check = "checkVector3"
fields = ["x", "y", "z"]
'''

# Decorated names the fixture .def files export. The Fx list deliberately leaves
# Node::getChild(const char*) and Vector3f::ZERO out so the link check has misses.
FX_EXPORTS = [
    "?swap@Vector3f@Fx@@QEAAXAEAV12@@Z",
    "?UNIT_Y@Vector3f@Fx@@2V12@B",
    "??0Angle@Fx@@QEAA@AEBVTurn@1@@Z",
    "??HAngle@Fx@@QEBA?AV01@AEBVTurn@1@@Z",
    "?allocate@Alloc@Fx@@QEAAPEAXI@Z",
    "??0Node@Fx@@QEAA@XZ",
    "??1Node@Fx@@UEAA@XZ",
    "?setPosition@Node@Fx@@QEAAXAEBVVector3f@2@@Z",
    "?setPosition@Node@Fx@@QEAAXMMM@Z",
    "?getPosition@Node@Fx@@QEBAAEBVVector3f@2@XZ",
    "?yaw@Node@Fx@@QEAAXAEBVAngle@2@W4TransformSpace@12@@Z",
    "?translate@Node@Fx@@QEAAXAEBVVector3f@2@W4TransformSpace@12@@Z",
    "?look@Node@Fx@@QEAAXAEBVVector3f@2@0@Z",
    "?orient@Node@Fx@@QEAAXAEBVVector3f@2@0@Z",
    "?getParent@Node@Fx@@QEBAPEAV12@XZ",
    "?getChild@Node@Fx@@QEBAPEAV12@I@Z",
    "?setListener@Node@Fx@@QEAAXPEAVListener@2@@Z",
    "?getDeferred@Node@Fx@@QEBAPEAVDeferred@2@XZ",
    "?pick@Node@Fx@@QEAAHH@Z",
    "?pick@Node@Fx@@QEAAHM@Z",
    "?intersects@Node@Fx@@QEBA_NAEBVVector3f@2@PEAM@Z",
    "?getName@Node@Fx@@QEBAPEBDXZ",
    "?setName@Node@Fx@@QEAAXPEBD@Z",
    "?setParent@Node@Fx@@QEAAXPEAV12@@Z",
    "?trace@Node@Fx@@QEAAXPEBDZZ",
    "?legacy@Node@Fx@@QEAAXXZ",
    "?hiddenImpl@Node@Fx@@QEAAXXZ",
    "?_notifyMoved@Node@Fx@@QEAAXXZ",
    "?find@Node@Fx@@SAPEAV12@PEBD@Z",
    "?count@Node@Fx@@SAIXZ",
    "?internalUpdate@Node@Fx@@IEAAXXZ",
    "??0SceneNode@Fx@@QEAA@XZ",
    "?attach@SceneNode@Fx@@QEAAXPEAVThing@2@@Z",
    "?detach@SceneNode@Fx@@QEAAXPEAVThing@2@@Z",
    "?numAttached@SceneNode@Fx@@QEBAIXZ",
    "?createChild@SceneNode@Fx@@QEAAPEAV12@W4TransformSpace@Node@2@AEBVVector3f@2@@Z",
    "?later@Deferred@Fx@@QEAAXXZ",
]

MG_EXPORTS = [
    "??0UString@Mg@@QEAA@XZ",
    "??0UString@Mg@@QEAA@PEBD@Z",
    "?asUTF8_c_str@UString@Mg@@QEBAPEBDXZ",
    "??0Widget@Mg@@QEAA@XZ",
    "??1Widget@Mg@@UEAA@XZ",
    "?setVisible@Widget@Mg@@QEAAX_N@Z",
    "?getVisible@Widget@Mg@@QEBA_NXZ",
    "?setPosition@Widget@Mg@@QEAAXAEBU?$TPoint@H@types@2@@Z",
    "?setPosition@Widget@Mg@@QEAAXHH@Z",
    "?getPosition@Widget@Mg@@QEBA?AU?$TPoint@H@types@2@XZ",
    "?setCaption@Widget@Mg@@QEAAXAEBVUString@2@@Z",
    "?getCaption@Widget@Mg@@QEBAAEBVUString@2@XZ",
    "?getParent@Widget@Mg@@QEBAPEAV12@XZ",
    "??0Button@Mg@@QEAA@XZ",
    "?setStateSelected@Button@Mg@@QEAAX_N@Z",
    "?getStateSelected@Button@Mg@@QEBA_NXZ",
]

# Farm::noAddress is left out of the import library and has no RVA comment.
KL_SYMBOLS = [
    "??0Farm@@QEAA@PEAVGameData@@AEBVVector3@Ogre@@@Z",
    "?_CONSTRUCTOR@Farm@@QEAAPEAV1@PEAVGameData@@AEBVVector3@Ogre@@@Z",
    "??1Farm@@UEAA@XZ",
    "?_DESTRUCTOR@Farm@@QEAAXXZ",
    "?update@Farm@@UEAAXXZ",
    "?_NV_update@Farm@@QEAAXXZ",
    "?operate@Farm@@QEAAXPEAVCharacter@@M@Z",
    "?destroyAPlant@Farm@@QEAA_NXZ",
    "?getCropMult@Farm@@QEAAMW4CropType@@@Z",
    "?getFertilityMultiplier@Farm@@SAMMPEAVGameData@@@Z",
    "??1Base@@UEAA@XZ",
    "?update@Base@@UEAAXXZ",
    "?baseThing@Base@@QEAAXXZ",
]


def write_def(path, exports, indented=False, data_marks=()):
    lines = ["LIBRARY %s" % path.stem, "EXPORTS"]
    for name in exports:
        line = ("    " if indented else "") + name + (" DATA" if name in data_marks else ("" if indented else " "))
        lines.append(line)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(("\r\n".join(lines) + "\r\n").encode("ascii"))


def write_fake_lib(path, symbols):
    """A COFF archive with only the first linker member, enough for the symbol index."""
    names = []
    for symbol in symbols:
        names.append(symbol)
        names.append("__imp_" + symbol)
    strings = b"".join(name.encode("ascii") + b"\0" for name in names)
    body = struct.pack(">I", len(names)) + b"".join(struct.pack(">I", 0) for _ in names) + strings
    if len(body) % 2:
        body += b"\n"
    header = b"/".ljust(16) + b"0".ljust(12) + b"0".ljust(6) + b"0".ljust(6) + b"0".ljust(8) + str(len(body)).encode().ljust(10) + b"`\n"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(b"!<arch>\n" + header + body)


def build_project(root, out_params="skip", companion=False):
    """Create the three fixture libraries under ``root`` and return it."""
    root = pathlib.Path(root)
    include = root / "extern" / "KenshiLib" / "Include"
    libraries = root / "extern" / "KenshiLib" / "Libraries"
    (include / "fx").mkdir(parents=True, exist_ok=True)
    (include / "mg").mkdir(parents=True, exist_ok=True)
    (include / "kl").mkdir(parents=True, exist_ok=True)
    shutil.copy(FIXTURES / "ogre_like" / "Fx.h", include / "fx" / "Fx.h")
    shutil.copy(FIXTURES / "mygui_like" / "Mg.h", include / "mg" / "Mg.h")
    shutil.copy(FIXTURES / "kenshilib_like" / "Farm.h", include / "kl" / "Farm.h")
    write_def(libraries / "fx" / "Fx_x64.def", FX_EXPORTS)
    write_def(libraries / "mg" / "Mg_x64.def", MG_EXPORTS, indented=True, data_marks={"??_7Widget@Mg@@6B@"})
    write_fake_lib(libraries / "KenshiLike.lib", KL_SYMBOLS)
    bindings = root / "src" / "Bindings"
    for name, text in (("OgreLike", OGRE_LIKE_TOML % {"out_params": out_params,
                                                    "out_scalars": 'out_scalars = "return"\n' if out_params == "fill" else ""}), ("MyGUILike", MYGUI_LIKE_TOML),
                       ("KenshiLike", KENSHI_LIKE_TOML)):
        (bindings / name).mkdir(parents=True, exist_ok=True)
        (bindings / name / "binding.toml").write_text(text.lstrip(), encoding="utf-8")
    if companion:
        (bindings / "OgreLike" / "SceneNodeBinding.manual.cpp").write_text(
            '#include "pch.h"\n#include "Bindings/OgreLike/SceneNodeBinding.h"\n#include "Lua/BindingHelpers.h"\n\n'
            "namespace KenshiLua\n{\n"
            "// lua: describe() -> string\n"
            "static int SceneNode_describe(lua_State* L)\n{\n    lua_pushstring(L, \"scene node\");\n    return 1;\n}\n\n"
            "void registerManual_SceneNode(lua_State* L)\n{\n"
            "    luaL_getmetatable(L, SceneNodeBinding::getMetatableName());\n"
            "    static const luaL_Reg extra[] = { { \"describe\", SceneNode_describe }, { 0, 0 } };\n"
            "    luaL_setfuncs(L, extra, 0);\n    lua_pop(L, 1);\n}\n}\n", encoding="utf-8")
    (root / "KenshiLua.vcxproj").write_text(MINIMAL_VCXPROJ, encoding="utf-8", newline="")
    (root / "KenshiLua.vcxproj.filters").write_text(MINIMAL_FILTERS, encoding="utf-8", newline="")
    (root / "tools" / "bindings" / "models").mkdir(parents=True, exist_ok=True)
    return root


MINIMAL_VCXPROJ = (
    '<?xml version="1.0" encoding="utf-8"?>\r\n'
    '<Project DefaultTargets="Build" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">\r\n'
    '  <ItemGroup>\r\n'
    '    <ClInclude Include="src\\Bindings\\Kenshi\\AABB2DBinding.h" />\r\n'
    '    <ClInclude Include="src\\Bindings\\MyGUI\\ButtonBinding.h" />\r\n'
    '    <ClInclude Include="src\\Bindings\\OgreLike\\FxBindings.h" />\r\n'
    '    <ClInclude Include="src\\Bindings\\OgreLike\\NodeBinding.h" />\r\n'
    '    <ClInclude Include="src\\Bindings\\OgreLike\\StaleBinding.h" />\r\n'
    '  </ItemGroup>\r\n'
    '  <ItemGroup>\r\n'
    '    <ClCompile Include="src\\Bindings\\Kenshi\\AABB2DBinding.cpp" />\r\n'
    '    <ClCompile Include="src\\Bindings\\MyGUI\\ButtonBinding.cpp" />\r\n'
    '    <ClCompile Include="src\\Bindings\\OgreLike\\NodeBinding.cpp" />\r\n'
    '    <ClCompile Include="src\\Bindings\\OgreLike\\StaleBinding.cpp" />\r\n'
    '  </ItemGroup>\r\n'
    '</Project>\r\n'
)

MINIMAL_FILTERS = (
    '<?xml version="1.0" encoding="utf-8"?>\r\n'
    '<Project ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">\r\n'
    '  <ItemGroup>\r\n'
    '    <ClCompile Include="src\\Bindings\\Kenshi\\AABB2DBinding.cpp" />\r\n'
    '    <ClCompile Include="src\\Bindings\\OgreLike\\NodeBinding.cpp" />\r\n'
    '  </ItemGroup>\r\n'
    '  <ItemGroup>\r\n'
    '    <ClInclude Include="src\\Bindings\\Kenshi\\AABB2DBinding.h" />\r\n'
    '    <ClInclude Include="src\\Bindings\\OgreLike\\NodeBinding.h" />\r\n'
    '  </ItemGroup>\r\n'
    '</Project>\r\n'
)
