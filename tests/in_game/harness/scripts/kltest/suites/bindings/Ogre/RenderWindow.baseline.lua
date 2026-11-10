-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.RenderWindow: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.RenderWindow",
    short_name = "RenderWindow",
    metatable = "KenshiLua.Ogre.RenderWindow",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "getMetrics", static = false },
        { name = "getVSyncInterval", static = false },
        { name = "getViewPointToPixelScale", static = false },
        { name = "isActive", static = false },
        { name = "isClosed", static = false },
        { name = "isDeactivatedOnFocusChange", static = false },
        { name = "isFullScreen", static = false },
        { name = "isHidden", static = false },
        { name = "isPrimary", static = false },
        { name = "isRenderWindow", static = false },
        { name = "isVSyncEnabled", static = false },
        { name = "isVisible", static = false },
        { name = "setDeactivateOnFocusChange", static = false },
        { name = "setHidden", static = false },
        { name = "setVSyncEnabled", static = false },
        { name = "setVSyncInterval", static = false },
        { name = "setVisible", static = false },
        { name = "suggestPixelFormat", static = false },
        { name = "windowMovedOrResized", static = false },
    },
    properties = {},
    chain = {
        {
            lua_type = "Ogre.RenderTarget",
            metatable = "KenshiLua.Ogre.RenderTarget",
            custom_indexer = false,
            methods = { "addViewport", "detachDepthBuffer", "getBatchCount", "getColourDepth", "getDepthBufferPool", "getFSAA", "getFSAAHint", "getHeight", "getMetrics", "getName", "getNumViewports", "getPriority", "getStatistics", "getTriangleCount", "getViewport", "getWidth", "isActive", "isFsaaResolveDirty", "isHardwareGammaEnabled", "isPrimary", "isRenderWindow", "isStereoEnabled", "removeAllViewports", "removeViewport", "requiresTextureFlipping", "resetStatistics", "setActive", "setDepthBufferPool", "setFSAA", "setFsaaResolveDirty", "setPriority", "suggestPixelFormat", "writeContentsToFile", "writeContentsToTimestampedFile" },
            properties = {},
        },
    },
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/RenderWindow/baseline", function(ctx)
    ctx.test("Ogre.RenderWindow.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.RenderWindow.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.RenderWindow.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.RenderWindow.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
