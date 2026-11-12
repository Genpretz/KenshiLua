-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.ILayer: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.ILayer",
    short_name = "ILayer",
    metatable = "KenshiLua.MyGUI.ILayer",
    class_table = "MyGUI.ILayer",
    custom_indexer = false,
    methods = {
        { name = "getClassTypeName", static = true },
        { name = "getLayerNodeCount", static = false },
        { name = "getName", static = false },
        { name = "getPosition", static = false },
        { name = "getSize", static = false },
        { name = "getTypeName", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/ILayer/baseline", function(ctx)
    ctx.test("MyGUI.ILayer.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.ILayer.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.ILayer.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
