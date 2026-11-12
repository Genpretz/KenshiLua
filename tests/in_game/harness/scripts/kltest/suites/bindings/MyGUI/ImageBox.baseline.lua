-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.ImageBox: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.ImageBox",
    short_name = "ImageBox",
    metatable = "KenshiLua.MyGUI.ImageBox",
    class_table = "MyGUI.ImageBox",
    custom_indexer = false,
    methods = {
        { name = "addItem", static = false },
        { name = "addItemFrame", static = false },
        { name = "addItemFrameDuplicate", static = false },
        { name = "deleteAllItemFrames", static = false },
        { name = "deleteAllItems", static = false },
        { name = "deleteItem", static = false },
        { name = "deleteItemFrame", static = false },
        { name = "getClassTypeName", static = true },
        { name = "getImageIndex", static = false },
        { name = "getImageSize", static = false },
        { name = "getItemCount", static = false },
        { name = "getItemFrameRate", static = false },
        { name = "getItemSelect", static = false },
        { name = "getTypeName", static = false },
        { name = "insertItem", static = false },
        { name = "insertItemFrame", static = false },
        { name = "insertItemFrameDuplicate", static = false },
        { name = "resetItemSelect", static = false },
        { name = "setImageCoord", static = false },
        { name = "setImageIndex", static = false },
        { name = "setImageInfo", static = false },
        { name = "setImageRect", static = false },
        { name = "setImageTexture", static = false },
        { name = "setImageTile", static = false },
        { name = "setItem", static = false },
        { name = "setItemFrameRate", static = false },
        { name = "setItemGroup", static = false },
        { name = "setItemName", static = false },
        { name = "setItemResource", static = false },
        { name = "setItemSelect", static = false },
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

runner.register_menu_suite("bindings/MyGUI/ImageBox/baseline", function(ctx)
    ctx.test("MyGUI.ImageBox.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.ImageBox.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.ImageBox.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("MyGUI.ImageBox.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
