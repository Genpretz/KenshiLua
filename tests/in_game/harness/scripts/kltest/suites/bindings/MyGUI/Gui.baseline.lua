-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.Gui: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.Gui",
    short_name = "Gui",
    metatable = "KenshiLua.MyGUI.Gui",
    class_table = "MyGUI.Gui",
    custom_indexer = false,
    methods = {
        { name = "createWidgetRealT", static = false },
        { name = "createWidgetT", static = false },
        { name = "destroyChildWidget", static = false },
        { name = "destroyWidget", static = false },
        { name = "destroyWidgets", static = false },
        { name = "findWidgetT", static = false },
        { name = "getClassTypeName", static = true },
        { name = "getEnumerator", static = false },
        { name = "getInstance", static = true },
        { name = "getInstancePtr", static = true },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/Gui/baseline", function(ctx)
    ctx.test("MyGUI.Gui.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.Gui.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.Gui.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
