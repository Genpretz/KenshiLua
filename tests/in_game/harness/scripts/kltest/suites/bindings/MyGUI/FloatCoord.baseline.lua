-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.FloatCoord: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.FloatCoord",
    short_name = "FloatCoord",
    metatable = "KenshiLua.MyGUI.FloatCoord",
    class_table = "MyGUI.FloatCoord",
    custom_indexer = false,
    methods = {
        { name = "bottom", static = false },
        { name = "clear", static = false },
        { name = "empty", static = false },
        { name = "inside", static = false },
        { name = "operator_add", static = false },
        { name = "operator_add_assign", static = false },
        { name = "operator_eq", static = false },
        { name = "operator_sub", static = false },
        { name = "operator_sub_assign", static = false },
        { name = "parse", static = true },
        { name = "point", static = false },
        { name = "print", static = false },
        { name = "right", static = false },
        { name = "set", static = false },
        { name = "size", static = false },
        { name = "swap", static = false },
    },
    properties = {
        { name = "height", readable = true, writable = true },
        { name = "left", readable = true, writable = true },
        { name = "top", readable = true, writable = true },
        { name = "width", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/FloatCoord/baseline", function(ctx)
    ctx.test("MyGUI.FloatCoord.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.FloatCoord.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.FloatCoord.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("MyGUI.FloatCoord.height: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["height"], { kind = "primitive", name = "number" }, "MyGUI.FloatCoord.height")
        end)
    end)

    ctx.test("MyGUI.FloatCoord.left: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["left"], { kind = "primitive", name = "number" }, "MyGUI.FloatCoord.left")
        end)
    end)

    ctx.test("MyGUI.FloatCoord.top: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["top"], { kind = "primitive", name = "number" }, "MyGUI.FloatCoord.top")
        end)
    end)

    ctx.test("MyGUI.FloatCoord.width: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["width"], { kind = "primitive", name = "number" }, "MyGUI.FloatCoord.width")
        end)
    end)
end, { exclude_from = { "smoke" } })
