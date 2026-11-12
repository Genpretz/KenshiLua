-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.ComboBox: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.ComboBox",
    short_name = "ComboBox",
    metatable = "KenshiLua.MyGUI.ComboBox",
    class_table = "MyGUI.ComboBox",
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
        { name = "getComboModeDrop", static = false },
        { name = "getFlowDirection", static = false },
        { name = "getIndexSelected", static = false },
        { name = "getItemCount", static = false },
        { name = "getItemNameAt", static = false },
        { name = "getMaxListLength", static = false },
        { name = "getSmoothShow", static = false },
        { name = "getTypeName", static = false },
        { name = "insertItemAt", static = false },
        { name = "removeAllItems", static = false },
        { name = "removeItemAt", static = false },
        { name = "setComboModeDrop", static = false },
        { name = "setFlowDirection", static = false },
        { name = "setIndexSelected", static = false },
        { name = "setItemNameAt", static = false },
        { name = "setMaxListLength", static = false },
        { name = "setSmoothShow", static = false },
    },
    properties = {},
    chain = {
        {
            lua_type = "MyGUI.EditBox",
            metatable = "KenshiLua.MyGUI.EditBox",
            custom_indexer = false,
            methods = { "addText", "deleteTextSelection", "eraseText", "getCaption", "getEditMultiLine", "getEditPassword", "getEditReadOnly", "getEditStatic", "getEditWordWrap", "getHScrollPosition", "getHScrollRange", "getInvertSelected", "getMaxTextLength", "getOnlyText", "getOverflowToTheLeft", "getPasswordChar", "getTabPrinting", "getTextCursor", "getTextInterval", "getTextLength", "getTextRegion", "getTextSelection", "getTextSelectionEnd", "getTextSelectionLength", "getTextSelectionStart", "getTextSize", "getTypeName", "getVScrollPosition", "getVScrollRange", "insertText", "isTextSelection", "isVisibleHScroll", "isVisibleVScroll", "setCaption", "setCoord", "setEditMultiLine", "setEditPassword", "setEditReadOnly", "setEditStatic", "setEditWordWrap", "setFontHeight", "setFontName", "setHScrollPosition", "setInvertSelected", "setMaxTextLength", "setOnlyText", "setOverflowToTheLeft", "setPasswordChar", "setPosition", "setSize", "setTabPrinting", "setTextAlign", "setTextColour", "setTextCursor", "setTextIntervalColour", "setTextSelection", "setTextSelectionColour", "setTextShadow", "setTextShadowColour", "setVScrollPosition", "setVisibleHScroll", "setVisibleVScroll" },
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

runner.register_menu_suite("bindings/MyGUI/ComboBox/baseline", function(ctx)
    ctx.test("MyGUI.ComboBox.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.ComboBox.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.ComboBox.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("MyGUI.ComboBox.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
