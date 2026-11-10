-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Resource: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Resource",
    short_name = "Resource",
    metatable = "KenshiLua.Ogre.Resource",
    class_table = "Ogre.Resource",
    custom_indexer = false,
    methods = {
        { name = "calculateSize", static = false },
        { name = "changeGroupOwnership", static = false },
        { name = "cleanupDictionary", static = true },
        { name = "escalateLoading", static = false },
        { name = "getCreator", static = false },
        { name = "getGroup", static = false },
        { name = "getHandle", static = false },
        { name = "getLoadingState", static = false },
        { name = "getName", static = false },
        { name = "getOrigin", static = false },
        { name = "getParameter", static = false },
        { name = "getSize", static = false },
        { name = "getStateCount", static = false },
        { name = "isBackgroundLoaded", static = false },
        { name = "isLoaded", static = false },
        { name = "isLoading", static = false },
        { name = "isManuallyLoaded", static = false },
        { name = "isPrepared", static = false },
        { name = "isReloadable", static = false },
        { name = "load", static = false },
        { name = "prepare", static = false },
        { name = "reload", static = false },
        { name = "setBackgroundLoaded", static = false },
        { name = "setManuallyLoaded", static = false },
        { name = "setParameter", static = false },
        { name = "setToLoaded", static = false },
        { name = "touch", static = false },
        { name = "unload", static = false },
    },
    properties = {},
    chain = {},
    enums = {
        {
            name = "Ogre.Resource.LoadingState",
            constants = {
                { "LOADSTATE_UNLOADED", 0 },
                { "LOADSTATE_LOADING", 1 },
                { "LOADSTATE_LOADED", 2 },
                { "LOADSTATE_UNLOADING", 3 },
                { "LOADSTATE_PREPARED", 4 },
                { "LOADSTATE_PREPARING", 5 },
            },
        },
    },
}

runner.register_game_suite("bindings/Ogre/Resource/baseline", function(ctx)
    ctx.test("Ogre.Resource.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Resource.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Resource.enums: values match the headers", function(t)
        baseline.expect_enum(t, class)
    end)

    ctx.test("Ogre.Resource.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
