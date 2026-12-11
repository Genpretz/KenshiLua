"""Regression tests for the LuaLS definition generators."""

import contextlib
import io
import json
import pathlib
import re
import shutil
import sys
import tempfile
import unittest
from unittest import mock


PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
TOOLS_DIR = PROJECT_ROOT / "tools" / "luals"
sys.path.insert(0, str(TOOLS_DIR))

import container_contracts
import check_fixtures
import extract_enum_values
import generate_binding_inventory
import generate_coverage_report
import generate_definitions
import generate_type_audit

sys.path.insert(0, str(PROJECT_ROOT / "tools/bindings"))
sys.path.insert(0, str(PROJECT_ROOT / "tests/luals/bindgen"))
import fixture_lib
from bindgen import emitter as bindgen_emitter
from bindgen import model as bindgen_model
from bindgen import registry as bindgen_registry


class ContainerCatalogTests(unittest.TestCase):
    def test_factory_overloads_follow_catalog_availability_and_aliases(self):
        entry = {
            "kind": "template_instance", "template": "LektorPtrBinding", "lua_type": "Lektor<Item>",
            "metatable": "lektor<Item*>", "factories": [],
        }
        self.assertEqual([], container_contracts.factory_overloads([entry])["lektor"])
        entry["factories"] = [{
            "family": "lektor", "metatable": "lektor<Item*>",
            "aliases": ["lektor<Item*>", "legacy-item-name", "legacy-item-name*", "KenshiLua.Item"],
        }]
        overloads = container_contracts.factory_overloads([entry])["lektor"]
        names = {params[0][1] for params, _ in overloads}
        self.assertTrue({"lektor<Item*>", "Item*", "legacy-item-name*"}.issubset(names))
        self.assertNotIn("Item", names)
        self.assertNotIn("legacy-item-name", names)
        self.assertNotIn("KenshiLua.Item", names)

    def test_factory_aliases_preserve_each_argument_pointer_depth(self):
        matches = container_contracts.factory_spelling_matches
        self.assertTrue(matches("lektor", "int", "lektor<int>"))
        self.assertTrue(matches("lektor", "string", "lektor<std::string>"))
        self.assertFalse(matches("lektor", "", "lektor<int>"))
        self.assertFalse(matches("ogre_unordered_map", "GameData*,", "ogre_unordered_map<GameData*, bool>"))
        self.assertFalse(matches("lektor", "int*", "lektor<int>"))
        self.assertFalse(matches("lektor", "ModInfo", "lektor<ModInfo*>"))
        self.assertFalse(matches("lektor", "ModInfo**", "lektor<ModInfo*>"))
        self.assertTrue(matches("ogre_unordered_map", "GameData*, bool",
                                "ogre_unordered_map<GameData*, bool>"))
        self.assertFalse(matches("ogre_unordered_map", "GameData, bool",
                                 "ogre_unordered_map<GameData*, bool>"))
        self.assertFalse(matches("ogre_unordered_map", "hand, Character",
                                 "ogre_unordered_map<hand, Character*>"))

    def test_scaffold_reports_container_requirements_without_local_registration(self):
        """Kenshi scaffolds from the emitter name the FastArray catalog entry instead of registering it."""
        golden_model = fixture_lib.GOLDEN / "KenshiLike.model.json"
        if not golden_model.is_file():
            self.skipTest("bindgen golden model missing; run tests/luals/test_bindgen.py with KENSHILUA_UPDATE_GOLDEN=1")
        root = pathlib.Path(tempfile.mkdtemp(prefix="bindgen_scaffold_"))
        self.addCleanup(shutil.rmtree, root, True)
        fixture_lib.build_project(root)
        models_dir = root / "tools" / "bindings" / "models"
        shutil.copy(golden_model, models_dir / "KenshiLike.json")
        config = bindgen_registry.discover(root).get("KenshiLike")
        model = bindgen_model.load_model("KenshiLike", models_dir)
        env = bindgen_emitter.build_environment(config, model, root)
        plans = bindgen_emitter.plan_library(env, ["Farm"])
        source = bindgen_emitter.render_files(env, plans, models_dir)["FarmBinding.cpp"]
        self.assertIn("Review src/Lua/Containers/RegisterArrays.cpp", source)
        self.assertIn("OgreFastArrayPtrBinding<Character*>", source)
        self.assertIn("OgreFastArrayPrimitiveBinding<float>", source)
        self.assertNotRegex(
            generate_binding_inventory.strip_cpp_comments(source),
            r"OgreFastArray\w*Binding<.*?>::registerBinding",
        )

    def test_catalog_macro_preserves_names_metadata_and_factory_expressions(self):
        source = '''
            KENSHILUA_DEFINE_CONTAINER(Containers::ValuesBinding, "std::map<int, float>",
                nullptr, ValueBinding::getMetatableName(), NULL,
                (ContainerFactoryDefinition("map", Containers::ValuesBinding::createNew, Names)))
        '''
        arguments, = generate_binding_inventory.container_macro_arguments(source)
        self.assertEqual(6, len(arguments))
        self.assertEqual('"std::map<int, float>"', arguments[1])
        self.assertEqual("ValueBinding::getMetatableName()", arguments[3])
        self.assertIn("Containers::ValuesBinding::createNew", arguments[5])

    def test_truncated_catalog_macro_fails(self):
        with self.assertRaisesRegex(ValueError, "unterminated"):
            list(generate_binding_inventory.container_macro_arguments(
                'KENSHILUA_DEFINE_CONTAINER(Containers::BrokenBinding, "broken"'))

    def test_factory_aliases_are_read_from_the_definition(self):
        source = 'static const char* const Names[] = { "KenshiLua.Character", "KenshiLua.Character*" };'
        factory = generate_binding_inventory.container_factory_contract(
            '(ContainerFactoryDefinition("lektor", Containers::CharactersBinding::createNew, Names))',
            source, "lektor<Character*>",
        )
        self.assertEqual("lektor", factory["family"])
        self.assertEqual(
            ["KenshiLua.Character", "KenshiLua.Character*", "lektor<Character*>"], factory["aliases"],
        )
        with self.assertRaisesRegex(ValueError, "missing factory aliases"):
            generate_binding_inventory.container_factory_contract(
                '(ContainerFactoryDefinition("lektor", Containers::CharactersBinding::createNew, Missing))',
                source, "lektor<Character*>",
            )

    def test_location_check_rejects_direct_and_alias_registration(self):
        for source in (
            'LektorPtrBinding<Character*>::registerBinding(L, "lektor<Character*>");',
            'LektorPtrBinding<Character*> :: registerBinding(L);',
            'CharactersBinding::registerBinding(L);',
            'Containers::CharactersBinding::registerBinding(L);',
        ):
            with self.subTest(source=source), self.assertRaisesRegex(ValueError, "outside central"):
                generate_binding_inventory.validate_container_registration_location(
                    source, "CharacterBinding.cpp", {"LektorPtrBinding"}, {"CharactersBinding"},
                )
        generate_binding_inventory.validate_container_registration_location(
            '// CharactersBinding::registerBinding(L);\nCharacterBinding::registerBinding(L);',
            "CharacterBinding.cpp", {"LektorPtrBinding"}, {"CharactersBinding"},
        )

    def test_explicit_default_set_policy_does_not_change_type_identity(self):
        self.assertEqual(
            generate_binding_inventory.canonical_container_id("StdSetBinding", "hand"),
            generate_binding_inventory.canonical_container_id(
                "StdSetBinding", "hand, std::less<hand>, Ogre::STLAllocator<hand, Ogre::GeneralAllocPolicy>",
            ),
        )
        self.assertNotEqual(
            generate_binding_inventory.canonical_container_id("StdSetBinding", "hand"),
            generate_binding_inventory.canonical_container_id(
                "StdSetBinding", "hand, std::less<hand>, std::allocator<hand>",
            ),
        )

    def test_literal_container_consumers_must_use_a_registered_name(self):
        source = 'return pushObject<lektor<Item*>>(L, &instance->items, "lektor<Item*>");'
        generate_binding_inventory.validate_container_metatable_references(
            source, "HolderBinding.cpp", {"lektor<Item*>"},
        )
        with self.assertRaisesRegex(ValueError, "unregistered container metatable"):
            generate_binding_inventory.validate_container_metatable_references(source, "HolderBinding.cpp", set())
        generate_binding_inventory.validate_container_metatable_references(
            '// ' + source + '\nreturn pushObject<Item>(L, instance->item, "KenshiLua.Item");',
            "HolderBinding.cpp", set(),
        )

    def test_startup_collection_reachability_follows_calls_across_files(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = pathlib.Path(temporary)
            directory = root / "src/Lua/Containers"
            directory.mkdir(parents=True)
            (directory.parent / "RegisterBindings.cpp").write_text(
                "void LuaBindings::registerAll(lua_State* L) { registerContainers(L); }\n"
                "void LuaBindings::registerContainers(lua_State* L) { collectValues(definitions); }",
                encoding="utf-8",
            )
            (directory / "RegisterValues.cpp").write_text(
                "void LuaBindings::collectValues(ContainerBindingList& definitions) { installValues(); }\n"
                "void LuaBindings::collectUnused(ContainerBindingList& definitions) { unused(); }",
                encoding="utf-8",
            )
            with mock.patch.object(generate_binding_inventory, "PROJECT_ROOT", root):
                sources = generate_binding_inventory.container_registration_sources()
            self.assertEqual(3, len(sources))
            self.assertIn("installValues", sources[-1]["body"])
            self.assertFalse(any("unused()" in entry["body"] for entry in sources))

    def catalog_fixture(self, root, declarations, definitions, collected):
        directory = root / "src/Lua/Containers"
        directory.mkdir(parents=True)
        (root / "src/Bindings").mkdir()
        (directory / "ValueTypes.h").write_text(declarations, encoding="utf-8")
        (directory / "RegisterValues.cpp").write_text(
            definitions + "\nvoid LuaBindings::collectValues(ContainerBindingList& definitions) {\n" +
            "\n".join("definitions.push_back(&containerBindingDefinition<Containers::" + alias +
                      "::MetadataType>());" for alias in collected) + "\n}", encoding="utf-8",
        )
        (directory.parent / "RegisterBindings.cpp").write_text(
            "void LuaBindings::registerAll(lua_State* L) { collectValues(definitions); }", encoding="utf-8",
        )

    def test_catalog_rejects_unreachable_duplicate_and_conflicting_definitions(self):
        declaration = "typedef LektorValueBinding<int> IntsBinding;\n"
        definition = ('KENSHILUA_DEFINE_CONTAINER(Containers::IntsBinding, "lektor<int>", '
                      'NULL, NULL, NULL, ContainerFactoryDefinition())\n')
        variants = (
            (declaration, definition, [], "unreachable"),
            (declaration, definition, ["IntsBinding", "IntsBinding"], "duplicate container registration"),
            (declaration, definition + definition, ["IntsBinding"], "duplicate container definition"),
            (declaration + "typedef LektorValueBinding<float> FloatsBinding;\n",
             definition + definition.replace("IntsBinding", "FloatsBinding"),
             ["IntsBinding", "FloatsBinding"], "duplicate container metatable"),
            (declaration + "typedef LektorValueBinding<int> OtherIntsBinding;\n",
             definition + definition.replace("IntsBinding", "OtherIntsBinding").replace("lektor<int>", "other<int>"),
             ["IntsBinding", "OtherIntsBinding"], "multiple metatables"),
        )
        for declarations, descriptions, collected, message in variants:
            with self.subTest(message=message), tempfile.TemporaryDirectory() as temporary:
                root = pathlib.Path(temporary)
                self.catalog_fixture(root, declarations, descriptions, collected)
                with mock.patch.object(generate_binding_inventory, "PROJECT_ROOT", root), \
                     mock.patch.object(generate_binding_inventory, "find_template_definitions", return_value={
                         "LektorValueBinding": {"body": "", "text": "", "path": "ValueBinding.h"},
                     }), self.assertRaisesRegex(ValueError, message):
                    generate_binding_inventory.parse_template_instances({}, {})

    def test_factory_constructor_must_match_its_container(self):
        with self.assertRaisesRegex(ValueError, "constructor does not match"):
            generate_binding_inventory.container_factory_contract(
                '(ContainerFactoryDefinition("lektor", Containers::WrongBinding::createNew))',
                "", "lektor<int>", "IntsBinding",
            )


class EnumExtractionTests(unittest.TestCase):
    def test_enum_sources_are_discovered_across_sdk_directories(self):
        source = '''
            namespace KenshiLua {
                // Input/Enums.h
                void registerInputKeys(lua_State* L) {
                    lua_createtable(L, 0, 1);
                    setEnum(L, "KEY_ESCAPE", 27);
                    setNestedClassTable(L, "Input", "KeyCode");
                    lua_pop(L, 1);
                }
                void registerInputEnumBindings(lua_State* L) {
                    registerInputKeys(L);
                }
            }
        '''
        with tempfile.TemporaryDirectory() as temporary:
            root = pathlib.Path(temporary)
            directory = root / "Input"
            directory.mkdir()
            (directory / "EnumBinding.cpp").write_text(source, encoding="utf-8")
            with mock.patch.object(generate_definitions, "BINDINGS_DIR", root):
                globals_, nested = generate_definitions.parse_enums()
            self.assertEqual({}, globals_)
            self.assertEqual({"Input": {"KeyCode": {"KEY_ESCAPE": 27}}}, nested)

            sys.path.insert(0, str(PROJECT_ROOT / "tools" / "docs"))
            import generate_enums_reference
            with mock.patch.object(generate_enums_reference, "BINDINGS_DIR", root):
                sections = generate_enums_reference.parse_enum_bindings()
            self.assertEqual(1, len(sections))
            self.assertEqual("Input/Enums.h", sections[0]["header"])
            self.assertEqual(1, len(sections[0]["enums"]))
            self.assertEqual(["Input.KeyCode"], sections[0]["enums"][0]["globals"])
            self.assertEqual(27, sections[0]["enums"][0]["entries"][0]["int_val"])

    def test_namespace_enum_values_and_exported_class_owners_do_not_collide(self):
        source = '''
            namespace OIS {
                class ForwardOnly;
                enum Type { First = 7, Second };
                class _OISExport Keyboard {
                public:
                    enum Modifier { Shift = 0x1, Ctrl = 0x10, Alt = 0x100 };
                };
                enum AfterClass { Value = 21 };
            }
            namespace Other {
                enum Type { First = 99, Second };
                class OTHER_API Keyboard {
                public:
                    enum Modifier { Ctrl = 2 };
                };
            }
        '''
        with tempfile.TemporaryDirectory() as temporary:
            root = pathlib.Path(temporary)
            (root / "Enums.h").write_text(source, encoding="utf-8")
            values = extract_enum_values.parse_header_enums(root)
        self.assertEqual(7, values["OIS::Type::First"])
        self.assertEqual(8, values["OIS::Second"])
        self.assertEqual(99, values["Other::Type::First"])
        self.assertEqual(2, values["Other::Keyboard::Modifier::Ctrl"])
        self.assertEqual(16, values["OIS::Keyboard::Modifier::Ctrl"])
        self.assertEqual(256, values["OIS::Keyboard::Alt"])
        self.assertEqual(21, values["OIS::AfterClass::Value"])
        self.assertNotIn("OIS::Keyboard::AfterClass::Value", values)

    def test_initializer_expressions_and_macros_are_evaluated(self):
        # The enum header sorts before the macro header, as MyGUI_Align.h does before MyGUI_Macros.h.
        enums = '''
            namespace Lib {
                struct Align {
                    enum Enum {
                        HCenter = LIB_FLAG_NONE,
                        Left = LIB_FLAG(1),
                        Right = LIB_FLAG(2),
                        HStretch = Left | Right,
                        Top = LIB_FLAG(3),
                        Default = Left | Top
                    };
                };
                enum Mixed { Letter = 'A', Shifted = (1u << 4) + 1, Inverted = ~0, Copy = Align::Top, Next };
                enum Unknown { Known = 3, Cast = static_cast<int>(4), AfterCast, Later = 9 };
            }
        '''
        macros = '''
            #define LIB_FLAG_NONE  0
            #define LIB_FLAG(num)  (1<<(num))
        '''
        with tempfile.TemporaryDirectory() as temporary:
            root = pathlib.Path(temporary)
            (root / "A_Align.h").write_text(enums, encoding="utf-8")
            (root / "B_Macros.h").write_text(macros, encoding="utf-8")
            values = extract_enum_values.parse_header_enums(root)
        self.assertEqual({"HCenter": 0, "Left": 2, "Right": 4, "HStretch": 6, "Top": 8, "Default": 10},
                         {name: values["Lib::Align::" + name]
                          for name in ("HCenter", "Left", "Right", "HStretch", "Top", "Default")})
        self.assertEqual(65, values["Lib::Mixed::Letter"])
        self.assertEqual(17, values["Lib::Mixed::Shifted"])
        self.assertEqual(-1, values["Lib::Mixed::Inverted"])
        self.assertEqual(8, values["Lib::Mixed::Copy"])
        self.assertEqual(9, values["Lib::Mixed::Next"])
        self.assertEqual(3, values["Lib::Unknown::Known"])
        self.assertNotIn("Lib::Unknown::Cast", values)
        self.assertNotIn("Lib::Unknown::AfterCast", values)
        self.assertEqual(9, values["Lib::Unknown::Later"])

    def test_mygui_align_uses_flag_values(self):
        _, nested = generate_definitions.parse_enums()
        self.assertEqual({"HCenter": 0, "VCenter": 0, "Center": 0, "Left": 2, "Right": 4, "HStretch": 6,
                          "Top": 8, "Bottom": 16, "VStretch": 24, "Stretch": 30, "Default": 10},
                         nested["MyGUI"]["Align"])

    def test_ois_enums_preserve_sdk_names_and_scan_codes(self):
        _, nested = generate_definitions.parse_enums()
        ois = {parent + "." + name: values
               for parent, enums in nested.items() if parent == "OIS" or parent.startswith("OIS.")
               for name, values in enums.items()}
        self.assertEqual(12, len(ois))
        keys = ois["OIS.KeyCode"]
        self.assertEqual(145, len(keys))
        for name, value in {"KC_UNASSIGNED": 0, "KC_ESCAPE": 1, "KC_A": 0x1e,
                            "KC_F8": 0x42, "KC_NUMPADENTER": 0x9c,
                            "KC_MEDIASELECT": 0xed}.items():
            self.assertEqual(value, keys[name])
        self.assertEqual({"Shift": 1, "Ctrl": 16, "Alt": 256}, ois["OIS.Keyboard.Modifier"])
        self.assertEqual(7, ois["OIS.MouseButtonID"]["MB_Button7"])
        self.assertEqual(4, ois["OIS.Type"]["OISTablet"])
        self.assertEqual(12, ois["OIS.Effect.EType"]["Custom"])

    def test_missing_include_directory_fails(self):
        with tempfile.TemporaryDirectory() as temporary:
            missing = pathlib.Path(temporary) / "missing"
            with self.assertRaisesRegex(FileNotFoundError, "git submodule update"):
                extract_enum_values.parse_header_enums(missing)

    def test_empty_include_directory_fails(self):
        with tempfile.TemporaryDirectory() as temporary:
            with self.assertRaisesRegex(ValueError, "contains no headers"):
                extract_enum_values.parse_header_enums(pathlib.Path(temporary))

    def test_unmatched_registered_enum_fails(self):
        with mock.patch.object(generate_definitions, "parse_header_enums", return_value={}):
            with self.assertRaisesRegex(ValueError, "registered enum values"):
                generate_definitions.parse_enums()

    def test_all_registered_enum_values_are_resolved(self):
        global_enums, nested_enums = generate_definitions.parse_enums()
        resolved_count = sum(len(values) for values in global_enums.values())
        resolved_count += sum(
            len(values)
            for fields in nested_enums.values()
            for values in fields.values()
        )

        source = "\n".join(
            path.read_text(encoding="utf-8")
            for path in generate_definitions.BINDINGS_DIR.rglob("*EnumBinding.cpp")
        )
        registration_count = len(re.findall(r"\bsetEnum\s*\(", source))
        self.assertEqual(registration_count, resolved_count)

    def test_exact_nested_enum_paths_and_values_are_preserved(self):
        global_enums, nested_enums = generate_definitions.parse_enums()

        self.assertEqual(0, nested_enums["AppearanceManager.DataCategory"]["Enum"]["None"])
        self.assertEqual(2, nested_enums["KenshiLib.BinaryVersion"]["KenshiPlatform"]["UNKNOWN"])
        self.assertEqual(15, nested_enums["hkVector4ComparisonMask"]["Mask"]["MASK_XYZW"])
        self.assertEqual(58, global_enums["hkVectorConstant"]["HK_QUADREAL_END"])
        self.assertEqual(4, nested_enums["NavMeshGenerator"]["TaskType"]["GENERATE_STITCH"])


class DefinitionGenerationTests(unittest.TestCase):
    def generate_with_catalog(self, metadata, descriptions):
        inventory = {"classes": [{
            "binding": "ExampleBinding", "kind": "class", "lua_type": "Example",
            "methods": [{"name": "check", "signature": {"params": [], "returns": ["boolean"]}},
                        {"name": "_NV_check", "signature": {"params": [], "returns": ["boolean"]}},
                        {"name": "other", "signature": {"params": [], "returns": ["string"]}}],
            "properties": [{"name": "name", "type": "string"}],
        }, {
            "binding": "ChildBinding", "kind": "class", "lua_type": "Child",
            "parent_binding": "ExampleBinding",
            "methods": [{"name": "check", "signature": {"params": [], "returns": ["boolean"]}}],
        }]}
        with tempfile.TemporaryDirectory() as temporary:
            inventory_path = pathlib.Path(temporary) / "inventory.json"
            description_path = pathlib.Path(temporary) / "descriptions.json"
            inventory_path.write_text(json.dumps(inventory), encoding="utf-8")
            description_path.write_text(json.dumps(descriptions), encoding="utf-8")
            with mock.patch.object(generate_definitions, "INVENTORY_PATH", inventory_path),                  mock.patch.object(generate_definitions, "DESCRIPTION_PATH", description_path):
                return generate_definitions.generate(metadata, "test", {}, {}, [])

    def test_catalog_descriptions_reach_reviewed_and_inventory_members(self):
        metadata = {"classes": [{
            "name": "Example", "inventory_fields": "Example",
            "fields": [{"name": "name", "type": "string"}],
        }]}
        before = json.loads(json.dumps(metadata))
        descriptions = {"classes": {"Example": {
            "description": "Catalog class description.",
            "methods": {"check": "Catalog check description.", "other": "Catalog other description."},
            "properties": {"name": "Catalog field description."},
        }}}
        first = self.generate_with_catalog(metadata, descriptions)
        second = self.generate_with_catalog(metadata, descriptions)
        self.assertEqual(before, metadata)
        self.assertEqual(first, second)
        for text in ("Catalog class description.", "Catalog field description.",
                     "--- Catalog check description.", "Catalog other description.",
                     "Inherited API from `Example`. Catalog check description."):
            self.assertIn(text, first)

    def test_unused_catalog_descriptions_fail_generation(self):
        descriptions = {"classes": {
            "Example": {"methods": {"check": "Shown.", "missing": "Not bound.", "_NV_check": "Hidden."}},
            "Unbound": {"description": "Not bound."},
        }}
        with self.assertRaises(ValueError) as raised:
            self.generate_with_catalog({"classes": [{"name": "Example", "inventory_fields": "Example"}]}, descriptions)
        message = str(raised.exception)
        for name in ("Example.missing", "Example._NV_check", "Unbound"):
            self.assertIn(name, message)
        self.assertNotIn("Example.check", message)

    def test_runtime_descriptions_fail_generation(self):
        metadata = {"classes": [{
            "name": "Example", "inventory_fields": "Example",
            "description": "Class text.",
            "fields": [{"name": "name", "type": "string", "description": "Field text."}],
            "descriptions": {"check": "Member text."},
        }]}
        with self.assertRaises(ValueError) as raised:
            self.generate_with_catalog(metadata, {"classes": {}})
        message = str(raised.exception)
        for path in ("classes[Example].description", "classes[Example].fields[name].description",
                     "classes[Example].descriptions"):
            self.assertIn(path, message)

    def test_generation_failure_does_not_modify_outputs(self):
        output_before = generate_definitions.OUTPUT_PATH.read_bytes()
        addon_before = generate_definitions.ADDON_LIBRARY_PATH.read_bytes()

        with mock.patch.object(
            generate_definitions,
            "parse_enums",
            side_effect=ValueError("unmatched test enum"),
        ), mock.patch.object(sys, "argv", ["generate_definitions.py"]), contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(1, generate_definitions.main())

        self.assertEqual(output_before, generate_definitions.OUTPUT_PATH.read_bytes())
        self.assertEqual(addon_before, generate_definitions.ADDON_LIBRARY_PATH.read_bytes())

    def test_committed_definitions_are_reproducible(self):
        metadata = json.loads(generate_definitions.METADATA_PATH.read_text(encoding="utf-8"))
        global_enums, nested_enums = generate_definitions.parse_enums()
        generated = generate_definitions.generate(
            metadata,
            generate_definitions.read_version(),
            global_enums,
            nested_enums,
            generate_definitions.parse_event_names(),
        )

        self.assertEqual(generated, generate_definitions.OUTPUT_PATH.read_text(encoding="utf-8"))
        self.assertEqual(generated, generate_definitions.ADDON_LIBRARY_PATH.read_text(encoding="utf-8"))

    def test_deep_enum_parent_tables_are_declared_in_order(self):
        generated = generate_definitions.OUTPUT_PATH.read_text(encoding="utf-8")

        root = generated.index("KenshiLib = {}")
        parent = generated.index("KenshiLib.BinaryVersion = {}")
        enum = generated.index("KenshiLib.BinaryVersion.KenshiPlatform = {")
        self.assertLess(root, parent)
        self.assertLess(parent, enum)

    def test_kenshilib_descriptions_are_emitted(self):
        descriptions = json.loads(
            generate_definitions.DESCRIPTION_PATH.read_text(encoding="utf-8")
        )
        self.assertGreaterEqual(len(descriptions["classes"]), 90)
        self.assertGreaterEqual(
            sum(len(entry["methods"]) for entry in descriptions["classes"].values()),
            3000,
        )
        self.assertGreaterEqual(
            sum(len(entry["properties"]) for entry in descriptions["classes"].values()),
            1700,
        )

        generated = generate_definitions.OUTPUT_PATH.read_text(encoding="utf-8")
        self.assertIn(
            "Primary entity actor representing all humanoid and creature characters",
            generated,
        )
        self.assertIn(
            "Deducts `amount` from the balance returned by `getOwnerships()`",
            generated,
        )
        self.assertIn("---@class HavokCharacter", generated)
        self.assertIn("---@field havokCharacter HavokCharacter", generated)
        self.assertIn("Active sneaking stance toggle.", generated)

    def test_handle_comparison_contracts_match_binding_overloads(self):
        metadata = json.loads(generate_definitions.METADATA_PATH.read_text(encoding="utf-8"))
        handle = next(entry for entry in metadata["classes"] if entry["name"] == "hand")
        fields = {field["name"]: field for field in handle["fields"]}
        for name in ("operator_eq", "operator_ne"):
            self.assertIn("other: hand|RootObjectBase|boolean", fields[name]["type"])
        generated = generate_definitions.OUTPUT_PATH.read_text(encoding="utf-8")
        descriptions = generate_definitions.load_all_descriptions()["classes"]["hand"]["methods"]
        self.assertIn(descriptions["isValid"], generated)
        self.assertIn(descriptions["operator_bool"], generated)

    def test_non_virtual_methods_are_hidden_but_event_names_remain(self):
        generated = generate_definitions.OUTPUT_PATH.read_text(encoding="utf-8")

        self.assertNotRegex(generated, r"---@field _NV_[A-Za-z0-9_]+")
        self.assertIn('---| "Character::_NV_takeMoney"', generated)

    def test_zone_manager_ground_sound_call_styles_stay_distinct(self):
        generated = generate_definitions.OUTPUT_PATH.read_text(encoding="utf-8")

        self.assertIn(
            "---@field getGroundSound "
            "(fun(self: ZoneManager, type: GroundType, barefoot?: boolean): string)|"
            "(fun(self: ZoneManager, pos: table): string)",
            generated,
        )
        self.assertIn(
            "---@field getGroundSound fun(type: GroundType, barefoot?: boolean): string",
            generated,
        )
        self.assertNotIn(
            "---@field getGroundSound fun(arg1: ZoneManager|integer, "
            "type: boolean|integer|table, barefoot?: boolean): string",
            generated,
        )

    def test_statics_that_take_a_receiver_offer_both_call_forms_on_the_instance(self):
        generated = generate_definitions.OUTPUT_PATH.read_text(encoding="utf-8")

        self.assertIn(
            "---@field isEntity (fun(self: TownBuildingsManager, obj: Ogre.MovableObject): boolean)|"
            "(fun(obj: Ogre.MovableObject): boolean)",
            generated,
        )
        # The global table holds the class-table form only.
        self.assertIn("---@field isEntity fun(obj: Ogre.MovableObject): boolean", generated)

    def test_class_table_only_statics_stay_off_the_instance_type(self):
        generated = generate_definitions.OUTPUT_PATH.read_text(encoding="utf-8")

        def class_block(name):
            match = re.search(r"^---@class " + re.escape(name) + r"(?: :[^\n]*)?\n(.*?)(?=^---@class |\Z)",
                              generated, re.MULTILINE | re.DOTALL)
            self.assertIsNotNone(match, name)
            return match.group(1)

        # Hand-written: registered on the Building class table only.
        self.assertIn(
            "---@field buildingContainsEntity fun(obj?: Ogre.MovableObject|nil, list: PhysicsCollection): boolean",
            class_block("BuildingStatics"),
        )
        self.assertNotIn("@field buildingContainsEntity", class_block("Building"))
        self.assertIn("---@type BuildingStatics\n---@diagnostic disable-next-line: missing-fields\nBuilding = {}",
                      generated)
        # Generated: Ogre's static_methods = "class_table".
        self.assertIn("---@field getSingleton fun(): Ogre.LogManager", class_block("Ogre.LogManagerStatics"))
        self.assertNotIn("@field getSingleton", class_block("Ogre.LogManager"))


class BindingInventoryTests(unittest.TestCase):
    def test_class_table_only_statics_are_collected_and_flagged(self):
        body = """
            static const luaL_Reg methods[] = {
                { "both", ExampleBinding::both },
                { 0, 0 }
            };
            pushGlobalTable(L, "Example");
            registerStaticMethod(L, "both", ExampleBinding::both);
            registerStaticMethod(L, "tableOnly", ExampleBinding::tableOnly);
            // registerStaticMethod(L, "commented", ExampleBinding::commented);
            lua_setglobal(L, "Example");
        """
        methods = generate_binding_inventory.class_table_statics(generate_binding_inventory.parse_methods(body), body)
        self.assertEqual([
            {"name": "both", "callback": "ExampleBinding::both", "static": True},
            {"name": "tableOnly", "callback": "ExampleBinding::tableOnly", "static": True, "class_table_only": True},
        ], methods)

        # Hand-written bindings get them too, with an inferred signature.
        inventory = json.loads(generate_binding_inventory.OUTPUT_PATH.read_text(encoding="utf-8"))
        building = next(entry for entry in inventory["classes"] if entry["binding"] == "BuildingBinding")
        method = next(method for method in building["methods"] if method["name"] == "buildingContainsEntity")
        self.assertTrue(method["class_table_only"])
        self.assertEqual(["boolean"], method["signature"]["returns"])

    def test_static_index_helper_resolves_slots_and_marks_receiver(self):
        source = """
            static int staticArgumentBase(lua_State* L)
            {
                return testObject<Example>(L, 1, ExampleBinding::getMetatableName()) ? 2 : 1;
            }

            int ExampleBinding::probe(lua_State* L)
            {
                int idx = staticArgumentBase(L);
                Ogre::MovableObject* obj = readOgreObjectCompat<Ogre::MovableObject>(L, idx, MovableObjectBinding::getMetatableName(), "Example.probe");
                if (!obj) return luaL_argerror(L, idx, "Ogre.MovableObject expected");
                Ogre::SceneNode* parent = readOgreObjectCompat<Ogre::SceneNode>(L, idx + 1, SceneNodeBinding::getMetatableName(), "Example.probe");
                float max = (float)luaL_checknumber(L, idx + 2);
                lua_pushboolean(L, Example::probe(obj, parent, max) ? 1 : 0);
                return 1;
            }
        """
        method = {"name": "probe", "callback": "ExampleBinding::probe", "static": True}
        signature = generate_binding_inventory.infer_method_signature(
            method, {"text": source}, "ExampleBinding"
        )
        # The rejected null makes slot 1 required; the accepted one leaves slot 2 nil-able.
        self.assertEqual([
            {"name": "arg1", "optional": False, "type": "ref:binding:MovableObjectBinding"},
            {"name": "arg2", "optional": True, "type": "ref:binding:SceneNodeBinding|nil"},
            {"name": "arg3", "optional": False, "type": "number"},
        ], signature["params"])
        self.assertTrue(signature["accepts_receiver"])
        self.assertEqual(["boolean"], signature["returns"])

    def test_operator_arguments_are_read_from_shared_operand_helper(self):
        source = """
            static bool readOperand(lua_State* L, int& value)
            {
                if (!lua_isnumber(L, 2)) return false;
                value = (int)lua_tointeger(L, 2);
                return true;
            }

            int ValueBinding::operator_eq(lua_State* L)
            {
                int value;
                lua_pushboolean(L, readOperand(L, value) && value == 0);
                return 1;
            }
        """
        method = {"name": "operator_eq", "callback": "ValueBinding::operator_eq"}
        signature = generate_binding_inventory.infer_method_signature(
            method, {"text": source}, "ValueBinding"
        )
        self.assertEqual([{"name": "arg1", "optional": False, "type": "integer"}],
                         signature["params"])
        self.assertEqual(["boolean"], signature["returns"])

    def test_global_table_paths_are_classified_without_setglobal(self):
        for path in ("MyGUI", "MyGUI.Factory"):
            with self.subTest(path=path):
                body = '''
                    pushGlobalTablePath(L, "%s");
                    luaL_register(L, NULL, globalMethods);
                    lua_pop(L, 1);
                ''' % path
                self.assertEqual(
                    ("global_table", [path]),
                    generate_binding_inventory.classify_binding(body),
                )
        self.assertEqual(
            ("global_table", ["MyGUI"]),
            generate_binding_inventory.classify_binding('''
                KenshiLua::pushGlobalTablePath(L, "MyGUI");
                lua_setglobal(L, "MyGUI");
            '''),
        )

    def test_global_table_classification_preserves_userdata_classes(self):
        self.assertEqual(
            ("class", ["Example"]),
            generate_binding_inventory.classify_binding('''
                registerClass(L, getMetatableName(), meta, methods);
                pushGlobalTablePath(L, "Example");
            '''),
        )
        self.assertEqual(
            ("class", ["MyGUI.Gui"]),
            generate_binding_inventory.classify_binding('''
                registerClass(L, getMetatableName(), meta, methods);
                lua_newtable(L);
                registerStaticMethod(L, "getInstance", getInstance);
                setNestedClassTable(L, "MyGUI", "Gui");
                lua_pop(L, 1);
            '''),
        )
        self.assertEqual(
            ("binding", []),
            generate_binding_inventory.classify_binding('''
                // pushGlobalTablePath(L, "Commented");
                /* lua_setglobal(L, "AlsoCommented"); */
                // setNestedClassTable(L, "Hidden", "Class");
                pushGlobalTable(L, "Unpublished");
                pushGlobalTablePath(L, dynamicPath);
            '''),
        )

    def test_commented_registrations_are_ignored(self):
        body = r'''
            static const luaL_Reg methods[] = {
                { "live", Binding::live },
                // { "lineComment", Binding::lineComment },
                /* { "blockComment", Binding::blockComment }, */
                { 0, 0 }
            };
            registerGetter(L, "liveProperty", Binding_get_liveProperty);
            // registerGetter(L, "lineProperty", Binding_get_lineProperty);
            /* registerSetter(L, "blockProperty", Binding_set_blockProperty); */
        '''
        self.assertEqual(
            [{"name": "live", "callback": "Binding::live", "static": False}],
            generate_binding_inventory.parse_methods(body),
        )
        self.assertEqual(
            [{"name": "liveProperty", "access": "readonly"}],
            generate_binding_inventory.parse_properties(body, body),
        )
        self.assertEqual(
            ["LiveBinding"],
            generate_binding_inventory.registration_calls(
                "LiveBinding::registerBinding(L); "
                "// HiddenBinding::registerBinding(L);"
            ),
        )

    def test_type_dispatch_branches_make_unread_slots_optional(self):
        dispatch = """
            hand* subject = testObject<hand>(L, 2, HandBinding::getMetatableName());
            if (subject)
            {
                Ogre::Vector3 v;
                if (!readVector3(L, 3, v)) return luaL_argerror(L, 3, "Vector3 table expected");
                lua_pushboolean(L, 1);
                return 1;
            }
            RootObjectBase* c = testObject<RootObjectBase>(L, 2, RootObjectBaseBinding::getMetatableName());
            if (!c) return luaL_argerror(L, 2, "hand or RootObjectBase expected");
            lua_pushboolean(L, 0);
            return 1;
        """
        self.assertEqual({3}, generate_binding_inventory.dispatch_optional_slots(dispatch, 2))
        # A branch that raises is not a successful call, so slot 3 stays required.
        guarded = """
            float a = (float)luaL_checknumber(L, 2);
            if (a < 0)
            {
                return luaL_argerror(L, 2, "must not be negative");
            }
            float b = (float)luaL_checknumber(L, 3);
            lua_pushnumber(L, a + b);
            return 1;
        """
        self.assertEqual(set(), generate_binding_inventory.dispatch_optional_slots(guarded, 2))

    def test_typed_ogre_readers_and_pushes_in_hand_written_bindings(self):
        module = generate_binding_inventory
        module.index_value_readers({
            "RadianBinding": {"text": """
                bool RadianBinding::read(lua_State* L, int idx, Ogre::Radian& out)
                {
                    Ogre::Radian* own = testObject<Ogre::Radian>(L, idx, RadianBinding::getMetatableName());
                    if (own) { out = *own; return true; }
                    Ogre::Degree* degree = testObject<Ogre::Degree>(L, idx, DegreeBinding::getMetatableName());
                    if (degree) { out = Ogre::Radian(*degree); return true; }
                    return false;
                }
            """},
            "IdStringBinding": {"text": """
                bool IdStringBinding::read(lua_State* L, int idx, Ogre::IdString& out)
                {
                    Ogre::IdString* own = testObject<Ogre::IdString>(L, idx, IdStringBinding::getMetatableName());
                    if (own) { out = *own; return true; }
                    if (lua_type(L, idx) == LUA_TSTRING) { out = Ogre::IdString(lua_tostring(L, idx)); return true; }
                    if (lua_type(L, idx) == LUA_TNUMBER) { out = Ogre::IdString((Ogre::uint32)lua_tonumber(L, idx)); return true; }
                    return false;
                }
            """},
        })
        self.addCleanup(module.VALUE_READERS.clear)
        self.assertEqual({
            "RadianBinding": ["ref:binding:RadianBinding", "ref:binding:DegreeBinding"],
            "IdStringBinding": ["ref:binding:IdStringBinding", "string", "integer"],
        }, module.VALUE_READERS)

        body = """
            Building* building = checkObject<Building>(L, 2, BuildingBinding::getMetatableName());
            Ogre::MovableObject* entity = readOgreObjectCompat<Ogre::MovableObject>(L, 3, MovableObjectBinding::getMetatableName(), "site");
            Ogre::Radian angle;
            if (!RadianBinding::read(L, 4, angle)) return luaL_argerror(L, 4, "Ogre.Radian or Ogre.Degree expected");
            Ogre::IdString id;
            IdStringBinding::read(L, 5, id);
            inst->bounds = *checkObject<Ogre::Aabb>(L, 6, AabbBinding::getMetatableName());
            return 0;
        """
        reads = {}
        for index, match, type_for in module.stack_reads(body):
            reads.setdefault(index, set()).add(type_for(match))
        self.assertEqual({"ref:binding:MovableObjectBinding|nil"}, reads[3])
        self.assertEqual({"ref:binding:RadianBinding|ref:binding:DegreeBinding"}, reads[4])
        self.assertEqual({"ref:binding:IdStringBinding|string|integer"}, reads[5])
        # The dereferenced checkObject reads slot 6; its class comes from the metatable argument
        # (object_reads), not from the C++ template argument.
        self.assertNotIn(6, reads)
        self.assertIn((6, "ref:binding:AabbBinding"), list(module.object_reads(body)))
        self.assertEqual({3}, {int(index) for index in module.COMPAT_READ.findall(body)})
        self.assertEqual("ref:binding:UnknownBinding", module.value_reader_types("UnknownBinding"))

        # Setters: the binding reference outranks the unparsed C++ name; the compat read adds nil.
        self.assertEqual(["ref:binding:AabbBinding"], module.infer_setter_value_types(
            "inst->bounds = *checkObject<Ogre::Aabb>(L, 2, AabbBinding::getMetatableName()); return 0;"
        ))
        self.assertEqual(["ref:binding:SceneNodeBinding|nil"], module.infer_setter_value_types(
            'inst->node = readOgreObjectCompat<Ogre::SceneNode>(L, 2, SceneNodeBinding::getMetatableName(), "site"); return 0;'
        ))
        self.assertEqual(["ref:binding:RadianBinding|ref:binding:DegreeBinding"], module.infer_setter_value_types(
            "Ogre::Radian angle; if (!RadianBinding::read(L, 2, angle)) return luaL_argerror(L, 2, \"angle\"); return 0;"
        ))

        # Getters: typed pushes as the return expression and as a statement, shared pointers and hooks.
        returns = module.infer_return_contract
        self.assertEqual((["nil"], ["SceneNodeBinding"], [], [], False), returns("""
            if (!inst->node) { lua_pushnil(L); return 1; }
            pushObject<Ogre::SceneNode>(L, inst->node, SceneNodeBinding::getMetatableName());
            return 1;
        """))
        self.assertEqual(([], ["AabbBinding"], [], [], False), returns(
            "return pushValue<Ogre::Aabb>(L, inst->bounds, AabbBinding::getMetatableName());"
        ))
        self.assertEqual(([], ["TexturePtrBinding"], [], [], False), returns(
            "return pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, inst->texture, TexturePtrBinding::getMetatableName());"
        ))
        self.assertEqual(["Ogre.MovableObject"], returns(
            "OgreBindings::pushMovableObject(L, instance->ent); return 1;"
        )[0])

    def test_mygui_value_bindings_keep_distinct_types(self):
        inventory = generate_binding_inventory.build_inventory()
        types = {entry["binding"]: entry["lua_type"] for entry in inventory["classes"]}
        expected = {
            "IntPointBinding": "MyGUI.IntPoint",
            "IntSizeBinding": "MyGUI.IntSize",
            "IntCoordBinding": "MyGUI.IntCoord",
            "IntRectBinding": "MyGUI.IntRect",
            "FloatPointBinding": "MyGUI.FloatPoint",
            "FloatSizeBinding": "MyGUI.FloatSize",
            "FloatCoordBinding": "MyGUI.FloatCoord",
            "FloatRectBinding": "MyGUI.FloatRect",
            "ColourBinding": "MyGUI.Colour",
        }
        self.assertEqual(expected, {binding: types[binding] for binding in expected})

    def test_inventory_lua_types_are_unique(self):
        inventory = generate_binding_inventory.build_inventory()
        lua_types = [entry["lua_type"] for entry in inventory["classes"]]
        self.assertEqual(len(lua_types), len(set(lua_types)))

    def test_container_generics_are_declared_once(self):
        metadata = {"classes": [], "aliases": []}
        inventory = {"classes": [
            {"kind": "template_instance", "template": "LektorPtrBinding", "lua_type": "Lektor<Character>",
             "methods": [{"name": "pop"}, {"name": "toTable"}]},
            {"kind": "template_instance", "template": "LektorValueBinding", "lua_type": "Lektor<iVector2>",
             "methods": [{"name": "push"}]},
        ]}
        generate_definitions.add_container_generics(metadata, inventory, set())
        self.assertEqual(["Lektor<T>"], [entry["name"] for entry in metadata["classes"]])
        fields = {field["name"]: field["type"] for field in metadata["classes"][0]["fields"]}
        self.assertEqual("T|nil", fields["[integer]"])
        self.assertEqual("fun(self: Lektor<T>): T|nil", fields["pop"])
        self.assertEqual("fun(self: Lektor<T>): table<integer, T>", fields["toTable"])
        self.assertEqual("fun(self: Lektor<T>, value: T)", fields["push"])
        self.assertEqual([container_contracts.ITERATOR_ALIAS], metadata["aliases"])

    def test_factory_overloads_follow_runtime_name_resolution(self):
        classes = [
            {"kind": "template_instance", "template": "LektorPtrBinding",
             "lua_type": "Lektor<Character>", "metatable": "lektor<Character*>"},
            {"kind": "template_instance", "template": "LektorValueBinding",
             "lua_type": "Lektor<ModInfo>", "metatable": "lektor<ModInfo>"},
            {"kind": "template_instance", "template": "LektorPtrBinding",
             "lua_type": "Lektor<ModInfo>", "metatable": "lektor<ModInfo*>"},
            {"kind": "template_instance", "template": "LektorStringBinding",
             "lua_type": "Lektor<string>", "metatable": "lektor<std::string>"},
            {"kind": "template_instance", "template": "OgreUnorderedMapBinding",
             "lua_type": "OgreUnorderedMap<TutorialItem, TutorialGUILine>",
             "metatable": "ogre_unordered_map<TutorialItem*, TutorialGUILine*>"},
        ]
        overloads = container_contracts.factory_overloads(classes)
        lektor = {params[0][1]: lua_type for params, lua_type in overloads["lektor"]}
        self.assertEqual("Lektor<Character>", lektor["Character*"])
        self.assertNotIn("Character", lektor)
        self.assertEqual("Lektor<Character>", lektor["lektor<Character*>"])
        self.assertEqual("Lektor<string>", lektor["string"])
        self.assertEqual("Lektor<ModInfo>", lektor["ModInfo"])
        self.assertEqual("Lektor<ModInfo>", lektor["ModInfo*"])
        self.assertNotIn("string*", lektor)
        maps = {tuple(value for _, value in params): lua_type for params, lua_type in overloads["ogre_unordered_map"]}
        self.assertIn(("TutorialItem*", "TutorialGUILine*"), maps)
        self.assertNotIn(("TutorialItem", "TutorialGUILine*"), maps)
        self.assertNotIn(("TutorialItem*", "TutorialGUILine"), maps)
        self.assertNotIn(("TutorialItem", "TutorialGUILine"), maps)

    def test_static_method_tables_get_statics_classes(self):
        metadata = {"classes": [], "globals": [{"name": "Declared", "type": "X", "initialValue": "{}"}]}
        inventory = {"classes": [
            {"kind": "class", "lua_type": "CombatClass", "global_names": ["CombatClass"]},
            {"kind": "class", "lua_type": "Other", "global_names": ["Declared"]},
        ]}
        generate_definitions.add_static_tables(metadata, inventory)
        self.assertEqual(["CombatClassStatics"], [entry["name"] for entry in metadata["classes"]])
        self.assertEqual("CombatClass", metadata["classes"][0]["inventory_fields"])
        self.assertEqual(
            {"name": "CombatClass", "type": "CombatClassStatics", "initialValue": "{}"},
            metadata["globals"][-1],
        )

    def test_every_runtime_global_is_declared(self):
        report = generate_coverage_report.build_report()
        self.assertEqual({}, report["undeclared_runtime_globals"])
        self.assertIn("lektor", generate_coverage_report.runtime_globals())
        self.assertNotIn("_benchGcStore", generate_coverage_report.runtime_globals())

    def test_core_binding_signatures_are_inferred_from_lua_stack_checks(self):
        inventory = generate_binding_inventory.build_inventory()
        bindings = {entry["lua_type"]: entry for entry in inventory["classes"]}

        def signature(lua_type, method):
            entry = next(item for item in bindings[lua_type]["methods"] if item["name"] == method)
            return entry["signature"]["params"]

        self.assertEqual([{"name": "n", "type": "integer", "optional": False}], signature("Character", "takeMoney"))
        self.assertEqual(
            ["boolean"],
            next(item for item in bindings["Character"]["methods"] if item["name"] == "takeMoney")["signature"]["returns"],
        )
        self.assertEqual(
            [
                {"name": "item", "type": "Item", "optional": False},
                {"name": "dropOnFail", "type": "boolean", "optional": True},
                {"name": "destroyOnFail", "type": "boolean", "optional": True},
            ],
            signature("Character", "giveItem"),
        )
        self.assertEqual(
            [{"name": "what", "type": "integer", "optional": False}, {"name": "unmodified", "type": "boolean", "optional": True}],
            signature("CharStats", "getStat"),
        )
        # Header-derived types fill parameters the stack checks miss: the
        # dual-call static index and MyGUI readers.
        self.assertEqual(
            [{"name": "shift", "type": "table", "optional": False}],
            signature("CombatClass", "shiftEffects"),
        )
        self.assertEqual(
            [{"name": "value", "type": "MyGUI.Colour", "optional": False}],
            signature("ScreenLabel", "setColor"),
        )
        self.assertEqual(
            "StdMap<number, Tasker>",
            signature("AITaskSytem", "chooseGoalFrom")[0]["type"],
        )
        self.assertEqual(
            "AnimationClassBase.SingleAnimation",
            signature("AnimationClassBase.AnimationLayer", "addToRemoveList")[0]["type"],
        )
        # lua_pushlightuserdata hands Lua a raw pointer whatever the declared
        # NavMesh* type, so the header must not relabel it.
        self.assertEqual(
            "lightuserdata",
            next(
                item for item in bindings["NavMeshGenerator"]["properties"]
                if item["name"] == "navmesh"
            )["type"],
        )
        # MyGUIBindings::pushWidget takes its type from the declared
        # MyGUI::ScrollBar* header type.
        self.assertEqual(
            "MyGUI.ScrollBar|nil",
            next(
                item for item in bindings["DataPanelLine_SliderEditable"]["properties"]
                if item["name"] == "sliderBar"
            )["type"],
        )
        # Objects pushed with an explicit base metatable keep the base type;
        # the declared subclass's methods are not available.
        self.assertEqual(
            "MyGUI.Widget|nil",
            next(
                item for item in bindings["CraftingInventoryLayout"]["properties"]
                if item["name"] == "queueBtn"
            )["type"],
        )
        signature = lambda lua_type, name: next(
            item for item in bindings[lua_type]["methods"] if item["name"] == name
        )["signature"]
        # Static-style callback registered as a method: no self.
        self.assertTrue(signature("FarmBuilding", "getFertilityMultiplier").get("no_self"))
        self.assertEqual(
            ["number", "GameData"],
            [param["type"] for param in signature("FarmBuilding", "getFertilityMultiplier")["params"]],
        )
        # Dual-call `1 + offset` reads, arrays built with lua_rawseti, and
        # records built with lua_setfield.
        self.assertEqual(["string"], [p["type"] for p in signature("UtilityT", "makeSureGameFolderExists")["params"]])
        self.assertEqual(["ZoneMap[]"], signature("ZoneManager", "getAllActiveZones")["returns"])
        self.assertEqual(
            "{ height: integer, width: integer }",
            next(item for item in bindings["DialogueSpeechBubble"]["properties"] if item["name"] == "baseSize")["type"],
        )
        self.assertEqual(["Faction[]"], [p["type"] for p in signature("Dialogue", "isAtTownOf")["params"]])
        self.assertEqual("YesNoMaybeValue", bindings.get("YesNoMaybeValue", {}).get("lua_type"))

        # Directly registered containers are inventoried and typed as
        # instantiations of their template's generic class.
        lektor = bindings["Lektor<Character>"]
        self.assertEqual("lektor<Character*>", lektor["metatable"])
        self.assertEqual({"key": "integer", "type": "Character|nil"}, lektor["indexer"])
        methods = {item["name"]: item["signature"] for item in lektor["methods"]}
        self.assertEqual(["Character|nil"], methods["pop"]["returns"])
        self.assertEqual([{"name": "value", "type": "Character", "optional": False}], methods["push"]["params"])
        self.assertEqual(["table<integer, Character>"], methods["toTable"]["returns"])
        self.assertEqual(
            ["Lektor<Character>", "nil"],
            next(
                item for item in bindings["PlayerInterface"]["methods"]
                if item["name"] == "getAllPlayerCharacters"
            )["signature"]["returns"],
        )
        # lektor<ModInfo*> and lektor<ModInfo> are both writable lektors of
        # ModInfo in Lua; central registration makes lektor<ModInfo> writable.
        mod_info = bindings["Lektor<ModInfo>"]
        self.assertEqual(
            {"lektor<ModInfo>", "lektor<ModInfo*>"},
            {factory["metatable"] for factory in mod_info["factories"]},
        )
        mod_info_aliases = {
            alias: factory["metatable"] for factory in mod_info["factories"] for alias in factory["aliases"]
        }
        self.assertEqual("lektor<ModInfo*>", mod_info_aliases["KenshiLua.ModInfo"])
        self.assertEqual(
            {"lektor<ModInfo*>", "lektor<ModInfo>"},
            {mod_info["metatable"]} | set(mod_info.get("metatable_aliases", [])),
        )
        self.assertEqual("LektorValueBinding", bindings["Lektor<hand>"]["template"])
        self.assertEqual(["Town*"], bindings["Lektor<Town>"]["template_args"])
        self.assertEqual(
            "Lektor<Town>", next(prop["type"] for prop in bindings["TownList"]["properties"] if prop["name"] == "deletedTowns"),
        )
        # Typedef aliases registering one metatable are one Lua type.
        self.assertEqual("ogre_unordered_set<hand>", bindings["OgreUnorderedSet<hand>"]["metatable"])
        self.assertEqual(
            1, sum(1 for entry in inventory["classes"] if entry["metatable"] == "std::set<hand>")
        )
        game_data_by_id = bindings["OgreUnorderedMap<integer, GameData>"]
        self.assertEqual({"key": "integer", "type": "GameData|nil"}, game_data_by_id["indexer"])
        self.assertEqual(
            ["ContainerIterator<integer, GameData>"],
            next(item for item in game_data_by_id["methods"] if item["name"] == "pairs")["signature"]["returns"],
        )
        self.assertEqual(
            ["Character"],
            next(item for item in bindings["ActivePlatoon"]["methods"] if item["name"] == "getSquadLeader")["signature"]["returns"],
        )
        self.assertEqual(
            ["OgreFastArray<AnimationData>"],
            next(item for item in bindings["AppearanceManager"]["methods"] if item["name"] == "getCharacterIdleAnimations")["signature"]["returns"],
        )
        self.assertEqual(
            ["table"],
            next(item for item in bindings["Character"]["methods"] if item["name"] == "getPredictedPosition")["signature"]["returns"],
        )
        self.assertEqual(
            ["boolean", "integer", "integer"],
            next(
                item for item in bindings["InventorySection"]["methods"]
                if item["name"] == "getValidInventoryPosition"
            )["signature"]["return_values"],
        )
        self.assertEqual(
            ["integer", "number"],
            next(
                item for item in bindings["CombatClass"]["methods"]
                if item["name"] == "whoAttacksYouOrMe"
            )["signature"]["return_values"],
        )
        self.assertEqual(
            ["number", "Character|nil"],
            next(
                item for item in bindings["Character"]["methods"]
                if item["name"] == "getStealingSuccessChance"
            )["signature"]["return_values"],
        )
        self.assertEqual(
            ["boolean", "GameData|nil", "number", "number"],
            next(
                item for item in bindings["ZoneManager"]["methods"]
                if item["name"] == "getGroundEffect"
            )["signature"]["return_values"],
        )
        self.assertEqual(
            ["number", "hand"],
            next(
                item for item in bindings["AI"]["methods"]
                if item["name"] == "findWeapon"
            )["signature"]["return_values"],
        )
        # isEnemy(hand, Vector3) and isEnemy(RootObjectBase) dispatch on argument 2.
        self.assertEqual([False, True], [param["optional"] for param in signature("AI", "isEnemy")["params"]])
        character_properties = {
            item["name"]: item
            for item in bindings["Character"]["properties"]
        }
        self.assertEqual("boolean", character_properties["stealthMode"]["type"])
        self.assertEqual("Inventory", character_properties["inventory"]["type"])
        editor_properties = {
            item["name"]: item
            for item in bindings["CharacterEditWindow"]["properties"]
        }
        self.assertEqual("MyGUI.Button|nil", editor_properties["importButton"]["type"])
        self.assertEqual(
            [],
            next(item for item in bindings["StdDeque<number>"]["methods"] if item["name"] == "push_back")["signature"]["returns"],
        )
        self.assertEqual(
            ["integer"],
            next(item for item in bindings["StdDeque<number>"]["methods"] if item["name"] == "size")["signature"]["returns"],
        )

    def test_bulk_binding_signature_inference_has_broad_coverage(self):
        inventory = generate_binding_inventory.build_inventory()
        methods = [method for entry in inventory["classes"] for method in entry["methods"]]
        signatures = [method for method in methods if "signature" in method]
        self.assertEqual(len(methods), len(signatures))
        inferred_returns = [
            method
            for method in signatures
            if method["signature"].get("returns")
        ]
        self.assertGreaterEqual(len(inferred_returns), 2800)
        properties = [prop for entry in inventory["classes"] for prop in entry["properties"]]
        typed_properties = [prop for prop in properties if prop.get("type")]
        self.assertGreaterEqual(len(typed_properties), 2600)

    def test_local_mygui_inheritance_is_inventoried(self):
        inventory = generate_binding_inventory.build_inventory()
        bindings = {entry["binding"]: entry for entry in inventory["classes"]}
        # The generated widgets parent as in C++.
        self.assertEqual("TextBoxBinding", bindings["ButtonBinding"]["parent_binding"])
        self.assertEqual("EditBoxBinding", bindings["ComboBoxBinding"]["parent_binding"])
        self.assertEqual("TextBoxBinding", bindings["WindowBinding"]["parent_binding"])
        self.assertEqual("WidgetBinding", bindings["TextBoxBinding"]["parent_binding"])

    def test_runtime_global_functions_are_inventoried(self):
        inventory = generate_binding_inventory.build_inventory()
        functions = {entry["name"] for entry in inventory["global_functions"]}
        expected = {
            "registerHandler",
            "unregisterHandler",
            "getGameWorld",
            "getPlayerInterface",
            "getInputHandler",
            "getSelectedCharacter",
            "getRootObjectFactory",
            "getGlobalConstants",
            "getOptionsHolder",
            "getForgottenGUI",
            "getSharedKing",
            "getKingOfRenderThread",
            "print",
        }
        self.assertEqual(expected, functions)

    def test_generic_container_instances_are_inventoried(self):
        inventory = generate_binding_inventory.build_inventory()
        bindings = {}
        for entry in inventory["classes"]:
            for binding in [entry["binding"]] + entry.get("binding_aliases", []):
                bindings.setdefault(binding, entry)
        animation_data = bindings["AnimationDataFastArrayBinding"]
        # A pointer array registered with an element metatable is typed by that element.
        self.assertEqual("OgreFastArray<AnimationData>", animation_data["lua_type"])
        self.assertIn(
            "Ogre::FastArray<AnimationData*>",
            [animation_data["metatable"]] + animation_data.get("metatable_aliases", []),
        )
        self.assertEqual("OgreFastArrayPtrBinding", animation_data["template"])
        self.assertIn("push_back", {method["name"] for method in animation_data["methods"]})
        self.assertIn("TownFacilitiesTagsBinding", bindings)
        self.assertEqual(
            {"clearAll", "setTag", "has"},
            {"clearAll", "setTag", "has"}.intersection(
                method["name"] for method in bindings["TownFacilitiesTagsBinding"]["methods"]
            ),
        )
        self.assertEqual(
            [{"name": "flags", "access": "readwrite", "type": "integer"}],
            bindings["TownFacilitiesTagsBinding"]["properties"],
        )
        lektor_methods = {
            method["name"]
            for method in bindings["CombatTechniqueDataLektorBinding"]["methods"]
        }
        self.assertTrue({"push", "pop", "removeAt", "toTable"}.issubset(lektor_methods))

    def test_similarly_named_template_aliases_keep_distinct_runtime_types(self):
        inventory = generate_binding_inventory.build_inventory()
        bindings = {}
        for entry in inventory["classes"]:
            for binding in [entry["binding"]] + entry.get("binding_aliases", []):
                bindings[binding] = entry
        state_maps = [bindings[name] for name in (
            "EventDeliveredStatesMapBinding",
            "RepetitionStatesMapBinding",
            "StatesMapBinding",
        )]
        self.assertEqual(3, len({entry["metatable"] for entry in state_maps}))
        self.assertEqual(
            {"StdMap<integer, hand>", "StdMap<integer, DialogState>", "OgreUnorderedMap<integer, GameData>"},
            {entry["lua_type"] for entry in state_maps},
        )


class CoverageReportTests(unittest.TestCase):
    def test_emitted_globals_include_nested_table_paths(self):
        with tempfile.TemporaryDirectory() as temporary:
            definitions = pathlib.Path(temporary) / "definitions.lua"
            definitions.write_text(
                "MyGUI = {}\n"
                "MyGUI.Gui = {}\n"
                "MyGUI.Nested.Factory = {}\n"
                "function MyGUI.Nested.create() end\n"
                "--- MyGUI.Commented = {}\n"
                "local hidden = {}\n",
                encoding="utf-8",
            )
            with mock.patch.object(generate_coverage_report, "DEFINITIONS_PATH", definitions):
                self.assertEqual(
                    {"MyGUI", "MyGUI.Gui", "MyGUI.Nested.Factory", "MyGUI.Nested.create"},
                    generate_coverage_report.emitted_globals(),
                )

    def test_committed_coverage_report_is_reproducible(self):
        generated = generate_coverage_report.serialize(generate_coverage_report.build_report())
        self.assertEqual(
            generated,
            generate_coverage_report.OUTPUT_PATH.read_text(encoding="utf-8"),
        )

    def test_inventory_completion_gate_is_satisfied(self):
        report = generate_coverage_report.build_report()
        self.assertTrue(report["summary"]["complete"])
        self.assertEqual(report["summary"]["bindings"], report["summary"]["complete_bindings"])
        self.assertEqual(report["summary"]["methods"], report["summary"]["covered_methods"])
        self.assertEqual(100.0, report["summary"]["signature_percent"])
        self.assertGreaterEqual(report["summary"]["inferred_return_percent"], 98.0)
        self.assertGreaterEqual(report["summary"]["inferred_property_percent"], 90.0)
        self.assertGreaterEqual(report["summary"]["kenshilib_method_description_percent"], 50.0)
        self.assertGreaterEqual(report["summary"]["kenshilib_property_description_percent"], 30.0)

    def test_all_registration_calls_resolve(self):
        report = generate_coverage_report.build_report()
        self.assertEqual(0, report["summary"]["unresolved_registration_calls"])

    def test_first_mygui_expansion_batch_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        expected = {
            "MyGUI.Button",
            "MyGUI.Canvas",
            "MyGUI.ComboBox",
            "MyGUI.DDContainer",
            "MyGUI.EditBox",
            "MyGUI.ImageBox",
            "MyGUI.ItemBox",
            "MyGUI.ListBox",
            "MyGUI.MenuControl",
            "MyGUI.MenuItem",
            "MyGUI.MultiListBox",
            "MyGUI.ProgressBar",
            "MyGUI.ScrollView",
            "MyGUI.ScrollBar",
            "MyGUI.TabItem",
            "MyGUI.TabControl",
            "MyGUI.TextBox",
            "MyGUI.Widget",
            "MyGUI.Window",
        }
        self.assertTrue(all(bindings[lua_type]["complete"] for lua_type in expected))

    def test_runtime_global_functions_are_complete(self):
        report = generate_coverage_report.build_report()
        self.assertEqual(
            report["summary"]["functions"],
            report["summary"]["covered_functions"],
        )

    def test_root_opaque_bindings_are_declared(self):
        report = generate_coverage_report.build_report()
        opaque_roots = [
            entry
            for entry in report["bindings"]
            if entry["method_count"] == 0
            and entry["property_count"] == 0
            and not entry["expected_parent"]
        ]
        self.assertTrue(opaque_roots)
        self.assertTrue(all(entry["complete"] for entry in opaque_roots))

    def test_inventory_layout_foundations_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["BaseLayout"]["complete"])
        self.assertTrue(bindings["InventoryLayout"]["complete"])
        self.assertTrue(bindings["StdMap<string, InventorySectionGUI>"]["complete"])
        self.assertTrue(bindings["InventorySectionGUI"]["complete"])
        self.assertTrue(bindings["GameDataCopyStandalone"]["complete"])

    def test_small_inventory_layout_subclasses_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        expected = {
            "AnimalInventoryLayout",
            "BackpackInventoryLayout",
            "BuildingContainerInventoryLayout",
            "CharacterInventoryLayout",
            "FurnaceInventoryLayout",
            "GenericFixedInventoryLayout",
            "GenericInventoryLayout",
            "LimbsInventoryLayout",
            "ProductionInventoryLayout",
            "ResearchBuildingInventoryLayout",
            "TraderInventoryLayout",
        }
        self.assertTrue(all(bindings[lua_type]["complete"] for lua_type in expected))

    def test_build_inventory_layouts_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["BuildInventoryLayout"]["complete"])
        self.assertTrue(bindings["CraftingInventoryLayout"]["complete"])

    def test_inventory_support_types_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["SectionItem"]["complete"])
        self.assertTrue(bindings["OgreVector<SectionItem>"]["complete"])
        self.assertTrue(bindings["Inventory_HasRoomCache"]["complete"])

    def test_inventory_item_base_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["InventoryItemBase"]["complete"])

    def test_inventory_value_dependencies_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["iVector2"]["complete"])
        self.assertTrue(bindings["StringPair"]["complete"])

    def test_game_save_state_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["GameSaveState"]["complete"])
        self.assertTrue(bindings["OgreUnorderedMap<integer, GameData>"]["complete"])

    def test_game_data_container_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["GameDataContainer"]["complete"])

    def test_game_data_manager_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["GameDataManager"]["complete"])
        self.assertTrue(bindings["GameDataManager"]["inheritance_declared"])

    def test_game_data_value_types_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["GameDataGroup"]["complete"])
        self.assertTrue(bindings["GameDataValuePair"]["complete"])

    def test_dialogue_value_types_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["DialogAction"]["complete"])
        self.assertTrue(bindings["DialogChoiceList"]["complete"])

    def test_dialog_condition_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["DialogCondition"]["complete"])

    def test_dialog_line_data_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["DialogLineData"]["complete"])
        self.assertTrue(bindings["OgreUnorderedMap<GameData, integer>"]["complete"])

    def test_dialogue_support_bindings_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["CampaignTriggerData"]["complete"])
        self.assertTrue(bindings["TimeOfDay"]["complete"])
        self.assertTrue(bindings["WorldEventStateQueryList"]["complete"])

    def test_world_event_state_query_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["WorldEventStateQuery"]["complete"])

    def test_compact_value_bindings_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        for name in (
            "AkSoundPosition",
            "CombatClass_AttackSlotManager_SlotData",
            "EdgeCache_Edge",
            "Faction_CharacteristicsData",
        ):
            self.assertTrue(bindings[name]["complete"])

    def test_ak_vector_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["AkVector"]["complete"])

    def test_small_record_bindings_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        for name in (
            "ManagementScreen_TechItemViewData",
            "MapScreen_MapRoad",
            "NavMeshGenerator_TaskQueue",
            "TownBuildingsManager_BuildingInfo",
            "MessageQueue_Node",
            "MeshDataLookup",
        ):
            self.assertTrue(bindings[name]["complete"])

    def test_nav_mesh_generator_task_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["NavMeshGenerator_Task"]["complete"])

    def test_aabb_and_ai_options_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["AABB2D"]["complete"])
        self.assertTrue(bindings["AIOptions"]["complete"])

    def test_small_auxiliary_bindings_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        for name in (
            "FactoryCallbackInterface",
            "NxBox",
            "TriggerCallback",
            "StatGroup",
            "StateT",
            "ZoneSpacialGrid_ZoneCell",
            "rendHit",
            "RobotLimbItem",
        ):
            self.assertTrue(bindings[name]["complete"])

    def test_perf_timer_bindings_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["CPerfTimer"]["complete"])
        self.assertTrue(bindings["CPerfTimerT"]["complete"])

    def test_dialog_state_records_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["FlagCondition"]["complete"])
        self.assertTrue(bindings["DialogState"]["complete"])

    def test_message_for_b_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["MessageForB"]["complete"])

    def test_level_editor_list_bindings_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        for name in ("FactionListWindow", "ItemListWindow", "NpcListWindow", "TownListWindow"):
            self.assertTrue(bindings[name]["complete"])

    def test_havok_allocator_binding_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["hkContainerHeapAllocator_Allocator"]["complete"])

    def test_resource_load_bindings_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        for name in ("ResourceLinePanel", "ResourceLoadRequestMesh", "ResourceLoadRequestTexture"):
            self.assertTrue(bindings[name]["complete"])

    def test_texture_and_message_box_bindings_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["Box"]["complete"])
        self.assertTrue(bindings["TextureArrayLoadData"]["complete"])

    def test_character_state_records_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        for name in ("Character_CarryMsg", "Character_RagdollMsg", "TaskStateData", "Spot"):
            self.assertTrue(bindings[name]["complete"])

    def test_resource_data_records_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["MeshLoadData"]["complete"])
        self.assertTrue(bindings["ParticlePool_ParticleData"]["complete"])

    def test_editor_and_perception_records_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["GameDataEditorWindow_DataItem"]["complete"])
        self.assertTrue(bindings["WhoSeesMe"]["complete"])

    def test_building_and_timer_records_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        for name in ("BuildingCategory", "BuildingGroup", "hkResult", "SimpleTimeStamper"):
            self.assertTrue(bindings[name]["complete"])

    def test_squad_list_window_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["SquadListWindow"]["complete"])

    def test_squad_and_message_box_manager_bindings_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        for name in ("SquadItemBox", "SquadData", "MessageBoxManager"):
            self.assertTrue(bindings[name]["complete"])

    def test_portrait_and_map_marker_bindings_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["PortraitImage"]["complete"])
        self.assertTrue(bindings["MapMarkerCharacter"]["complete"])

    def test_data_panel_line_text_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["DataPanelLine_Text"]["complete"])

    def test_repetition_counter_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["RepetitionCounter"]["complete"])

    def test_shop_trader_inventory_section_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["ShopTraderInventorySection"]["complete"])

    def test_terrain_blood_queue_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["Terrain_BloodQueue"]["complete"])

    def test_utility_value_bindings_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        for name in ("TripleInt", "hkBool", "TradeResult"):
            self.assertTrue(bindings[name]["complete"])

    def test_appearance_animal_is_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["AppearanceAnimal"]["complete"])

    def test_editor_window_and_portrait_box_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        self.assertTrue(bindings["GameDataEditorWindow"]["complete"])
        self.assertTrue(bindings["PortraitSquadItemBox"]["complete"])

    def test_core_character_building_town_and_stats_bindings_are_complete(self):
        report = generate_coverage_report.build_report()
        bindings = {entry["lua_type"]: entry for entry in report["bindings"]}
        for name in ("Character", "Building", "TownBase", "CharStats"):
            self.assertTrue(bindings[name]["complete"])


