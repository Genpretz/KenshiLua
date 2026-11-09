"""Regression tests for tools/testing/generate_binding_tests.py (plan section 7.5)."""

import contextlib
import io
import json
import pathlib
import shutil
import sys
import tempfile
import unittest

PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
FIXTURES = PROJECT_ROOT / "tests" / "luals" / "binding_tests"
sys.path.insert(0, str(PROJECT_ROOT / "tools" / "testing"))

import generate_binding_tests as gbt  # noqa: E402


def fixture_paths(root):
    """A fixture tree laid out like the repository, rooted at a temporary directory."""
    root = pathlib.Path(root)
    shutil.copy(FIXTURES / "inventory.json", root / "inventory.json")
    shutil.copy(FIXTURES / "enums.json", root / "enums.json")
    (root / "providers").mkdir()
    shutil.copy(FIXTURES / "providers" / "Ogre.json", root / "providers" / "Ogre.json")
    suites = root / "kltest" / "suites" / "bindings" / "Ogre"
    suites.mkdir(parents=True)
    shutil.copy(FIXTURES / "handwritten" / "SceneNode.lua", suites / "SceneNode.lua")
    return gbt.Paths(
        root=root,
        inventory=root / "inventory.json",
        providers_dir=root / "providers",
        kltest_dir=root / "kltest",
        coverage_json=root / "coverage" / "binding_test_coverage.json",
        coverage_md=root / "docs" / "BindingTestCoverage.md",
        enum_bindings_dir=root / "unused",
        enum_tables_json=root / "enums.json",
    )


def baseline_text(result, paths, library, stem):
    return result.outputs[paths.suites_dir / library / (stem + ".baseline.lua")]


def coverage_record(result, paths, lua_type):
    report = json.loads(result.outputs[paths.coverage_json])
    return next(record for record in report["classes"] if record["lua_type"] == lua_type)


class FixtureLayoutTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.paths = fixture_paths(self.tmp.name)

    def write_provider_map(self, mutate):
        path = self.paths.providers_dir / "Ogre.json"
        data = json.loads(path.read_text(encoding="utf-8"))
        mutate(data)
        path.write_text(json.dumps(data, indent=2), encoding="utf-8")

    def test_baselines_cover_inheritance_properties_enums_and_providers(self):
        result = gbt.generate(self.paths)
        self.assertEqual([], result.errors)
        generated = {
            path.name[: -len(".baseline.lua")]
            for path in result.outputs
            if path.name.endswith(".baseline.lua")
        }
        # Only classes of the joined library: no Kenshi root class, global table or container.
        self.assertEqual(
            {"Camera", "Light", "MovableObject", "Node", "Radian", "SceneManager", "SceneNode"}, generated
        )

        scene_node = baseline_text(result, self.paths, "Ogre", "SceneNode")
        self.assertIn('runner.register_menu_suite("bindings/Ogre/SceneNode/baseline"', scene_node)
        self.assertIn('end, { exclude_from = { "smoke" } })', scene_node)
        self.assertIn('metatable = "KenshiLua.Ogre.Node"', scene_node)
        self.assertIn('"getName"', scene_node)
        self.assertIn('ctx.test("Ogre.SceneNode.inherited: parent chain resolves inherited members"', scene_node)
        self.assertIn('ctx.test("Ogre.SceneNode.showBoundingBox: boolean or nil"', scene_node)
        self.assertIn('inst["showBoundingBox"], { kind = "primitive", name = "boolean" }', scene_node)
        self.assertIn('ctx.test("Ogre.SceneNode.attached: Ogre.MovableObject[] or nil"', scene_node)
        self.assertNotIn("Ogre.SceneNode.visible:", scene_node, "write-only properties get no instance case")
        self.assertIn("baseline.with_instance(t, class, function(inst)", scene_node)
        self.assertNotIn("t.skip(", scene_node)
        for forbidden in ("attachObject(", "setPosition", "inst:"):
            self.assertNotIn(forbidden, scene_node, "baselines call no methods")

        node = baseline_text(result, self.paths, "Ogre", "Node")
        self.assertIn('ctx.test("Ogre.Node.enums: values match the headers"', node)
        self.assertIn('name = "Ogre.Node.TransformSpace",', node)
        self.assertIn('constants = { { "TS_LOCAL", 0 }, { "TS_PARENT", 1 }, { "TS_WORLD", 2 } },', node)
        self.assertNotIn("SceneMemoryMgrTypes", node, "library-level enums are not owned by a class")
        self.assertIn('{ kind = "class", name = "Ogre.SceneManager", metatable = "KenshiLua.Ogre.SceneManager" }', node)
        self.assertIn('{ kind = "record", fields = { "w", "x", "y", "z" } }', node)
        self.assertIn('ctx.test("Ogre.Node.tag: readable (declared type any) or nil"', node)
        self.assertIn('class_table = "Ogre.Node"', node)

        light = baseline_text(result, self.paths, "Ogre", "Light")
        self.assertIn('t.skip("no provider")', light)
        self.assertNotIn("with_instance", light)
        self.assertIn('ctx.test("Ogre.Light.enums: values match the headers"', light)
        self.assertIn('metatable = "KenshiLua.Ogre.MovableObject"', light)
        self.assertIn('runner.register_menu_suite("bindings/Ogre/Light/baseline"', light)

        movable = baseline_text(result, self.paths, "Ogre", "MovableObject")
        self.assertIn('runner.register_game_suite("bindings/Ogre/MovableObject/baseline"', movable)

        camera = baseline_text(result, self.paths, "Ogre", "Camera")
        self.assertIn('t.skip("unreachable: cameras are created by the game\'s viewport setup")', camera)

        radian = baseline_text(result, self.paths, "Ogre", "Radian")
        self.assertIn("with_instance", radian)
        self.assertIn('ctx.test("Ogre.Radian.tostring: names the class"', radian)

    def test_manifest_matches_the_directory(self):
        result = gbt.generate(self.paths)
        manifest = result.outputs[self.paths.manifest_path]
        for stem in ("Camera", "Light", "MovableObject", "Node", "Radian", "SceneManager", "SceneNode"):
            self.assertIn('dofile("kltest/suites/bindings/Ogre/{0}.baseline.lua")'.format(stem), manifest)
        self.assertIn('require("kltest.suites.bindings.Ogre.SceneNode")', manifest)
        self.assertTrue(manifest.endswith("return true\n"))

        gbt.write_outputs(result, self.paths)
        self.assertEqual([], gbt.check_outputs(gbt.generate(self.paths), self.paths))

        # A new hand-written file that the committed manifest does not load fails the check.
        extra = self.paths.suites_dir / "Ogre" / "Light.lua"
        extra.write_text(
            'local runner = require("kltest.runner")\n'
            'runner.register_menu_suite("bindings/Ogre/Light/cases", function(ctx)\n'
            '    ctx.test("Ogre.Light.getType: returns an integer", function(t) end)\n'
            "end)\n",
            encoding="utf-8",
        )
        problems = gbt.check_outputs(gbt.generate(self.paths), self.paths)
        self.assertTrue(any("manifest.lua" in problem for problem in problems), problems)
        extra.unlink()

        # A stale generated baseline is reported, and a suite file for an unknown class is an error.
        stale = self.paths.suites_dir / "Ogre" / "Gone.baseline.lua"
        stale.write_text("-- stale\n", encoding="utf-8")
        problems = gbt.check_outputs(gbt.generate(self.paths), self.paths)
        self.assertTrue(any("Gone.baseline.lua" in problem and "stale" in problem for problem in problems), problems)
        stale.unlink()

        unknown = self.paths.suites_dir / "Ogre" / "Nope.lua"
        unknown.write_text("-- unknown\n", encoding="utf-8")
        result = gbt.generate(self.paths)
        self.assertTrue(any("Nope" in error for error in result.errors), result.errors)
        unknown.unlink()

        orphan_dir = self.paths.suites_dir / "Kenshi"
        orphan_dir.mkdir()
        result = gbt.generate(self.paths)
        self.assertTrue(any("no provider map" in error for error in result.errors), result.errors)

    def test_manifest_is_generated_even_when_it_loads_nothing(self):
        self.paths.providers_dir.joinpath("Ogre.json").write_text('{"roots": {}, "types": {}}', encoding="utf-8")
        shutil.rmtree(self.paths.suites_dir / "Ogre")
        inventory = json.loads(self.paths.inventory.read_text(encoding="utf-8"))
        inventory["classes"] = [entry for entry in inventory["classes"] if entry["lua_type"] == "Renderer"]
        self.paths.inventory.write_text(json.dumps(inventory), encoding="utf-8")
        result = gbt.generate(self.paths)
        self.assertEqual([], result.errors)
        self.assertEqual(
            "-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py\n"
            "-- Loads every suite file under kltest/suites/bindings. The generator's --check fails\n"
            "-- when a file exists there that this manifest does not load.\n"
            "\n"
            "return true\n",
            result.outputs[self.paths.manifest_path],
        )

    def test_provider_maps_validate_against_the_inventory(self):
        def typo_key(data):
            data["types"]["Ogre.SceneNod"] = data["types"].pop("Ogre.SceneNode")

        self.write_provider_map(typo_key)
        errors = gbt.generate(self.paths).errors
        self.assertTrue(any("Ogre.SceneNod: not a bound class" in error for error in errors), errors)

        self.paths = fixture_paths(tempfile.mkdtemp(dir=self.tmp.name))

        def typo_step(data):
            data["types"]["Ogre.SceneNode"] = {"steps": "scene.getSceneManager().getRootSceneNod()"}
            data["types"]["Ogre.Node"] = {"steps": "scene.getSceneManager().rootSceneNod"}
            data["types"]["Ogre.Radian"] = {"steps": "nowhere.getRootSceneNode()"}
            data["types"]["Ogre.Light"] = {"steps": "scene.getSceneManager().getCamera()"}
            data["types"]["Ogre.Camera"] = {"steps": "scene.getSceneManager().rootSceneNode()"}
            data["types"]["Ogre.MovableObject"] = {"steps": "scene.getSceneManager().getRootSceneNode"}

        self.write_provider_map(typo_step)
        errors = gbt.generate(self.paths).errors
        self.assertTrue(any("Ogre.SceneManager has no member 'getRootSceneNod'" in error for error in errors), errors)
        self.assertTrue(any("Ogre.SceneManager has no member 'rootSceneNod'" in error for error in errors), errors)
        self.assertTrue(any("unknown root 'nowhere'" in error for error in errors), errors)
        self.assertTrue(any("getCamera() takes 1 required argument" in error for error in errors), errors)
        self.assertTrue(any("rootSceneNode is a property; drop the ()" in error for error in errors), errors)
        self.assertTrue(any("getRootSceneNode is a method; add ()" in error for error in errors), errors)

        self.paths = fixture_paths(tempfile.mkdtemp(dir=self.tmp.name))

        def bad_shapes(data):
            data["types"]["Ogre.SceneNode"] = {"steps": "scene.getSceneManager()", "lua": "return nil"}
            data["types"]["Ogre.Node"] = {"construct": "Ogre.Node()", "cleanup": "x"}
            data["types"]["Ogre.Camera"] = {"unreachable": ""}
            data["types"]["Ogre.MovableObject"] = {"lua": "return nil", "phase": "later"}
            data["types"]["Renderer"] = {"lua": "return nil"}
            data["roots"]["scene"]["phase"] = "title"
            data["roots"]["player"]["type"] = "Ogre.Nothing"

        self.write_provider_map(bad_shapes)
        errors = gbt.generate(self.paths).errors
        self.assertTrue(any("exactly one of steps, lua, construct, unreachable" in error for error in errors), errors)
        self.assertTrue(any("keys not allowed with construct: cleanup" in error for error in errors), errors)
        self.assertTrue(any("unreachable needs a reason" in error for error in errors), errors)
        self.assertTrue(any("type Ogre.MovableObject: phase must be one of menu, game" in error for error in errors), errors)
        self.assertTrue(any("type Renderer: belongs to library Kenshi" in error for error in errors), errors)
        self.assertTrue(any("root scene: phase must be one of menu, game" in error for error in errors), errors)
        self.assertTrue(any("root player: type 'Ogre.Nothing' is not a bound class" in error for error in errors), errors)

    def test_steps_that_yield_another_class_warn_but_do_not_fail(self):
        def unrelated(data):
            data["types"]["Ogre.Radian"] = {"steps": "scene.getSceneManager()"}

        self.write_provider_map(unrelated)
        result = gbt.generate(self.paths)
        self.assertEqual([], result.errors)
        self.assertTrue(any("yield Ogre.SceneManager" in warning for warning in result.warnings), result.warnings)

    def test_handwritten_case_names_are_enforced(self):
        path = self.paths.suites_dir / "Ogre" / "SceneNode.lua"
        path.write_text(
            'local runner = require("kltest.runner")\n'
            'runner.register_menu_suite("bindings/Ogre/SceneNode", function(ctx)\n'
            '    ctx.test("SceneNode.attachObject: missing library table", function(t) end)\n'
            '    ctx.test("Ogre.SceneNode.tostring: reserved member", function(t) end)\n'
            '    ctx.test("Ogre.SceneNode.fly: unknown member", function(t) end)\n'
            '    ctx.test("Ogre.Node.getName: wrong class", function(t) end)\n'
            '    ctx.test(name_variable, function(t) end)\n'
            "    ctx.test('Ogre.SceneNode.numAttachedObjects: single quotes are fine', function(t) end)\n"
            "end)\n",
            encoding="utf-8",
        )
        result = gbt.generate(self.paths)
        errors = "\n".join(result.errors)
        self.assertIn("registers suite 'bindings/Ogre/SceneNode'; expected 'bindings/Ogre/SceneNode/cases'", errors)
        self.assertIn("'SceneNode.attachObject: missing library table' must start with 'Ogre.SceneNode.<member>:'", errors)
        self.assertIn("uses the reserved baseline member 'tostring'", errors)
        self.assertIn("names 'fly', which is not a member of Ogre.SceneNode", errors)
        self.assertIn("'Ogre.Node.getName: wrong class' must start with", errors)
        self.assertIn("case names must be string literals", errors)
        self.assertNotIn("numAttachedObjects", errors)

    def test_coverage_report_records_providers_blockers_and_hand_written_cases(self):
        result = gbt.generate(self.paths)
        report = json.loads(result.outputs[self.paths.coverage_json])
        self.assertEqual(["Ogre"], sorted(report["libraries"]))
        totals = report["libraries"]["Ogre"]
        self.assertEqual(7, totals["classes"])
        self.assertEqual(5, totals["with_provider"])
        self.assertEqual(1, totals["unreachable"])
        self.assertEqual(1, totals["no_provider"])
        self.assertEqual(2, totals["handwritten_cases"])
        self.assertEqual(["Ogre.SceneMemoryMgrTypes"], totals["library_enums"])

        light = coverage_record(result, self.paths, "Ogre.Light")
        self.assertIsNone(light["provider"])
        self.assertEqual(["no provider"], light["blockers"])
        self.assertEqual(["diffuseColour", "getType", "powerScale"], light["uncovered_members"])
        self.assertEqual(1, light["baseline"]["enums"])
        self.assertEqual(3, light["baseline"]["inherited"])

        movable = coverage_record(result, self.paths, "Ogre.MovableObject")
        self.assertEqual({"kind": "lua", "phase": "game"}, movable["provider"])
        self.assertIn("provider phase game", movable["blockers"])
        self.assertEqual(["getMovableType", "getParentSceneNode"], movable["uncovered_members"])

        node = coverage_record(result, self.paths, "Ogre.Node")
        self.assertIn("declared type any", node["blockers"])
        self.assertEqual(["tag"], node["untyped_properties"])
        self.assertIn("tag", node["uncovered_members"])
        self.assertNotIn("name", node["uncovered_members"])

        scene_node = coverage_record(result, self.paths, "Ogre.SceneNode")
        self.assertEqual("kltest/suites/bindings/Ogre/SceneNode.lua", scene_node["handwritten"]["file"])
        self.assertEqual(2, scene_node["handwritten"]["cases"])
        self.assertEqual(["attachObject", "getName"], scene_node["handwritten"]["covered_members"])
        self.assertNotIn("attachObject", scene_node["uncovered_members"])
        self.assertNotIn("showBoundingBox", scene_node["uncovered_members"])
        self.assertIn("visible", scene_node["uncovered_members"], "write-only properties stay uncovered")

        camera = coverage_record(result, self.paths, "Ogre.Camera")
        self.assertEqual("unreachable", camera["provider"]["kind"])

        markdown = result.outputs[self.paths.coverage_md]
        self.assertIn("| Ogre | 7 | 5 | 1 | 1 |", markdown)
        self.assertIn("| Ogre.Light | menu | none |", markdown)
        self.assertIn("`Ogre.SceneMemoryMgrTypes`", markdown)

    def test_runtime_provider_tables_mirror_the_map(self):
        result = gbt.generate(self.paths)
        providers = result.outputs[self.paths.runtime_providers_dir / "Ogre.lua"]
        self.assertIn('M.library = "Ogre"', providers)
        self.assertIn('    scene = {\n        phase = "menu",\n        type = "Renderer",', providers)
        self.assertIn("        get = function(_ctx, _providers)\n            return getKingOfRenderThread().render", providers)
        self.assertIn('    ["Ogre.Radian"] = {\n        kind = "construct",', providers)
        self.assertIn("        get = function()\n            return Ogre.Radian(1.5)", providers)
        self.assertIn("        get = function(ctx, providers)\n            local node = providers.libraries", providers)
        self.assertIn("        cleanup = function(ctx, _providers, _instance)\n            ctx.wait_frames(1)", providers)
        self.assertIn('        steps = {\n            { name = "getSceneManager", call = true },\n            { name = "rootSceneNode", call = false },\n        },', providers)
        self.assertIn('        reason = "cameras are created by the game\'s viewport setup",', providers)
        init = result.outputs[self.paths.runtime_providers_dir / "init.lua"]
        self.assertIn('M.order = { "Ogre" }', init)
        self.assertIn('Ogre = require("kltest.providers.Ogre"),', init)

    def test_check_passes_after_writing_and_fails_on_drift(self):
        result = gbt.generate(self.paths)
        written = gbt.write_outputs(result, self.paths)
        self.assertEqual(len(result.outputs), len(written))
        self.assertEqual([], gbt.check_outputs(gbt.generate(self.paths), self.paths))
        self.assertEqual([], gbt.write_outputs(gbt.generate(self.paths), self.paths), "rewrite is a no-op")

        target = self.paths.suites_dir / "Ogre" / "Node.baseline.lua"
        target.write_text(target.read_text(encoding="utf-8") + "-- drift\n", encoding="utf-8")
        problems = gbt.check_outputs(gbt.generate(self.paths), self.paths)
        self.assertEqual(1, len(problems))
        self.assertIn("Node.baseline.lua: out of date", problems[0])

        self.paths.coverage_json.unlink()
        problems = gbt.check_outputs(gbt.generate(self.paths), self.paths)
        self.assertTrue(any("binding_test_coverage.json: missing" in problem for problem in problems), problems)

    def test_library_option_requires_a_provider_map(self):
        with self.assertRaises(gbt.GenerationError):
            gbt.generate(self.paths, ["Kenshi"])
        result = gbt.generate(self.paths, ["Ogre"])
        self.assertEqual([], result.errors)

    def test_suggest_providers_walks_typed_getters_from_the_roots(self):
        def drop_node(data):
            del data["types"]["Ogre.Node"]

        self.write_provider_map(drop_node)
        text = gbt.suggest_providers(self.paths, "Ogre")
        self.assertIn('"Ogre.Node": {\n    "steps": "scene.getSceneManager().getRootSceneNode().getParent()"\n  }', text)
        self.assertIn("Not reachable through typed getters from the roots (1):\n  Ogre.Light", text)

    def test_lua_literals_escape_strings_and_keep_tables_simple(self):
        self.assertEqual('"a\\"b\\\\c\\n"', gbt.lua_string('a"b\\c\n'))
        self.assertEqual('{ name = "x", static = true }', gbt.lua_literal({"name": "x", "static": True}))
        self.assertEqual('{ { "A", 0 }, { "B", -2147483648 } }', gbt.lua_literal([["A", 0], ["B", -2147483648]]))
        self.assertEqual('{ ["a.b"] = nil }', gbt.lua_literal({"a.b": None}))
        self.assertEqual(-2147483648, gbt.signed_enum_value(0x80000000))

    def test_library_and_class_names_follow_the_metatable_prefix(self):
        self.assertEqual("Ogre", gbt.library_of({"metatable": "KenshiLua.Ogre.SceneNode"}))
        self.assertEqual("MyGUI", gbt.library_of({"metatable": "KenshiLua.MyGUI.Button"}))
        self.assertEqual("Kenshi", gbt.library_of({"metatable": "KenshiLua.AnimationClassBase.AnimationLayer"}))
        self.assertEqual("Demo", gbt.library_of({"metatable": "KenshiLua.Character", "library": "Demo"}))
        entry = {"lua_type": "Ogre.ManualObject_ManualObjectSection"}
        self.assertEqual("ManualObject_ManualObjectSection", gbt.class_name(entry, "Ogre"))
        nested = {"lua_type": "AnimationClassBase.AnimationLayer"}
        self.assertEqual("AnimationClassBase_AnimationLayer", gbt.class_file_stem(nested, "Kenshi"))


