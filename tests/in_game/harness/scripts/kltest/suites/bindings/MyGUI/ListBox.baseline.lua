-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.ListBox: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.ListBox",
    short_name = "ListBox",
    metatable = "KenshiLua.MyGUI.ListBox",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "addItem", static = false },
        { name = "beginToItemAt", static = false },
        { name = "beginToItemFirst", static = false },
        { name = "beginToItemLast", static = false },
        { name = "beginToItemSelected", static = false },
        { name = "clearIndexSelected", static = false },
        { name = "findItemIndexWith", static = false },
        { name = "getIndexSelected", static = false },
        { name = "getItemCount", static = false },
        { name = "getItemNameAt", static = false },
        { name = "getOptimalHeight", static = false },
        { name = "getWidgetByIndex", static = false },
        { name = "insertItemAt", static = false },
        { name = "isItemSelectedVisible", static = false },
        { name = "isItemVisibleAt", static = false },
        { name = "removeAllItems", static = false },
        { name = "removeItemAt", static = false },
        { name = "setIndexSelected", static = false },
        { name = "setItemNameAt", static = false },
        { name = "setScrollPosition", static = false },
        { name = "setScrollVisible", static = false },
        { name = "swapItemsAt", static = false },
    },
    properties = {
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

runner.register_menu_suite("bindings/MyGUI/ListBox/baseline", function(ctx)
    ctx.test("MyGUI.ListBox.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.ListBox.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.ListBox.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("MyGUI.ListBox.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("MyGUI.ListBox.count: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["count"], { kind = "primitive", name = "number" }, "MyGUI.ListBox.count")
        end)
    end)

    ctx.test("MyGUI.ListBox.indexSelected: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["indexSelected"], { kind = "primitive", name = "number" }, "MyGUI.ListBox.indexSelected")
        end)
    end)

    ctx.test("MyGUI.ListBox.itemCount: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["itemCount"], { kind = "primitive", name = "number" }, "MyGUI.ListBox.itemCount")
        end)
    end)

    ctx.test("MyGUI.ListBox.selectedIndex: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["selectedIndex"], { kind = "primitive", name = "number" }, "MyGUI.ListBox.selectedIndex")
        end)
    end)
end, { exclude_from = { "smoke" } })
