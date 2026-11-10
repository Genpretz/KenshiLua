-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Root: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Root",
    short_name = "Root",
    metatable = "KenshiLua.Ogre.Root",
    class_table = "Ogre.Root",
    custom_indexer = false,
    methods = {
        { name = "addResourceLocation", static = false },
        { name = "clearEventTimes", static = false },
        { name = "convertColourValue", static = false },
        { name = "createSceneManager", static = false },
        { name = "destroyAllRenderQueueInvocationSequences", static = false },
        { name = "destroyRenderQueueInvocationSequence", static = false },
        { name = "destroyRenderTarget", static = false },
        { name = "destroySceneManager", static = false },
        { name = "detachRenderTarget", static = false },
        { name = "endRenderingQueued", static = false },
        { name = "getAutoCreatedWindow", static = false },
        { name = "getDefaultMinPixelSize", static = false },
        { name = "getDisplayMonitorCount", static = false },
        { name = "getErrorDescription", static = false },
        { name = "getFrameSmoothingPeriod", static = false },
        { name = "getFreqUpdatedBuffersUploadOption", static = false },
        { name = "getMeshManager", static = false },
        { name = "getNextFrameNumber", static = false },
        { name = "getRemoveRenderQueueStructuresOnClear", static = false },
        { name = "getRenderSystem", static = false },
        { name = "getRenderSystemByName", static = false },
        { name = "getRenderTarget", static = false },
        { name = "getSceneManager", static = false },
        { name = "getSingleton", static = true },
        { name = "getSingletonPtr", static = true },
        { name = "getTextureManager", static = false },
        { name = "getTimer", static = false },
        { name = "hasMovableObjectFactory", static = false },
        { name = "hasSceneManager", static = false },
        { name = "isBlendIndicesGpuRedundant", static = false },
        { name = "isBlendWeightsGpuRedundant", static = false },
        { name = "isInitialised", static = false },
        { name = "queueEndRendering", static = false },
        { name = "removeResourceLocation", static = false },
        { name = "setBlendIndicesGpuRedundant", static = false },
        { name = "setBlendWeightsGpuRedundant", static = false },
        { name = "setDefaultMinPixelSize", static = false },
        { name = "setFrameSmoothingPeriod", static = false },
        { name = "setFreqUpdatedBuffersUploadOption", static = false },
        { name = "setRemoveRenderQueueStructuresOnClear", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Root/baseline", function(ctx)
    ctx.test("Ogre.Root.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Root.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Root.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
