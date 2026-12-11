"""Tests for the libclang-based binding generator (tools/bindings/bindgen).

Parser fixture tests need libclang and the MSVC 2010 headers the parser reads,
and are skipped with a reason when either is missing, as on the Linux CI runner;
every other test reads the committed golden models under
tests/luals/bindgen/golden and runs without them. Set KENSHILUA_UPDATE_GOLDEN=1 to
rewrite the golden models and emitter outputs from the current tooling.
"""

import contextlib
import io
import json
import os
import pathlib
import re
import shutil
import sys
import tempfile
import unittest

PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(PROJECT_ROOT / "tools" / "bindings"))
sys.path.insert(0, str(PROJECT_ROOT / "tests" / "luals" / "bindgen"))
sys.path.insert(0, str(PROJECT_ROOT / "tools" / "luals"))

import fixture_lib  # noqa: E402
import check_binding_structure  # noqa: E402
from bindgen import BindgenError  # noqa: E402
from bindgen import config as config_module  # noqa: E402
from bindgen import emitter  # noqa: E402
from bindgen import linkcheck  # noqa: E402
from bindgen import model as model_module  # noqa: E402
from bindgen import project as project_module  # noqa: E402
from bindgen import register as register_module  # noqa: E402
from bindgen import registry as registry_module  # noqa: E402
from bindgen import explain as explain_module  # noqa: E402
import sdk_headers as sdk_headers_module  # noqa: E402

GOLDEN = fixture_lib.GOLDEN
UPDATE_GOLDEN = os.environ.get("KENSHILUA_UPDATE_GOLDEN") == "1"
FIXTURE_LIBRARIES = ("OgreLike", "MyGUILike", "KenshiLike")

try:
    from clang import cindex  # noqa: F401
    HAVE_LIBCLANG = True
except ImportError:
    HAVE_LIBCLANG = False

from bindgen.parser import DEFAULT_VC10_INCLUDE  # noqa: E402

HAVE_VC10_HEADERS = pathlib.Path(os.environ.get("KENSHILUA_VC10_INCLUDE", DEFAULT_VC10_INCLUDE)).is_dir()

# The unbound reference generator's own skip-line regex, read from its source so
# the emitted grammar is validated against the consumer, not a copy.
UNBOUND_SOURCE = (PROJECT_ROOT / "tools" / "audit" / "generate_unbound_reference.py").read_text(encoding="utf-8")
UNBOUND_METHOD_RE = re.compile(re.search(r"method_re = re\.compile\(r'([^']+)'\)", UNBOUND_SOURCE).group(1))


def golden_model_path(name):
    return GOLDEN / ("%s.model.json" % name)


def load_golden_model(name):
    path = golden_model_path(name)
    if not path.is_file():
        raise unittest.SkipTest("golden model %s missing; run with KENSHILUA_UPDATE_GOLDEN=1 and libclang" % path.name)
    return json.loads(path.read_text(encoding="utf-8"))


def volatile_free(model):
    """Drop machine-specific parts before comparing models."""
    cleaned = json.loads(json.dumps(model))
    cleaned.pop("inputs", None)
    cleaned.pop("inputs_sha256", None)
    cleaned.pop("parser", None)
    diagnostics = cleaned.get("diagnostics", {})
    cleaned["diagnostics"] = {"errors": diagnostics.get("errors", 0), "warnings": diagnostics.get("warnings", 0)}
    return cleaned


class FixtureProject:
    """A temporary project with the fixture libraries and the golden models installed."""

    def __init__(self, out_params="skip", companion=False, models=True):
        self.directory = pathlib.Path(tempfile.mkdtemp(prefix="bindgen_test_"))
        fixture_lib.build_project(self.directory, out_params=out_params, companion=companion)
        self.models_dir = self.directory / "tools" / "bindings" / "models"
        if models:
            for name in FIXTURE_LIBRARIES:
                source = golden_model_path(name)
                if source.is_file():
                    shutil.copy(source, self.models_dir / source.name.replace(".model", ""))
        self.registry = registry_module.discover(self.directory)

    def config(self, name):
        return self.registry.get(name)

    def model(self, name):
        return model_module.load_model(name, self.models_dir)

    def render(self, name, classes=None):
        config = self.config(name)
        model = self.model(name)
        env = emitter.build_environment(config, model, self.directory)
        plans = emitter.plan_library(env, classes)
        files = emitter.render_files(env, plans, self.models_dir)
        if classes is None and config.mode == "managed":
            files.update(register_module.render_register(env, plans, self.models_dir))
            files.update(register_module.render_enum_files(env, self.models_dir))
        return files, plans

    def cleanup(self):
        shutil.rmtree(self.directory, ignore_errors=True)


def compare_golden(test, directory_name, files):
    directory = GOLDEN / directory_name
    if UPDATE_GOLDEN:
        if directory.is_dir():
            shutil.rmtree(directory)
        directory.mkdir(parents=True)
        for name, text in files.items():
            (directory / name).write_text(text, encoding="utf-8", newline="\n")
        return
    if not directory.is_dir():
        test.skipTest("golden directory %s missing; run with KENSHILUA_UPDATE_GOLDEN=1" % directory_name)
    expected_names = sorted(p.name for p in directory.iterdir())
    test.assertEqual(expected_names, sorted(files), "golden file set differs for %s" % directory_name)
    for name in expected_names:
        expected = (directory / name).read_text(encoding="utf-8")
        test.assertEqual(expected, files[name], "%s/%s differs from the golden file" % (directory_name, name))


