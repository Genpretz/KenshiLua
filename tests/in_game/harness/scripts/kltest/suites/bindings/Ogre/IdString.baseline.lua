-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.IdString: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.IdString",
    short_name = "IdString",
    metatable = "KenshiLua.Ogre.IdString",
    class_table = "Ogre.IdString",
    custom_indexer = false,
    methods = {
        { name = "getFriendlyText", static = false },
        { name = "getReleaseText", static = false },
        { name = "operator_add", static = false },
        { name = "operator_add_assign", static = false },
        { name = "operator_eq", static = false },
        { name = "operator_lt", static = false },
    },
    properties = {
        { name = "mHash", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/IdString/baseline", function(ctx)
    ctx.test("Ogre.IdString.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.IdString.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.IdString.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.IdString.mHash: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["mHash"], { kind = "primitive", name = "number" }, "Ogre.IdString.mHash")
        end)
    end)
end, { exclude_from = { "smoke" } })
