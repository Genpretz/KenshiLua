-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.RenderTarget: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.RenderTarget",
    short_name = "RenderTarget",
    metatable = "KenshiLua.Ogre.RenderTarget",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "addViewport", static = false },
        { name = "detachDepthBuffer", static = false },
        { name = "getBatchCount", static = false },
        { name = "getColourDepth", static = false },
        { name = "getDepthBufferPool", static = false },
        { name = "getFSAA", static = false },
        { name = "getFSAAHint", static = false },
        { name = "getHeight", static = false },
        { name = "getMetrics", static = false },
        { name = "getName", static = false },
        { name = "getNumViewports", static = false },
        { name = "getPriority", static = false },
        { name = "getStatistics", static = false },
        { name = "getTriangleCount", static = false },
        { name = "getViewport", static = false },
        { name = "getWidth", static = false },
        { name = "isActive", static = false },
        { name = "isFsaaResolveDirty", static = false },
        { name = "isHardwareGammaEnabled", static = false },
        { name = "isPrimary", static = false },
        { name = "isRenderWindow", static = false },
        { name = "isStereoEnabled", static = false },
        { name = "removeAllViewports", static = false },
        { name = "removeViewport", static = false },
        { name = "requiresTextureFlipping", static = false },
        { name = "resetStatistics", static = false },
        { name = "setActive", static = false },
        { name = "setDepthBufferPool", static = false },
        { name = "setFSAA", static = false },
        { name = "setFsaaResolveDirty", static = false },
        { name = "setPriority", static = false },
        { name = "suggestPixelFormat", static = false },
        { name = "writeContentsToFile", static = false },
        { name = "writeContentsToTimestampedFile", static = false },
    },
    properties = {},
    chain = {},
    enums = {
        {
            name = "Ogre.RenderTarget.FrameBuffer",
            constants = { { "FB_FRONT", 0 }, { "FB_BACK", 1 }, { "FB_AUTO", 2 } },
        },
        {
            name = "Ogre.RenderTarget.StatFlags",
            constants = {
                { "SF_NONE", 0 },
                { "SF_FPS", 1 },
                { "SF_AVG_FPS", 2 },
                { "SF_BEST_FPS", 4 },
                { "SF_WORST_FPS", 8 },
                { "SF_TRIANGLE_COUNT", 16 },
                { "SF_ALL", 65535 },
            },
        },
    },
}

runner.register_menu_suite("bindings/Ogre/RenderTarget/baseline", function(ctx)
    ctx.test("Ogre.RenderTarget.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.RenderTarget.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.RenderTarget.enums: values match the headers", function(t)
        baseline.expect_enum(t, class)
    end)

    ctx.test("Ogre.RenderTarget.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
