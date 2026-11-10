-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.ResourceManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.ResourceManager",
    short_name = "ResourceManager",
    metatable = "KenshiLua.MyGUI.ResourceManager",
    class_table = "MyGUI.ResourceManager",
    custom_indexer = false,
    methods = {
        { name = "getCategoryName", static = false },
        { name = "getClassTypeName", static = true },
        { name = "getCount", static = false },
        { name = "getInstance", static = true },
        { name = "getInstancePtr", static = true },
        { name = "isExist", static = false },
        { name = "load", static = false },
        { name = "removeByName", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/ResourceManager/baseline", function(ctx)
    ctx.test("MyGUI.ResourceManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.ResourceManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.ResourceManager.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
