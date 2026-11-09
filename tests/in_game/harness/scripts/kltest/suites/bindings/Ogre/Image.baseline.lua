-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Image: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Image",
    short_name = "Image",
    metatable = "KenshiLua.Ogre.Image",
    class_table = nil,
    custom_indexer = false,
    methods = {},
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Image/baseline", function(ctx)
    ctx.test("Ogre.Image.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Image.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Image.tostring: names the class", function(t)
        t.skip("unreachable: needs an image load (tier 3)")
    end)
end, { exclude_from = { "smoke" } })
