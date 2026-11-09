-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.IntCoord: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.IntCoord",
    short_name = "IntCoord",
    metatable = "KenshiLua.MyGUI.IntCoord",
    class_table = "MyGUI.IntCoord",
    custom_indexer = true,
    methods = {
        { name = "new", static = true },
    },
    properties = {
        { name = "h", readable = true, writable = true },
        { name = "height", readable = true, writable = true },
        { name = "left", readable = true, writable = true },
        { name = "point", readable = true, writable = false },
        { name = "size", readable = true, writable = false },
        { name = "top", readable = true, writable = true },
        { name = "w", readable = true, writable = true },
        { name = "width", readable = true, writable = true },
        { name = "x", readable = true, writable = true },
        { name = "y", readable = true, writable = true },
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

    ctx.test("MyGUI.IntCoord.h: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["h"], { kind = "any" }, "MyGUI.IntCoord.h")
        end)
    end)

    ctx.test("MyGUI.IntCoord.height: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["height"], { kind = "any" }, "MyGUI.IntCoord.height")
        end)
    end)

    ctx.test("MyGUI.IntCoord.left: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["left"], { kind = "any" }, "MyGUI.IntCoord.left")
        end)
    end)

    ctx.test("MyGUI.IntCoord.point: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["point"], { kind = "any" }, "MyGUI.IntCoord.point")
        end)
    end)

    ctx.test("MyGUI.IntCoord.size: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["size"], { kind = "any" }, "MyGUI.IntCoord.size")
        end)
    end)

    ctx.test("MyGUI.IntCoord.top: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["top"], { kind = "any" }, "MyGUI.IntCoord.top")
        end)
    end)

    ctx.test("MyGUI.IntCoord.w: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["w"], { kind = "any" }, "MyGUI.IntCoord.w")
        end)
    end)

    ctx.test("MyGUI.IntCoord.width: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["width"], { kind = "any" }, "MyGUI.IntCoord.width")
        end)
    end)

    ctx.test("MyGUI.IntCoord.x: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["x"], { kind = "any" }, "MyGUI.IntCoord.x")
        end)
    end)

    ctx.test("MyGUI.IntCoord.y: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["y"], { kind = "any" }, "MyGUI.IntCoord.y")
        end)
    end)
end, { exclude_from = { "smoke" } })
