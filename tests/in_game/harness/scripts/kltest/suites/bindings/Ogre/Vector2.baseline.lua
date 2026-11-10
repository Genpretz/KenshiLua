-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Vector2: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Vector2",
    short_name = "Vector2",
    metatable = "KenshiLua.Ogre.Vector2",
    class_table = "Ogre.Vector2",
    custom_indexer = false,
    methods = {
        { name = "angleBetween", static = false },
        { name = "angleTo", static = false },
        { name = "crossProduct", static = false },
        { name = "distance", static = false },
        { name = "dotProduct", static = false },
        { name = "isNaN", static = false },
        { name = "isZeroLength", static = false },
        { name = "length", static = false },
        { name = "makeCeil", static = false },
        { name = "makeFloor", static = false },
        { name = "midPoint", static = false },
        { name = "normalise", static = false },
        { name = "normalisedCopy", static = false },
        { name = "operator_add", static = false },
        { name = "operator_add_assign", static = false },
        { name = "operator_div", static = false },
        { name = "operator_div_assign", static = false },
        { name = "operator_eq", static = false },
        { name = "operator_index", static = false },
        { name = "operator_lt", static = false },
        { name = "operator_mul", static = false },
        { name = "operator_mul_assign", static = false },
        { name = "operator_sub", static = false },
        { name = "operator_sub_assign", static = false },
        { name = "operator_unm", static = false },
        { name = "perpendicular", static = false },
        { name = "randomDeviant", static = false },
        { name = "reflect", static = false },
        { name = "squaredDistance", static = false },
        { name = "squaredLength", static = false },
        { name = "swap", static = false },
    },
    properties = {
        { name = "x", readable = true, writable = true },
        { name = "y", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Vector2/baseline", function(ctx)
    ctx.test("Ogre.Vector2.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Vector2.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Vector2.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.Vector2.x: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["x"], { kind = "primitive", name = "number" }, "Ogre.Vector2.x")
        end)
    end)

    ctx.test("Ogre.Vector2.y: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["y"], { kind = "primitive", name = "number" }, "Ogre.Vector2.y")
        end)
    end)
end, { exclude_from = { "smoke" } })
