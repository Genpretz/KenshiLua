-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.IntCoord: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.IntCoord",
    short_name = "IntCoord",
    metatable = "KenshiLua.MyGUI.IntCoord",
    class_table = "MyGUI.IntCoord",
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

runner.register_menu_suite("bindings/MyGUI/IntCoord/baseline", function(ctx)
    ctx.test("MyGUI.IntCoord.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.IntCoord.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.IntCoord.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("MyGUI.IntCoord.height: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["height"], { kind = "primitive", name = "number" }, "MyGUI.IntCoord.height")
        end)
    end)

    ctx.test("MyGUI.IntCoord.left: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["left"], { kind = "primitive", name = "number" }, "MyGUI.IntCoord.left")
        end)
    end)

    ctx.test("MyGUI.IntCoord.top: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["top"], { kind = "primitive", name = "number" }, "MyGUI.IntCoord.top")
        end)
    end)

    ctx.test("MyGUI.IntCoord.width: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["width"], { kind = "primitive", name = "number" }, "MyGUI.IntCoord.width")
        end)
    end)
end, { exclude_from = { "smoke" } })
