-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Light: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Light",
    short_name = "Light",
    metatable = "KenshiLua.Ogre.Light",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "getAs4DVector", static = false },
        { name = "getAttenuationConstant", static = false },
        { name = "getAttenuationLinear", static = false },
        { name = "getAttenuationQuadric", static = false },
        { name = "getAttenuationRange", static = false },
        { name = "getCustomParameter", static = false },
        { name = "getDerivedDirection", static = false },
        { name = "getDerivedDirectionUpdated", static = false },
        { name = "getDiffuseColour", static = false },
        { name = "getDirection", static = false },
        { name = "getMovableType", static = false },
        { name = "getPowerScale", static = false },
        { name = "getShadowFarClipDistance", static = false },
        { name = "getShadowFarDistance", static = false },
        { name = "getShadowFarDistanceSquared", static = false },
        { name = "getShadowNearClipDistance", static = false },
        { name = "getSpecularColour", static = false },
        { name = "getSpotlightFalloff", static = false },
        { name = "getSpotlightInnerAngle", static = false },
        { name = "getSpotlightNearClipDistance", static = false },
        { name = "getSpotlightOuterAngle", static = false },
        { name = "getType", static = false },
        { name = "resetShadowFarDistance", static = false },
        { name = "setAttenuation", static = false },
        { name = "setAttenuationBasedOnRadius", static = false },
        { name = "setCustomParameter", static = false },
        { name = "setDiffuseColour", static = false },
        { name = "setDirection", static = false },
        { name = "setPowerScale", static = false },
        { name = "setShadowFarClipDistance", static = false },
        { name = "setShadowFarDistance", static = false },
        { name = "setShadowNearClipDistance", static = false },
        { name = "setSpecularColour", static = false },
        { name = "setSpotAabb", static = false },
        { name = "setSpotlightFalloff", static = false },
        { name = "setSpotlightInnerAngle", static = false },
        { name = "setSpotlightNearClipDistance", static = false },
        { name = "setSpotlightOuterAngle", static = false },
        { name = "setSpotlightRange", static = false },
        { name = "setType", static = false },
    },
    properties = {
        { name = "tempSquareDist", readable = true, writable = true },
    },
    chain = {
        {
            lua_type = "Ogre.MovableObject",
            metatable = "KenshiLua.Ogre.MovableObject",
            custom_indexer = false,
            methods = { "addQueryFlags", "addVisibilityFlags", "detachFromParent", "getCastShadows", "getId", "getLightMask", "getLocalAabb", "getMovableType", "getName", "getParentNode", "getParentSceneNode", "getQueryFlags", "getReceivesShadows", "getRenderQueueGroup", "getRenderingDistance", "getRenderingMinPixelSize", "getVisibilityFlags", "getVisible", "getWorldAabb", "getWorldAabbUpdated", "getWorldRadius", "getWorldRadiusUpdated", "instanceBatchCullFrustumThreaded", "isAttached", "isDebugDisplayEnabled", "isStatic", "isVisible", "removeQueryFlags", "removeVisibilityFlags", "setCastShadows", "setDebugDisplayEnabled", "setLightMask", "setLocalAabb", "setName", "setQueryFlags", "setRenderQueueGroup", "setRenderQueueGroupAndPriority", "setRenderingDistance", "setRenderingMinPixelSize", "setStatic", "setVisibilityFlags", "setVisible" },
            properties = { "mGlobalIndex", "mParentIndex" },
        },
    },
    enums = {
        {
            name = "Ogre.Light.LightTypes",
            constants = { { "LT_POINT", 0 }, { "LT_DIRECTIONAL", 1 }, { "LT_SPOTLIGHT", 2 } },
        },
    },
}

runner.register_menu_suite("bindings/Ogre/Light/baseline", function(ctx)
    ctx.test("Ogre.Light.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Light.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Light.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.Light.enums: values match the headers", function(t)
        baseline.expect_enum(t, class)
    end)

    ctx.test("Ogre.Light.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.Light.tempSquareDist: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["tempSquareDist"], { kind = "primitive", name = "number" }, "Ogre.Light.tempSquareDist")
        end)
    end)
end, { exclude_from = { "smoke" } })
