-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.MenuControl: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.MenuControl",
    short_name = "MenuControl",
    metatable = "KenshiLua.MyGUI.MenuControl",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "addItem", static = false },
        { name = "clearItemDataAt", static = false },
        { name = "createItemChildAt", static = false },
        { name = "findItemIndexWith", static = false },
        { name = "getItemAt", static = false },
        { name = "getItemById", static = false },
        { name = "getItemCount", static = false },
        { name = "getItemIdAt", static = false },
        { name = "getItemIndex", static = false },
        { name = "getItemIndexById", static = false },
        { name = "getItemNameAt", static = false },
        { name = "getItemTypeAt", static = false },
        { name = "getPopupAccept", static = false },
        { name = "getPopupMode", static = false },
        { name = "getVerticalAlignment", static = false },
        { name = "insertItemAt", static = false },
        { name = "removeAllItems", static = false },
        { name = "removeItemAt", static = false },
        { name = "setItemChildVisibleAt", static = false },
        { name = "setItemDataAt", static = false },
        { name = "setItemIdAt", static = false },
        { name = "setItemNameAt", static = false },
        { name = "setItemTypeAt", static = false },
        { name = "setPopupAccept", static = false },
        { name = "setPopupMode", static = false },
        { name = "setVerticalAlignment", static = false },
    },
    properties = {},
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
        t.skip("no provider")
    end)
end, { exclude_from = { "smoke" } })
