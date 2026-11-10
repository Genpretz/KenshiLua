-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.LayerManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.LayerManager",
    short_name = "LayerManager",
    metatable = "KenshiLua.MyGUI.LayerManager",
    class_table = "MyGUI.LayerManager",
    custom_indexer = false,
    methods = {
        { name = "attachToLayerNode", static = false },
        { name = "createLayerAt", static = false },
        { name = "detachFromLayer", static = false },
        { name = "getByName", static = false },
        { name = "getCategoryName", static = false },
        { name = "getClassTypeName", static = true },
        { name = "getEnumerator", static = false },
        { name = "getInstance", static = true },
        { name = "getInstancePtr", static = true },
        { name = "getLayer", static = false },
        { name = "getLayerCount", static = false },
        { name = "getWidgetFromPoint", static = false },
        { name = "isExist", static = false },
        { name = "upLayerItem", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/LayerManager/baseline", function(ctx)
    ctx.test("MyGUI.LayerManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.LayerManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.LayerManager.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
