-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.ScrollBar: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.ScrollBar",
    short_name = "ScrollBar",
    metatable = "KenshiLua.MyGUI.ScrollBar",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "getLineSize", static = false },
        { name = "getMinTrackSize", static = false },
        { name = "getMoveToClick", static = false },
        { name = "getRepeatEnabled", static = false },
        { name = "getScrollPage", static = false },
        { name = "getScrollPosition", static = false },
        { name = "getScrollRange", static = false },
        { name = "getScrollViewPage", static = false },
        { name = "getScrollWheelPage", static = false },
        { name = "getTrackSize", static = false },
        { name = "getVerticalAlignment", static = false },
        { name = "setMinTrackSize", static = false },
        { name = "setMoveToClick", static = false },
        { name = "setRepeatEnabled", static = false },
        { name = "setScrollPage", static = false },
        { name = "setScrollPosition", static = false },
        { name = "setScrollRange", static = false },
        { name = "setScrollViewPage", static = false },
        { name = "setScrollWheelPage", static = false },
        { name = "setTrackSize", static = false },
        { name = "setVerticalAlignment", static = false },
    },
    properties = {
        { name = "position", readable = true, writable = true },
        { name = "range", readable = true, writable = true },
        { name = "scrollPosition", readable = true, writable = true },
        { name = "scrollRange", readable = true, writable = true },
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

runner.register_menu_suite("bindings/MyGUI/ScrollBar/baseline", function(ctx)
    ctx.test("MyGUI.ScrollBar.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.ScrollBar.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.ScrollBar.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("MyGUI.ScrollBar.tostring: names the class", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.ScrollBar.position: number or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.ScrollBar.range: number or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.ScrollBar.scrollPosition: number or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.ScrollBar.scrollRange: number or nil", function(t)
        t.skip("no provider")
    end)
end, { exclude_from = { "smoke" } })
