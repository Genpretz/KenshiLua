-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.PointerManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.PointerManager",
    short_name = "PointerManager",
    metatable = "KenshiLua.MyGUI.PointerManager",
    class_table = "MyGUI.PointerManager",
    custom_indexer = false,
    methods = {
        { name = "getClassTypeName", static = true },
        { name = "getDefaultPointer", static = false },
        { name = "getInstance", static = true },
        { name = "getInstancePtr", static = true },
        { name = "getLayerName", static = false },
        { name = "isVisible", static = false },
        { name = "resetToDefaultPointer", static = false },
        { name = "setDefaultPointer", static = false },
        { name = "setLayerName", static = false },
        { name = "setPointer", static = false },
        { name = "setVisible", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/PointerManager/baseline", function(ctx)
    ctx.test("MyGUI.PointerManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.PointerManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.PointerManager.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
