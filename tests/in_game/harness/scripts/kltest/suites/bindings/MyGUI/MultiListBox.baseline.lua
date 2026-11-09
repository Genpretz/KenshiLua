-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.MultiListBox: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.MultiListBox",
    short_name = "MultiListBox",
    metatable = "KenshiLua.MyGUI.MultiListBox",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "addColumn", static = false },
        { name = "addItem", static = false },
        { name = "clearIndexSelected", static = false },
        { name = "findSubItemWith", static = false },
        { name = "getColumnCount", static = false },
        { name = "getColumnNameAt", static = false },
        { name = "getColumnWidthAt", static = false },
        { name = "getIndexSelected", static = false },
        { name = "getItemCount", static = false },
        { name = "getItemNameAt", static = false },
        { name = "getSubItemNameAt", static = false },
        { name = "insertColumnAt", static = false },
        { name = "insertItemAt", static = false },
        { name = "removeAllColumns", static = false },
        { name = "removeAllItems", static = false },
        { name = "removeColumnAt", static = false },
        { name = "removeItemAt", static = false },
        { name = "setColumnNameAt", static = false },
        { name = "setColumnWidthAt", static = false },
        { name = "setIndexSelected", static = false },
        { name = "setItemNameAt", static = false },
        { name = "setSubItemNameAt", static = false },
        { name = "swapItemsAt", static = false },
    },
    properties = {
        { name = "columnCount", readable = true, writable = false },
        { name = "count", readable = true, writable = false },
        { name = "indexSelected", readable = true, writable = true },
        { name = "itemCount", readable = true, writable = false },
        { name = "selectedIndex", readable = true, writable = true },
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

runner.register_menu_suite("bindings/MyGUI/MultiListBox/baseline", function(ctx)
    ctx.test("MyGUI.MultiListBox.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.MultiListBox.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.MultiListBox.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("MyGUI.MultiListBox.tostring: names the class", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.MultiListBox.columnCount: number or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.MultiListBox.count: number or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.MultiListBox.indexSelected: number or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.MultiListBox.itemCount: number or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.MultiListBox.selectedIndex: number or nil", function(t)
        t.skip("no provider")
    end)
end, { exclude_from = { "smoke" } })
