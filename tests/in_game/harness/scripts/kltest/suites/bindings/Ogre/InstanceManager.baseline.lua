-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.InstanceManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.InstanceManager",
    short_name = "InstanceManager",
    metatable = "KenshiLua.Ogre.InstanceManager",
    class_table = nil,
    custom_indexer = false,
    methods = {},
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/InstanceManager/baseline", function(ctx)
    ctx.test("Ogre.InstanceManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.InstanceManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.InstanceManager.tostring: names the class", function(t)
        t.skip("unreachable: the game creates no instance managers the harness can find")
    end)
end, { exclude_from = { "smoke" } })
