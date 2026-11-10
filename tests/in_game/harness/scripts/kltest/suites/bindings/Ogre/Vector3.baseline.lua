-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Vector3: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Vector3",
    short_name = "Vector3",
    metatable = "KenshiLua.Ogre.Vector3",
    class_table = "Ogre.Vector3",
    custom_indexer = false,
    methods = {
        { name = "absDotProduct", static = false },
        { name = "angleBetween", static = false },
        { name = "crossProduct", static = false },
        { name = "directionEquals", static = false },
        { name = "distance", static = false },
        { name = "dotProduct", static = false },
        { name = "getRotationTo", static = false },
        { name = "isNaN", static = false },
        { name = "isZeroLength", static = false },
        { name = "length", static = false },
        { name = "makeAbs", static = false },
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
        { name = "positionCloses", static = false },
        { name = "positionEquals", static = false },
        { name = "primaryAxis", static = false },
        { name = "randomDeviant", static = false },
        { name = "reflect", static = false },
        { name = "squaredDistance", static = false },
        { name = "squaredLength", static = false },
        { name = "swap", static = false },
    },
    properties = {
        { name = "x", readable = true, writable = true },
        { name = "y", readable = true, writable = true },
        { name = "z", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Vector3/baseline", function(ctx)
    ctx.test("Ogre.Vector3.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Vector3.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Vector3.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.Vector3.x: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["x"], { kind = "primitive", name = "number" }, "Ogre.Vector3.x")
        end)
    end)

    ctx.test("Ogre.Vector3.y: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["y"], { kind = "primitive", name = "number" }, "Ogre.Vector3.y")
        end)
    end)

    ctx.test("Ogre.Vector3.z: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["z"], { kind = "primitive", name = "number" }, "Ogre.Vector3.z")
        end)
    end)
end, { exclude_from = { "smoke" } })
