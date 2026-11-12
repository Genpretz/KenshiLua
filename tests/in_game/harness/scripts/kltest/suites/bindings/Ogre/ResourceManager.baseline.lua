-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.ResourceManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.ResourceManager",
    short_name = "ResourceManager",
    metatable = "KenshiLua.Ogre.ResourceManager",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "createResource", static = false },
        { name = "getByHandle", static = false },
        { name = "getLoadingOrder", static = false },
        { name = "getMemoryBudget", static = false },
        { name = "getMemoryUsage", static = false },
        { name = "getResourceByName", static = false },
        { name = "getResourceType", static = false },
        { name = "getVerbose", static = false },
        { name = "load", static = false },
        { name = "prepare", static = false },
        { name = "remove", static = false },
        { name = "removeUnreferencedResources", static = false },
        { name = "resourceExists", static = false },
        { name = "setMemoryBudget", static = false },
        { name = "setVerbose", static = false },
        { name = "unload", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/ResourceManager/baseline", function(ctx)
    ctx.test("Ogre.ResourceManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.ResourceManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.ResourceManager.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