class CommittedOutputTests(unittest.TestCase):
    def test_committed_outputs_are_reproducible(self):
        paths = gbt.Paths.default(PROJECT_ROOT)
        result = gbt.generate(paths)
        self.assertEqual([], result.errors)
        self.assertEqual([], gbt.check_outputs(result, paths))

    def test_check_command_passes(self):
        with contextlib.redirect_stdout(io.StringIO()) as out:
            code = gbt.main(["--check"])
        self.assertEqual(0, code, out.getvalue())

    def test_committed_coverage_report_is_current(self):
        paths = gbt.Paths.default(PROJECT_ROOT)
        result = gbt.generate(paths)
        self.assertEqual(result.outputs[paths.coverage_json], paths.coverage_json.read_text(encoding="utf-8"))
        self.assertEqual(result.outputs[paths.coverage_md], paths.coverage_md.read_text(encoding="utf-8"))
        report = json.loads(result.outputs[paths.coverage_json])
        self.assertEqual(sorted(result.libraries), sorted(report["libraries"]))

    def test_committed_manifest_loads_every_suite_file(self):
        paths = gbt.Paths.default(PROJECT_ROOT)
        manifest = paths.manifest_path.read_text(encoding="utf-8")
        for path in paths.suites_dir.rglob("*.lua"):
            if path.name == "manifest.lua":
                continue
            relative = path.relative_to(paths.suites_dir).as_posix()
            if relative.endswith(".baseline.lua"):
                self.assertIn('dofile("kltest/suites/bindings/{0}")'.format(relative), manifest)
            else:
                module = "kltest.suites.bindings." + relative[: -len(".lua")].replace("/", ".")
                self.assertIn('require("{0}")'.format(module), manifest)

    def test_bootstrap_loads_the_manifest_behind_a_guard(self):
        bootstrap = (
            PROJECT_ROOT / "tests" / "in_game" / "harness" / "scripts" / "init" / "00_test_bootstrap.lua"
        ).read_text(encoding="utf-8")
        self.assertIn('pcall(require, "kltest.suites.bindings.manifest")', bootstrap)
        self.assertIn("KenshiLua.logWarn", bootstrap)


if __name__ == "__main__":
    unittest.main()
