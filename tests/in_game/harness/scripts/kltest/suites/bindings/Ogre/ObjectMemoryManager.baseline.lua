-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.ObjectMemoryManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.ObjectMemoryManager",
    short_name = "ObjectMemoryManager",
    metatable = "KenshiLua.Ogre.ObjectMemoryManager",
    class_table = nil,
    custom_indexer = false,
    methods = {},
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/ObjectMemoryManager/baseline", function(ctx)
    ctx.test("Ogre.ObjectMemoryManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.ObjectMemoryManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.ObjectMemoryManager.tostring: names the class", function(t)
        t.skip("unreachable: internal to SceneManager; no bound accessor returns it yet")
    end)
end, { exclude_from = { "smoke" } })
