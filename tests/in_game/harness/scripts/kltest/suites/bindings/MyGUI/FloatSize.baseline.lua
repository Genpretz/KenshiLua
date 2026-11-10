-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.FloatSize: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.FloatSize",
    short_name = "FloatSize",
    metatable = "KenshiLua.MyGUI.FloatSize",
    class_table = "MyGUI.FloatSize",
    custom_indexer = false,
    methods = {
        { name = "clear", static = false },
        { name = "empty", static = false },
        { name = "operator_add", static = false },
        { name = "operator_add_assign", static = false },
        { name = "operator_eq", static = false },
        { name = "operator_sub", static = false },
        { name = "operator_sub_assign", static = false },
        { name = "parse", static = true },
        { name = "print", static = false },
        { name = "set", static = false },
        { name = "swap", static = false },
    },
    properties = {
        { name = "height", readable = true, writable = true },
        { name = "width", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/FloatSize/baseline", function(ctx)
    ctx.test("MyGUI.FloatSize.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.FloatSize.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.FloatSize.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("MyGUI.FloatSize.height: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["height"], { kind = "primitive", name = "number" }, "MyGUI.FloatSize.height")
        end)
    end)

    ctx.test("MyGUI.FloatSize.width: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["width"], { kind = "primitive", name = "number" }, "MyGUI.FloatSize.width")
        end)
    end)
end, { exclude_from = { "smoke" } })
