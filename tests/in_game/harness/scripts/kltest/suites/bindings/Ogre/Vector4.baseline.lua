-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Vector4: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Vector4",
    short_name = "Vector4",
    metatable = "KenshiLua.Ogre.Vector4",
    class_table = "Ogre.Vector4",
    custom_indexer = false,
    methods = {
        { name = "dotProduct", static = false },
        { name = "isNaN", static = false },
        { name = "operator_add", static = false },
        { name = "operator_add_assign", static = false },
        { name = "operator_div", static = false },
        { name = "operator_div_assign", static = false },
        { name = "operator_eq", static = false },
        { name = "operator_index", static = false },
        { name = "operator_mul", static = false },
        { name = "operator_mul_assign", static = false },
        { name = "operator_sub", static = false },
        { name = "operator_sub_assign", static = false },
        { name = "operator_unm", static = false },
        { name = "swap", static = false },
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

runner.register_menu_suite("bindings/Ogre/Vector4/baseline", function(ctx)
    ctx.test("Ogre.Vector4.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Vector4.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Vector4.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.Vector4.w: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["w"], { kind = "primitive", name = "number" }, "Ogre.Vector4.w")
        end)
    end)

    ctx.test("Ogre.Vector4.x: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["x"], { kind = "primitive", name = "number" }, "Ogre.Vector4.x")
        end)
    end)

    ctx.test("Ogre.Vector4.y: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["y"], { kind = "primitive", name = "number" }, "Ogre.Vector4.y")
        end)
    end)

    ctx.test("Ogre.Vector4.z: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["z"], { kind = "primitive", name = "number" }, "Ogre.Vector4.z")
        end)
    end)
end, { exclude_from = { "smoke" } })
