-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Log: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Log",
    short_name = "Log",
    metatable = "KenshiLua.Ogre.Log",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "getLogDetail", static = false },
        { name = "getName", static = false },
        { name = "isDebugOutputEnabled", static = false },
        { name = "isFileOutputSuppressed", static = false },
        { name = "isTimeStampEnabled", static = false },
        { name = "logMessage", static = false },
        { name = "setDebugOutputEnabled", static = false },
        { name = "setLogDetail", static = false },
        { name = "setTimeStampEnabled", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Log/baseline", function(ctx)
    ctx.test("Ogre.Log.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Log.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Log.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
