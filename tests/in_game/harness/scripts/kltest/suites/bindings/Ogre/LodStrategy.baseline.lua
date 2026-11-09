-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.LodStrategy: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.LodStrategy",
    short_name = "LodStrategy",
    metatable = "KenshiLua.Ogre.LodStrategy",
    class_table = nil,
    custom_indexer = false,
    methods = {},
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/LodStrategy/baseline", function(ctx)
    ctx.test("Ogre.LodStrategy.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.LodStrategy.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.LodStrategy.tostring: names the class", function(t)
        t.skip("unreachable: needs LodStrategyManager (tier 3)")
    end)
end, { exclude_from = { "smoke" } })
