-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Skeleton: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Skeleton",
    short_name = "Skeleton",
    metatable = "KenshiLua.Ogre.Skeleton",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "addLinkedSkeletonAnimationSource", static = false },
        { name = "createAnimation", static = false },
        { name = "createBone", static = false },
        { name = "getAnimation", static = false },
        { name = "getBlendMode", static = false },
        { name = "getBone", static = false },
        { name = "getManualBonesDirty", static = false },
        { name = "getNumAnimations", static = false },
        { name = "getNumBones", static = false },
        { name = "getRootBone", static = false },
        { name = "hasAnimation", static = false },
        { name = "hasBone", static = false },
        { name = "hasManualBones", static = false },
        { name = "optimiseAllAnimations", static = false },
        { name = "removeAllLinkedSkeletonAnimationSources", static = false },
        { name = "removeAnimation", static = false },
        { name = "reset", static = false },
        { name = "setBindingPose", static = false },
        { name = "setBlendMode", static = false },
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

runner.register_game_suite("bindings/Ogre/Skeleton/baseline", function(ctx)
    ctx.test("Ogre.Skeleton.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Skeleton.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Skeleton.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.Skeleton.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
