-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.Canvas: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.Canvas",
    short_name = "Canvas",
    metatable = "KenshiLua.MyGUI.Canvas",
    class_table = "MyGUI.Canvas",
    custom_indexer = false,
    methods = {
        { name = "createTexture", static = false },
        { name = "destroyTexture", static = false },
        { name = "getClassTypeName", static = true },
        { name = "getDefaultTextureFormat", static = true },
        { name = "getDefaultTextureUsage", static = true },
        { name = "getResizeMode", static = false },
        { name = "getTextureFormat", static = false },
        { name = "getTextureName", static = false },
        { name = "getTextureRealHeight", static = false },
        { name = "getTextureRealSize", static = false },
        { name = "getTextureRealWidth", static = false },
        { name = "getTextureSrcHeight", static = false },
        { name = "getTextureSrcSize", static = false },
        { name = "getTextureSrcWidth", static = false },
        { name = "getTypeName", static = false },
        { name = "isLocked", static = false },
        { name = "isTextureCreated", static = false },
        { name = "isTextureManaged", static = false },
        { name = "isTextureSrcSize", static = false },
        { name = "setCoord", static = false },
        { name = "setResizeMode", static = false },
        { name = "setSize", static = false },
        { name = "setTextureManaged", static = false },
        { name = "unlock", static = false },
        { name = "updateTexture", static = false },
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
    enums = {
        {
            name = "MyGUI.Canvas.TextureResizeMode",
            constants = { { "TRM_PT_CONST_SIZE", 0 }, { "TRM_PT_VIEW_REQUESTED", 1 }, { "TRM_PT_VIEW_ALL", 2 } },
        },
    },
}

runner.register_menu_suite("bindings/MyGUI/Canvas/baseline", function(ctx)
    ctx.test("MyGUI.Canvas.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.Canvas.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.Canvas.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("MyGUI.Canvas.enums: values match the headers", function(t)
        baseline.expect_enum(t, class)
    end)

    ctx.test("MyGUI.Canvas.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
