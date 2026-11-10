-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.ColourValue: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.ColourValue",
    short_name = "ColourValue",
    metatable = "KenshiLua.Ogre.ColourValue",
    class_table = "Ogre.ColourValue",
    custom_indexer = false,
    methods = {
        { name = "getAsABGR", static = false },
        { name = "getAsARGB", static = false },
        { name = "getAsBGRA", static = false },
        { name = "getAsRGBA", static = false },
        { name = "getHSB", static = false },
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
        { name = "saturate", static = false },
        { name = "saturateCopy", static = false },
        { name = "setAsABGR", static = false },
        { name = "setAsARGB", static = false },
        { name = "setAsBGRA", static = false },
        { name = "setAsRGBA", static = false },
        { name = "setHSB", static = false },
    },
    properties = {
        { name = "a", readable = true, writable = true },
        { name = "b", readable = true, writable = true },
        { name = "g", readable = true, writable = true },
        { name = "r", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/ColourValue/baseline", function(ctx)
    ctx.test("Ogre.ColourValue.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.ColourValue.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.ColourValue.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.ColourValue.a: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["a"], { kind = "primitive", name = "number" }, "Ogre.ColourValue.a")
        end)
    end)

    ctx.test("Ogre.ColourValue.b: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["b"], { kind = "primitive", name = "number" }, "Ogre.ColourValue.b")
        end)
    end)

    ctx.test("Ogre.ColourValue.g: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["g"], { kind = "primitive", name = "number" }, "Ogre.ColourValue.g")
        end)
    end)

    ctx.test("Ogre.ColourValue.r: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["r"], { kind = "primitive", name = "number" }, "Ogre.ColourValue.r")
        end)
    end)
end, { exclude_from = { "smoke" } })
