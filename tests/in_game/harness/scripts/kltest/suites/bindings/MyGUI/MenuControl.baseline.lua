-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.MenuControl: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.MenuControl",
    short_name = "MenuControl",
    metatable = "KenshiLua.MyGUI.MenuControl",
    class_table = "MyGUI.MenuControl",
    custom_indexer = false,
    methods = {
        { name = "addItem", static = false },
        { name = "clearItemData", static = false },
        { name = "clearItemDataAt", static = false },
        { name = "createItemChild", static = false },
        { name = "createItemChildAt", static = false },
        { name = "findItemById", static = false },
        { name = "findItemIndex", static = false },
        { name = "findItemIndexWith", static = false },
        { name = "findItemWith", static = false },
        { name = "getClassTypeName", static = true },
        { name = "getItemAt", static = false },
        { name = "getItemById", static = false },
        { name = "getItemChild", static = false },
        { name = "getItemChildAt", static = false },
        { name = "getItemCount", static = false },
        { name = "getItemId", static = false },
        { name = "getItemIdAt", static = false },
        { name = "getItemIndex", static = false },
        { name = "getItemIndexById", static = false },
        { name = "getItemName", static = false },
        { name = "getItemNameAt", static = false },
        { name = "getItemType", static = false },
        { name = "getItemTypeAt", static = false },
        { name = "getMenuItemParent", static = false },
        { name = "getPopupAccept", static = false },
        { name = "getTypeName", static = false },
        { name = "getVerticalAlignment", static = false },
        { name = "insertItem", static = false },
        { name = "insertItemAt", static = false },
        { name = "removeAllItems", static = false },
        { name = "removeItem", static = false },
        { name = "removeItemAt", static = false },
        { name = "removeItemChild", static = false },
        { name = "removeItemChildAt", static = false },
        { name = "setItemChildVisible", static = false },
        { name = "setItemChildVisibleAt", static = false },
        { name = "setItemId", static = false },
        { name = "setItemIdAt", static = false },
        { name = "setItemName", static = false },
        { name = "setItemNameAt", static = false },
        { name = "setItemType", static = false },
        { name = "setItemTypeAt", static = false },
        { name = "setPopupAccept", static = false },
        { name = "setVerticalAlignment", static = false },
        { name = "setVisible", static = false },
        { name = "setVisibleSmooth", static = false },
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

runner.register_menu_suite("bindings/MyGUI/MenuControl/baseline", function(ctx)
    ctx.test("MyGUI.MenuControl.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.MenuControl.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.MenuControl.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("MyGUI.MenuControl.tostring: names the class", function(t)
        t.skip("unreachable: Kenshi ships no MenuBar or PopupMenu skin, and MyGUI's menus need one to create their items")
    end)
end, { exclude_from = { "smoke" } })
