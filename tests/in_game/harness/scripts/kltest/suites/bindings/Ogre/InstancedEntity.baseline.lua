-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.InstancedEntity: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.InstancedEntity",
    short_name = "InstancedEntity",
    metatable = "KenshiLua.Ogre.InstancedEntity",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "getCustomParam", static = false },
        { name = "setCustomParam", static = false },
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

runner.register_menu_suite("bindings/Ogre/InstancedEntity/baseline", function(ctx)
    ctx.test("Ogre.InstancedEntity.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.InstancedEntity.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.InstancedEntity.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.InstancedEntity.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