class RegistryAndConfigTests(unittest.TestCase):
    def test_mygui_is_generated_and_legacy_classes_are_not_emitted(self):
        # OgreBindingsPlan.md step 5 is done: every MyGUI class is generated, and the hand-written
        # enum file stays because MyGUI has no [enums] section. A class marked legacy = true is
        # parsed for types but never planned.
        config = registry_module.discover(PROJECT_ROOT).get("MyGUI")
        self.assertEqual([], [rule.name for rule in config.classes if rule.legacy])
        self.assertFalse(config.generate_enums)
        self.assertTrue(registry_module.discover(PROJECT_ROOT).get("Ogre").generate_enums)
        model = model_module.load_model("MyGUI", PROJECT_ROOT / "tools" / "bindings" / "models")
        env = emitter.build_environment(config, model, PROJECT_ROOT)
        planned = {plan.qualified for plan in emitter.plan_library(env)}
        self.assertIn("MyGUI::Widget", planned)
        next(rule for rule in config.classes if rule.name == "MyGUI::Widget").legacy = True
        env = emitter.build_environment(config, model, PROJECT_ROOT)
        planned = {plan.qualified for plan in emitter.plan_library(env)}
        self.assertNotIn("MyGUI::Widget", planned)
        self.assertIn("MyGUI::ClipboardManager", planned)
        with self.assertRaisesRegex(BindgenError, "still hand-written"):
            emitter.plan_library(env, ["Widget"])

    def test_template_instance_binds_as_its_typedef(self):
        # MyGUI::types::TCoord<int> is bound as IntCoord: the template's record with T replaced by
        # int, including the dependent TPoint<type-parameter-0-0> arguments libclang reports.
        from bindgen.typemap import TypeRef
        config = registry_module.discover(PROJECT_ROOT).get("MyGUI")
        model = model_module.load_model("MyGUI", PROJECT_ROOT / "tools" / "bindings" / "models")
        env = emitter.build_environment(config, model, PROJECT_ROOT)
        plan = emitter.plan_library(env, ["IntCoord"])[0]
        self.assertEqual("MyGUI::types::TCoord<int>", plan.qualified)
        self.assertEqual("KenshiLua.MyGUI.IntCoord", plan.metatable)
        self.assertEqual("value", plan.kind)
        bound = {member.name: member for member in plan.bound_members()}
        self.assertEqual(("value", "MyGUI::types::TPoint<int>"), (bound["point"].ret.category, bound["point"].ret.detail))
        self.assertIn("inside", bound)
        self.assertFalse(any(member.flattened for member in bound.values()))
        self.assertEqual(plan.qualified, emitter.plan_library(env, ["MyGUI::types::TCoord<int>"])[0].qualified)
        # A typedef spelling outside the template names the same instance, spelled out in full.
        ref = TypeRef({"type": "const MyGUI::IntPoint &", "canonical": "const MyGUI::types::TPoint<int> &",
                       "base": "MyGUI::types::TPoint", "base_kind": "struct", "template_args": ["int"],
                       "const": True, "reference": "lvalue", "pointer": 0}, env)
        self.assertEqual(("value", "MyGUI::types::TPoint<int>"), (ref.category, ref.detail))
        self.assertEqual("MyGUI::types::TPoint<int>", ref.value_type())

    def test_binding_names_are_unique_across_libraries(self):
        # MyGUI::ResourceManager beside Ogre's ResourceManagerBinding: the C++ classes share the
        # KenshiLua namespace and the object files one directory, so the MyGUI one is renamed.
        config = registry_module.discover(PROJECT_ROOT).get("MyGUI")
        model = model_module.load_model("MyGUI", PROJECT_ROOT / "tools" / "bindings" / "models")
        env = emitter.build_environment(config, model, PROJECT_ROOT)
        plan = emitter.plan_library(env, ["ResourceManager"])[0]
        self.assertEqual("MyGUIResourceManagerBinding", plan.binding)
        self.assertEqual("KenshiLua.MyGUI.ResourceManager", plan.metatable)
        config.class_rules["MyGUI::ResourceManager"].binding = ""
        plans = emitter.plan_library(env, ["ResourceManager"])
        with self.assertRaisesRegex(BindgenError, "collides with Bindings/Ogre/ResourceManagerBinding.h"):
            emitter.render_files(env, plans)

    def test_pure_virtual_members_are_called_through_the_vtable(self):
        config = registry_module.discover(PROJECT_ROOT).get("MyGUI")
        model = model_module.load_model("MyGUI", PROJECT_ROOT / "tools" / "bindings" / "models")
        record = next(m for m in model["classes"]["MyGUI::RenderManager"]["methods"] if m["name"] == "getViewSize")
        self.assertEqual("virtual", record["link"]["status"])
        env = emitter.build_environment(config, model, PROJECT_ROOT)
        plan = emitter.plan_library(env, ["RenderManager"])[0]
        self.assertIn("getViewSize", {member.name for member in plan.bound_members()})

    def test_enum_structs_are_integers_with_functions_on_their_table(self):
        # MyGUI::Align is the integer of its Enum: an argument is built from the integer, a result
        # pushes getValue(), and the struct's functions take the value first on MyGUI.Align.
        config = registry_module.discover(PROJECT_ROOT).get("MyGUI")
        model = model_module.load_model("MyGUI", PROJECT_ROOT / "tools" / "bindings" / "models")
        env = emitter.build_environment(config, model, PROJECT_ROOT)
        files, plans = {}, emitter.plan_library(env, ["Align", "InputManager"])
        files.update(emitter.render_files(env, plans))
        align = files["AlignBinding.cpp"]
        self.assertEqual("enum_struct", plans[0].kind)
        self.assertIn("MyGUI::Align self((MyGUI::Align::Enum)luaL_checkinteger(L, 1));", align)
        self.assertIn('pushGlobalTablePath(L, "MyGUI.Align");', align)
        self.assertIn('registerStaticMethod(L, "parse", AlignBinding::parse);', align)
        self.assertNotIn("registerClass", align)
        self.assertNotIn("getMetatableName", files["AlignBinding.h"])
        self.assertIn("operator_bor_assign(...) - operator", align)
        self.assertIn("lua_pushinteger(L, (lua_Integer)(result).getValue());", align)
        inject = files["InputManagerBinding.cpp"]
        self.assertIn("MyGUI::MouseButton _id = MyGUI::MouseButton((MyGUI::MouseButton::Enum)luaL_checkinteger(L, 4));",
                      inject)

    def test_widget_vectors_are_lua_arrays_and_after_call_follows_the_call(self):
        # MyGUI::VectorWidgetPtr is a Lua array; loadLayout tracks the widgets it loaded before
        # pushing them; unloadLayout's non-const reference is read only (read_only_references).
        config = registry_module.discover(PROJECT_ROOT).get("MyGUI")
        model = model_module.load_model("MyGUI", PROJECT_ROOT / "tools" / "bindings" / "models")
        env = emitter.build_environment(config, model, PROJECT_ROOT)
        files = emitter.render_files(env, emitter.plan_library(env, ["LayoutManager", "Gui"]))
        layouts = files["LayoutManagerBinding.cpp"]
        call = layouts.index("self->loadLayout(_file, _prefix, _parent);")
        track = layouts.index("MyGUIBindings::trackCreatedWidgets(L, result);", call)
        self.assertLess(track, layouts.index("lua_createtable(L, (int)result.size(), 0);", call))
        self.assertIn("luaL_checktype(L, 2, LUA_TTABLE);", layouts)
        self.assertIn("self->unloadLayout(_widgets);", layouts)
        self.assertIn("getEnumerator(...) - manual binding (published contract) in GuiBinding.manual.cpp",
                      files["GuiBinding.cpp"])
        config.read_only_references.discard("MyGUI::LayoutManager::unloadLayout")
        plan = emitter.plan_library(env, ["LayoutManager"])[0]
        reasons = {member.name: member.reason for member in plan.skipped_members}
        self.assertTrue(reasons["unloadLayout"].startswith("out parameter ("))

    def test_widget_leaves_bind_their_cpp_call_forms(self):
        # A defaulted argument Lua cannot pass ends the call (ListBox::addItem(name), Any data);
        # ambiguity costs only the colliding argument count (Canvas::createTexture with three
        # integers); widget subclasses push through pushWidget; the RTTI macro members bind; and
        # the register file includes a hand-written parent's header (Widget).
        config = registry_module.discover(PROJECT_ROOT).get("MyGUI")
        model = model_module.load_model("MyGUI", PROJECT_ROOT / "tools" / "bindings" / "models")
        env = emitter.build_environment(config, model, PROJECT_ROOT)
        plans = emitter.plan_library(env, ["ListBox", "Canvas", "MenuItem", "TextBox"])
        files = emitter.render_files(env, plans)
        lists = files["ListBoxBinding.cpp"]
        self.assertIn("Any _data = Any::Null) -> void  [MyGUI_ListBox.h:51, exported, args 1]", lists)
        self.assertIn("self->addItem(_name);", lists)
        self.assertIn("void addItem(...) - returns unbound MyGUI type MyGUI::Any (tier 3)", lists)
        canvas = files["CanvasBinding.cpp"]
        self.assertIn("int CanvasBinding::createTexture(lua_State* L)", canvas)
        self.assertIn("void createTexture(...) - ambiguous overload: createTexture(TextureResizeMode _resizeMode, "
                      "TextureUsage _usage, PixelFormat _format) vs createTexture(integer _width, integer _height, "
                      "TextureResizeMode _resizeMode)", canvas)
        self.assertIn("if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER", canvas)
        self.assertNotIn("if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER", canvas)
        self.assertIn("MyGUIBindings::pushWidget(L, result);", files["MenuItemBinding.cpp"])
        text = files["TextBoxBinding.cpp"]
        self.assertIn('{ "getTypeName", TextBoxBinding::getTypeName },', text)
        self.assertIn('registerStaticMethod(L, "getClassTypeName", TextBoxBinding::getClassTypeName);', text)
        self.assertIn("bool isType(...) - unsupported arg type (std::type_info)", text)
        register = register_module.render_register(env, plans)[config.register_file]
        self.assertIn('#include "Bindings/MyGUI/WidgetBinding.h"', register)
        self.assertIn("setMetatableParent(L, TextBoxBinding::getMetatableName(), WidgetBinding::getMetatableName());",
                      register)

    def test_provenance_argument_count_ends_the_lua_signature(self):
        text = ("// MyGUI::ListBox::addItem(const MyGUI::UString & _name, MyGUI::Any _data = Any::Null) -> void"
                "  [MyGUI_ListBox.h:51, exported, args 1]\nint ListBoxBinding::addItem(lua_State* L)\n")
        signature = sdk_headers_module.parse_provenance(text)["methods"]["addItem"][0]
        self.assertEqual(["_name"], [param["name"] for param in signature["params"]])
        self.assertEqual("exported", signature["link"])

    def test_template_arguments_split_at_the_top_level(self):
        self.assertEqual(["ClipboardManager"], emitter.template_arguments("Singleton<ClipboardManager>"))
        self.assertEqual(["std::pair<int, int>", "bool"], emitter.template_arguments("X<std::pair<int, int>, bool>"))
        self.assertEqual([], emitter.template_arguments("Plain"))

    def test_real_registry_lists_the_three_libraries_with_their_modes(self):
        registry = registry_module.discover(PROJECT_ROOT)
        modes = {library.name: library.mode for library in registry}
        self.assertEqual({"Kenshi": "scaffold", "MyGUI": "managed", "Ogre": "managed"}, modes)
        ogre = registry.get("Ogre")
        self.assertEqual("KenshiLua.Ogre.SceneNode", ogre.metatable("SceneNode"))
        self.assertEqual("Ogre.SceneNode", ogre.lua_type("SceneNode"))
        self.assertEqual("ManualObject_ManualObjectSection", ogre.class_lua_name("Ogre::ManualObject::ManualObjectSection"))
        self.assertEqual("#include <ogre/OgreSceneNode.h>", ogre.include_line("OgreSceneNode.h"))
        self.assertEqual('#include "kenshi/Building/FarmBuilding.h"', registry.get("Kenshi").include_line("Building/FarmBuilding.h"))

    def test_unknown_library_is_an_error(self):
        registry = registry_module.discover(PROJECT_ROOT)
        with self.assertRaisesRegex(BindgenError, "unknown library"):
            registry.get("Nope")

    def write_config(self, text):
        root = pathlib.Path(tempfile.mkdtemp(prefix="bindgen_cfg_"))
        self.addCleanup(shutil.rmtree, root, True)
        path = root / "src" / "Bindings" / "X" / "binding.toml"
        path.parent.mkdir(parents=True)
        path.write_text(text, encoding="utf-8")
        return path, root

    def test_config_rejects_unknown_keys_and_bad_choices(self):
        path, root = self.write_config('[library]\nname = "X"\nbogus = 1\n')
        with self.assertRaisesRegex(BindgenError, "unknown key"):
            config_module.load_config(path, root)
        path, root = self.write_config('[library]\nname = "X"\n[output]\nmode = "random"\n')
        with self.assertRaisesRegex(BindgenError, "mode"):
            config_module.load_config(path, root)
        path, root = self.write_config('[library]\nname = "X"\n[rules]\nout_params = "maybe"\n')
        with self.assertRaisesRegex(BindgenError, "out_params"):
            config_module.load_config(path, root)

    def test_after_call_entries_are_statements(self):
        with self.assertRaisesRegex(BindgenError, "ending in ';'"):
            config_module.ClassRule({"name": "X::Y", "after_call": {"make": "track(result)"}}, "t")
        with self.assertRaisesRegex(BindgenError, "before_call entry 'make' must be a C\\+\\+ statement"):
            config_module.ClassRule({"name": "X::Y", "before_call": {"make": "check(L)"}}, "t")

    def test_before_call_follows_the_arguments_and_names_them_as_the_header_does(self):
        # The index checks run after the arguments are read and before the call, at every
        # argument count; the header's idx is the generated local idx_ outside string literals.
        config = registry_module.discover(PROJECT_ROOT).get("Ogre")
        model = model_module.load_model("Ogre", PROJECT_ROOT / "tools" / "bindings" / "models")
        env = emitter.build_environment(config, model, PROJECT_ROOT)
        files = emitter.render_files(env, emitter.plan_library(env, ["InstanceManager", "InstancedEntity"]))
        entity = files["InstancedEntityBinding.cpp"]
        read = entity.index("unsigned char idx_ = (unsigned char)luaL_checkinteger(L, 2);")
        check = entity.index('OgreBindings::checkCustomParamIndex(L, self, idx_, "Ogre::InstancedEntity::getCustomParam");')
        self.assertLess(read, check)
        self.assertLess(check, entity.index("self->getCustomParam(idx_);"))
        manager = files["InstanceManagerBinding.cpp"]
        guard = 'OgreBindings::checkBatchSettingId(L, (int)id, "Ogre::InstanceManager::setSetting");'
        self.assertEqual(2, manager.count(guard))
        self.assertLess(manager.index(guard), manager.index("self->setSetting(id, enabled, materialName);"))
        self.assertLess(manager.rindex(guard), manager.index("self->setSetting(id, enabled);"))
        config.class_rules["Ogre::InstancedEntity"].before_call["getCustomParam"] = \
            'check(L, self->idx, idx, "idx \\"idx\\"");'
        files = emitter.render_files(env, emitter.plan_library(env, ["InstancedEntity"]))
        self.assertIn('check(L, self->idx, idx_, "idx \\"idx\\"");', files["InstancedEntityBinding.cpp"])

    def test_class_binding_override_must_end_in_binding(self):
        with self.assertRaisesRegex(BindgenError, "ending in Binding"):
            config_module.ClassRule({"name": "X::Y", "binding": "XY"}, "t")

    def test_template_instance_value_needs_a_lua_name(self):
        path, root = self.write_config('[library]\nname = "X"\n[types.values]\n"X::T<int>" = {}\n')
        with self.assertRaisesRegex(BindgenError, "needs a lua name"):
            config_module.load_config(path, root)

    def test_out_scalars_needs_the_fill_rule(self):
        path, root = self.write_config('[library]\nname = "X"\n[rules]\nout_scalars = "return"\n')
        with self.assertRaisesRegex(BindgenError, "out_scalars"):
            config_module.load_config(path, root)

    def test_managed_config_needs_headers_link_and_root(self):
        path, root = self.write_config('[library]\nname = "X"\n[output]\nmode = "managed"\n[headers]\nroot = "r"\nfiles = ["a.h"]\n')
        with self.assertRaisesRegex(BindgenError, r"\[link\]"):
            config_module.load_config(path, root)
        path, root = self.write_config(
            '[library]\nname = "X"\n[output]\nmode = "managed"\n[headers]\nroot = "r"\nfiles = ["a.h"]\n'
            '[link]\ndef = ["x.def"]\nlibrary_name = "X"\n')
        with self.assertRaisesRegex(BindgenError, "registration_root"):
            config_module.load_config(path, root)

    def test_legacy_config_only_needs_metadata(self):
        path, root = self.write_config('[library]\nname = "X"\nlua_table = "X"\n[output]\nmode = "legacy"\n')
        config = config_module.load_config(path, root)
        self.assertEqual("KenshiLua.X.", config.metatable_prefix)
        self.assertEqual([], config.classes)

    def test_class_rule_deny_globs_but_operator_keys_are_literal(self):
        rule = config_module.ClassRule({"name": "Fx::T", "deny": {"destroyAll*": "owned", "operator*": "use get()", "exact": "why"}}, "t")
        self.assertEqual("owned", rule.deny_reason("destroyAllLights"))
        self.assertEqual("why", rule.deny_reason("exact"))
        self.assertEqual("use get()", rule.deny_reason("operator*"))
        self.assertIsNone(rule.deny_reason("operator="))
        self.assertIsNone(rule.deny_reason("destroy"))
        with self.assertRaisesRegex(BindgenError, "reason"):
            config_module.ClassRule({"name": "X", "deny": {"a": ""}}, "t")
        with self.assertRaisesRegex(BindgenError, "manual"):
            config_module.ClassRule({"name": "X", "overloads": {"a": "auto"}}, "t")

    def test_duplicate_class_entries_fail(self):
        path, root = self.write_config(
            '[library]\nname = "X"\n[output]\nmode = "legacy"\n[[classes]]\nname = "A"\n[[classes]]\nname = "A"\n')
        with self.assertRaisesRegex(BindgenError, "listed twice"):
            config_module.load_config(path, root)


