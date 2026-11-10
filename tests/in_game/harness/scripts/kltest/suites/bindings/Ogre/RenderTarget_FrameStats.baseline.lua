-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.RenderTarget_FrameStats: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.RenderTarget_FrameStats",
    short_name = "RenderTarget_FrameStats",
    metatable = "KenshiLua.Ogre.RenderTarget_FrameStats",
    class_table = "Ogre.RenderTarget_FrameStats",
    custom_indexer = false,
    methods = {},
    properties = {
        { name = "batchCount", readable = true, writable = true },
        { name = "triangleCount", readable = true, writable = true },
        { name = "vBlankMissCount", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/RenderTarget_FrameStats/baseline", function(ctx)
    ctx.test("Ogre.RenderTarget_FrameStats.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.RenderTarget_FrameStats.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.RenderTarget_FrameStats.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.RenderTarget_FrameStats.batchCount: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["batchCount"], { kind = "primitive", name = "number" }, "Ogre.RenderTarget_FrameStats.batchCount")
        end)
    end)

    ctx.test("Ogre.RenderTarget_FrameStats.triangleCount: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["triangleCount"], { kind = "primitive", name = "number" }, "Ogre.RenderTarget_FrameStats.triangleCount")
        end)
    end)

    ctx.test("Ogre.RenderTarget_FrameStats.vBlankMissCount: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["vBlankMissCount"], { kind = "primitive", name = "number" }, "Ogre.RenderTarget_FrameStats.vBlankMissCount")
        end)
    end)
end, { exclude_from = { "smoke" } })
