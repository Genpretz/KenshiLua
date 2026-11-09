-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Read-only baseline for MyGUI.Colour: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/MyGUI.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "MyGUI.Colour",
    short_name = "Colour",
    metatable = "KenshiLua.MyGUI.Colour",
    class_table = "MyGUI.Colour",
    custom_indexer = true,
    methods = {
        { name = "new", static = true },
        { name = "parse", static = true },
    },
    properties = {
        { name = "a", readable = true, writable = true },
        { name = "alpha", readable = true, writable = true },
        { name = "b", readable = true, writable = true },
        { name = "blue", readable = true, writable = true },
        { name = "g", readable = true, writable = true },
        { name = "green", readable = true, writable = true },
        { name = "r", readable = true, writable = true },
        { name = "red", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/MyGUI/Colour/baseline", function(ctx)
    ctx.test("MyGUI.Colour.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("MyGUI.Colour.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("MyGUI.Colour.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("MyGUI.Colour.a: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["a"], { kind = "any" }, "MyGUI.Colour.a")
        end)
    end)

    ctx.test("MyGUI.Colour.alpha: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["alpha"], { kind = "primitive", name = "number" }, "MyGUI.Colour.alpha")
        end)
    end)

    ctx.test("MyGUI.Colour.b: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["b"], { kind = "any" }, "MyGUI.Colour.b")
        end)
    end)

    ctx.test("MyGUI.Colour.blue: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["blue"], { kind = "primitive", name = "number" }, "MyGUI.Colour.blue")
        end)
    end)

    ctx.test("MyGUI.Colour.g: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["g"], { kind = "any" }, "MyGUI.Colour.g")
        end)
    end)

    ctx.test("MyGUI.Colour.green: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["green"], { kind = "primitive", name = "number" }, "MyGUI.Colour.green")
        end)
    end)

    ctx.test("MyGUI.Colour.r: readable (declared type any) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["r"], { kind = "any" }, "MyGUI.Colour.r")
        end)
    end)

    ctx.test("MyGUI.Colour.red: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["red"], { kind = "primitive", name = "number" }, "MyGUI.Colour.red")
        end)
    end)
end, { exclude_from = { "smoke" } })
