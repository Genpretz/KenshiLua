-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.Align: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.Align",
    short_name = "Align",
    metatable = "",
    class_table = "MyGUI.Align",
    custom_indexer = false,
    methods = {
        { name = "getValue", static = false },
        { name = "isBottom", static = false },
        { name = "isCenter", static = false },
        { name = "isDefault", static = false },
        { name = "isHCenter", static = false },
        { name = "isHStretch", static = false },
        { name = "isLeft", static = false },
        { name = "isRight", static = false },
        { name = "isStretch", static = false },
        { name = "isTop", static = false },
        { name = "isVCenter", static = false },
        { name = "isVStretch", static = false },
        { name = "parse", static = true },
        { name = "print", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/Align/baseline", function(ctx)
    ctx.test("MyGUI.Align.functions: every bound function resolves on the table", function(t)
        baseline.expect_functions(t, class)
    end)
end, { exclude_from = { "smoke" } })
