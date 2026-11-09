-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.MenuItem: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.MenuItem",
    short_name = "MenuItem",
    metatable = "KenshiLua.MyGUI.MenuItem",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "clearItemData", static = false },
        { name = "createItemChild", static = false },
        { name = "getItemChecked", static = false },
        { name = "getItemChild", static = false },
        { name = "getItemId", static = false },
        { name = "getItemIndex", static = false },
        { name = "getItemName", static = false },
        { name = "getItemType", static = false },
        { name = "removeItemChild", static = false },
        { name = "setItemChecked", static = false },
        { name = "setItemChildVisible", static = false },
        { name = "setItemData", static = false },
        { name = "setItemId", static = false },
        { name = "setItemName", static = false },
        { name = "setItemType", static = false },
    },
    properties = {
        { name = "checked", readable = true, writable = true },
        { name = "itemId", readable = true, writable = true },
        { name = "itemName", readable = true, writable = true },
    },
    chain = {
        {
            lua_type = "MyGUI.Button",
            metatable = "KenshiLua.MyGUI.Button",
            custom_indexer = false,
            methods = { "getModeImage", "getStateSelected", "setImageResource", "setModeImage", "setStateSelected" },
            properties = { "selected", "stateSelected" },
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

runner.register_menu_suite("bindings/MyGUI/MenuItem/baseline", function(ctx)
    ctx.test("MyGUI.MenuItem.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.MenuItem.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.MenuItem.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("MyGUI.MenuItem.tostring: names the class", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.MenuItem.checked: boolean or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.MenuItem.itemId: string or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.MenuItem.itemName: string or nil", function(t)
        t.skip("no provider")
    end)
end, { exclude_from = { "smoke" } })
