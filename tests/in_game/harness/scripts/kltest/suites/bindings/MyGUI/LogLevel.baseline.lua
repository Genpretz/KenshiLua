-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.LogLevel: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.LogLevel",
    short_name = "LogLevel",
    metatable = "",
    class_table = "MyGUI.LogLevel",
    custom_indexer = false,
    methods = {
        { name = "getValue", static = false },
        { name = "parse", static = true },
        { name = "print", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/LogLevel/baseline", function(ctx)
    ctx.test("MyGUI.LogLevel.functions: every bound function resolves on the table", function(t)
        baseline.expect_functions(t, class)
    end)
end, { exclude_from = { "smoke" } })
