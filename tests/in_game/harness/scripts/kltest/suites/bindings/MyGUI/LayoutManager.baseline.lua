-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.LayoutManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.LayoutManager",
    short_name = "LayoutManager",
    metatable = "KenshiLua.MyGUI.LayoutManager",
    class_table = "MyGUI.LayoutManager",
    custom_indexer = false,
    methods = {
        { name = "getClassTypeName", static = true },
        { name = "getCurrentLayout", static = false },
        { name = "getInstance", static = true },
        { name = "getInstancePtr", static = true },
        { name = "isExist", static = false },
        { name = "loadLayout", static = false },
        { name = "unloadLayout", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/LayoutManager/baseline", function(ctx)
    ctx.test("MyGUI.LayoutManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.LayoutManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.LayoutManager.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
