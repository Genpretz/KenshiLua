-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.FloatRect: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.FloatRect",
    short_name = "FloatRect",
    metatable = "KenshiLua.MyGUI.FloatRect",
    class_table = "MyGUI.FloatRect",
    custom_indexer = false,
    methods = {
        { name = "clear", static = false },
        { name = "empty", static = false },
        { name = "height", static = false },
        { name = "inside", static = false },
        { name = "intersect", static = false },
        { name = "operator_add", static = false },
        { name = "operator_add_assign", static = false },
        { name = "operator_eq", static = false },
        { name = "operator_sub", static = false },
        { name = "operator_sub_assign", static = false },
        { name = "parse", static = true },
        { name = "print", static = false },
        { name = "set", static = false },
        { name = "swap", static = false },
        { name = "width", static = false },
    },
    properties = {
        { name = "bottom", readable = true, writable = true },
        { name = "left", readable = true, writable = true },
        { name = "right", readable = true, writable = true },
        { name = "top", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/FloatRect/baseline", function(ctx)
    ctx.test("MyGUI.FloatRect.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.FloatRect.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.FloatRect.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("MyGUI.FloatRect.bottom: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["bottom"], { kind = "primitive", name = "number" }, "MyGUI.FloatRect.bottom")
        end)
    end)

    ctx.test("MyGUI.FloatRect.left: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["left"], { kind = "primitive", name = "number" }, "MyGUI.FloatRect.left")
        end)
    end)

    ctx.test("MyGUI.FloatRect.right: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["right"], { kind = "primitive", name = "number" }, "MyGUI.FloatRect.right")
        end)
    end)

    ctx.test("MyGUI.FloatRect.top: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["top"], { kind = "primitive", name = "number" }, "MyGUI.FloatRect.top")
        end)
    end)
end, { exclude_from = { "smoke" } })
