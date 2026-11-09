-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.ComboBox: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.ComboBox",
    short_name = "ComboBox",
    metatable = "KenshiLua.MyGUI.ComboBox",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "addItem", static = false },
        { name = "beginToItemAt", static = false },
        { name = "beginToItemFirst", static = false },
        { name = "beginToItemLast", static = false },
        { name = "beginToItemSelected", static = false },
        { name = "clearIndexSelected", static = false },
        { name = "findItemIndexWith", static = false },
        { name = "getComboModeDrop", static = false },
        { name = "getFlowDirection", static = false },
        { name = "getIndexSelected", static = false },
        { name = "getItemCount", static = false },
        { name = "getItemNameAt", static = false },
        { name = "getMaxListLength", static = false },
        { name = "getSmoothShow", static = false },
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
    properties = {
        { name = "comboModeDrop", readable = true, writable = true },
        { name = "count", readable = true, writable = false },
        { name = "indexSelected", readable = true, writable = true },
        { name = "itemCount", readable = true, writable = false },
        { name = "modeDrop", readable = true, writable = true },
        { name = "selectedIndex", readable = true, writable = true },
    },
    chain = {
        {
            lua_type = "MyGUI.EditBox",
            metatable = "KenshiLua.MyGUI.EditBox",
            custom_indexer = false,
            methods = { "addText", "deleteTextSelection", "eraseText", "getEditMultiLine", "getEditPassword", "getEditReadOnly", "getEditStatic", "getEditWordWrap", "getMaxTextLength", "getOnlyText", "getOverflowToTheLeft", "getPasswordChar", "getTextCursor", "getTextInterval", "getTextLength", "getTextSelection", "getTextSelectionEnd", "getTextSelectionLength", "getTextSelectionStart", "insertText", "isTextSelection", "setEditMultiLine", "setEditPassword", "setEditReadOnly", "setEditStatic", "setEditWordWrap", "setMaxTextLength", "setOnlyText", "setOverflowToTheLeft", "setPasswordChar", "setTextCursor", "setTextIntervalColour", "setTextSelection", "setTextSelectionColour" },
            properties = { "multiLine", "readOnly", "wordWrap" },
        },
        {
            lua_type = "MyGUI.TextBox",
            metatable = "KenshiLua.MyGUI.TextBox",
            custom_indexer = false,
            methods = { "getFontHeight", "getFontName", "getTextAlign", "getTextColour", "getTextRegion", "getTextSize", "setCaptionWithReplacing", "setFontHeight", "setFontName", "setTextAlign", "setTextColour" },
            properties = { "fontHeight", "fontName" },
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
        t.skip("no provider")
    end)

    ctx.test("MyGUI.ComboBox.comboModeDrop: boolean or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.ComboBox.count: number or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.ComboBox.indexSelected: number or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.ComboBox.itemCount: number or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.ComboBox.modeDrop: boolean or nil", function(t)
        t.skip("no provider")
    end)

    ctx.test("MyGUI.ComboBox.selectedIndex: number or nil", function(t)
        t.skip("no provider")
    end)
end, { exclude_from = { "smoke" } })
