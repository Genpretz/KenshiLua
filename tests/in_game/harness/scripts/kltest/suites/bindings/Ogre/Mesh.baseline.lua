-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Mesh: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Mesh",
    short_name = "Mesh",
    metatable = "KenshiLua.Ogre.Mesh",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "buildEdgeList", static = false },
        { name = "buildTangentVectors", static = false },
        { name = "clearBoneAssignments", static = false },
        { name = "clone", static = false },
        { name = "createAnimation", static = false },
        { name = "createPose", static = false },
        { name = "createSubMesh", static = false },
        { name = "destroySubMesh", static = false },
        { name = "freeEdgeList", static = false },
        { name = "getAnimation", static = false },
        { name = "getAutoBuildEdgeLists", static = false },
        { name = "getBoneBoundingRadius", static = false },
        { name = "getBoundingSphereRadius", static = false },
        { name = "getBounds", static = false },
        { name = "getIndexBufferUsage", static = false },
        { name = "getLodStrategyName", static = false },
        { name = "getNumAnimations", static = false },
        { name = "getNumLodLevels", static = false },
        { name = "getNumSubMeshes", static = false },
        { name = "getOldSkeleton", static = false },
        { name = "getPose", static = false },
        { name = "getPoseCount", static = false },
        { name = "getSharedVertexDataAnimationIncludesNormals", static = false },
        { name = "getSharedVertexDataAnimationType", static = false },
        { name = "getSkeletonName", static = false },
        { name = "getSubMesh", static = false },
        { name = "getVertexBufferUsage", static = false },
        { name = "hasAnimation", static = false },
        { name = "hasManualLodLevel", static = false },
        { name = "hasSkeleton", static = false },
        { name = "hasVertexAnimation", static = false },
        { name = "isEdgeListBuilt", static = false },
        { name = "isIndexBufferShadowed", static = false },
        { name = "isPreparedForShadowVolumes", static = false },
        { name = "isVertexBufferShadowed", static = false },
        { name = "mergeAdjacentTexcoords", static = false },
        { name = "nameSubMesh", static = false },
        { name = "prepareForShadowVolume", static = false },
        { name = "removeAllAnimations", static = false },
        { name = "removeAllPoses", static = false },
        { name = "removeAnimation", static = false },
        { name = "removeLodLevels", static = false },
        { name = "removePose", static = false },
        { name = "setAutoBuildEdgeLists", static = false },
        { name = "setIndexBufferPolicy", static = false },
        { name = "setLodStrategyName", static = false },
        { name = "setSkeletonName", static = false },
        { name = "setVertexBufferPolicy", static = false },
        { name = "suggestTangentVectorBuildParams", static = false },
        { name = "unnameSubMesh", static = false },
        { name = "updateManualLodLevel", static = false },
        { name = "updateMaterialForAllSubMeshes", static = false },
    },
    properties = {},
    chain = {
        {
            lua_type = "Ogre.Resource",
            metatable = "KenshiLua.Ogre.Resource",
            custom_indexer = false,
            methods = { "calculateSize", "changeGroupOwnership", "escalateLoading", "getCreator", "getGroup", "getHandle", "getLoadingState", "getName", "getOrigin", "getParameter", "getSize", "getStateCount", "isBackgroundLoaded", "isLoaded", "isLoading", "isManuallyLoaded", "isPrepared", "isReloadable", "load", "prepare", "reload", "setBackgroundLoaded", "setManuallyLoaded", "setParameter", "setToLoaded", "touch", "unload" },
            properties = {},
        },
    },
    enums = {},
}

runner.register_game_suite("bindings/Ogre/Mesh/baseline", function(ctx)
    ctx.test("Ogre.Mesh.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Mesh.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Mesh.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.Mesh.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
