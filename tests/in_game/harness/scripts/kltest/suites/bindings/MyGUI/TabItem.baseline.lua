-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.TabItem: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.TabItem",
    short_name = "TabItem",
    metatable = "KenshiLua.MyGUI.TabItem",
    class_table = "MyGUI.TabItem",
    custom_indexer = false,
    methods = {
        { name = "getCaption", static = false },
        { name = "getClassTypeName", static = true },
        { name = "getTypeName", static = false },
        { name = "setButtonWidth", static = false },
        { name = "setCaption", static = false },
    },
    properties = {},
    chain = {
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
            methods = { "bringToFront", "changeWidgetSkin", "clearUserString", "createWidget", "createWidgetReal", "destroy", "findWidget", "getAbsoluteCoord", "getAbsolutePosition", "getAbsoluteRect", "getAlign", "getAlpha", "getCaption", "getChildAt", "getChildCount", "getClientCoord", "getClientWidget", "getCoord", "getCoordReal", "getDepth", "getEnabled", "getEnumerator", "getInheritedEnabled", "getInheritedVisible", "getInheritsAlpha", "getInheritsPick", "getLayerName", "getName", "getNeedKeyFocus", "getNeedMouseFocus", "getParent", "getPointer", "getPosition", "getRealCoord", "getRealPosition", "getRealSize", "getRootWidget", "getSize", "getType", "getUserString", "getVisible", "getWidgetStyle", "isRootWidget", "isUserString", "off", "on", "registerCallback", "setAlign", "setAlpha", "setCaption", "setColour", "setCoord", "setCoordReal", "setDepth", "setEnabled", "setInheritsAlpha", "setInheritsPick", "setMaskPick", "setNeedKeyFocus", "setNeedMouseFocus", "setPointer", "setPosition", "setProperty", "setRealCoord", "setRealPosition", "setRealSize", "setSize", "setUserString", "setVisible", "setWidgetStyle", "upLayerItem" },
            properties = { "alpha", "caption", "enabled", "name", "text", "type", "visible" },
        },
    },
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/TabItem/baseline", function(ctx)
    ctx.test("MyGUI.TabItem.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.TabItem.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.TabItem.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("MyGUI.TabItem.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
