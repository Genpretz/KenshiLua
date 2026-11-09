-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.ProgressBar: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.ProgressBar",
    short_name = "ProgressBar",
    metatable = "KenshiLua.MyGUI.ProgressBar",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "getFlowDirection", static = false },
        { name = "getProgressAutoTrack", static = false },
        { name = "getProgressPosition", static = false },
        { name = "getProgressRange", static = false },
        { name = "setFlowDirection", static = false },
        { name = "setProgressAutoTrack", static = false },
        { name = "setProgressPosition", static = false },
        { name = "setProgressRange", static = false },
    },
    properties = {
        { name = "position", readable = true, writable = true },
        { name = "progressPosition", readable = true, writable = true },
        { name = "progressRange", readable = true, writable = true },
        { name = "range", readable = true, writable = true },
    },
    chain = {
        {
            lua_type = "MyGUI.Widget",
            metatable = "KenshiLua.MyGUI.Widget",
            custom_indexer = false,
            methods = { "bringToFront", "changeWidgetSkin", "clearUserString", "createWidget", "createWidgetReal", "destroy", "findWidget", "getAbsoluteCoord", "getAbsolutePosition", "getAbsoluteRect", "getAlign", "getAlpha", "getCaption", "getChildAt", "getChildCount", "getClientCoord", "getClientWidget", "getCoord", "getCoordReal", "getDepth", "getEnabled", "getEnumerator", "getInheritedEnabled", "getInheritedVisible", "getInheritsAlpha", "getInheritsPick", "getLayerName", "getName", "getNeedKeyFocus", "getNeedMouseFocus", "getParent", "getPointer", "getPosition", "getRealCoord", "getRealPosition", "getRealSize", "getRootWidget", "getSize", "getType", "getUserString", "getVisible", "getWidgetStyle", "isRootWidget", "isUserString", "off", "on", "registerCallback", "setAlign", "setAlpha", "setCaption", "setColour", "setCoord", "setCoordReal", "setDepth", "setEnabled", "setInheritsAlpha", "setInheritsPick", "setMaskPick", "setNeedKeyFocus", "setNeedMouseFocus", "setPointer", "setPosition", "setProperty", "setRealCoord", "setRealPosition", "setRealSize", "setSize", "setUserString", "setVisible", "setWidgetStyle", "upLayerItem" },
            properties = { "alpha", "caption", "enabled", "name", "text", "type", "visible" },
        },
    },
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/ProgressBar/baseline", function(ctx)
    ctx.test("MyGUI.ProgressBar.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.ProgressBar.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.ProgressBar.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("MyGUI.ProgressBar.tostring: names the class", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.ProgressBar.position: number or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.ProgressBar.progressPosition: number or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.ProgressBar.progressRange: number or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.ProgressBar.range: number or nil", function(t)
        t.skip("no provider")
    end)
end, { exclude_from = { "smoke" } })
