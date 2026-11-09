-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.FloatCoord: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.FloatCoord",
    short_name = "FloatCoord",
    metatable = "KenshiLua.MyGUI.FloatCoord",
    class_table = "MyGUI.FloatCoord",
    custom_indexer = true,
    methods = {
        { name = "new", static = true },
    },
    properties = {
        { name = "h", readable = true, writable = true },
        { name = "height", readable = true, writable = true },
        { name = "left", readable = true, writable = true },
        { name = "top", readable = true, writable = true },
        { name = "w", readable = true, writable = true },
        { name = "width", readable = true, writable = true },
        { name = "x", readable = true, writable = true },
        { name = "y", readable = true, writable = true },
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

    ctx.test("MyGUI.FloatCoord.h: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["h"], { kind = "any" }, "MyGUI.FloatCoord.h")
        end)
    end)

    ctx.test("MyGUI.FloatCoord.height: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["height"], { kind = "any" }, "MyGUI.FloatCoord.height")
        end)
    end)

    ctx.test("MyGUI.FloatCoord.left: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["left"], { kind = "any" }, "MyGUI.FloatCoord.left")
        end)
    end)

    ctx.test("MyGUI.FloatCoord.top: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["top"], { kind = "any" }, "MyGUI.FloatCoord.top")
        end)
    end)

    ctx.test("MyGUI.FloatCoord.w: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["w"], { kind = "any" }, "MyGUI.FloatCoord.w")
        end)
    end)

    ctx.test("MyGUI.FloatCoord.width: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["width"], { kind = "any" }, "MyGUI.FloatCoord.width")
        end)
    end)

    ctx.test("MyGUI.FloatCoord.x: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["x"], { kind = "any" }, "MyGUI.FloatCoord.x")
        end)
    end)

    ctx.test("MyGUI.FloatCoord.y: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["y"], { kind = "any" }, "MyGUI.FloatCoord.y")
        end)
    end)
end, { exclude_from = { "smoke" } })
