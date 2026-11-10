-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Viewport: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Viewport",
    short_name = "Viewport",
    metatable = "KenshiLua.Ogre.Viewport",
    class_table = "Ogre.Viewport",
    custom_indexer = false,
    methods = {
        { name = "clear", static = false },
        { name = "getActualDimensions", static = false },
        { name = "getActualHeight", static = false },
        { name = "getActualLeft", static = false },
        { name = "getActualTop", static = false },
        { name = "getActualWidth", static = false },
        { name = "getDefaultOrientationMode", static = true },
        { name = "getDrawBuffer", static = false },
        { name = "getHeight", static = false },
        { name = "getLeft", static = false },
        { name = "getMaterialScheme", static = false },
        { name = "getOrientationMode", static = false },
        { name = "getOverlaysEnabled", static = false },
        { name = "getRenderQueueInvocationSequenceName", static = false },
        { name = "getSkiesEnabled", static = false },
        { name = "getTarget", static = false },
        { name = "getTop", static = false },
        { name = "getVisibilityMask", static = false },
        { name = "getWidth", static = false },
        { name = "pointOrientedToScreen", static = false },
        { name = "setDefaultOrientationMode", static = true },
        { name = "setDimensions", static = false },
        { name = "setDrawBuffer", static = false },
        { name = "setMaterialScheme", static = false },
        { name = "setOrientationMode", static = false },
        { name = "setOverlaysEnabled", static = false },
        { name = "setRenderQueueInvocationSequenceName", static = false },
        { name = "setSkiesEnabled", static = false },
    },
    properties = {
        { name = "mGlobalIndex", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Viewport/baseline", function(ctx)
    ctx.test("Ogre.Viewport.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Viewport.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Viewport.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.Viewport.mGlobalIndex: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["mGlobalIndex"], { kind = "primitive", name = "number" }, "Ogre.Viewport.mGlobalIndex")
        end)
    end)
end, { exclude_from = { "smoke" } })
