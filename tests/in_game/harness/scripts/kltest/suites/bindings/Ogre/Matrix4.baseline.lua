-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Matrix4: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Matrix4",
    short_name = "Matrix4",
    metatable = "KenshiLua.Ogre.Matrix4",
    class_table = "Ogre.Matrix4",
    custom_indexer = false,
    methods = {
        { name = "adjoint", static = false },
        { name = "concatenate", static = false },
        { name = "concatenateAffine", static = false },
        { name = "decomposition", static = false },
        { name = "determinant", static = false },
        { name = "extract3x3Matrix", static = false },
        { name = "extractQuaternion", static = false },
        { name = "getScale", static = true },
        { name = "getTrans", static = true },
        { name = "hasNegativeScale", static = false },
        { name = "hasScale", static = false },
        { name = "inverse", static = false },
        { name = "inverseAffine", static = false },
        { name = "isAffine", static = false },
        { name = "makeInverseTransform", static = false },
        { name = "makeTrans", static = false },
        { name = "makeTransform", static = false },
        { name = "operator_add", static = false },
        { name = "operator_eq", static = false },
        { name = "operator_mul", static = false },
        { name = "operator_sub", static = false },
        { name = "setScale", static = false },
        { name = "setTrans", static = false },
        { name = "swap", static = false },
        { name = "transformAffine", static = false },
        { name = "transpose", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Matrix4/baseline", function(ctx)
    ctx.test("Ogre.Matrix4.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Matrix4.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Matrix4.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
