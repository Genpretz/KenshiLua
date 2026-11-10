-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.SubEntity: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.SubEntity",
    short_name = "SubEntity",
    metatable = "KenshiLua.Ogre.SubEntity",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "getCastsShadows", static = false },
        { name = "getCustomParameter", static = false },
        { name = "getHlmsCasterHash", static = false },
        { name = "getHlmsHash", static = false },
        { name = "getIndexDataEndIndex", static = false },
        { name = "getIndexDataStartIndex", static = false },
        { name = "getMaterial", static = false },
        { name = "getMaterialName", static = false },
        { name = "getNumWorldTransforms", static = false },
        { name = "getParent", static = false },
        { name = "getPolygonModeOverrideable", static = false },
        { name = "getSquaredViewDepth", static = false },
        { name = "getSubMesh", static = false },
        { name = "getUseIdentityProjection", static = false },
        { name = "getUseIdentityView", static = false },
        { name = "hasCustomParameter", static = false },
        { name = "postRender", static = false },
        { name = "preRender", static = false },
        { name = "removeCustomParameter", static = false },
        { name = "resetIndexDataStartEndIndex", static = false },
        { name = "setCustomParameter", static = false },
        { name = "setIndexDataEndIndex", static = false },
        { name = "setIndexDataStartIndex", static = false },
        { name = "setMaterial", static = false },
        { name = "setMaterialName", static = false },
        { name = "setPolygonModeOverrideable", static = false },
        { name = "setUseIdentityProjection", static = false },
        { name = "setUseIdentityView", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_game_suite("bindings/Ogre/SubEntity/baseline", function(ctx)
    ctx.test("Ogre.SubEntity.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.SubEntity.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.SubEntity.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
