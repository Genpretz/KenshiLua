-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.Widget: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.Widget",
    short_name = "Widget",
    metatable = "KenshiLua.MyGUI.Widget",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "bringToFront", static = false },
        { name = "changeWidgetSkin", static = false },
        { name = "clearUserString", static = false },
        { name = "createWidget", static = false },
        { name = "createWidgetReal", static = false },
        { name = "destroy", static = false },
        { name = "findWidget", static = false },
        { name = "getAbsoluteCoord", static = false },
        { name = "getAbsolutePosition", static = false },
        { name = "getAbsoluteRect", static = false },
        { name = "getAlign", static = false },
        { name = "getAlpha", static = false },
        { name = "getCaption", static = false },
        { name = "getChildAt", static = false },
        { name = "getChildCount", static = false },
        { name = "getClientCoord", static = false },
        { name = "getClientWidget", static = false },
        { name = "getCoord", static = false },
        { name = "getCoordReal", static = false },
        { name = "getDepth", static = false },
        { name = "getEnabled", static = false },
        { name = "getEnumerator", static = false },
        { name = "getInheritedEnabled", static = false },
        { name = "getInheritedVisible", static = false },
        { name = "getInheritsAlpha", static = false },
        { name = "getInheritsPick", static = false },
        { name = "getLayerName", static = false },
        { name = "getName", static = false },
        { name = "getNeedKeyFocus", static = false },
        { name = "getNeedMouseFocus", static = false },
        { name = "getParent", static = false },
        { name = "getPointer", static = false },
        { name = "getPosition", static = false },
        { name = "getRealCoord", static = false },
        { name = "getRealPosition", static = false },
        { name = "getRealSize", static = false },
        { name = "getRootWidget", static = false },
        { name = "getSize", static = false },
        { name = "getType", static = false },
        { name = "getUserString", static = false },
        { name = "getVisible", static = false },
        { name = "getWidgetStyle", static = false },
        { name = "isRootWidget", static = false },
        { name = "isUserString", static = false },
        { name = "off", static = false },
        { name = "on", static = false },
        { name = "registerCallback", static = false },
        { name = "setAlign", static = false },
        { name = "setAlpha", static = false },
        { name = "setCaption", static = false },
        { name = "setColour", static = false },
        { name = "setCoord", static = false },
        { name = "setCoordReal", static = false },
        { name = "setDepth", static = false },
        { name = "setEnabled", static = false },
        { name = "setInheritsAlpha", static = false },
        { name = "setInheritsPick", static = false },
        { name = "setMaskPick", static = false },
        { name = "setNeedKeyFocus", static = false },
        { name = "setNeedMouseFocus", static = false },
        { name = "setPointer", static = false },
        { name = "setPosition", static = false },
        { name = "setProperty", static = false },
        { name = "setRealCoord", static = false },
        { name = "setRealPosition", static = false },
        { name = "setRealSize", static = false },
        { name = "setSize", static = false },
        { name = "setUserString", static = false },
        { name = "setVisible", static = false },
        { name = "setWidgetStyle", static = false },
        { name = "upLayerItem", static = false },
    },
    properties = {
        { name = "alpha", readable = true, writable = true },
        { name = "caption", readable = true, writable = true },
        { name = "enabled", readable = true, writable = true },
        { name = "name", readable = true, writable = false },
        { name = "text", readable = true, writable = true },
        { name = "type", readable = true, writable = false },
        { name = "visible", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/Widget/baseline", function(ctx)
    ctx.test("MyGUI.Widget.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.Widget.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.Widget.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("MyGUI.Widget.alpha: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["alpha"], { kind = "primitive", name = "number" }, "MyGUI.Widget.alpha")
        end)
    end)

    ctx.test("MyGUI.Widget.caption: string or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["caption"], { kind = "primitive", name = "string" }, "MyGUI.Widget.caption")
        end)
    end)

    ctx.test("MyGUI.Widget.enabled: boolean or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["enabled"], { kind = "primitive", name = "boolean" }, "MyGUI.Widget.enabled")
        end)
    end)

    ctx.test("MyGUI.Widget.name: string or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["name"], { kind = "primitive", name = "string" }, "MyGUI.Widget.name")
        end)
    end)

    ctx.test("MyGUI.Widget.text: string or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["text"], { kind = "primitive", name = "string" }, "MyGUI.Widget.text")
        end)
    end)

    ctx.test("MyGUI.Widget.type: string or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["type"], { kind = "primitive", name = "string" }, "MyGUI.Widget.type")
        end)
    end)

    ctx.test("MyGUI.Widget.visible: boolean or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["visible"], { kind = "primitive", name = "boolean" }, "MyGUI.Widget.visible")
        end)
    end)
end, { exclude_from = { "smoke" } })
