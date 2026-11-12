-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.PopupMenu: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.PopupMenu",
    short_name = "PopupMenu",
    metatable = "KenshiLua.MyGUI.PopupMenu",
    class_table = "MyGUI.PopupMenu",
    custom_indexer = false,
    methods = {
        { name = "getClassTypeName", static = true },
        { name = "getTypeName", static = false },
    },
    properties = {},
    chain = {
        {
            lua_type = "MyGUI.MenuControl",
            metatable = "KenshiLua.MyGUI.MenuControl",
            custom_indexer = false,
            methods = { "addItem", "clearItemData", "clearItemDataAt", "createItemChild", "createItemChildAt", "findItemById", "findItemIndex", "findItemIndexWith", "findItemWith", "getItemAt", "getItemById", "getItemChild", "getItemChildAt", "getItemCount", "getItemId", "getItemIdAt", "getItemIndex", "getItemIndexById", "getItemName", "getItemNameAt", "getItemType", "getItemTypeAt", "getMenuItemParent", "getPopupAccept", "getTypeName", "getVerticalAlignment", "insertItem", "insertItemAt", "removeAllItems", "removeItem", "removeItemAt", "removeItemChild", "removeItemChildAt", "setItemChildVisible", "setItemChildVisibleAt", "setItemId", "setItemIdAt", "setItemName", "setItemNameAt", "setItemType", "setItemTypeAt", "setPopupAccept", "setVerticalAlignment", "setVisible", "setVisibleSmooth" },
            properties = {},
        },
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

runner.register_menu_suite("bindings/MyGUI/PopupMenu/baseline", function(ctx)
    ctx.test("MyGUI.PopupMenu.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.PopupMenu.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.PopupMenu.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("MyGUI.PopupMenu.tostring: names the class", function(t)
        t.skip("unreachable: Kenshi ships no MenuBar or PopupMenu skin, and MyGUI's menus need one to create their items")
    end)
end, { exclude_from = { "smoke" } })
