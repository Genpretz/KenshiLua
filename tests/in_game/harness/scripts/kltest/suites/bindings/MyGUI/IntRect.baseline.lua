-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.IntRect: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.IntRect",
    short_name = "IntRect",
    metatable = "KenshiLua.MyGUI.IntRect",
    class_table = "MyGUI.IntRect",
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

runner.register_menu_suite("bindings/MyGUI/IntRect/baseline", function(ctx)
    ctx.test("MyGUI.IntRect.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.IntRect.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.IntRect.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("MyGUI.IntRect.bottom: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["bottom"], { kind = "any" }, "MyGUI.IntRect.bottom")
        end)
    end)

    ctx.test("MyGUI.IntRect.height: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["height"], { kind = "any" }, "MyGUI.IntRect.height")
        end)
    end)

    ctx.test("MyGUI.IntRect.left: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["left"], { kind = "any" }, "MyGUI.IntRect.left")
        end)
    end)

    ctx.test("MyGUI.IntRect.right: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["right"], { kind = "any" }, "MyGUI.IntRect.right")
        end)
    end)

    ctx.test("MyGUI.IntRect.top: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["top"], { kind = "any" }, "MyGUI.IntRect.top")
        end)
    end)

    ctx.test("MyGUI.IntRect.width: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["width"], { kind = "any" }, "MyGUI.IntRect.width")
        end)
    end)
end, { exclude_from = { "smoke" } })
