-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.ManualObject: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.ManualObject",
    short_name = "ManualObject",
    metatable = "KenshiLua.Ogre.ManualObject",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "begin", static = false },
        { name = "beginUpdate", static = false },
        { name = "clear", static = false },
        { name = "colour", static = false },
        { name = "convertToMesh", static = false },
        { name = "end", static = false },
        { name = "estimateIndexCount", static = false },
        { name = "estimateVertexCount", static = false },
        { name = "getCurrentIndexCount", static = false },
        { name = "getCurrentVertexCount", static = false },
        { name = "getDynamic", static = false },
        { name = "getKeepDeclarationOrder", static = false },
        { name = "getMovableType", static = false },
        { name = "getNumSections", static = false },
        { name = "getSection", static = false },
        { name = "getUseIdentityProjection", static = false },
        { name = "getUseIdentityView", static = false },
        { name = "hasEdgeList", static = false },
        { name = "index", static = false },
        { name = "normal", static = false },
        { name = "position", static = false },
        { name = "quad", static = false },
        { name = "setDynamic", static = false },
        { name = "setKeepDeclarationOrder", static = false },
        { name = "setMaterialName", static = false },
        { name = "setUseIdentityProjection", static = false },
        { name = "setUseIdentityView", static = false },
        { name = "tangent", static = false },
        { name = "textureCoord", static = false },
        { name = "triangle", static = false },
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

runner.register_menu_suite("bindings/Ogre/ManualObject/baseline", function(ctx)
    ctx.test("Ogre.ManualObject.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.ManualObject.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.ManualObject.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.ManualObject.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
