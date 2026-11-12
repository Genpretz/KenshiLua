-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.ScrollBar: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.ScrollBar",
    short_name = "ScrollBar",
    metatable = "KenshiLua.MyGUI.ScrollBar",
    class_table = "MyGUI.ScrollBar",
    custom_indexer = false,
    methods = {
        { name = "getClassTypeName", static = true },
        { name = "getLineSize", static = false },
        { name = "getMinTrackSize", static = false },
        { name = "getMoveToClick", static = false },
        { name = "getRepeatEnabled", static = false },
        { name = "getRepeatStepTime", static = false },
        { name = "getRepeatTriggerTime", static = false },
        { name = "getScrollPage", static = false },
        { name = "getScrollPosition", static = false },
        { name = "getScrollRange", static = false },
        { name = "getScrollViewPage", static = false },
        { name = "getScrollWheelPage", static = false },
        { name = "getTrackSize", static = false },
        { name = "getTypeName", static = false },
        { name = "getVerticalAlignment", static = false },
        { name = "setCoord", static = false },
        { name = "setMinTrackSize", static = false },
        { name = "setMoveToClick", static = false },
        { name = "setPosition", static = false },
        { name = "setRepeatEnabled", static = false },
        { name = "setRepeatStepTime", static = false },
        { name = "setRepeatTriggerTime", static = false },
        { name = "setScrollPage", static = false },
        { name = "setScrollPosition", static = false },
        { name = "setScrollRange", static = false },
        { name = "setScrollViewPage", static = false },
        { name = "setScrollWheelPage", static = false },
        { name = "setSize", static = false },
        { name = "setTrackSize", static = false },
        { name = "setVerticalAlignment", static = false },
    },
    properties = {},
    chain = {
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

runner.register_menu_suite("bindings/MyGUI/ScrollBar/baseline", function(ctx)
    ctx.test("MyGUI.ScrollBar.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.ScrollBar.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.ScrollBar.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("MyGUI.ScrollBar.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