class LinkCheckTests(unittest.TestCase):
    def test_def_layouts_unindented_trailing_space_and_indented_data(self):
        root = pathlib.Path(tempfile.mkdtemp(prefix="bindgen_def_"))
        self.addCleanup(shutil.rmtree, root, True)
        ogre_style = root / "a.def"
        ogre_style.write_bytes(b"LIBRARY A \r\nEXPORTS \r\n?f@C@N@@QEAAXXZ \r\n?g@C@N@@QEAAXH@Z \r\n")
        mygui_style = root / "b.def"
        mygui_style.write_bytes(b"LIBRARY B.dll\r\nEXPORTS\r\n    ?f@C@N@@QEAAXXZ\r\n    ??_7C@N@@6B@ DATA\r\n")
        self.assertEqual({"?f@C@N@@QEAAXXZ", "?g@C@N@@QEAAXH@Z"}, linkcheck.load_def(ogre_style))
        self.assertEqual({"?f@C@N@@QEAAXXZ", "??_7C@N@@6B@"}, linkcheck.load_def(mygui_style))
        index = linkcheck.LinkIndex("A", exports=linkcheck.load_def(ogre_style))
        self.assertEqual("exported", index.status("?f@C@N@@QEAAXXZ")[0])
        self.assertEqual("inline", index.status("?f@C@N@@QEAAXXZ", is_inline=True)[0])
        status, evidence = index.status("?f@C@N@@QEAAXM@Z")
        self.assertEqual("missing", status)
        self.assertEqual([{"export": "?f@C@N@@QEAAXXZ", "access": "public"}], evidence["near_misses"])
        self.assertEqual("protected virtual", linkcheck.decode_access("?h@C@N@@MEAAXXZ"))
        self.assertEqual("public static data", linkcheck.decode_access("?ZERO@Vector3@Ogre@@2V12@B"))

    @unittest.skipUnless((PROJECT_ROOT / "extern/KenshiLib/Libraries/ogre/OgreMain_x64.def").is_file(), "KenshiLib submodule missing")
    def test_real_ogre_export_and_missing_mygui_symbol(self):
        ogre = linkcheck.load_def(PROJECT_ROOT / "extern/KenshiLib/Libraries/ogre/OgreMain_x64.def")
        self.assertIn("?setPosition@Node@Ogre@@QEAAXAEBVVector3@2@@Z", ogre)
        mygui = linkcheck.load_def(PROJECT_ROOT / "extern/KenshiLib/Libraries/mygui/MyGUIEngine_x64.def")
        self.assertFalse(any("resolveWidgetSkin" in name for name in mygui), "commit 7e891c9 bound this unexported symbol")
        index = linkcheck.LinkIndex("MyGUIEngine_x64", exports=mygui)
        status, evidence = index.status("?resolveWidgetSkin@WidgetManager@MyGUI@@QEAAXAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z")
        self.assertEqual("missing", status)
        self.assertEqual("def", evidence["source"])

    def test_fake_import_library_index_and_rva_fallback(self):
        root = pathlib.Path(tempfile.mkdtemp(prefix="bindgen_lib_"))
        self.addCleanup(shutil.rmtree, root, True)
        path = root / "K.lib"
        fixture_lib.write_fake_lib(path, ["?eat@Farm@@QEAAXM@Z"])
        symbols = linkcheck.load_lib_symbols(path)
        self.assertIn("__imp_?eat@Farm@@QEAAXM@Z", symbols)
        index = linkcheck.LinkIndex("K", lib_symbols=symbols, rva_fallback=True)
        self.assertEqual("exported", index.status("?eat@Farm@@QEAAXM@Z")[0])
        self.assertEqual("rva", index.status("?x@Farm@@QEAAXXZ", rva="0x10")[0])
        self.assertEqual("missing", index.status("?x@Farm@@QEAAXXZ")[0])
        with self.assertRaisesRegex(BindgenError, "not a COFF archive"):
            (root / "bad.lib").write_bytes(b"nope")
            linkcheck.load_lib_symbols(root / "bad.lib")

    @unittest.skipUnless((PROJECT_ROOT / "extern/KenshiLib/Libraries/KenshiLib.lib").is_file(), "KenshiLib submodule missing")
    def test_real_kenshilib_import_library_indexes_symbols(self):
        symbols = linkcheck.load_lib_symbols(PROJECT_ROOT / "extern/KenshiLib/Libraries/KenshiLib.lib")
        self.assertIn("?eat@FarmBuilding@@QEAAXM@Z", symbols)

    def test_import_library_is_the_authority_over_def_hits(self):
        root = pathlib.Path(tempfile.mkdtemp(prefix="bindgen_deflib_"))
        self.addCleanup(shutil.rmtree, root, True)
        fixture_lib.write_def(root / "Fx_x64.def", ["?f@C@N@@QEAAXXZ", "?g@C@N@@QEAAXH@Z"])
        fixture_lib.write_fake_lib(root / "Fx_x64.lib", ["?f@C@N@@QEAAXXZ", "?h@C@N@@QEAAXXZ"])
        exports = linkcheck.load_def(root / "Fx_x64.def")
        symbols = linkcheck.load_lib_symbols(root / "Fx_x64.lib")
        both = linkcheck.LinkIndex("Fx_x64", exports=exports, lib_symbols=symbols)
        self.assertEqual(("exported", {"source": "lib", "symbol": "?f@C@N@@QEAAXXZ", "in_def": True}),
                         both.status("?f@C@N@@QEAAXXZ"))
        # Declared in the .def, never defined in the library: the link would fail.
        status, evidence = both.status("?g@C@N@@QEAAXH@Z")
        self.assertEqual("missing", status)
        self.assertEqual("in .def but not in the import library", evidence["reason"])
        self.assertTrue(evidence["lib_checked"])
        # A library symbol the .def lacks links but fails when the game loads the DLL
        # ("The specified procedure could not be found"), so it is missing too.
        status, evidence = both.status("?h@C@N@@QEAAXXZ")
        self.assertEqual("missing", status)
        self.assertEqual("in the import library but not exported by the DLL (.def)", evidence["reason"])
        self.assertTrue(evidence["lib_checked"])
        status, evidence = both.status("?g@C@N@@QEAAXM@Z")
        self.assertEqual("missing", status)
        self.assertEqual([{"export": "?g@C@N@@QEAAXH@Z", "access": "public"}], evidence["near_misses"])
        self.assertTrue(evidence["lib_checked"])
        self.assertEqual("inline", both.status("?g@C@N@@QEAAXH@Z", is_inline=True)[0])
        # Without a lib the .def alone decides, as before.
        def_only = linkcheck.LinkIndex("Fx_x64", exports=exports)
        self.assertEqual(("exported", {"source": "def"}), def_only.status("?g@C@N@@QEAAXH@Z"))

    def test_link_config_with_def_and_lib_indexes_both(self):
        root = pathlib.Path(tempfile.mkdtemp(prefix="bindgen_deflib_cfg_"))
        self.addCleanup(shutil.rmtree, root, True)
        fixture_lib.write_def(root / "libs" / "Fx_x64.def", ["?f@C@N@@QEAAXXZ", "?g@C@N@@QEAAXH@Z"])
        fixture_lib.write_fake_lib(root / "libs" / "Fx_x64.lib", ["?f@C@N@@QEAAXXZ"])
        toml_path = root / "src" / "Bindings" / "Fx" / "binding.toml"
        toml_path.parent.mkdir(parents=True)
        toml_path.write_text(
            '[library]\nname = "Fx"\nlua_table = "Fx"\n[output]\nmode = "legacy"\n'
            '[link]\ndef = ["libs/Fx_x64.def"]\nlib = "libs/Fx_x64.lib"\nlibrary_name = "Fx_x64"\n',
            encoding="utf-8")
        config = config_module.load_config(toml_path, root)
        index = linkcheck.LinkIndex.from_config(config)
        self.assertEqual(["libs/Fx_x64.def", "libs/Fx_x64.lib"], index.sources)
        self.assertEqual("exported", index.status("?f@C@N@@QEAAXXZ")[0])
        status, evidence = index.status("?g@C@N@@QEAAXH@Z")
        self.assertEqual("missing", status)
        self.assertEqual("in .def but not in the import library", evidence["reason"])
        toml_path.write_text(
            '[library]\nname = "Fx"\nlua_table = "Fx"\n[output]\nmode = "legacy"\n'
            '[link]\ndef = ["libs/Fx_x64.def"]\nlib = "libs/absent.lib"\nlibrary_name = "Fx_x64"\n',
            encoding="utf-8")
        with self.assertRaisesRegex(BindgenError, "import library missing"):
            linkcheck.LinkIndex.from_config(config_module.load_config(toml_path, root))

    @unittest.skipUnless((PROJECT_ROOT / "extern/KenshiLib/Libraries/ogre/OgreMain_x64.lib").is_file(), "KenshiLib submodule missing")
    def test_real_ogre_aabb_intersection_is_in_def_but_not_in_lib(self):
        # OgreAabb.h declares Aabb::intersection inline and never defines it; the .def
        # lists it, OgreMain_x64.lib does not, and linking a binding to it fails.
        exports = linkcheck.load_def(PROJECT_ROOT / "extern/KenshiLib/Libraries/ogre/OgreMain_x64.def")
        symbols = linkcheck.load_lib_symbols(PROJECT_ROOT / "extern/KenshiLib/Libraries/ogre/OgreMain_x64.lib")
        mangled = "?intersection@Aabb@Ogre@@QEBA?AU12@AEBU12@@Z"
        self.assertIn(mangled, exports)
        self.assertFalse(linkcheck.LinkIndex("OgreMain_x64", lib_symbols=symbols).in_lib(mangled))
        index = linkcheck.LinkIndex("OgreMain_x64", exports=exports, lib_symbols=symbols)
        status, evidence = index.status(mangled)
        self.assertEqual("missing", status)
        self.assertEqual("in .def but not in the import library", evidence["reason"])
        self.assertEqual("exported", index.status("?merge@Aabb@Ogre@@QEAAXAEBU12@@Z")[0])
        # The .def alone would have claimed it linkable.
        self.assertEqual("exported", linkcheck.LinkIndex("OgreMain_x64", exports=exports).status(mangled)[0])


