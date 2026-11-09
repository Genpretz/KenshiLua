-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.LogManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.LogManager",
    short_name = "LogManager",
    metatable = "KenshiLua.Ogre.LogManager",
    class_table = "Ogre.LogManager",
    custom_indexer = false,
    methods = {
        { name = "createLog", static = false },
        { name = "destroyLog", static = false },
        { name = "getDefaultLog", static = false },
        { name = "getLog", static = false },
        { name = "getSingleton", static = true },
        { name = "getSingletonPtr", static = true },
        { name = "logMessage", static = false },
        { name = "setDefaultLog", static = false },
        { name = "setLogDetail", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/LogManager/baseline", function(ctx)
    ctx.test("Ogre.LogManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.LogManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.LogManager.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
