-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Quaternion: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Quaternion",
    short_name = "Quaternion",
    metatable = "KenshiLua.Ogre.Quaternion",
    class_table = "Ogre.Quaternion",
    custom_indexer = false,
    methods = {
        { name = "Dot", static = false },
        { name = "Exp", static = false },
        { name = "FromAngleAxis", static = false },
        { name = "FromAxes", static = false },
        { name = "FromRotationMatrix", static = false },
        { name = "Intermediate", static = true },
        { name = "Inverse", static = false },
        { name = "Log", static = false },
        { name = "Norm", static = false },
        { name = "Slerp", static = true },
        { name = "SlerpExtraSpins", static = true },
        { name = "Squad", static = true },
        { name = "ToAngleAxis", static = false },
        { name = "ToAxes", static = false },
        { name = "ToRotationMatrix", static = false },
        { name = "UnitInverse", static = false },
        { name = "equals", static = false },
        { name = "getPitch", static = false },
        { name = "getRoll", static = false },
        { name = "getYaw", static = false },
        { name = "isNaN", static = false },
        { name = "nlerp", static = true },
        { name = "normalise", static = false },
        { name = "operator_add", static = false },
        { name = "operator_eq", static = false },
        { name = "operator_index", static = false },
        { name = "operator_mul", static = false },
        { name = "operator_sub", static = false },
        { name = "operator_unm", static = false },
        { name = "orientationEquals", static = false },
        { name = "swap", static = false },
        { name = "xAxis", static = false },
        { name = "yAxis", static = false },
        { name = "zAxis", static = false },
    },
    properties = {
        { name = "w", readable = true, writable = true },
        { name = "x", readable = true, writable = true },
        { name = "y", readable = true, writable = true },
        { name = "z", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Quaternion/baseline", function(ctx)
    ctx.test("Ogre.Quaternion.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Quaternion.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Quaternion.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.Quaternion.w: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["w"], { kind = "primitive", name = "number" }, "Ogre.Quaternion.w")
        end)
    end)

    ctx.test("Ogre.Quaternion.x: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["x"], { kind = "primitive", name = "number" }, "Ogre.Quaternion.x")
        end)
    end)

    ctx.test("Ogre.Quaternion.y: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["y"], { kind = "primitive", name = "number" }, "Ogre.Quaternion.y")
        end)
    end)

    ctx.test("Ogre.Quaternion.z: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["z"], { kind = "primitive", name = "number" }, "Ogre.Quaternion.z")
        end)
    end)
end, { exclude_from = { "smoke" } })
