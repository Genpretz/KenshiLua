-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.MaterialManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.MaterialManager",
    short_name = "MaterialManager",
    metatable = "KenshiLua.Ogre.MaterialManager",
    class_table = "Ogre.MaterialManager",
    custom_indexer = false,
    methods = {
        { name = "create", static = false },
        { name = "getActiveScheme", static = false },
        { name = "getByName", static = false },
        { name = "getDefaultAnisotropy", static = false },
        { name = "getDefaultSettings", static = false },
        { name = "getDefaultTextureFiltering", static = false },
        { name = "getSingleton", static = true },
        { name = "getSingletonPtr", static = true },
        { name = "initialise", static = false },
        { name = "setActiveScheme", static = false },
        { name = "setDefaultAnisotropy", static = false },
        { name = "setDefaultTextureFiltering", static = false },
    },
    properties = {},
    chain = {
        {
            lua_type = "Ogre.ResourceManager",
            metatable = "KenshiLua.Ogre.ResourceManager",
            custom_indexer = false,
            methods = { "createResource", "getByHandle", "getLoadingOrder", "getMemoryBudget", "getMemoryUsage", "getResourceByName", "getResourceType", "getVerbose", "load", "prepare", "remove", "removeUnreferencedResources", "resourceExists", "setMemoryBudget", "setVerbose", "unload" },
            properties = {},
        },
    },
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/MaterialManager/baseline", function(ctx)
    ctx.test("Ogre.MaterialManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.MaterialManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.MaterialManager.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.MaterialManager.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