class ModelTests(unittest.TestCase):
    def test_dumps_is_deterministic_and_sorted(self):
        text = model_module.dumps({"b": 1, "a": {"d": 2, "c": [3]}})
        self.assertEqual('{\n  "a": {\n    "c": [\n      3\n    ],\n    "d": 2\n  },\n  "b": 1\n}\n', text)

    def test_staleness_tracks_input_changes(self):
        root = pathlib.Path(tempfile.mkdtemp(prefix="bindgen_model_"))
        self.addCleanup(shutil.rmtree, root, True)
        (root / "h.h").write_text("int a;", encoding="utf-8")
        model = model_module.new_model("X")
        model["inputs"] = ["h.h"]
        model["inputs_sha256"] = model_module.hash_inputs(root, model["inputs"])
        self.assertIsNone(model_module.staleness(model, root))
        (root / "h.h").write_text("int b;", encoding="utf-8")
        self.assertIn("inputs changed", model_module.staleness(model, root))
        (root / "h.h").unlink()
        self.assertIn("missing", model_module.staleness(model, root))
        with self.assertRaisesRegex(BindgenError, "stale"):
            model_module.require_fresh(model, root)

    def test_hash_inputs_reads_crlf_as_lf(self):
        root = pathlib.Path(tempfile.mkdtemp(prefix="bindgen_model_"))
        self.addCleanup(shutil.rmtree, root, True)
        (root / "h.h").write_bytes(b"int a;\nint b;\n")
        lf = model_module.hash_inputs(root, ["h.h"])
        (root / "h.h").write_bytes(b"int a;\r\nint b;\r\n")
        self.assertEqual(lf, model_module.hash_inputs(root, ["h.h"]))
        (root / "h.h").write_bytes(b"int a;\r\nint c;\r\n")
        self.assertNotEqual(lf, model_module.hash_inputs(root, ["h.h"]))

    def test_load_model_reports_missing_and_wrong_library(self):
        root = pathlib.Path(tempfile.mkdtemp(prefix="bindgen_model_"))
        self.addCleanup(shutil.rmtree, root, True)
        with self.assertRaisesRegex(BindgenError, "no model"):
            model_module.load_model("X", root)
        model_module.write_model(model_module.new_model("Y"), root / "X.json")
        with self.assertRaisesRegex(BindgenError, "is for library"):
            model_module.load_model("X", root)

    def test_find_class_accepts_bare_namespaced_and_nested_names(self):
        model = model_module.new_model("Fx")
        model["classes"] = {"Fx::Node": {}, "Fx::Outer::Inner": {}, "Fx::A::Same": {}, "Fx::B::Same": {}}
        self.assertEqual("Fx::Node", model_module.find_class(model, "Node", "Fx"))
        self.assertEqual("Fx::Outer::Inner", model_module.find_class(model, "Outer_Inner", "Fx"))
        with self.assertRaisesRegex(BindgenError, "ambiguous"):
            model_module.find_class(model, "Same", "Fx")
        with self.assertRaisesRegex(BindgenError, "not in the"):
            model_module.find_class(model, "Missing", "Fx")


