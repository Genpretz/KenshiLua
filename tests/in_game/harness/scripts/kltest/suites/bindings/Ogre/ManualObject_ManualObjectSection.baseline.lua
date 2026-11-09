-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.ManualObject_ManualObjectSection: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.ManualObject_ManualObjectSection",
    short_name = "ManualObject_ManualObjectSection",
    metatable = "KenshiLua.Ogre.ManualObject_ManualObjectSection",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "get32BitIndices", static = false },
        { name = "getCastsShadows", static = false },
        { name = "getCustomParameter", static = false },
        { name = "getHlmsCasterHash", static = false },
        { name = "getHlmsHash", static = false },
        { name = "getMaterial", static = false },
        { name = "getMaterialGroup", static = false },
        { name = "getMaterialName", static = false },
        { name = "getNumWorldTransforms", static = false },
        { name = "getPolygonModeOverrideable", static = false },
        { name = "getSquaredViewDepth", static = false },
        { name = "getUseIdentityProjection", static = false },
        { name = "getUseIdentityView", static = false },
        { name = "hasCustomParameter", static = false },
        { name = "postRender", static = false },
        { name = "preRender", static = false },
        { name = "removeCustomParameter", static = false },
        { name = "set32BitIndices", static = false },
        { name = "setCustomParameter", static = false },
        { name = "setMaterialName", static = false },
        { name = "setPolygonModeOverrideable", static = false },
        { name = "setUseIdentityProjection", static = false },
        { name = "setUseIdentityView", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/ManualObject_ManualObjectSection/baseline", function(ctx)
    ctx.test("Ogre.ManualObject_ManualObjectSection.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.ManualObject_ManualObjectSection.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.ManualObject_ManualObjectSection.tostring: names the class", function(t)
        t.skip("unreachable: needs a ManualObject with a begun section; covered by hand-written cases")
    end)
end, { exclude_from = { "smoke" } })
