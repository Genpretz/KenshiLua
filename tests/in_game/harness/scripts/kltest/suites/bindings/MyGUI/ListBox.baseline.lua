-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.ListBox: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.ListBox",
    short_name = "ListBox",
    metatable = "KenshiLua.MyGUI.ListBox",
    class_table = "MyGUI.ListBox",
    custom_indexer = false,
    methods = {
        { name = "addItem", static = false },
        { name = "beginToItemAt", static = false },
        { name = "beginToItemFirst", static = false },
        { name = "beginToItemLast", static = false },
        { name = "beginToItemSelected", static = false },
        { name = "clearIndexSelected", static = false },
        { name = "clearItemDataAt", static = false },
        { name = "findItemIndexWith", static = false },
        { name = "getClassTypeName", static = true },
        { name = "getIndexSelected", static = false },
        { name = "getItemCount", static = false },
        { name = "getItemNameAt", static = false },
        { name = "getOptimalHeight", static = false },
        { name = "getTypeName", static = false },
        { name = "getWidgetByIndex", static = false },
        { name = "insertItemAt", static = false },
        { name = "isItemSelectedVisible", static = false },
        { name = "isItemVisibleAt", static = false },
        { name = "removeAllItems", static = false },
        { name = "removeItemAt", static = false },
        { name = "setActivateOnClick", static = false },
        { name = "setCoord", static = false },
        { name = "setIndexSelected", static = false },
        { name = "setItemNameAt", static = false },
        { name = "setPosition", static = false },
        { name = "setScrollPosition", static = false },
        { name = "setScrollVisible", static = false },
        { name = "setSize", static = false },
        { name = "swapItemsAt", static = false },
    },
    properties = {},
    chain = {
        {
            lua_type = "MyGUI.Widget",
            metatable = "KenshiLua.MyGUI.Widget",
            custom_indexer = false,
            methods = { "attachToWidget", "changeWidgetSkin", "clearUserString", "clearUserStrings", "createWidgetRealT", "createWidgetT", "detachFromLayer", "detachFromWidget", "findWidget", "getAbsoluteCoord", "getAbsoluteLeft", "getAbsolutePosition", "getAbsoluteRect", "getAbsoluteTop", "getAlign", "getAlpha", "getBottom", "getChildAt", "getChildCount", "getClientCoord", "getClientWidget", "getCoord", "getDepth", "getEnabled", "getEnumerator", "getHeight", "getInheritedEnabled", "getInheritedVisible", "getInheritsAlpha", "getInheritsPick", "getLayer", "getLeft", "getName", "getNeedKeyFocus", "getNeedMouseFocus", "getNeedToolTip", "getParent", "getParentSize", "getPointer", "getPosition", "getRight", "getRootKeyFocus", "getRootMouseFocus", "getSize", "getTop", "getTypeName", "getUserString", "getVisible", "getWidgetStyle", "getWidth", "isMaskPickInside", "isRootWidget", "isUserString", "off", "on", "registerCallback", "removeAllRenderItems", "restoreLayerItem", "saveLayerItem", "setAlign", "setAlpha", "setColour", "setCoord", "setDepth", "setEnabled", "setEnabledSilent", "setInheritsAlpha", "setInheritsPick", "setMaskPick", "setNeedKeyFocus", "setNeedMouseFocus", "setNeedToolTip", "setPointer", "setPosition", "setProperty", "setRealCoord", "setRealPosition", "setRealSize", "setSize", "setUserString", "setVisible", "setWidgetStyle", "upLayerItem" },
            properties = {},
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
end, { exclude_from = { "smoke" } })