@unittest.skipUnless(HAVE_LIBCLANG, "libclang is not installed (pip install -r tools/bindings/requirements.txt)")
@unittest.skipUnless(HAVE_VC10_HEADERS, "the MSVC 2010 headers are not installed (set KENSHILUA_VC10_INCLUDE)")
class ParserFixtureTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        from bindgen import parser as parser_module
        cls.project = FixtureProject(models=False)
        cls.models = {}
        for name in FIXTURE_LIBRARIES:
            model, _ = parser_module.parse_library(cls.project.config(name), cls.project.directory)
            cls.models[name] = model
            if UPDATE_GOLDEN:
                GOLDEN.mkdir(parents=True, exist_ok=True)
                model_module.write_model(model, golden_model_path(name))

    @classmethod
    def tearDownClass(cls):
        cls.project.cleanup()

    def test_models_match_the_golden_files(self):
        for name in FIXTURE_LIBRARIES:
            with self.subTest(library=name):
                golden = load_golden_model(name)
                self.assertEqual(volatile_free(golden), volatile_free(self.models[name]))

    def test_fixture_headers_parse_without_errors(self):
        for name in FIXTURE_LIBRARIES:
            self.assertEqual(0, self.models[name]["diagnostics"]["errors"], name)

    def method(self, library, cls, name, index=0):
        methods = [m for m in self.models[library]["classes"][cls]["methods"] if m["name"] == name]
        return methods[index]

    def test_ogre_like_declarations(self):
        model = self.models["OgreLike"]
        angle = model["classes"]["Fx::Angle"]
        ctors = [m for m in angle["methods"] if m.get("ctor")]
        self.assertTrue(ctors[0].get("explicit"))
        self.assertEqual("Fx::Angle", ctors[0]["owner"])
        self.assertEqual("Fx::Real", ctors[0]["params"][0]["type"])
        self.assertEqual("float", ctors[0]["params"][0]["canonical"])
        self.assertTrue(ctors[1].get("converting"))
        self.assertEqual("const Fx::Turn &", ctors[1]["params"][0]["type"])
        look = self.method("OgreLike", "Fx::Node", "look")
        self.assertEqual("Vector3f::UNIT_Y", look["params"][1]["default"])
        self.assertEqual("exported", look["params"][1]["default_symbols"][0]["link"])
        orient = self.method("OgreLike", "Fx::Node", "orient")
        self.assertEqual("missing", orient["params"][0 + 1]["default_symbols"][0]["link"])
        self.assertEqual("hiddenImpl", self.method("OgreLike", "Fx::Node", "hiddenImpl")["name"])
        self.assertEqual("FX_DECLARE_IMPL", self.method("OgreLike", "Fx::Node", "hiddenImpl")["macro"])
        self.assertTrue(self.method("OgreLike", "Fx::Node", "legacy").get("deprecated"))
        self.assertTrue(self.method("OgreLike", "Fx::Node", "as").get("template"))
        self.assertTrue(self.method("OgreLike", "Fx::Node", "trace").get("variadic"))
        self.assertEqual("missing", self.method("OgreLike", "Fx::Node", "getChild", 1)["link"]["status"])
        self.assertEqual("exported", self.method("OgreLike", "Fx::Node", "getChild", 0)["link"]["status"])
        self.assertEqual("inline", self.method("OgreLike", "Fx::Vector3f", "length")["link"]["status"])
        self.assertEqual("protected", self.method("OgreLike", "Fx::Node", "internalUpdate")["access"])
        bases = [b["name"] for b in model["classes"]["Fx::Node"]["bases"]]
        self.assertEqual(["Fx::Alloc", "Fx::Positioned", "Fx::Thing"], bases)
        enum = model["enums"]["Fx::Node::TransformSpace"]
        self.assertEqual("Fx::Node", enum["owner"])
        self.assertEqual([("TS_LOCAL", 0), ("TS_PARENT", 1), ("TS_WORLD", 2)], [(v["name"], v["value"]) for v in enum["values"]])
        self.assertEqual(100, model["enums"]["Fx::RenderQueueGroup"]["values"][2]["value"])
        free = [f for f in model["free_functions"] if f["params"][1]["base"] == "Fx::Vector3f"]
        self.assertEqual(1, len(free))
        self.assertEqual("operator*", free[0]["name"])
        self.assertEqual({"canonical": "float", "type": "float"}, {k: v for k, v in model["typedefs"]["Fx::Real"].items()})

    def test_kenshilib_dialect_comments_are_harvested(self):
        model = self.models["KenshiLike"]
        farm = model["classes"]["Farm"]
        update = self.method("KenshiLike", "Farm", "update")
        self.assertEqual("0xE5540", update["rva"])
        self.assertEqual("0x0", update["vtable_offset"])
        self.assertEqual("exported", update["link"]["status"])
        self.assertEqual("missing", self.method("KenshiLike", "Farm", "noAddress")["link"]["status"])
        fields = {f["name"]: f for f in farm["fields"]}
        self.assertEqual("0x10", fields["workers"]["offset"])
        self.assertEqual("0x5C", fields["isHydroponic"]["offset"])
        self.assertEqual("rva", fields["farmCount"]["link"]["status"])
        self.assertEqual("0x1C0A810", fields["farmCount"]["rva"])
        self.assertEqual({"Base": {"offset": "0x0", "length": "0x10"}}, farm["base_offsets"])
        self.assertIn("CropType", model["enums"])

    def test_mygui_like_macro_members_and_events(self):
        model = self.models["MyGUILike"]
        widget = model["classes"]["Mg::Widget"]
        macro = [m for m in widget["methods"] if m["name"] == "getClassTypeName"][0]
        self.assertEqual("MG_RTTI_DERIVED", macro["macro"])
        event = [f for f in widget["fields"] if f["name"] == "eventMouseButtonClick"][0]
        self.assertIn("delegates::CDelegate1", event["canonical"])
        self.assertEqual("Mg::types::TPoint<int>", model["typedefs"]["Mg::IntPoint"]["canonical"])


class EmitterGoldenTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.project = FixtureProject(companion=True)
        if not golden_model_path("OgreLike").is_file():
            raise unittest.SkipTest("golden models missing; run with KENSHILUA_UPDATE_GOLDEN=1 and libclang")
        cls.files, cls.plans = cls.project.render("OgreLike")
        cls.kenshi_files, cls.kenshi_plans = cls.project.render("KenshiLike", ["Farm"])
        fill_project = FixtureProject(out_params="fill")
        cls.fill_files, _ = fill_project.render("OgreLike", ["Node"])
        fill_project.cleanup()

    @classmethod
    def tearDownClass(cls):
        cls.project.cleanup()

    def plan(self, lua_name, plans=None):
        return next(p for p in (plans or self.plans) if p.lua_name == lua_name)

    def test_ogre_like_golden_output(self):
        compare_golden(self, "OgreLike", self.files)

    def test_fill_golden_output(self):
        compare_golden(self, "OgreLike_fill", self.fill_files)

    def test_kenshi_like_scaffold_golden_output(self):
        compare_golden(self, "KenshiLike", self.kenshi_files)

    def test_arity_ladder_for_defaults(self):
        node = self.files["NodeBinding.cpp"]
        self.assertIn("// Fx::Node::translate(const Fx::Vector3f & d, Fx::Node::TransformSpace relativeTo = TS_PARENT) -> void  [Fx.h:", node)
        self.assertIn("int argc = lua_gettop(L) - 1;", node)
        self.assertIn("if (argc >= 2)", node)
        self.assertIn("self->translate(d, relativeTo);", node)
        self.assertIn("self->translate(d);", node)

    def test_overload_chain_and_overloads_comment(self):
        node = self.files["NodeBinding.cpp"]
        self.assertIn("// Overloads: setPosition(Vector3f pos) and setPosition(number x, number y, number z).", node)
        self.assertIn("if (argc == 1 && lua_istable(L, 2)) return Node_setPosition_0(L, self, argc);", node)
        self.assertIn("if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Node_setPosition_1(L, self, argc);", node)
        # getChild(const char*) is not exported, so the group collapses to one bound overload.
        self.assertIn("int NodeBinding::getChild(lua_State* L)", node)
        self.assertNotIn("// Overloads: getChild", node)
        self.assertIn("unsigned int index = (unsigned int)luaL_checkinteger(L, 2);", node)

    def test_ambiguous_overloads_are_skipped_with_both_signatures(self):
        node = self.files["NodeBinding.cpp"]
        self.assertIn("pick(...) - ambiguous overload: pick(integer a) vs pick(number a)", node)
        self.assertNotIn("int NodeBinding::pick(", node)

    def test_out_parameter_rule_in_both_modes(self):
        node = self.files["NodeBinding.cpp"]
        self.assertIn("bool intersects(...) - out parameter (Fx::Real * distance)", node)
        self.assertIn("void getAxes(...) - out parameter (Fx::Vector3f & axis)", node)
        self.assertIn("void getCorners(...) - pointer not confirmed as one value (Fx::Vector3f * corners)", node)
        # A pair return is not an out parameter: it binds in both modes, shaped as in C++.
        self.assertIn('lua_setfield(L, -2, "first");', node)
        fill = self.fill_files["NodeBinding.cpp"]
        # Number slots: left out of the Lua arguments, returned after the result (out_scalars = "return").
        self.assertIn("Fx::Real distance = 0;", fill)
        self.assertIn("self->intersects(point, &distance)", fill)
        self.assertIn("lua_pushnumber(L, (lua_Number)distance);", fill)
        self.assertIn("self->getExtents(left, right);", fill)
        self.assertIn("Fx::Node::TransformSpace space = (Fx::Node::TransformSpace)0;", fill)
        self.assertIn("bool result = self->isVisible(point, &space);", fill)
        # Objects the call fills: passed by the caller, filled in place, tables written back.
        self.assertIn("checkVector3(L, 2, axis);", fill)
        self.assertIn("Fx::Angle* angle = checkObject<Fx::Angle>(L, 3, AngleBinding::getMetatableName());", fill)
        self.assertIn("self->getAxes(axis, *angle);", fill)
        self.assertIn("storeVector3(L, 2, axis);", fill)
        # Pairs keep first and second.
        self.assertIn("std::pair<bool, Fx::Real> result = self->cast(direction);", fill)
        self.assertIn('lua_setfield(L, -2, "second");', fill)
        # A null-default input pointer is an optional argument.
        self.assertIn("const Fx::Angle* tilt = lua_isnoneornil(L, 3) ? nullptr : checkObject<Fx::Angle>(L, 3, AngleBinding::getMetatableName());", fill)
        # Arrays stay skipped; the overload with out arguments yields to the one without.
        self.assertIn("void getCorners(...) - pointer not confirmed as one value (Fx::Vector3f * corners)", fill)
        self.assertIn("bool hit(...) - ambiguous overload: same Lua arguments as hit(Vector3f point), which has no out arguments", fill)
        self.assertIn("std::pair<bool, Fx::Real> result = self->hit(point);", fill)

    def test_link_and_type_skip_reasons(self):
        node = self.files["NodeBinding.cpp"]
        self.assertIn("getChild(...) - not exported from Fx_x64", node)
        self.assertIn("setListener(...) - requires a C++ listener implementation", node)
        self.assertIn("getDeferred(...) - returns unbound OgreLike type Fx::Deferred (tier 3)", node)
        self.assertIn("hiddenImpl(...) - macro-generated member (FX_DECLARE_IMPL)", node)
        self.assertIn("legacy(...) - deprecated", node)
        self.assertIn("as(...) - template method", node)
        self.assertIn("trace(...) - variadic", node)
        self.assertIn("_notifyMoved(...) - internal API (underscore prefix)", node)
        self.assertIn("orient(...) - default argument needs unexported symbol Fx::Vector3f::ZERO", node)
        self.assertIn("self->orient(target, up);", node)
        self.assertNotIn("self->orient(target);", node)

    def test_skip_lines_match_the_unbound_generator_regex(self):
        for name, text in list(self.files.items()) + list(self.kenshi_files.items()):
            if not name.endswith(".cpp"):
                continue
            in_block = False
            for line in text.split("\n"):
                if line.startswith("Skipped methods needing manual binding"):
                    in_block = True
                    continue
                if in_block and line.strip() == "*/":
                    in_block = False
                    continue
                if in_block and line.strip():
                    self.assertRegex(line, UNBOUND_METHOD_RE, "%s: %r" % (name, line))

    def test_managed_skip_reasons_use_the_closed_vocabulary(self):
        for name, text in self.files.items():
            for match in check_binding_structure.SKIP_METHOD_LINE.finditer(text):
                reason = match.group(1).strip()
                self.assertTrue(any(reason.startswith(prefix) for prefix in emitter.SKIP_REASONS), "%s: %s" % (name, reason))

    def test_flattened_non_first_base_members_and_parent(self):
        node = self.files["NodeBinding.cpp"]
        # Positioned is the first real base but unbound; Thing is bound (identity-only) but not first.
        self.assertIn("// Fx::Positioned::baseScale() const -> Fx::Real  [Fx.h:", node)
        self.assertIn("int NodeBinding::baseScale(lua_State* L)", node)
        self.assertIn("// Fx::Thing::getId() const -> Fx::uint32  [Fx.h:", node)
        self.assertIn("int NodeBinding::getId(lua_State* L)", node)
        self.assertIsNone(self.plan("Node").parent)
        self.assertEqual("Fx::Node", self.plan("SceneNode").parent)
        scene = self.files["SceneNodeBinding.cpp"]
        self.assertNotIn("getId", scene)
        self.assertIn("// Inheritance (Fx.SceneNode -> Fx.Node) is wired in Register.cpp", scene)

    def test_polymorphic_push_hook_and_nullable_pointer(self):
        node = self.files["NodeBinding.cpp"]
        self.assertIn("FxBindings::pushNode(L, result);", node)
        self.assertIn("Fx::Node* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<Fx::Node>(L, 2, NodeBinding::getMetatableName());", node)
        self.assertIn('#include "Bindings/OgreLike/FxBindings.h"', node)

    def test_statics_constructors_and_class_table(self):
        node = self.files["NodeBinding.cpp"]
        self.assertIn('pushGlobalTablePath(L, "Fx.Node");', node)
        self.assertIn('registerStaticMethod(L, "find", NodeBinding::find);', node)
        self.assertIn('registerStaticMethod(L, "count", NodeBinding::count);', node)
        vector = self.files["Vector3fBinding.cpp"]
        self.assertIn("// Overloads: Vector3f(), Vector3f(Vector3f other) and Vector3f(number fX, number fY, number fZ).", vector)
        self.assertIn("registerConstructor(L, Vector3fBinding::construct);", vector)
        self.assertIn('if (strcmp(key, "UNIT_Y") == 0)', vector)
        self.assertNotIn('"ZERO"', vector)
        self.assertIn("ZERO (const Fx::Vector3f) - not exported from Fx_x64", vector)
        self.assertIn("static int Vector3f_meta_mul(lua_State* L)", vector)
        self.assertIn('{ "__mul", Vector3f_meta_mul },', vector)
        self.assertIn("Vector3f_store(L, 1, self);", vector)
        self.assertIn("// structure: no getInstance (table math type; the receiver is read into a stack temporary)", vector)
        self.assertIn("static int Vector3f_index(lua_State* L)", vector)

    def test_value_type_conversions_follow_implicit_constructors(self):
        angle = self.files["AngleBinding.cpp"]
        self.assertIn("bool AngleBinding::read(lua_State* L, int idx, Fx::Angle& out)", angle)
        self.assertIn("Fx::Turn* turn = testObject<Fx::Turn>(L, idx, TurnBinding::getMetatableName());", angle)
        self.assertNotIn("lua_type(L, idx) == LUA_TNUMBER", angle.split("bool AngleBinding::read")[1].split("}")[0])
        turn = self.files["TurnBinding.cpp"]
        self.assertIn("if (lua_type(L, idx) == LUA_TNUMBER) { out = Fx::Turn((Fx::Real)lua_tonumber(L, idx)); return true; }", turn)
        node = self.files["NodeBinding.cpp"]
        self.assertIn('if (!AngleBinding::read(L, 2, angle)) return luaL_argerror(L, 2, "Fx.Angle or Fx.Turn expected");', node)
        self.assertIn('{ "__gc",       ownedObjectGc<Fx::Angle> },', angle)

    def test_assignment_operators_return_the_receiver(self):
        # C++ returns *this from +=, so Lua gets back the object it called, not a copy.
        angle = self.files["AngleBinding.cpp"]
        body = angle.split("int AngleBinding::operator_add_assign(lua_State* L)")[1].split("\n}\n")[0]
        self.assertIn("(*self) += a;", body)
        self.assertIn("lua_pushvalue(L, 1);", body)
        self.assertNotIn("pushValue", body)
        vector = self.files["Vector3fBinding.cpp"]
        body = vector.split("int Vector3fBinding::operator_add_assign(lua_State* L)")[1].split("\n}\n")[0]
        self.assertIn("self += rhs;", body)
        self.assertIn("lua_pushvalue(L, 1);", body)
        self.assertIn("Vector3f_store(L, 1, self);", body)
        self.assertNotIn("pushVector3", body)
        # Other operators still return a new value.
        self.assertIn("pushValue<Fx::Angle>(L, result, AngleBinding::getMetatableName());", angle)
        self.assertIn("pushVector3(L, result);", vector)

    def test_identity_only_class_lists_every_member(self):
        thing = self.files["ThingBinding.cpp"]
        self.assertIn("getId(...) - not in allow list", thing)
        self.assertIn("static const luaL_Reg methods[] = {\n        { 0, 0 }\n    };", thing)

    def test_section_comments_and_banner(self):
        node = self.files["NodeBinding.cpp"]
        self.assertTrue(node.startswith("// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --class Node\n"))
        self.assertIn("// Source: fx/Fx.h class Fx::Node\n", node)
        for section in (emitter.SECTION_GETTERS, emitter.SECTION_METHODS, emitter.SECTION_STATICS, emitter.SECTION_REGISTRATION):
            self.assertIn(section, node)
        self.assertLess(node.index(emitter.SECTION_GETTERS), node.index(emitter.SECTION_METHODS))
        self.assertLess(node.index(emitter.SECTION_METHODS), node.index(emitter.SECTION_STATICS))
        self.assertLess(node.index(emitter.SECTION_STATICS), node.index(emitter.SECTION_REGISTRATION))
        self.assertTrue(self.files["NodeBinding.h"].startswith("#pragma once\n// GENERATED FILE - do not edit."))

    def test_exceptions_wrap_every_call(self):
        node = self.files["NodeBinding.cpp"]
        self.assertIn("catch (const Fx::Exception& e)", node)
        self.assertIn('return luaL_error(L, "Fx::Node::translate: %s", error.c_str());', node)

    def test_register_file_wires_companion_enums_and_inheritance(self):
        register = self.files["Register.cpp"]
        self.assertIn("void registerManual_SceneNode(lua_State* L);", register)
        self.assertIn("    SceneNodeBinding::registerBinding(L);\n    registerManual_SceneNode(L);", register)
        self.assertIn("void registerManual_OgreLike(lua_State* L);", register)
        self.assertIn("setMetatableParent(L, SceneNodeBinding::getMetatableName(), NodeBinding::getMetatableName());", register)
        self.assertIn("void FxBindings::registerAll(lua_State* L)", register)
        self.assertIn("registerOgreLikeEnumBindings(L);", register)
        enums = self.files["FxEnumBinding.cpp"]
        self.assertIn("    // Fx.h\n", enums)
        self.assertIn('setEnum(L, "TS_WORLD", Fx::Node::TS_WORLD);', enums)
        self.assertIn('setNestedClassTable(L, "Fx.Node", "TransformSpace");', enums)
        self.assertIn('setNestedClassTable(L, "Fx", "RenderQueueGroup");', enums)
        self.assertIn("void registerOgreLikeEnumBindings(lua_State* L);", self.files["FxEnumBinding.h"])

    def test_no_post_cpp03_constructs(self):
        for name, text in list(self.files.items()) + list(self.kenshi_files.items()):
            code = check_binding_structure.strip_comments(text)
            for pattern, label in check_binding_structure.POST_CPP03:
                self.assertIsNone(pattern.search(code), "%s uses %s" % (name, label))
            self.assertNotIn(">>", code, name)

    def test_kenshi_scaffold_conventions(self):
        farm = self.kenshi_files["FarmBinding.cpp"]
        self.assertTrue(farm.startswith("// GENERATED SCAFFOLD. Regenerate with: python tools/bindings/generate.py emit --library KenshiLike --class Farm --out tools/generated/\n"))
        self.assertIn("static Farm* getInstance(lua_State* L, int idx)", farm)
        self.assertNotIn("getInstance", self.kenshi_files["FarmBinding.h"])
        self.assertIn('static_assert(offsetof(Farm, workers) == 0x10, "Farm::workers offset mismatch");', farm)
        self.assertIn('static_assert(offsetof(Farm, isHydroponic) == 0x5C, "Farm::isHydroponic offset mismatch");', farm)
        self.assertIn('// Review src/Lua/Containers/RegisterArrays.cpp for OgreFastArrayPtrBinding<Character*>, "Ogre::FastArray<Character*>", element nullptr.', farm)
        self.assertIn('// Review src/Lua/Containers/RegisterArrays.cpp for OgreFastArrayPrimitiveBinding<float>, "Ogre::FastArray<float>", element nullptr.', farm)
        self.assertNotRegex(check_binding_structure.strip_comments(farm), r"OgreFastArray\w*Binding<.*?>::registerBinding")
        self.assertIn("LIGHTUSERDATA DEPENDENCIES:\n  - Farm_get_clickHull: StaticBoxEntity * (unbound pointer)", farm)
        self.assertIn("noAddress(...) - no RVA", farm)
        self.assertIn("_NV_update(...) - internal API (underscore prefix)", farm)
        self.assertIn('pushGlobalTable(L, "Farm");', farm)
        self.assertIn('lua_setglobal(L, "Farm");', farm)
        self.assertIn("// Inheritance (Farm -> Base) is wired in RegisterBindings.cpp::registerInheritance()", farm)
        self.assertNotIn("try", farm)

    def test_explain_reports_decisions_and_link_evidence(self):
        text = explain_module.explain_class(self.project.config("OgreLike"), self.project.model("OgreLike"), self.project.directory, "Node", method="getChild")
        self.assertIn("bound as getChild (methods[]), arities 1", text)
        self.assertIn("skipped: not exported from Fx_x64", text)
        self.assertIn("near misses: ?getChild@Node@Fx@@QEBAPEAV12@I@Z (public)", text)

    def test_check_library_reports_drift_and_project_items(self):
        config = self.project.config("OgreLike")
        model = self.project.model("OgreLike")
        problems = emitter.check_library(config, model, self.project.directory, self.project.models_dir)
        self.assertTrue(any("missing generated file src/Bindings/OgreLike/NodeBinding.cpp" in p for p in problems))
        for name, text in self.files.items():
            (config.source_dir / name).write_text(text, encoding="utf-8", newline="\n")
        problems = emitter.check_library(config, model, self.project.directory, self.project.models_dir)
        self.assertFalse(any("differs" in p or "missing generated" in p for p in problems), problems)
        self.assertTrue(any("KenshiLua.vcxproj lacks" in p for p in problems))
        (config.source_dir / "NodeBinding.cpp").write_text("// GENERATED FILE - do not edit. edited\n", encoding="utf-8")
        problems = emitter.check_library(config, model, self.project.directory, self.project.models_dir)
        self.assertTrue(any("NodeBinding.cpp differs" in p for p in problems))


