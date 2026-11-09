-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.IntSize: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.IntSize",
    short_name = "IntSize",
    metatable = "KenshiLua.MyGUI.IntSize",
    class_table = "MyGUI.IntSize",
    custom_indexer = true,
    methods = {
        { name = "new", static = true },
    },
    properties = {
        { name = "h", readable = true, writable = true },
        { name = "height", readable = true, writable = true },
        { name = "w", readable = true, writable = true },
        { name = "width", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/IntSize/baseline", function(ctx)
    ctx.test("MyGUI.IntSize.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.IntSize.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.IntSize.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("MyGUI.IntSize.h: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["h"], { kind = "any" }, "MyGUI.IntSize.h")
        end)
    end)

    ctx.test("MyGUI.IntSize.height: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["height"], { kind = "any" }, "MyGUI.IntSize.height")
        end)
    end)

    ctx.test("MyGUI.IntSize.w: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["w"], { kind = "any" }, "MyGUI.IntSize.w")
        end)
    end)

    ctx.test("MyGUI.IntSize.width: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["width"], { kind = "any" }, "MyGUI.IntSize.width")
        end)
    end)
end, { exclude_from = { "smoke" } })
