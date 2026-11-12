-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.MeshManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.MeshManager",
    short_name = "MeshManager",
    metatable = "KenshiLua.Ogre.MeshManager",
    class_table = "Ogre.MeshManager",
    custom_indexer = false,
    methods = {
        { name = "create", static = false },
        { name = "createCurvedIllusionPlane", static = false },
        { name = "createCurvedPlane", static = false },
        { name = "createManual", static = false },
        { name = "createPlane", static = false },
        { name = "getBoundsPaddingFactor", static = false },
        { name = "getByName", static = false },
        { name = "getPrepareAllMeshesForShadowVolumes", static = false },
        { name = "getSingleton", static = true },
        { name = "getSingletonPtr", static = true },
        { name = "load", static = false },
        { name = "loadResource", static = false },
        { name = "prepare", static = false },
        { name = "prepareResource", static = false },
        { name = "setBoundsPaddingFactor", static = false },
        { name = "setPrepareAllMeshesForShadowVolumes", static = false },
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

runner.register_menu_suite("bindings/Ogre/MeshManager/baseline", function(ctx)
    ctx.test("Ogre.MeshManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.MeshManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.MeshManager.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.MeshManager.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
