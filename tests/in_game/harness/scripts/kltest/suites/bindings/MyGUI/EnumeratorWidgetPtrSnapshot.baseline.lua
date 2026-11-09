-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.EnumeratorWidgetPtrSnapshot: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.EnumeratorWidgetPtrSnapshot",
    short_name = "EnumeratorWidgetPtrSnapshot",
    metatable = "KenshiLua.MyGUI.EnumeratorWidgetPtrSnapshot",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "current", static = false },
        { name = "next", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/EnumeratorWidgetPtrSnapshot/baseline", function(ctx)
    ctx.test("MyGUI.EnumeratorWidgetPtrSnapshot.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.EnumeratorWidgetPtrSnapshot.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.EnumeratorWidgetPtrSnapshot.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
