-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Frustum: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Frustum",
    short_name = "Frustum",
    metatable = "KenshiLua.Ogre.Frustum",
    class_table = "Ogre.Frustum",
    custom_indexer = false,
    methods = {
        { name = "calcViewMatrixRelative", static = false },
        { name = "disableCustomNearClipPlane", static = false },
        { name = "disableReflection", static = false },
        { name = "enableCustomNearClipPlane", static = false },
        { name = "enableReflection", static = false },
        { name = "getAspectRatio", static = false },
        { name = "getBoundingBox", static = false },
        { name = "getCastsShadows", static = false },
        { name = "getCustomParameter", static = false },
        { name = "getFOVy", static = false },
        { name = "getFarClipDistance", static = false },
        { name = "getFocalLength", static = false },
        { name = "getFrustumExtents", static = false },
        { name = "getFrustumOffset", static = false },
        { name = "getFrustumPlane", static = false },
        { name = "getHlmsCasterHash", static = false },
        { name = "getHlmsHash", static = false },
        { name = "getMaterial", static = false },
        { name = "getMovableType", static = false },
        { name = "getNearClipDistance", static = false },
        { name = "getNumWorldTransforms", static = false },
        { name = "getOrientationForViewUpdate", static = false },
        { name = "getOrientationMode", static = false },
        { name = "getOrthoWindowHeight", static = false },
        { name = "getOrthoWindowWidth", static = false },
        { name = "getPlaneBoundedVolume", static = false },
        { name = "getPolygonModeOverrideable", static = false },
        { name = "getPositionForViewUpdate", static = false },
        { name = "getProjectionMatrix", static = false },
        { name = "getProjectionMatrixRS", static = false },
        { name = "getProjectionMatrixWithRSDepth", static = false },
        { name = "getProjectionType", static = false },
        { name = "getReflectionMatrix", static = false },
        { name = "getReflectionPlane", static = false },
        { name = "getSquaredViewDepth", static = false },
        { name = "getUseIdentityProjection", static = false },
        { name = "getUseIdentityView", static = false },
        { name = "getViewMatrix", static = false },
        { name = "hasCustomParameter", static = false },
        { name = "isCustomNearClipPlaneEnabled", static = false },
        { name = "isCustomProjectionMatrixEnabled", static = false },
        { name = "isCustomViewMatrixEnabled", static = false },
        { name = "isReflected", static = false },
        { name = "isVisible", static = false },
        { name = "postRender", static = false },
        { name = "preRender", static = false },
        { name = "projectSphere", static = false },
        { name = "removeCustomParameter", static = false },
        { name = "resetFrustumExtents", static = false },
        { name = "setAspectRatio", static = false },
        { name = "setCustomParameter", static = false },
        { name = "setCustomProjectionMatrix", static = false },
        { name = "setCustomViewMatrix", static = false },
        { name = "setFOVy", static = false },
        { name = "setFarClipDistance", static = false },
        { name = "setFocalLength", static = false },
        { name = "setFrustumExtents", static = false },
        { name = "setFrustumOffset", static = false },
        { name = "setNearClipDistance", static = false },
        { name = "setOrientationMode", static = false },
        { name = "setOrthoWindow", static = false },
        { name = "setOrthoWindowHeight", static = false },
        { name = "setOrthoWindowWidth", static = false },
        { name = "setPolygonModeOverrideable", static = false },
        { name = "setProjectionType", static = false },
        { name = "setUseIdentityProjection", static = false },
        { name = "setUseIdentityView", static = false },
    },
    properties = {},
    chain = {
        {
            lua_type = "Ogre.MovableObject",
            metatable = "KenshiLua.Ogre.MovableObject",
            custom_indexer = false,
            methods = { "addQueryFlags", "addVisibilityFlags", "detachFromParent", "getCastShadows", "getId", "getLightMask", "getLocalAabb", "getMovableType", "getName", "getParentNode", "getParentSceneNode", "getQueryFlags", "getReceivesShadows", "getRenderQueueGroup", "getRenderingDistance", "getRenderingMinPixelSize", "getVisibilityFlags", "getVisible", "getWorldAabb", "getWorldAabbUpdated", "getWorldRadius", "getWorldRadiusUpdated", "instanceBatchCullFrustumThreaded", "isAttached", "isDebugDisplayEnabled", "isStatic", "isVisible", "removeQueryFlags", "removeVisibilityFlags", "setCastShadows", "setDebugDisplayEnabled", "setLightMask", "setLocalAabb", "setName", "setQueryFlags", "setRenderQueueGroup", "setRenderQueueGroupAndPriority", "setRenderingDistance", "setRenderingMinPixelSize", "setStatic", "setVisibilityFlags", "setVisible" },
            properties = { "mGlobalIndex", "mParentIndex" },
        },
    },
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Frustum/baseline", function(ctx)
    ctx.test("Ogre.Frustum.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Frustum.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Frustum.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.Frustum.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
