-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.PlaneBoundedVolume: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.PlaneBoundedVolume",
    short_name = "PlaneBoundedVolume",
    metatable = "KenshiLua.Ogre.PlaneBoundedVolume",
    class_table = "Ogre.PlaneBoundedVolume",
    custom_indexer = false,
    methods = {
        { name = "intersects", static = false },
    },
    properties = {
        { name = "outside", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/PlaneBoundedVolume/baseline", function(ctx)
    ctx.test("Ogre.PlaneBoundedVolume.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.PlaneBoundedVolume.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.PlaneBoundedVolume.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.PlaneBoundedVolume.outside: readable (declared type Ogre.Plane.Side) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["outside"], { kind = "any" }, "Ogre.PlaneBoundedVolume.outside")
        end)
    end)
end, { exclude_from = { "smoke" } })
