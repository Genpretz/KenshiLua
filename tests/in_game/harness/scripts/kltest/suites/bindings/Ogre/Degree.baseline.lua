-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Degree: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Degree",
    short_name = "Degree",
    metatable = "KenshiLua.Ogre.Degree",
    class_table = "Ogre.Degree",
    custom_indexer = false,
    methods = {
        { name = "operator_add", static = false },
        { name = "operator_add_assign", static = false },
        { name = "operator_div", static = false },
        { name = "operator_div_assign", static = false },
        { name = "operator_eq", static = false },
        { name = "operator_le", static = false },
        { name = "operator_lt", static = false },
        { name = "operator_mul", static = false },
        { name = "operator_mul_assign", static = false },
        { name = "operator_sub", static = false },
        { name = "operator_sub_assign", static = false },
        { name = "operator_unm", static = false },
        { name = "valueAngleUnits", static = false },
        { name = "valueDegrees", static = false },
        { name = "valueRadians", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Degree/baseline", function(ctx)
    ctx.test("Ogre.Degree.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Degree.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Degree.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
