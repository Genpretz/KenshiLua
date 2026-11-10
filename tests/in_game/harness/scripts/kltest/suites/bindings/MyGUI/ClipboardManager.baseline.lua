-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.ClipboardManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.ClipboardManager",
    short_name = "ClipboardManager",
    metatable = "KenshiLua.MyGUI.ClipboardManager",
    class_table = "MyGUI.ClipboardManager",
    custom_indexer = false,
    methods = {
        { name = "clearClipboardData", static = false },
        { name = "getClassTypeName", static = true },
        { name = "getClipboardData", static = false },
        { name = "getInstance", static = true },
        { name = "getInstancePtr", static = true },
        { name = "setClipboardData", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/ClipboardManager/baseline", function(ctx)
    ctx.test("MyGUI.ClipboardManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.ClipboardManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.ClipboardManager.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
