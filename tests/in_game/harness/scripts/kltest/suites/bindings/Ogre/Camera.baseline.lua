-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Camera: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Camera",
    short_name = "Camera",
    metatable = "KenshiLua.Ogre.Camera",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "getAutoAspectRatio", static = false },
        { name = "getAutoTrackOffset", static = false },
        { name = "getAutoTrackTarget", static = false },
        { name = "getCameraToViewportBoxVolume", static = false },
        { name = "getCameraToViewportRay", static = false },
        { name = "getCullingFrustum", static = false },
        { name = "getDerivedDirection", static = false },
        { name = "getDerivedOrientation", static = false },
        { name = "getDerivedPosition", static = false },
        { name = "getDerivedRight", static = false },
        { name = "getDerivedUp", static = false },
        { name = "getDirection", static = false },
        { name = "getFarClipDistance", static = false },
        { name = "getFrustumPlane", static = false },
        { name = "getLastViewport", static = false },
        { name = "getLodBias", static = false },
        { name = "getLodCamera", static = false },
        { name = "getMovableType", static = false },
        { name = "getNearClipDistance", static = false },
        { name = "getOrientation", static = false },
        { name = "getOrientationForViewUpdate", static = false },
        { name = "getPixelDisplayRatio", static = false },
        { name = "getPolygonMode", static = false },
        { name = "getPosition", static = false },
        { name = "getPositionForViewUpdate", static = false },
        { name = "getRealDirection", static = false },
        { name = "getRealOrientation", static = false },
        { name = "getRealPosition", static = false },
        { name = "getRealRight", static = false },
        { name = "getRealUp", static = false },
        { name = "getRight", static = false },
        { name = "getSceneManager", static = false },
        { name = "getUp", static = false },
        { name = "getUseMinPixelSize", static = false },
        { name = "getUseRenderingDistance", static = false },
        { name = "getViewMatrix", static = false },
        { name = "isRenderedRq", static = false },
        { name = "isVisible", static = false },
        { name = "isWindowSet", static = false },
        { name = "lookAt", static = false },
        { name = "move", static = false },
        { name = "moveRelative", static = false },
        { name = "pitch", static = false },
        { name = "projectSphere", static = false },
        { name = "resetWindow", static = false },
        { name = "roll", static = false },
        { name = "rotate", static = false },
        { name = "setAutoAspectRatio", static = false },
        { name = "setAutoTracking", static = false },
        { name = "setCullingFrustum", static = false },
        { name = "setDirection", static = false },
        { name = "setFixedYawAxis", static = false },
        { name = "setLodBias", static = false },
        { name = "setLodCamera", static = false },
        { name = "setOrientation", static = false },
        { name = "setPolygonMode", static = false },
        { name = "setPosition", static = false },
        { name = "setUseMinPixelSize", static = false },
        { name = "setUseRenderingDistance", static = false },
        { name = "setWindow", static = false },
        { name = "synchroniseBaseSettingsWith", static = false },
        { name = "yaw", static = false },
    },
    properties = {},
    chain = {
        {
            lua_type = "Ogre.Frustum",
            metatable = "KenshiLua.Ogre.Frustum",
            custom_indexer = false,
            methods = { "calcViewMatrixRelative", "disableCustomNearClipPlane", "disableReflection", "enableCustomNearClipPlane", "enableReflection", "getAspectRatio", "getBoundingBox", "getCastsShadows", "getCustomParameter", "getFOVy", "getFarClipDistance", "getFocalLength", "getFrustumExtents", "getFrustumOffset", "getFrustumPlane", "getHlmsCasterHash", "getHlmsHash", "getMaterial", "getMovableType", "getNearClipDistance", "getNumWorldTransforms", "getOrientationForViewUpdate", "getOrientationMode", "getOrthoWindowHeight", "getOrthoWindowWidth", "getPlaneBoundedVolume", "getPolygonModeOverrideable", "getPositionForViewUpdate", "getProjectionMatrix", "getProjectionMatrixRS", "getProjectionMatrixWithRSDepth", "getProjectionType", "getReflectionMatrix", "getReflectionPlane", "getSquaredViewDepth", "getUseIdentityProjection", "getUseIdentityView", "getViewMatrix", "hasCustomParameter", "isCustomNearClipPlaneEnabled", "isCustomProjectionMatrixEnabled", "isCustomViewMatrixEnabled", "isReflected", "isVisible", "postRender", "preRender", "projectSphere", "removeCustomParameter", "resetFrustumExtents", "setAspectRatio", "setCustomParameter", "setCustomProjectionMatrix", "setCustomViewMatrix", "setFOVy", "setFarClipDistance", "setFocalLength", "setFrustumExtents", "setFrustumOffset", "setNearClipDistance", "setOrientationMode", "setOrthoWindow", "setOrthoWindowHeight", "setOrthoWindowWidth", "setPolygonModeOverrideable", "setProjectionType", "setUseIdentityProjection", "setUseIdentityView" },
            properties = {},
        },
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

runner.register_menu_suite("bindings/Ogre/Camera/baseline", function(ctx)
    ctx.test("Ogre.Camera.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Camera.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Camera.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.Camera.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
