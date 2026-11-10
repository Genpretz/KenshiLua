-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.ResourceGroupManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.ResourceGroupManager",
    short_name = "ResourceGroupManager",
    metatable = "KenshiLua.Ogre.ResourceGroupManager",
    class_table = "Ogre.ResourceGroupManager",
    custom_indexer = false,
    methods = {
        { name = "addResourceLocation", static = false },
        { name = "createResourceGroup", static = false },
        { name = "deleteMatchingResources", static = false },
        { name = "deleteResource", static = false },
        { name = "findGroupContainingResource", static = false },
        { name = "getSingleton", static = true },
        { name = "getSingletonPtr", static = true },
        { name = "getWorldResourceGroupName", static = false },
        { name = "initialiseAllResourceGroups", static = false },
        { name = "initialiseResourceGroup", static = false },
        { name = "isResourceGroupInGlobalPool", static = false },
        { name = "isResourceGroupInitialised", static = false },
        { name = "isResourceGroupLoaded", static = false },
        { name = "linkWorldGeometryToResourceGroup", static = false },
        { name = "loadResourceGroup", static = false },
        { name = "prepareResourceGroup", static = false },
        { name = "resourceExists", static = false },
        { name = "resourceExistsInAnyGroup", static = false },
        { name = "resourceGroupExists", static = false },
        { name = "resourceLocationExists", static = false },
        { name = "resourceModifiedTime", static = false },
        { name = "setWorldResourceGroupName", static = false },
        { name = "undeclareResource", static = false },
        { name = "unlinkWorldGeometryFromResourceGroup", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/ResourceGroupManager/baseline", function(ctx)
    ctx.test("Ogre.ResourceGroupManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.ResourceGroupManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.ResourceGroupManager.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