class ProjectItemTests(unittest.TestCase):
    def test_items_insert_sorted_within_their_directory_and_append_for_new_ones(self):
        text, added = project_module.ensure_items(fixture_lib.MINIMAL_VCXPROJ, [
            ("ClCompile", "src\\Bindings\\OgreLike\\AabbBinding.cpp"),
            ("ClCompile", "src\\Bindings\\OgreLike\\ZedBinding.cpp"),
            ("ClInclude", "src\\Bindings\\OgreLike\\AabbBinding.h"),
            ("ClCompile", "src\\Bindings\\New\\FirstBinding.cpp"),
            ("ClCompile", "src\\Bindings\\OgreLike\\NodeBinding.cpp"),
        ])
        self.assertEqual(4, len(added))
        lines = [line.strip() for line in text.split("\r\n") if "<Cl" in line]
        compile_lines = [line for line in lines if line.startswith("<ClCompile")]
        self.assertEqual([
            '<ClCompile Include="src\\Bindings\\Kenshi\\AABB2DBinding.cpp" />',
            '<ClCompile Include="src\\Bindings\\MyGUI\\ButtonBinding.cpp" />',
            '<ClCompile Include="src\\Bindings\\OgreLike\\AabbBinding.cpp" />',
            '<ClCompile Include="src\\Bindings\\OgreLike\\NodeBinding.cpp" />',
            '<ClCompile Include="src\\Bindings\\OgreLike\\StaleBinding.cpp" />',
            '<ClCompile Include="src\\Bindings\\OgreLike\\ZedBinding.cpp" />',
            '<ClCompile Include="src\\Bindings\\New\\FirstBinding.cpp" />',
        ], compile_lines)
        self.assertIn("\r\n", text)
        text, removed = project_module.remove_items(text, [("ClCompile", "src\\Bindings\\OgreLike\\StaleBinding.cpp")])
        self.assertEqual(1, len(removed))
        self.assertNotIn("StaleBinding.cpp", text)

    def test_sync_adds_expected_items_and_drops_vanished_managed_files(self):
        project = FixtureProject(models=False)
        self.addCleanup(project.cleanup)
        config = project.config("OgreLike")
        # Hand-written files that exist on disk keep their items; StaleBinding does not exist and goes.
        (config.source_dir / "FxBindings.h").write_text("#pragma once\n", encoding="utf-8")
        notes = project_module.sync_project_items(project.directory, config, {"NodeBinding.cpp", "NodeBinding.h", "AngleBinding.cpp", "AngleBinding.h"})
        self.assertTrue(notes)
        vcxproj = (project.directory / "KenshiLua.vcxproj").read_text(encoding="utf-8")
        filters = (project.directory / "KenshiLua.vcxproj.filters").read_text(encoding="utf-8")
        for text in (vcxproj, filters):
            self.assertIn('<ClCompile Include="src\\Bindings\\OgreLike\\AngleBinding.cpp" />', text)
            self.assertIn('<ClInclude Include="src\\Bindings\\OgreLike\\AngleBinding.h" />', text)
            self.assertNotIn("StaleBinding", text)
        self.assertIn("FxBindings.h", vcxproj)
        self.assertEqual([], project_module.missing_project_items(project.directory, config, {"NodeBinding.cpp", "AngleBinding.h"}))
        self.assertEqual(["KenshiLua.vcxproj lacks <ClCompile Include=\"src\\Bindings\\OgreLike\\OtherBinding.cpp\" />",
                          "KenshiLua.vcxproj.filters lacks <ClCompile Include=\"src\\Bindings\\OgreLike\\OtherBinding.cpp\" />"],
                         project_module.missing_project_items(project.directory, config, {"OtherBinding.cpp"}))


