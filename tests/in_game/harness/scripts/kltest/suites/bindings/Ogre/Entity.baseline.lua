-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Entity: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Entity",
    short_name = "Entity",
    metatable = "KenshiLua.Ogre.Entity",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "addSoftwareAnimationRequest", static = false },
        { name = "chooseVertexDataForBinding", static = false },
        { name = "clone", static = false },
        { name = "detachAllObjectsFromBone", static = false },
        { name = "detachObjectFromBone", static = false },
        { name = "getAllAnimationStates", static = false },
        { name = "getAlwaysUpdateMainSkeleton", static = false },
        { name = "getDisplaySkeleton", static = false },
        { name = "getManualLodLevel", static = false },
        { name = "getMesh", static = false },
        { name = "getMovableType", static = false },
        { name = "getNumManualLodLevels", static = false },
        { name = "getNumSubEntities", static = false },
        { name = "getSkeleton", static = false },
        { name = "getSkipAnimationStateUpdate", static = false },
        { name = "getSoftwareAnimationNormalsRequests", static = false },
        { name = "getSoftwareAnimationRequests", static = false },
        { name = "getSubEntity", static = false },
        { name = "getUpdateBoundingBoxFromSkeleton", static = false },
        { name = "hasEdgeList", static = false },
        { name = "hasSkeleton", static = false },
        { name = "hasVertexAnimation", static = false },
        { name = "isHardwareAnimationEnabled", static = false },
        { name = "isInitialised", static = false },
        { name = "loadingComplete", static = false },
        { name = "preparingComplete", static = false },
        { name = "refreshAvailableAnimationState", static = false },
        { name = "removeSoftwareAnimationRequest", static = false },
        { name = "setAlwaysUpdateMainSkeleton", static = false },
        { name = "setDisplaySkeleton", static = false },
        { name = "setMaterial", static = false },
        { name = "setMaterialName", static = false },
        { name = "setPolygonModeOverrideable", static = false },
        { name = "setRenderQueueGroup", static = false },
        { name = "setRenderQueueGroupAndPriority", static = false },
        { name = "setSkipAnimationStateUpdate", static = false },
        { name = "setUpdateBoundingBoxFromSkeleton", static = false },
        { name = "shareSkeletonInstanceWith", static = false },
        { name = "sharesSkeletonInstance", static = false },
        { name = "stopSharingSkeletonInstance", static = false },
        { name = "unloadingComplete", static = false },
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

runner.register_game_suite("bindings/Ogre/Entity/baseline", function(ctx)
    ctx.test("Ogre.Entity.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Entity.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Entity.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.Entity.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
