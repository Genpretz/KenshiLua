-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.EditBox: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.EditBox",
    short_name = "EditBox",
    metatable = "KenshiLua.MyGUI.EditBox",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "addText", static = false },
        { name = "deleteTextSelection", static = false },
        { name = "eraseText", static = false },
        { name = "getEditMultiLine", static = false },
        { name = "getEditPassword", static = false },
        { name = "getEditReadOnly", static = false },
        { name = "getEditStatic", static = false },
        { name = "getEditWordWrap", static = false },
        { name = "getMaxTextLength", static = false },
        { name = "getOnlyText", static = false },
        { name = "getOverflowToTheLeft", static = false },
        { name = "getPasswordChar", static = false },
        { name = "getTextCursor", static = false },
        { name = "getTextInterval", static = false },
        { name = "getTextLength", static = false },
        { name = "getTextSelection", static = false },
        { name = "getTextSelectionEnd", static = false },
        { name = "getTextSelectionLength", static = false },
        { name = "getTextSelectionStart", static = false },
        { name = "insertText", static = false },
        { name = "isTextSelection", static = false },
        { name = "setEditMultiLine", static = false },
        { name = "setEditPassword", static = false },
        { name = "setEditReadOnly", static = false },
        { name = "setEditStatic", static = false },
        { name = "setEditWordWrap", static = false },
        { name = "setMaxTextLength", static = false },
        { name = "setOnlyText", static = false },
        { name = "setOverflowToTheLeft", static = false },
        { name = "setPasswordChar", static = false },
        { name = "setTextCursor", static = false },
        { name = "setTextIntervalColour", static = false },
        { name = "setTextSelection", static = false },
        { name = "setTextSelectionColour", static = false },
    },
    properties = {
        { name = "multiLine", readable = true, writable = true },
        { name = "readOnly", readable = true, writable = true },
        { name = "wordWrap", readable = true, writable = true },
    },
    chain = {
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

    ctx.test("MyGUI.EditBox.multiLine: boolean or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["multiLine"], { kind = "primitive", name = "boolean" }, "MyGUI.EditBox.multiLine")
        end)
    end)

    ctx.test("MyGUI.EditBox.readOnly: boolean or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["readOnly"], { kind = "primitive", name = "boolean" }, "MyGUI.EditBox.readOnly")
        end)
    end)

    ctx.test("MyGUI.EditBox.wordWrap: boolean or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["wordWrap"], { kind = "primitive", name = "boolean" }, "MyGUI.EditBox.wordWrap")
        end)
    end)
end, { exclude_from = { "smoke" } })
