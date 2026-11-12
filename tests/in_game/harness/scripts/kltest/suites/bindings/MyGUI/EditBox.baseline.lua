-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.EditBox: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.EditBox",
    short_name = "EditBox",
    metatable = "KenshiLua.MyGUI.EditBox",
    class_table = "MyGUI.EditBox",
    custom_indexer = false,
    methods = {
        { name = "addText", static = false },
        { name = "deleteTextSelection", static = false },
        { name = "eraseText", static = false },
        { name = "getCaption", static = false },
        { name = "getClassTypeName", static = true },
        { name = "getEditMultiLine", static = false },
        { name = "getEditPassword", static = false },
        { name = "getEditReadOnly", static = false },
        { name = "getEditStatic", static = false },
        { name = "getEditWordWrap", static = false },
        { name = "getHScrollPosition", static = false },
        { name = "getHScrollRange", static = false },
        { name = "getInvertSelected", static = false },
        { name = "getMaxTextLength", static = false },
        { name = "getOnlyText", static = false },
        { name = "getOverflowToTheLeft", static = false },
        { name = "getPasswordChar", static = false },
        { name = "getTabPrinting", static = false },
        { name = "getTextCursor", static = false },
        { name = "getTextInterval", static = false },
        { name = "getTextLength", static = false },
        { name = "getTextRegion", static = false },
        { name = "getTextSelection", static = false },
        { name = "getTextSelectionEnd", static = false },
        { name = "getTextSelectionLength", static = false },
        { name = "getTextSelectionStart", static = false },
        { name = "getTextSize", static = false },
        { name = "getTypeName", static = false },
        { name = "getVScrollPosition", static = false },
        { name = "getVScrollRange", static = false },
        { name = "insertText", static = false },
        { name = "isTextSelection", static = false },
        { name = "isVisibleHScroll", static = false },
        { name = "isVisibleVScroll", static = false },
        { name = "setCaption", static = false },
        { name = "setCoord", static = false },
        { name = "setEditMultiLine", static = false },
        { name = "setEditPassword", static = false },
        { name = "setEditReadOnly", static = false },
        { name = "setEditStatic", static = false },
        { name = "setEditWordWrap", static = false },
        { name = "setFontHeight", static = false },
        { name = "setFontName", static = false },
        { name = "setHScrollPosition", static = false },
        { name = "setInvertSelected", static = false },
        { name = "setMaxTextLength", static = false },
        { name = "setOnlyText", static = false },
        { name = "setOverflowToTheLeft", static = false },
        { name = "setPasswordChar", static = false },
        { name = "setPosition", static = false },
        { name = "setSize", static = false },
        { name = "setTabPrinting", static = false },
        { name = "setTextAlign", static = false },
        { name = "setTextColour", static = false },
        { name = "setTextCursor", static = false },
        { name = "setTextIntervalColour", static = false },
        { name = "setTextSelection", static = false },
        { name = "setTextSelectionColour", static = false },
        { name = "setTextShadow", static = false },
        { name = "setTextShadowColour", static = false },
        { name = "setVScrollPosition", static = false },
        { name = "setVisibleHScroll", static = false },
        { name = "setVisibleVScroll", static = false },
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
            methods = { "attachToWidget", "changeWidgetSkin", "clearUserString", "clearUserStrings", "createWidgetRealT", "createWidgetT", "detachFromLayer", "detachFromWidget", "findWidget", "getAbsoluteCoord", "getAbsoluteLeft", "getAbsolutePosition", "getAbsoluteRect", "getAbsoluteTop", "getAlign", "getAlpha", "getBottom", "getChildAt", "getChildCount", "getClientCoord", "getClientWidget", "getCoord", "getDepth", "getEnabled", "getEnumerator", "getHeight", "getInheritedEnabled", "getInheritedVisible", "getInheritsAlpha", "getInheritsPick", "getLayer", "getLeft", "getName", "getNeedKeyFocus", "getNeedMouseFocus", "getNeedToolTip", "getParent", "getParentSize", "getPointer", "getPosition", "getRight", "getRootKeyFocus", "getRootMouseFocus", "getSize", "getTop", "getTypeName", "getUserString", "getVisible", "getWidgetStyle", "getWidth", "isMaskPickInside", "isRootWidget", "isUserString", "off", "on", "registerCallback", "removeAllRenderItems", "restoreLayerItem", "saveLayerItem", "setAlign", "setAlpha", "setColour", "setCoord", "setDepth", "setEnabled", "setEnabledSilent", "setInheritsAlpha", "setInheritsPick", "setMaskPick", "setNeedKeyFocus", "setNeedMouseFocus", "setNeedToolTip", "setPointer", "setPosition", "setProperty", "setRealCoord", "setRealPosition", "setRealSize", "setSize", "setUserString", "setVisible", "setWidgetStyle", "upLayerItem" },
            properties = {},
        },
    },
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/EditBox/baseline", function(ctx)
    ctx.test("MyGUI.EditBox.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.EditBox.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.EditBox.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("MyGUI.EditBox.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
