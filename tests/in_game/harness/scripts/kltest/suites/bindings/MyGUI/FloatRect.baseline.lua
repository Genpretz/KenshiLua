-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.FloatRect: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.FloatRect",
    short_name = "FloatRect",
    metatable = "KenshiLua.MyGUI.FloatRect",
    class_table = "MyGUI.FloatRect",
    custom_indexer = true,
    methods = {
        { name = "new", static = true },
    },
    properties = {
        { name = "bottom", readable = true, writable = true },
        { name = "height", readable = true, writable = false },
        { name = "left", readable = true, writable = true },
        { name = "right", readable = true, writable = true },
        { name = "top", readable = true, writable = true },
        { name = "width", readable = true, writable = false },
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

    ctx.test("MyGUI.FloatRect.bottom: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["bottom"], { kind = "any" }, "MyGUI.FloatRect.bottom")
        end)
    end)

    ctx.test("MyGUI.FloatRect.height: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["height"], { kind = "any" }, "MyGUI.FloatRect.height")
        end)
    end)

    ctx.test("MyGUI.FloatRect.left: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["left"], { kind = "any" }, "MyGUI.FloatRect.left")
        end)
    end)

    ctx.test("MyGUI.FloatRect.right: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["right"], { kind = "any" }, "MyGUI.FloatRect.right")
        end)
    end)

    ctx.test("MyGUI.FloatRect.top: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["top"], { kind = "any" }, "MyGUI.FloatRect.top")
        end)
    end)

    ctx.test("MyGUI.FloatRect.width: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["width"], { kind = "any" }, "MyGUI.FloatRect.width")
        end)
    end)
end, { exclude_from = { "smoke" } })
