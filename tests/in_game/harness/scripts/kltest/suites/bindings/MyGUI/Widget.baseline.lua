-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.Widget: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.Widget",
    short_name = "Widget",
    metatable = "KenshiLua.MyGUI.Widget",
    class_table = "MyGUI.Widget",
    custom_indexer = false,
    methods = {
        { name = "attachToWidget", static = false },
        { name = "changeWidgetSkin", static = false },
        { name = "clearUserString", static = false },
        { name = "clearUserStrings", static = false },
        { name = "createWidgetRealT", static = false },
        { name = "createWidgetT", static = false },
        { name = "detachFromLayer", static = false },
        { name = "detachFromWidget", static = false },
        { name = "findWidget", static = false },
        { name = "getAbsoluteCoord", static = false },
        { name = "getAbsoluteLeft", static = false },
        { name = "getAbsolutePosition", static = false },
        { name = "getAbsoluteRect", static = false },
        { name = "getAbsoluteTop", static = false },
        { name = "getAlign", static = false },
        { name = "getAlpha", static = false },
        { name = "getBottom", static = false },
        { name = "getChildAt", static = false },
        { name = "getChildCount", static = false },
        { name = "getClassTypeName", static = true },
        { name = "getClientCoord", static = false },
        { name = "getClientWidget", static = false },
        { name = "getCoord", static = false },
        { name = "getDepth", static = false },
        { name = "getEnabled", static = false },
        { name = "getEnumerator", static = false },
        { name = "getHeight", static = false },
        { name = "getInheritedEnabled", static = false },
        { name = "getInheritedVisible", static = false },
        { name = "getInheritsAlpha", static = false },
        { name = "getInheritsPick", static = false },
        { name = "getLayer", static = false },
        { name = "getLeft", static = false },
        { name = "getName", static = false },
        { name = "getNeedKeyFocus", static = false },
        { name = "getNeedMouseFocus", static = false },
        { name = "getNeedToolTip", static = false },
        { name = "getParent", static = false },
        { name = "getParentSize", static = false },
        { name = "getPointer", static = false },
        { name = "getPosition", static = false },
        { name = "getRight", static = false },
        { name = "getRootKeyFocus", static = false },
        { name = "getRootMouseFocus", static = false },
        { name = "getSize", static = false },
        { name = "getTop", static = false },
        { name = "getTypeName", static = false },
        { name = "getUserString", static = false },
        { name = "getVisible", static = false },
        { name = "getWidgetStyle", static = false },
        { name = "getWidth", static = false },
        { name = "isMaskPickInside", static = false },
        { name = "isRootWidget", static = false },
        { name = "isUserString", static = false },
        { name = "off", static = false },
        { name = "on", static = false },
        { name = "registerCallback", static = false },
        { name = "removeAllRenderItems", static = false },
        { name = "restoreLayerItem", static = false },
        { name = "saveLayerItem", static = false },
        { name = "setAlign", static = false },
        { name = "setAlpha", static = false },
        { name = "setColour", static = false },
        { name = "setCoord", static = false },
        { name = "setDepth", static = false },
        { name = "setEnabled", static = false },
        { name = "setEnabledSilent", static = false },
        { name = "setInheritsAlpha", static = false },
        { name = "setInheritsPick", static = false },
        { name = "setMaskPick", static = false },
        { name = "setNeedKeyFocus", static = false },
        { name = "setNeedMouseFocus", static = false },
        { name = "setNeedToolTip", static = false },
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
    properties = {},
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
end, { exclude_from = { "smoke" } })
