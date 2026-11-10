-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Matrix3: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Matrix3",
    short_name = "Matrix3",
    metatable = "KenshiLua.Ogre.Matrix3",
    class_table = "Ogre.Matrix3",
    custom_indexer = false,
    methods = {
        { name = "Determinant", static = false },
        { name = "FromAngleAxis", static = false },
        { name = "FromAxes", static = false },
        { name = "FromEulerAnglesXYZ", static = false },
        { name = "FromEulerAnglesXZY", static = false },
        { name = "FromEulerAnglesYXZ", static = false },
        { name = "FromEulerAnglesYZX", static = false },
        { name = "FromEulerAnglesZXY", static = false },
        { name = "FromEulerAnglesZYX", static = false },
        { name = "GetColumn", static = false },
        { name = "Inverse", static = false },
        { name = "Orthonormalize", static = false },
        { name = "QDUDecomposition", static = false },
        { name = "SetColumn", static = false },
        { name = "SingularValueComposition", static = false },
        { name = "SingularValueDecomposition", static = false },
        { name = "SpectralNorm", static = false },
        { name = "TensorProduct", static = true },
        { name = "ToAngleAxis", static = false },
        { name = "ToEulerAnglesXYZ", static = false },
        { name = "ToEulerAnglesXZY", static = false },
        { name = "ToEulerAnglesYXZ", static = false },
        { name = "ToEulerAnglesYZX", static = false },
        { name = "ToEulerAnglesZXY", static = false },
        { name = "ToEulerAnglesZYX", static = false },
        { name = "Transpose", static = false },
        { name = "hasScale", static = false },
        { name = "operator_add", static = false },
        { name = "operator_eq", static = false },
        { name = "operator_mul", static = false },
        { name = "operator_sub", static = false },
        { name = "operator_unm", static = false },
        { name = "swap", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Matrix3/baseline", function(ctx)
    ctx.test("Ogre.Matrix3.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Matrix3.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Matrix3.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
