-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.PopupMenu: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.PopupMenu",
    short_name = "PopupMenu",
    metatable = "KenshiLua.MyGUI.PopupMenu",
    class_table = nil,
    custom_indexer = false,
    methods = {},
    properties = {},
    chain = {
        {
            lua_type = "MyGUI.MenuControl",
            metatable = "KenshiLua.MyGUI.MenuControl",
            custom_indexer = false,
            methods = { "addItem", "clearItemDataAt", "createItemChildAt", "findItemIndexWith", "getItemAt", "getItemById", "getItemCount", "getItemIdAt", "getItemIndex", "getItemIndexById", "getItemNameAt", "getItemTypeAt", "getPopupAccept", "getPopupMode", "getVerticalAlignment", "insertItemAt", "removeAllItems", "removeItemAt", "setItemChildVisibleAt", "setItemDataAt", "setItemIdAt", "setItemNameAt", "setItemTypeAt", "setPopupAccept", "setPopupMode", "setVerticalAlignment" },
            properties = {},
        },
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
        t.skip("no provider")
    end)
end, { exclude_from = { "smoke" } })