class FixtureDiagnosticsTests(unittest.TestCase):
    def test_workspace_discovery_skips_ignored_non_utf8_scripts(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = pathlib.Path(temporary)
            for folder in ("extern", "scratch", "luals/addon", "external_examples"):
                (root / folder).mkdir(parents=True)
            for folder in ("extern", "scratch", "luals/addon"):
                (root / folder / "ignored.lua").write_bytes(b"-- Copyright \xa9\n")
            included = root / "external_examples" / "example.lua"
            included.write_text("-- EXPECT-DIAGNOSTIC: undefined-field\n", encoding="utf-8")
            with mock.patch.object(check_fixtures, "PROJECT_ROOT", root):
                paths = check_fixtures.lua_paths(root, ["extern", "scratch", "luals/addon"])
                self.assertEqual({"external_examples/example.lua": included}, paths)
                self.assertEqual({"external_examples/example.lua": "undefined-field"},
                                 check_fixtures.expected_diagnostics(paths))

    def test_reported_diagnostics_resolves_posix_and_windows_uris(self):
        fixture = "tests/luals/invalid/example file.lua"
        for root, uri_root in (
            ("/home/runner/work/KenshiLua", "file:///home/runner/work/KenshiLua"),
            ("C:/work/KenshiLua", "file:///C:/work/KenshiLua"),
        ):
            with self.subTest(root=root), tempfile.TemporaryDirectory() as temporary:
                results = pathlib.Path(temporary) / "check.json"
                results.write_text(json.dumps({
                    uri_root + "/tests/luals/invalid/example%20file.lua": [
                        {"code": "undefined-field"}, {"code": "need-check-nil"},
                    ],
                    uri_root + "-other/tests/luals/invalid/example%20file.lua": [
                        {"code": "outside-repository"},
                    ],
                    uri_root + "/unrelated.lua": [{"code": "not-a-fixture"}],
                }), encoding="utf-8")
                with mock.patch.object(check_fixtures, "PROJECT_ROOT") as project_root:
                    project_root.resolve.return_value.as_posix.return_value = root
                    reported = check_fixtures.reported_diagnostics(results, {fixture: None})
                self.assertEqual(
                    {fixture: ["undefined-field", "need-check-nil"]}, reported,
                )


class TypeAuditTests(unittest.TestCase):
    def test_function_type_union_preserves_overloads(self):
        parsed = generate_type_audit.parse_lua_functions(
            "(fun(self: ZoneManager, type: GroundType, barefoot?: boolean): string)|"
            "(fun(self: ZoneManager, pos: table): string)"
        )

        self.assertEqual(2, len(parsed))
        self.assertEqual(["self", "type", "barefoot"], [p["name"] for p in parsed[0]["params"]])
        self.assertEqual(["self", "pos"], [p["name"] for p in parsed[1]["params"]])
        self.assertTrue(parsed[0]["params"][2]["optional"])
        self.assertEqual(["string"], parsed[0]["returns"])

    def test_overload_union_arity_uses_the_longest_overload(self):
        field_type = (
            "(fun(self: Grid, point: table, radius: number, out: Lektor<RootObject>, max: integer): integer)|"
            "(fun(self: Grid, point: table, radius: number, filter: integer, out: Lektor<RootObject>, "
            "maxnum: integer): integer)"
        )
        body = (
            "{ readVector3(L, 2, point); luaL_checknumber(L, 3);"
            " if (lua_type(L, 4) == LUA_TNUMBER) { luaL_checkinteger(L, 4); getInstance(L, 5);"
            " luaL_checkinteger(L, 6); lua_pushinteger(L, result); return 1; }"
            " getInstance(L, 4); luaL_checkinteger(L, 5); lua_pushinteger(L, result); return 1; }"
        )
        shorter = generate_type_audit.parse_lua_functions(field_type)[0]
        issues = generate_type_audit.classify_against_binding([], shorter, {}, body, field_type)
        self.assertNotIn("params_missing", [issue["category"] for issue in issues])

        single = "fun(self: Grid, point: table, radius: number, out: Lektor<RootObject>, max: integer): integer"
        parsed = generate_type_audit.parse_lua_functions(single)[0]
        issues = generate_type_audit.classify_against_binding([], parsed, {}, body, single)
        self.assertIn("params_missing", [issue["category"] for issue in issues])

    def test_header_class_with_leading_declspec(self):
        headers = generate_type_audit.HeaderIndex()
        with tempfile.TemporaryDirectory() as temporary:
            header = pathlib.Path(temporary) / "BaseLayout.h"
            header.write_text(
                "namespace wraps\n{\n"
                "__declspec(dllimport) class BaseLayout\n{\npublic:\n"
                "    MyGUI::Widget* getMainWidget() const;\n"
                "    MyGUI::Widget* mMainWidget;\n};\n}\n",
                encoding="utf-8",
            )
            headers.parse_file(header)
        self.assertEqual("wraps::BaseLayout", headers.resolve_class("wraps::BaseLayout"))
        owner, methods = headers.find_methods("wraps::BaseLayout", "getMainWidget")
        self.assertEqual("wraps::BaseLayout", owner)
        self.assertEqual(1, len(methods))
        self.assertEqual("MyGUI::Widget*", methods[0]["returns"])
        self.assertTrue(methods[0]["const"])
        self.assertEqual(
            ("wraps::BaseLayout", "MyGUI::Widget*"),
            headers.find_member("wraps::BaseLayout", "mMainWidget"),
        )

    def test_mygui_itembox_update_param_normalizes_to_clean_signature(self):
        headers = generate_type_audit.HeaderIndex()
        with tempfile.TemporaryDirectory() as temporary:
            header = pathlib.Path(temporary) / "MyGUI_ItemBox.h"
            header.write_text(
                "namespace MyGUI {\n"
                "class ItemBox {\npublic:\n"
                "    void insertItemAt(size_t _index, Any _data = Any::Null, bool update = true);\n"
                "    void addItem(Any _data = Any::Null, bool update = true);\n"
                "    void removeItemAt(size_t _index, bool update = true);\n"
                "};\n}\n",
                encoding="utf-8",
            )
            headers.parse_file(header)
        _, methods = headers.find_methods("MyGUI::ItemBox", "insertItemAt")
        self.assertEqual(2, len(methods[0]["params"]))
        self.assertEqual("size_t", methods[0]["params"][0]["type"])
        self.assertEqual("Any", methods[0]["params"][1]["type"])
        _, add_methods = headers.find_methods("MyGUI::ItemBox", "addItem")
        self.assertEqual(1, len(add_methods[0]["params"]))
        _, remove_methods = headers.find_methods("MyGUI::ItemBox", "removeItemAt")
        self.assertEqual(1, len(remove_methods[0]["params"]))

    def test_header_declaration_maps_out_params_to_returns(self):
        headers = generate_type_audit.HeaderIndex()
        with tempfile.TemporaryDirectory() as temporary:
            header = pathlib.Path(temporary) / "Zone.h"
            header.write_text(
                "class GameData;\n"
                "class ZoneManager : public Base\n{\npublic:\n"
                "    bool getGroundEffect(const Ogre::Vector3& pos, GameData*& effect, float& minSpeed);"
                "// public RVA = 0x1\n"
                "    float speed;\n};\n",
                encoding="utf-8",
            )
            headers.parse_file(header)
        decl = headers.classes["ZoneManager"]["methods"]["getGroundEffect"][0]
        self.assertEqual(["Base"], headers.classes["ZoneManager"]["bases"])
        self.assertEqual("float", headers.classes["ZoneManager"]["members"]["speed"])
        inventory = {"classes": [
            {"binding": "GameDataBinding", "lua_type": "GameData", "metatable": "KenshiLua.GameData", "kind": "class"},
        ]}
        mapper = generate_type_audit.TypeMapper(inventory, [], headers, set())
        params, returns = generate_type_audit.expected_signature(decl, mapper)
        self.assertEqual(["table"], [param["type"] for param in params])
        self.assertEqual(["boolean", "GameData|nil", "number"], returns)

    def test_compare_type_accepts_subclasses_and_reports_any(self):
        with mock.patch.dict(generate_type_audit.LUA_PARENTS, {"MyGUI.ImageBox": "MyGUI.Widget"}):
            self.assertIsNone(generate_type_audit.compare_type("MyGUI.ImageBox", "MyGUI.Widget|nil", set()))
        self.assertEqual("any_with_header_type", generate_type_audit.compare_type("any", "number", set()))
        self.assertEqual("type_mismatch", generate_type_audit.compare_type("lightuserdata", "MyGUI.Widget|nil", set()))

    def test_committed_audit_is_current(self):
        expected = generate_type_audit.serialize(generate_type_audit.build_report())
        self.assertEqual(expected, generate_type_audit.OUTPUT_PATH.read_text(encoding="utf-8"))




class BindingSuiteGeneratorTests(unittest.TestCase):
    def test_committed_binding_suite_is_reproducible(self):
        sys.path.insert(0, str(PROJECT_ROOT / "tools" / "testing"))
        import generate_binding_suite

        generated = generate_binding_suite.generate_lua_code()
        committed = generate_binding_suite.DEFAULT_OUTPUT_PATH.read_text(encoding="utf-8")
        self.assertEqual(generated, committed)

    def test_class_table_only_statics_are_checked_on_the_class_table(self):
        sys.path.insert(0, str(PROJECT_ROOT / "tools" / "testing"))
        import generate_binding_suite

        generated = generate_binding_suite.generate_lua_code()
        entry = re.search(r'name = "Building",\n(.*?)\n            \},', generated, re.DOTALL)
        self.assertIsNotNone(entry)
        self.assertIn('statics = { "buildingContainsEntity", "selectParts" },', entry.group(1))
        methods = re.search(r"methods = \{([^}]*)\}", entry.group(1)).group(1)
        self.assertNotIn('"buildingContainsEntity"', methods)
        self.assertIn('"getEntityMaterialName"', methods)


class BindingsReferenceTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        sys.path.insert(0, str(PROJECT_ROOT / "tools" / "docs"))
        import generate_bindings_reference

        cls.reference = generate_bindings_reference

    def test_checked_vectors_are_documented_as_arguments(self):
        body = """
            checkVector3(L, 2, a);
            checkVector3(L, 3, b);
            float padding = (float)luaL_checknumber(L, 4);
        """
        self.assertEqual([
            {"name": "a", "type": "Vector3"},
            {"name": "b", "type": "Vector3"},
            {"name": "padding", "type": "number"},
        ], self.reference.extract_args_from_body(body))

    def test_scalar_return_values_are_documented_in_order(self):
        body = """
            lua_pushinteger(L, result);
            lua_pushnumber(L, out);
            return 2;
        """
        self.assertEqual("integer, number", self.reference.extract_return_type_from_body(body))
        self.assertEqual("integer, integer", self.reference.extract_return_type_from_body(
            body.replace("lua_pushnumber", "lua_pushinteger")))

    def test_operator_argument_can_use_the_class_instance_reader(self):
        body = """
            Example* self = getInstance(L, 1);
            Example* other = getInstance(L, 2);
            *self = *other;
            return 0;
        """
        self.assertEqual([{"name": "other", "type": "Example"}],
                         self.reference.extract_args_from_body(body, "Example"))
        self.assertEqual([], self.reference.extract_args_from_body(body))

    def test_class_table_only_statics_are_documented_with_the_class_form_only(self):
        reference = (PROJECT_ROOT / "docs" / "BindingsReference.md").read_text(encoding="utf-8")
        rows = {line.split("|")[1].strip(): line for line in reference.splitlines()
                if line.startswith("| buildingContainsEntity ") or line.startswith("| getEntityMaterialName ")}
        self.assertTrue(rows["buildingContainsEntity"].endswith("| `Building.buildingContainsEntity(obj, list)` |"))
        # A static in methods[] as well keeps its instance form.
        self.assertIn("`Building.getEntityMaterialName(obj)`<br>`obj:getEntityMaterialName(obj)`",
                      rows["getEntityMaterialName"])

    def test_ogre_object_reads_are_documented_as_arguments(self):
        body = """
            Building* building = checkObject<Building>(L, 2, BuildingBinding::getMetatableName());
            Ogre::MovableObject* entity = readOgreObjectCompat<Ogre::MovableObject>(L, 3, MovableObjectBinding::getMetatableName(), "Example:add");
            int floor = (int)luaL_checkinteger(L, 4);
        """
        self.assertEqual([
            {"name": "building", "type": "Building"},
            {"name": "entity", "type": "Ogre::MovableObject"},
            {"name": "floor", "type": "integer"},
        ], self.reference.extract_args_from_body(body))

    def test_inventory_fills_what_body_matching_misses(self):
        params = [
            {"name": "ray", "optional": False, "type": "Ogre.Ray"},
            {"name": "position", "optional": False, "type": "table"},
            {"name": "e", "optional": True, "type": "Ogre.MovableObject|nil"},
        ]
        header = [{"args": [
            {"name": "ray", "type": "Ray"}, {"name": "position", "type": "Vector3"}, {"name": "e", "type": "MovableObject"},
        ], "ret_type": "void"}]
        # A static reading receiver-relative slots: body matching found nothing, and read the
        # record's field pushes as the result.
        args, ret_type = self.reference.merge_inventory_signature(
            {"params": params, "returns": ["{ first: boolean, second: number }"]}, {}, [], "boolean|number", True, header
        )
        self.assertEqual([
            {"name": "ray", "type": "Ogre::Ray"},
            {"name": "position", "type": "Vector3"},
            {"name": "e", "type": "Ogre::MovableObject"},
        ], args)
        self.assertEqual("{ first: boolean, second: number }", ret_type)

        # An argument body matching did find keeps its name and spelling; a found result stays.
        args, ret_type = self.reference.merge_inventory_signature(
            {"params": params[:2], "returns": ["number"]},
            {3: {"name": "where", "type": "Vector3"}}, [{"name": "where", "type": "Vector3"}], "integer", False,
        )
        self.assertEqual([{"name": "ray", "type": "Ogre::Ray"}, {"name": "where", "type": "Vector3"}], args)
        self.assertEqual("integer", ret_type)

    def test_operator_return_distinguishes_void_from_returning_the_receiver(self):
        self.assertEqual("void", self.reference.extract_return_type_from_body(
            "*self = *other; return 0;", "Example"))
        for stack_operation in ("lua_pushvalue", "lua_settop"):
            with self.subTest(stack_operation=stack_operation):
                self.assertEqual("Example", self.reference.extract_return_type_from_body(
                    f"*self = *other; {stack_operation}(L, 1); return 1;", "Example"))

    def test_inheritance_links_follow_runtime_registration_order(self):
        metatables = {
            "ChildBinding": "KenshiLua.Child",
            "ParentBinding": "KenshiLua.Parent",
            "OtherBinding": "KenshiLua.Other",
            "ListBinding": "KenshiLua.List",
        }
        bodies = {
            "ChildBinding": "setMetatableParent(L, getMetatableName(), OtherBinding::getMetatableName());",
            "OtherBinding": "setMetatableParent(L, OtherBinding::getMetatableName(), ParentBinding::getMetatableName());",
        }
        registry = (
            "setMetatableParent(L, ChildBinding::getMetatableName(),   ParentBinding::getMetatableName());\n"
            'setMetatableParent(L, ListBinding::getMetatableName(), "Selector<Data*>");\n'
        )
        self.assertEqual({
            "KenshiLua.Child": "KenshiLua.Parent",
            "KenshiLua.Other": "KenshiLua.Parent",
            "KenshiLua.List": "Selector<Data*>",
        }, self.reference.parse_metatable_parents(registry, bodies, metatables))

    def test_inherited_members_omit_names_registered_nearer(self):
        def methods(*names, static=()):
            return ([{"lua_name": name, "is_static": False} for name in names]
                    + [{"lua_name": name, "is_static": True} for name in static])

        def fields(*names):
            return [{"lua_name": name} for name in names]

        groups = self.reference.inherited_members(fields("own"), methods("shared"), [
            ("KenshiLua.Parent", fields("own", "level"), methods("shared", "getLevel", static=("getInstance",))),
            ("KenshiLua.Grandparent", fields("level", "pos"), methods("getLevel", "getPosition")),
            ("KenshiLua.MyGUI.Widget", None, None),
        ])
        self.assertEqual([
            ("KenshiLua.Parent", ["level"], ["getLevel"], ["getInstance"]),
            ("KenshiLua.Grandparent", ["pos"], ["getPosition"], []),
            ("KenshiLua.MyGUI.Widget", None, None, None),
        ], groups)

    def test_inheritance_chain_stops_at_a_cycle(self):
        parents = {"A": "B", "B": "C", "C": "A"}
        self.assertEqual(["B", "C"], self.reference.inheritance_chain("A", parents))

    def test_runtime_inheritance_matches_binding_inventory(self):
        parents = self.reference.find_metatable_parents(self.reference.find_binding_registrations())
        inventory = json.loads(generate_binding_inventory.OUTPUT_PATH.read_text(encoding="utf-8"))
        for entry in inventory["classes"]:
            if entry.get("parent_metatable"):
                self.assertEqual(entry["parent_metatable"], parents.get(entry["metatable"]), entry["metatable"])
        self.assertEqual("FitnessSelector<GameData*>", parents["KenshiLua.GameDataScoredList"])

    def test_managed_references_document_every_inventoried_member(self):
        references = self.reference.build_references()
        configs = {config.name: config for config in self.reference.managed_configs()}
        inventory = json.loads(generate_binding_inventory.OUTPUT_PATH.read_text(encoding="utf-8"))
        for entry in inventory["classes"]:
            config = configs.get(entry.get("library"))
            names = {m["name"] for m in entry.get("methods", [])} | {p["name"] for p in entry.get("properties", [])}
            if config is None or not names:
                continue
            document = references[self.reference.reference_output(config)]
            section = re.search(r"^## " + re.escape(entry["lua_type"]) + r"\n(.*?)(?=^## |\Z)", document, re.S | re.M)
            self.assertIsNotNone(section, entry["lua_type"])
            rows = set(re.findall(r"^\| ([A-Za-z_]\w*)(?: \[\d+\])? \|", section.group(1), re.M))
            self.assertEqual(set(), names - rows, entry["lua_type"])

    def test_mygui_events_match_the_callbacks_and_the_definitions(self):
        events = json.loads((PROJECT_ROOT / "src" / "Bindings" / "MyGUI" / "events.json").read_text(encoding="utf-8"))
        names = [event["name"] for event in events["events"]]
        callbacks = (PROJECT_ROOT / "src" / "Bindings" / "MyGUI" / "MyGuiCallbacks.cpp").read_text(encoding="utf-8")
        self.assertEqual(re.findall(r'strcmp\(eventType, "(\w+)"\) == 0', callbacks), names)
        runtime = json.loads((PROJECT_ROOT / "luals" / "metadata" / "runtime.json").read_text(encoding="utf-8"))
        alias = next(a for a in runtime["aliases"] if a["name"] == "MyGUI.WidgetEventName")
        self.assertEqual(re.findall(r'"(\w+)"', alias["definition"]), names)

    def test_hand_registered_members_need_a_lua_contract(self):
        member = self.reference.contract_members(
            [("current", False)], {"current": {"args": "", "returns": "MyGUI.Widget|nil"}}, "Example.cpp")[0]
        self.assertEqual(([], "MyGUI.Widget|nil", "Example.cpp"), (member["args"], member["ret_type"], member["source"]))
        with self.assertRaisesRegex(ValueError, "next has no '// lua:' contract"):
            self.reference.contract_members([("next", False)], {}, "Example.cpp")

if __name__ == "__main__":
    unittest.main()
