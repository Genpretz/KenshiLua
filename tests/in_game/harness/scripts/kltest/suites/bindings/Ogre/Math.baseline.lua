-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Math: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Math",
    short_name = "Math",
    metatable = "KenshiLua.Ogre.Math",
    class_table = "Ogre.Math",
    custom_indexer = false,
    methods = {
        { name = "ACos", static = true },
        { name = "ASin", static = true },
        { name = "ATan", static = true },
        { name = "ATan2", static = true },
        { name = "Abs", static = true },
        { name = "AngleUnitsToDegrees", static = true },
        { name = "AngleUnitsToRadians", static = true },
        { name = "Ceil", static = true },
        { name = "Cos", static = true },
        { name = "DegreesToAngleUnits", static = true },
        { name = "DegreesToRadians", static = true },
        { name = "Exp", static = true },
        { name = "Floor", static = true },
        { name = "IAbs", static = true },
        { name = "ICeil", static = true },
        { name = "IFloor", static = true },
        { name = "ISign", static = true },
        { name = "InvSqrt", static = true },
        { name = "Log", static = true },
        { name = "Log2", static = true },
        { name = "LogN", static = true },
        { name = "Pow", static = true },
        { name = "RadiansToAngleUnits", static = true },
        { name = "RadiansToDegrees", static = true },
        { name = "RangeRandom", static = true },
        { name = "RealEqual", static = true },
        { name = "Sign", static = true },
        { name = "Sin", static = true },
        { name = "Sqr", static = true },
        { name = "Sqrt", static = true },
        { name = "SymmetricRandom", static = true },
        { name = "Tan", static = true },
        { name = "UnitRandom", static = true },
        { name = "boundingRadiusFromAABB", static = true },
        { name = "buildReflectionMatrix", static = true },
        { name = "calculateBasicFaceNormal", static = true },
        { name = "calculateBasicFaceNormalWithoutNormalize", static = true },
        { name = "calculateFaceNormal", static = true },
        { name = "calculateFaceNormalWithoutNormalize", static = true },
        { name = "calculateTangentSpaceVector", static = true },
        { name = "gaussianDistribution", static = true },
        { name = "getAngleUnit", static = true },
        { name = "intersects", static = true },
        { name = "isNaN", static = true },
        { name = "makeViewMatrix", static = true },
        { name = "pointInTri2D", static = true },
        { name = "pointInTri3D", static = true },
        { name = "saturate", static = true },
        { name = "setAngleUnit", static = true },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Math/baseline", function(ctx)
    ctx.test("Ogre.Math.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Math.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Math.tostring: names the class", function(t)
        t.skip("unreachable: static-only class; its members live on the Ogre.Math class table and the hand-written cases call them")
    end)
end, { exclude_from = { "smoke" } })
