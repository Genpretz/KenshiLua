-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.MovableObject: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.MovableObject",
    short_name = "MovableObject",
    metatable = "KenshiLua.Ogre.MovableObject",
    class_table = "Ogre.MovableObject",
    custom_indexer = false,
    methods = {
        { name = "addQueryFlags", static = false },
        { name = "addVisibilityFlags", static = false },
        { name = "detachFromParent", static = false },
        { name = "getCastShadows", static = false },
        { name = "getDefaultQueryFlags", static = true },
        { name = "getDefaultVisibilityFlags", static = true },
        { name = "getId", static = false },
        { name = "getLightMask", static = false },
        { name = "getLocalAabb", static = false },
        { name = "getMovableType", static = false },
        { name = "getName", static = false },
        { name = "getParentNode", static = false },
        { name = "getParentSceneNode", static = false },
        { name = "getQueryFlags", static = false },
        { name = "getReceivesShadows", static = false },
        { name = "getRenderQueueGroup", static = false },
        { name = "getRenderingDistance", static = false },
        { name = "getRenderingMinPixelSize", static = false },
        { name = "getVisibilityFlags", static = false },
        { name = "getVisible", static = false },
        { name = "getWorldAabb", static = false },
        { name = "getWorldAabbUpdated", static = false },
        { name = "getWorldRadius", static = false },
        { name = "getWorldRadiusUpdated", static = false },
        { name = "instanceBatchCullFrustumThreaded", static = false },
        { name = "isAttached", static = false },
        { name = "isDebugDisplayEnabled", static = false },
        { name = "isStatic", static = false },
        { name = "isVisible", static = false },
        { name = "removeQueryFlags", static = false },
        { name = "removeVisibilityFlags", static = false },
        { name = "setCastShadows", static = false },
        { name = "setDebugDisplayEnabled", static = false },
        { name = "setDefaultQueryFlags", static = true },
        { name = "setDefaultVisibilityFlags", static = true },
        { name = "setLightMask", static = false },
        { name = "setLocalAabb", static = false },
        { name = "setName", static = false },
        { name = "setQueryFlags", static = false },
        { name = "setRenderQueueGroup", static = false },
        { name = "setRenderQueueGroupAndPriority", static = false },
        { name = "setRenderingDistance", static = false },
        { name = "setRenderingMinPixelSize", static = false },
        { name = "setStatic", static = false },
        { name = "setVisibilityFlags", static = false },
        { name = "setVisible", static = false },
    },
    properties = {
        { name = "mGlobalIndex", readable = true, writable = true },
        { name = "mParentIndex", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/MovableObject/baseline", function(ctx)
    ctx.test("Ogre.MovableObject.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.MovableObject.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.MovableObject.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.MovableObject.mGlobalIndex: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["mGlobalIndex"], { kind = "primitive", name = "number" }, "Ogre.MovableObject.mGlobalIndex")
        end)
    end)

    ctx.test("Ogre.MovableObject.mParentIndex: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["mParentIndex"], { kind = "primitive", name = "number" }, "Ogre.MovableObject.mParentIndex")
        end)
    end)
end, { exclude_from = { "smoke" } })
