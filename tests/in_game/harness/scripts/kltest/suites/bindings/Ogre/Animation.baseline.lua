-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Animation: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Animation",
    short_name = "Animation",
    metatable = "KenshiLua.Ogre.Animation",
    class_table = "Ogre.Animation",
    custom_indexer = false,
    methods = {
        { name = "apply", static = false },
        { name = "applyToNode", static = false },
        { name = "destroyAllNodeTracks", static = false },
        { name = "destroyAllNumericTracks", static = false },
        { name = "destroyAllOldNodeTracks", static = false },
        { name = "destroyAllTracks", static = false },
        { name = "destroyAllVertexTracks", static = false },
        { name = "destroyNumericTrack", static = false },
        { name = "destroyOldNodeTrack", static = false },
        { name = "destroyVertexTrack", static = false },
        { name = "getBaseKeyFrameTime", static = false },
        { name = "getDefaultInterpolationMode", static = true },
        { name = "getDefaultRotationInterpolationMode", static = true },
        { name = "getInterpolationMode", static = false },
        { name = "getLength", static = false },
        { name = "getName", static = false },
        { name = "getNumNodeTracks", static = false },
        { name = "getNumNumericTracks", static = false },
        { name = "getNumOldNodeTracks", static = false },
        { name = "getNumVertexTracks", static = false },
        { name = "getRotationInterpolationMode", static = false },
        { name = "getUseBaseKeyFrame", static = false },
        { name = "hasNumericTrack", static = false },
        { name = "hasOldNodeTrack", static = false },
        { name = "hasVertexTrack", static = false },
        { name = "optimise", static = false },
        { name = "setDefaultInterpolationMode", static = true },
        { name = "setDefaultRotationInterpolationMode", static = true },
        { name = "setInterpolationMode", static = false },
        { name = "setLength", static = false },
        { name = "setRotationInterpolationMode", static = false },
    },
    properties = {},
    chain = {},
    enums = {
        {
            name = "Ogre.Animation.InterpolationMode",
            constants = { { "IM_LINEAR", 0 }, { "IM_SPLINE", 1 } },
        },
        {
            name = "Ogre.Animation.RotationInterpolationMode",
            constants = { { "RIM_LINEAR", 0 }, { "RIM_SPHERICAL", 1 } },
        },
    },
}

runner.register_game_suite("bindings/Ogre/Animation/baseline", function(ctx)
    ctx.test("Ogre.Animation.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Animation.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Animation.enums: values match the headers", function(t)
        baseline.expect_enum(t, class)
    end)

    ctx.test("Ogre.Animation.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
