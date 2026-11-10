-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Timer: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Timer",
    short_name = "Timer",
    metatable = "KenshiLua.Ogre.Timer",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "getMicroseconds", static = false },
        { name = "getMicrosecondsCPU", static = false },
        { name = "getMilliseconds", static = false },
        { name = "getMillisecondsCPU", static = false },
        { name = "reset", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Timer/baseline", function(ctx)
    ctx.test("Ogre.Timer.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Timer.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Timer.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
