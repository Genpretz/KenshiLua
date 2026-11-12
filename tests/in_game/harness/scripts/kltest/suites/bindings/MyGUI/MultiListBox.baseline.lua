-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.MultiListBox: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.MultiListBox",
    short_name = "MultiListBox",
    metatable = "KenshiLua.MyGUI.MultiListBox",
    class_table = "MyGUI.MultiListBox",
    custom_indexer = false,
    methods = {
        { name = "addColumn", static = false },
        { name = "addItem", static = false },
        { name = "clearColumnDataAt", static = false },
        { name = "clearIndexSelected", static = false },
        { name = "clearItemDataAt", static = false },
        { name = "clearSubItemDataAt", static = false },
        { name = "findSubItemWith", static = false },
        { name = "getClassTypeName", static = true },
        { name = "getColumnCount", static = false },
        { name = "getColumnNameAt", static = false },
        { name = "getColumnWidthAt", static = false },
        { name = "getIndexSelected", static = false },
        { name = "getItemCount", static = false },
        { name = "getItemNameAt", static = false },
        { name = "getSubItemNameAt", static = false },
        { name = "getTypeName", static = false },
        { name = "insertColumnAt", static = false },
        { name = "insertItemAt", static = false },
        { name = "removeAllColumns", static = false },
        { name = "removeAllItems", static = false },
        { name = "removeColumnAt", static = false },
        { name = "removeItemAt", static = false },
        { name = "setColumnNameAt", static = false },
        { name = "setColumnResizingPolicyAt", static = false },
        { name = "setColumnWidthAt", static = false },
        { name = "setCoord", static = false },
        { name = "setIndexSelected", static = false },
        { name = "setItemNameAt", static = false },
        { name = "setPosition", static = false },
        { name = "setSize", static = false },
        { name = "setSubItemNameAt", static = false },
        { name = "sortByColumn", static = false },
        { name = "swapColumnsAt", static = false },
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
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
