-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.OldSkeletonInstance: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.OldSkeletonInstance",
    short_name = "OldSkeletonInstance",
    metatable = "KenshiLua.Ogre.OldSkeletonInstance",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "addLinkedSkeletonAnimationSource", static = false },
        { name = "getAnimation", static = false },
        { name = "getGroup", static = false },
        { name = "getHandle", static = false },
        { name = "getName", static = false },
        { name = "getNumAnimations", static = false },
        { name = "removeAllLinkedSkeletonAnimationSources", static = false },
    },
    properties = {},
    chain = {
        {
            lua_type = "Ogre.Skeleton",
            metatable = "KenshiLua.Ogre.Skeleton",
            custom_indexer = false,
            methods = { "addLinkedSkeletonAnimationSource", "createAnimation", "createBone", "getAnimation", "getBlendMode", "getBone", "getManualBonesDirty", "getNumAnimations", "getNumBones", "getRootBone", "hasAnimation", "hasBone", "hasManualBones", "optimiseAllAnimations", "removeAllLinkedSkeletonAnimationSources", "removeAnimation", "reset", "setBindingPose", "setBlendMode" },
            properties = {},
        },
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

runner.register_game_suite("bindings/Ogre/OldSkeletonInstance/baseline", function(ctx)
    ctx.test("Ogre.OldSkeletonInstance.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.OldSkeletonInstance.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.OldSkeletonInstance.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.OldSkeletonInstance.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