class StructureCheckTests(unittest.TestCase):
    MANAGED = "// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --class %s\n"

    def setUp(self):
        self.project = FixtureProject(models=False)
        self.addCleanup(self.project.cleanup)
        self.library = self.project.directory / "src" / "Bindings" / "OgreLike"

    def write(self, name, text):
        (self.library / name).write_text(text, encoding="utf-8")

    def run_check(self):
        lines = []
        code, report = check_binding_structure.run(libraries={"OgreLike"}, emit_check=False,
                                                   project_root=self.project.directory, out=lines.append)
        return code, report, lines

    def test_real_tree_has_no_enforced_violations(self):
        code, report = check_binding_structure.run(emit_check=False, project_root=PROJECT_ROOT, out=lambda line: None)
        self.assertEqual(0, code, report.enforced()[:10])

    def good_class(self, name, metatable="KenshiLua.Fx.Good"):
        return self.MANAGED % name + (
            '#include "pch.h"\nnamespace KenshiLua\n{\n'
            "Fx::%s* %sBinding::getInstance(lua_State* L, int idx)\n{\n    return checkObject<Fx::%s>(L, idx, %sBinding::getMetatableName());\n}\n"
            "/*\nSkipped methods needing manual binding:\n  line 10: void setListener(...) - requires a C++ listener implementation\n*/\n"
            "void %sBinding::registerBinding(lua_State* L)\n{\n    static const luaL_Reg methods[] = { { \"go\", %sBinding::go }, { 0, 0 } };\n"
            "    registerClass(L, %sBinding::getMetatableName(), 0, methods, genericPropertyIndex, genericPropertyNewIndex);\n}\n}\n"
        ) % ((name,) * 7)

    def good_header(self, name, metatable):
        return "#pragma once\n" + self.MANAGED % name + "class %sBinding\n{\npublic:\n    static const char* getMetatableName() { return \"%s\"; }\n};\n" % (name, metatable)

    def test_clean_managed_files_pass(self):
        self.write("GoodBinding.cpp", self.good_class("Good"))
        self.write("GoodBinding.h", self.good_header("Good", "KenshiLua.Fx.Good"))
        code, report, lines = self.run_check()
        self.assertEqual(0, code, lines)
        self.assertEqual([], report.enforced())

    def test_each_rule_fires(self):
        bad = self.MANAGED % "Bad" + (
            '#include "pch.h"\nnamespace KenshiLua\n{\n'
            "void BadBinding::registerBinding(lua_State* L)\n{\n"
            "    auto count = 1;\n"
            "    registerClass(L, BadBinding::getMetatableName(), 0, 0);\n"
            "    registerClass(L, BadBinding::getMetatableName(), 0, 0);\n"
            "    setMetatableParent(L, BadBinding::getMetatableName(), NodeBinding::getMetatableName());\n}\n"
            "/*\nSkipped methods needing manual binding:\n  line 1: free text without the grammar\n  line 2: void thing(...) - because reasons\n*/\n}\n")
        self.write("BadBinding.cpp", bad)
        self.write("BadBinding.h", self.good_header("Bad", "KenshiLua.Wrong.Bad"))
        companion = (
            '#include "pch.h"\nnamespace KenshiLua\n{\n'
            "static int Bad_extra(lua_State* L) { return 0; }\n"
            "void registerManual_Other(lua_State* L)\n{\n"
            "    registerClass(L, BadBinding::getMetatableName(), 0, 0);\n"
            "    static const luaL_Reg extra[] = { { \"extra\", Bad_extra }, { 0, 0 } };\n}\n}\n")
        self.write("BadBinding.manual.cpp", companion)
        self.write("Register.cpp", self.MANAGED % "all" + "namespace KenshiLua\n{\nvoid registerManual_Ghost(lua_State* L);\nvoid registerManual_OgreLike(lua_State* L);\nvoid FxBindings::registerAll(lua_State* L)\n{\n    registerManual_Ghost(L);\n}\n}\n")
        code, report, lines = self.run_check()
        self.assertEqual(1, code)
        rules = set(report.rules())
        for rule in ("getinstance", "methods-table", "register-class", "metatable-prefix", "skip-grammar", "skip-vocabulary",
                     "parent-location", "cpp03", "companion", "lua-comment"):
            self.assertIn(rule, rules, "\n".join(lines))
        messages = "\n".join(lines)
        self.assertIn("registerManual_Ghost is declared but GhostBinding.manual.cpp does not exist", messages)
        self.assertIn("registerManual_OgreLike is declared but no source", messages)
        self.assertIn("companion must define void registerManual_Bad", messages)
        self.assertIn("Register.cpp does not call registerManual_Bad", messages)
        self.assertIn("companions must not call registerClass", messages)
        self.assertIn("registers 'extra' without a '// lua: extra(...) -> ...' comment", messages)
        self.assertIn("post-C++03 construct: auto", messages)

    def test_duplicate_registration_between_generated_and_companion(self):
        self.write("GoodBinding.cpp", self.good_class("Good"))
        self.write("GoodBinding.h", self.good_header("Good", "KenshiLua.Fx.Good"))
        self.write("GoodBinding.manual.cpp", "// lua: go() -> nil\nnamespace KenshiLua\n{\nstatic int Good_go(lua_State* L) { return 0; }\nvoid registerManual_Good(lua_State* L)\n{\n    static const luaL_Reg extra[] = { { \"go\", Good_go }, { 0, 0 } };\n}\n}\n")
        self.write("Register.cpp", self.MANAGED % "all" + "namespace KenshiLua\n{\nvoid registerManual_Good(lua_State* L);\nvoid FxBindings::registerAll(lua_State* L)\n{\n    registerManual_Good(L);\n}\n}\n")
        code, report, lines = self.run_check()
        self.assertEqual(1, code)
        self.assertIn("duplicate-registration", report.rules())

    def test_legacy_files_are_report_only(self):
        self.write("OldBinding.cpp", "namespace KenshiLua\n{\nvoid OldBinding::registerBinding(lua_State* L)\n{\n}\n}\n")
        code, report, lines = self.run_check()
        self.assertEqual(0, code)
        self.assertTrue(report.counts["legacy"] > 0)
        self.assertEqual([], report.enforced())
        self.assertIn("legacy", lines[-2] + lines[-1])


class RealModelTests(unittest.TestCase):
    """The committed Ogre and Kenshi models stay loadable and in step with their configs."""

    def test_committed_models_load_and_are_fresh(self):
        registry = registry_module.discover(PROJECT_ROOT)
        for name in ("Ogre", "Kenshi"):
            model = model_module.load_model(name)
            config = registry.get(name)
            for rule in config.classes:
                self.assertIn(rule.name, model["classes"], "%s: %s missing from the model" % (name, rule.name))
            if not (PROJECT_ROOT / "extern/KenshiLib/Include/ogre/Ogre.h").is_file():
                continue
            # The Kenshi model hashes KenshiLib.lib, which is built locally and not committed.
            if name == "Kenshi" and not (PROJECT_ROOT / "extern/KenshiLib/Libraries/KenshiLib.lib").is_file():
                continue
            self.assertIsNone(model_module.staleness(model, PROJECT_ROOT), name)

    def test_real_ogre_emit_renders_every_configured_class(self):
        registry = registry_module.discover(PROJECT_ROOT)
        config = registry.get("Ogre")
        model = model_module.load_model("Ogre")
        env = emitter.build_environment(config, model, PROJECT_ROOT)
        plans = emitter.plan_library(env, None)
        files = emitter.render_files(env, plans, model_module.MODELS_DIR)
        self.assertEqual(len(config.classes) - 1 + len(config.shared_ptr), len(plans))
        self.assertEqual("KenshiLua.Ogre.Vector3", next(p for p in plans if p.lua_name == "Vector3").metatable)
        for name, text in files.items():
            self.assertNotIn(">>", check_binding_structure.strip_comments(text), name)


if __name__ == "__main__":
    unittest.main()
