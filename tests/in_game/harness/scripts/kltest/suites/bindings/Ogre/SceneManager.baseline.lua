-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.SceneManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.SceneManager",
    short_name = "SceneManager",
    metatable = "KenshiLua.Ogre.SceneManager",
    class_table = "Ogre.SceneManager",
    custom_indexer = false,
    methods = {
        { name = "addSpecialCaseRenderQueue", static = false },
        { name = "clearFrameData", static = false },
        { name = "clearSpecialCaseRenderQueues", static = false },
        { name = "createAnimation", static = false },
        { name = "createAnimationState", static = false },
        { name = "createCamera", static = false },
        { name = "createEntity", static = false },
        { name = "createInstanceManager", static = false },
        { name = "createInstancedEntity", static = false },
        { name = "createLight", static = false },
        { name = "createManualObject", static = false },
        { name = "createSceneNode", static = false },
        { name = "destroyAnimation", static = false },
        { name = "destroyAnimationState", static = false },
        { name = "destroyCamera", static = false },
        { name = "destroyEntity", static = false },
        { name = "destroyInstanceManager", static = false },
        { name = "destroyInstancedEntity", static = false },
        { name = "destroyLight", static = false },
        { name = "destroyManualObject", static = false },
        { name = "destroyMovableObject", static = false },
        { name = "destroySceneNode", static = false },
        { name = "destroyStaticGeometry", static = false },
        { name = "estimateWorldGeometry", static = false },
        { name = "extractAllMovableObjectsByType", static = false },
        { name = "extractMovableObject", static = false },
        { name = "findCamera", static = false },
        { name = "findCameraNoThrow", static = false },
        { name = "getAmbientLight", static = false },
        { name = "getAnimation", static = false },
        { name = "getAnimationState", static = false },
        { name = "getCameraInProgress", static = false },
        { name = "getCurrentCastersBox", static = false },
        { name = "getCurrentViewport", static = false },
        { name = "getDestinationRenderSystem", static = false },
        { name = "getDisplaySceneNodes", static = false },
        { name = "getFindVisibleObjects", static = false },
        { name = "getFlipCullingOnNegativeScale", static = false },
        { name = "getFogColour", static = false },
        { name = "getFogDensity", static = false },
        { name = "getFogEnd", static = false },
        { name = "getFogMode", static = false },
        { name = "getFogStart", static = false },
        { name = "getInstanceManager", static = false },
        { name = "getInstancingThreadedCullingMethod", static = false },
        { name = "getName", static = false },
        { name = "getNormaliseNormalsOnScale", static = false },
        { name = "getNumCompositorTextures", static = false },
        { name = "getNumInstancesPerBatch", static = false },
        { name = "getNumWorkerThreads", static = false },
        { name = "getRelativeOrigin", static = false },
        { name = "getRenderQueue", static = false },
        { name = "getRootSceneNode", static = false },
        { name = "getSceneNode", static = false },
        { name = "getShadowCasterRenderBackFaces", static = false },
        { name = "getShadowColour", static = false },
        { name = "getShadowDirLightTextureOffset", static = false },
        { name = "getShadowDirectionalLightExtrusionDistance", static = false },
        { name = "getShadowFarDistance", static = false },
        { name = "getShadowFarDistanceSquared", static = false },
        { name = "getShowBoundingBoxes", static = false },
        { name = "getSkyBoxNode", static = false },
        { name = "getSkyDomeNode", static = false },
        { name = "getSkyPlaneNode", static = false },
        { name = "getSpecialCaseRenderQueueMode", static = false },
        { name = "getVisibilityMask", static = false },
        { name = "getWorldGeometryRenderQueue", static = false },
        { name = "hasAnimation", static = false },
        { name = "hasAnimationState", static = false },
        { name = "hasInstanceManager", static = false },
        { name = "hasMovableObject", static = false },
        { name = "hasOption", static = false },
        { name = "hasStaticGeometry", static = false },
        { name = "injectMovableObject", static = false },
        { name = "isLateMaterialResolving", static = false },
        { name = "isRenderQueueToBeProcessed", static = false },
        { name = "isSkyBoxEnabled", static = false },
        { name = "isSkyDomeEnabled", static = false },
        { name = "isSkyPlaneEnabled", static = false },
        { name = "notifyStaticAabbDirty", static = false },
        { name = "notifyStaticDirty", static = false },
        { name = "prepareWorldGeometry", static = false },
        { name = "registerSceneNodeListener", static = false },
        { name = "removeSpecialCaseRenderQueue", static = false },
        { name = "setAmbientLight", static = false },
        { name = "setDisplaySceneNodes", static = false },
        { name = "setFindVisibleObjects", static = false },
        { name = "setFlipCullingOnNegativeScale", static = false },
        { name = "setFog", static = false },
        { name = "setLateMaterialResolving", static = false },
        { name = "setNormaliseNormalsOnScale", static = false },
        { name = "setRelativeOrigin", static = false },
        { name = "setShadowCasterRenderBackFaces", static = false },
        { name = "setShadowColour", static = false },
        { name = "setShadowDirLightTextureOffset", static = false },
        { name = "setShadowDirectionalLightExtrusionDistance", static = false },
        { name = "setShadowFarDistance", static = false },
        { name = "setShadowTextureCasterMaterial", static = false },
        { name = "setShadowTextureFadeEnd", static = false },
        { name = "setShadowTextureFadeStart", static = false },
        { name = "setSkyBox", static = false },
        { name = "setSkyBoxEnabled", static = false },
        { name = "setSkyDome", static = false },
        { name = "setSkyDomeEnabled", static = false },
        { name = "setSkyPlane", static = false },
        { name = "setSkyPlaneEnabled", static = false },
        { name = "setSpecialCaseRenderQueueMode", static = false },
        { name = "setVisibilityMask", static = false },
        { name = "setWorldGeometry", static = false },
        { name = "setWorldGeometryRenderQueue", static = false },
        { name = "showBoundingBoxes", static = false },
        { name = "unregisterSceneNodeListener", static = false },
        { name = "updateAllAnimations", static = false },
        { name = "updateAllLods", static = false },
        { name = "updateAllTransforms", static = false },
        { name = "waitForPendingUserScalableTask", static = false },
    },
    properties = {},
    chain = {},
    enums = {
        {
            name = "Ogre.SceneManager.PrefabType",
            constants = { { "PT_PLANE", 0 }, { "PT_CUBE", 1 }, { "PT_SPHERE", 2 } },
        },
    },
}

runner.register_menu_suite("bindings/Ogre/SceneManager/baseline", function(ctx)
    ctx.test("Ogre.SceneManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.SceneManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.SceneManager.enums: values match the headers", function(t)
        baseline.expect_enum(t, class)
    end)

    ctx.test("Ogre.SceneManager.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
