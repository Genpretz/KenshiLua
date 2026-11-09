-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.IntPoint: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.IntPoint",
    short_name = "IntPoint",
    metatable = "KenshiLua.MyGUI.IntPoint",
    class_table = "MyGUI.IntPoint",
    custom_indexer = true,
    methods = {
        { name = "new", static = true },
    },
    properties = {
        { name = "left", readable = true, writable = true },
        { name = "top", readable = true, writable = true },
        { name = "x", readable = true, writable = true },
        { name = "y", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/IntPoint/baseline", function(ctx)
    ctx.test("MyGUI.IntPoint.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.IntPoint.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.IntPoint.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("MyGUI.IntPoint.left: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["left"], { kind = "any" }, "MyGUI.IntPoint.left")
        end)
    end)

    ctx.test("MyGUI.IntPoint.top: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["top"], { kind = "any" }, "MyGUI.IntPoint.top")
        end)
    end)

    ctx.test("MyGUI.IntPoint.x: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["x"], { kind = "any" }, "MyGUI.IntPoint.x")
        end)
    end)

    ctx.test("MyGUI.IntPoint.y: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["y"], { kind = "any" }, "MyGUI.IntPoint.y")
        end)
    end)
end, { exclude_from = { "smoke" } })
