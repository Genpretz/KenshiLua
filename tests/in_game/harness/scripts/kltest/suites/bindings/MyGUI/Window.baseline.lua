-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.Window: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.Window",
    short_name = "Window",
    metatable = "KenshiLua.MyGUI.Window",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "destroySmooth", static = false },
        { name = "getActionScale", static = false },
        { name = "getAutoAlpha", static = false },
        { name = "getCaptionWidget", static = false },
        { name = "getMaxSize", static = false },
        { name = "getMinSize", static = false },
        { name = "getMovable", static = false },
        { name = "getSnap", static = false },
        { name = "setAutoAlpha", static = false },
        { name = "setMaxSize", static = false },
        { name = "setMinSize", static = false },
        { name = "setMovable", static = false },
        { name = "setSnap", static = false },
        { name = "setVisibleSmooth", static = false },
    },
    properties = {
        { name = "autoAlpha", readable = true, writable = true },
        { name = "movable", readable = true, writable = true },
        { name = "snap", readable = true, writable = true },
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

runner.register_menu_suite("bindings/MyGUI/Window/baseline", function(ctx)
    ctx.test("MyGUI.Window.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.Window.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.Window.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("MyGUI.Window.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("MyGUI.Window.autoAlpha: boolean or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["autoAlpha"], { kind = "primitive", name = "boolean" }, "MyGUI.Window.autoAlpha")
        end)
    end)

    ctx.test("MyGUI.Window.movable: boolean or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["movable"], { kind = "primitive", name = "boolean" }, "MyGUI.Window.movable")
        end)
    end)

    ctx.test("MyGUI.Window.snap: boolean or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["snap"], { kind = "primitive", name = "boolean" }, "MyGUI.Window.snap")
        end)
    end)
end, { exclude_from = { "smoke" } })
