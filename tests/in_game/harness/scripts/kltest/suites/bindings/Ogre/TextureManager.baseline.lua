-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.TextureManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.TextureManager",
    short_name = "TextureManager",
    metatable = "KenshiLua.Ogre.TextureManager",
    class_table = "Ogre.TextureManager",
    custom_indexer = false,
    methods = {
        { name = "create", static = false },
        { name = "createManual", static = false },
        { name = "getByName", static = false },
        { name = "getDefaultNumMipmaps", static = false },
        { name = "getNativeFormat", static = false },
        { name = "getPreferredFloatBitDepth", static = false },
        { name = "getPreferredIntegerBitDepth", static = false },
        { name = "getSingleton", static = true },
        { name = "getSingletonPtr", static = true },
        { name = "isEquivalentFormatSupported", static = false },
        { name = "isFormatSupported", static = false },
        { name = "isHardwareFilteringSupported", static = false },
        { name = "load", static = false },
        { name = "loadImage", static = false },
        { name = "prepare", static = false },
        { name = "setDefaultNumMipmaps", static = false },
        { name = "setPreferredBitDepths", static = false },
        { name = "setPreferredFloatBitDepth", static = false },
        { name = "setPreferredIntegerBitDepth", static = false },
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

runner.register_menu_suite("bindings/Ogre/TextureManager/baseline", function(ctx)
    ctx.test("Ogre.TextureManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.TextureManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.TextureManager.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.TextureManager.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
