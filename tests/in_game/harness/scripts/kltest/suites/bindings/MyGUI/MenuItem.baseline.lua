-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.MenuItem: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.MenuItem",
    short_name = "MenuItem",
    metatable = "KenshiLua.MyGUI.MenuItem",
    class_table = "MyGUI.MenuItem",
    custom_indexer = false,
    methods = {
        { name = "createItemChild", static = false },
        { name = "getClassTypeName", static = true },
        { name = "getItemChecked", static = false },
        { name = "getItemChild", static = false },
        { name = "getItemId", static = false },
        { name = "getItemIndex", static = false },
        { name = "getItemName", static = false },
        { name = "getItemType", static = false },
        { name = "getMenuCtrlParent", static = false },
        { name = "getTypeName", static = false },
        { name = "removeItem", static = false },
        { name = "setCaption", static = false },
        { name = "setFontHeight", static = false },
        { name = "setFontName", static = false },
        { name = "setItemChecked", static = false },
        { name = "setItemChildVisible", static = false },
        { name = "setItemId", static = false },
        { name = "setItemName", static = false },
        { name = "setItemType", static = false },
    },
    properties = {},
    chain = {
        {
            lua_type = "MyGUI.Button",
            metatable = "KenshiLua.MyGUI.Button",
            custom_indexer = false,
            methods = { "getModeImage", "getStateSelected", "getTypeName", "setImageGroup", "setImageName", "setImageResource", "setModeImage", "setStateSelected" },
            properties = {},
        },
        {
            lua_type = "MyGUI.TextBox",
            metatable = "KenshiLua.MyGUI.TextBox",
            custom_indexer = false,
            methods = { "getCaption", "getFontHeight", "getFontName", "getTextAlign", "getTextColour", "getTextRegion", "getTextShadow", "getTextShadowColour", "getTextSize", "getTypeName", "setCaption", "setCaptionWithReplacing", "setFontHeight", "setFontName", "setTextAlign", "setTextColour", "setTextShadow", "setTextShadowColour" },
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
        t.skip("unreachable: Kenshi ships no MenuBar or PopupMenu skin, and MyGUI's menus need one to create their items")
    end)
end, { exclude_from = { "smoke" } })
