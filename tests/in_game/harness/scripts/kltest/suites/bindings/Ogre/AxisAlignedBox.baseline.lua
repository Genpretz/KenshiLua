-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.AxisAlignedBox: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.AxisAlignedBox",
    short_name = "AxisAlignedBox",
    metatable = "KenshiLua.Ogre.AxisAlignedBox",
    class_table = "Ogre.AxisAlignedBox",
    custom_indexer = false,
    methods = {
        { name = "contains", static = false },
        { name = "distance", static = false },
        { name = "getCenter", static = false },
        { name = "getCorner", static = false },
        { name = "getHalfSize", static = false },
        { name = "getMaximum", static = false },
        { name = "getMinimum", static = false },
        { name = "getSize", static = false },
        { name = "intersection", static = false },
        { name = "intersects", static = false },
        { name = "isFinite", static = false },
        { name = "isInfinite", static = false },
        { name = "isNull", static = false },
        { name = "merge", static = false },
        { name = "operator_eq", static = false },
        { name = "scale", static = false },
        { name = "setExtents", static = false },
        { name = "setInfinite", static = false },
        { name = "setMaximum", static = false },
        { name = "setMaximumX", static = false },
        { name = "setMaximumY", static = false },
        { name = "setMaximumZ", static = false },
        { name = "setMinimum", static = false },
        { name = "setMinimumX", static = false },
        { name = "setMinimumY", static = false },
        { name = "setMinimumZ", static = false },
        { name = "setNull", static = false },
        { name = "squaredDistance", static = false },
        { name = "transform", static = false },
        { name = "transformAffine", static = false },
        { name = "volume", static = false },
    },
    properties = {},
    chain = {},
    enums = {
        {
            name = "Ogre.AxisAlignedBox.CornerEnum",
            constants = {
                { "FAR_LEFT_BOTTOM", 0 },
                { "FAR_LEFT_TOP", 1 },
                { "FAR_RIGHT_TOP", 2 },
                { "FAR_RIGHT_BOTTOM", 3 },
                { "NEAR_RIGHT_BOTTOM", 7 },
                { "NEAR_LEFT_BOTTOM", 6 },
                { "NEAR_LEFT_TOP", 5 },
                { "NEAR_RIGHT_TOP", 4 },
            },
        },
        {
            name = "Ogre.AxisAlignedBox.Extent",
            constants = { { "EXTENT_NULL", 0 }, { "EXTENT_FINITE", 1 }, { "EXTENT_INFINITE", 2 } },
        },
    },
}

runner.register_menu_suite("bindings/Ogre/AxisAlignedBox/baseline", function(ctx)
    ctx.test("Ogre.AxisAlignedBox.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.AxisAlignedBox.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.AxisAlignedBox.enums: values match the headers", function(t)
        baseline.expect_enum(t, class)
    end)

    ctx.test("Ogre.AxisAlignedBox.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
