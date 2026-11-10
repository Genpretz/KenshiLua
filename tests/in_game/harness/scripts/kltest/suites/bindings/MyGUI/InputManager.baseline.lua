-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.InputManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.InputManager",
    short_name = "InputManager",
    metatable = "KenshiLua.MyGUI.InputManager",
    class_table = "MyGUI.InputManager",
    custom_indexer = false,
    methods = {
        { name = "addWidgetModal", static = false },
        { name = "getClassTypeName", static = true },
        { name = "getInstance", static = true },
        { name = "getInstancePtr", static = true },
        { name = "getKeyFocusWidget", static = false },
        { name = "getLastPressedPosition", static = false },
        { name = "getMouseFocusWidget", static = false },
        { name = "getMousePosition", static = false },
        { name = "getMousePositionByLayer", static = false },
        { name = "injectKeyPress", static = false },
        { name = "injectKeyRelease", static = false },
        { name = "injectMouseMove", static = false },
        { name = "injectMousePress", static = false },
        { name = "injectMouseRelease", static = false },
        { name = "isCaptureMouse", static = false },
        { name = "isControlPressed", static = false },
        { name = "isFocusKey", static = false },
        { name = "isFocusMouse", static = false },
        { name = "isModalAny", static = false },
        { name = "isShiftPressed", static = false },
        { name = "removeWidgetModal", static = false },
        { name = "resetKeyFocusWidget", static = false },
        { name = "resetMouseCaptureWidget", static = false },
        { name = "setKeyFocusWidget", static = false },
        { name = "unlinkWidget", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/InputManager/baseline", function(ctx)
    ctx.test("MyGUI.InputManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.InputManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.InputManager.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
