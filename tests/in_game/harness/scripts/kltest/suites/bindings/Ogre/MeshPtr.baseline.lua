-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.MeshPtr: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.MeshPtr",
    short_name = "MeshPtr",
    metatable = "KenshiLua.Ogre.MeshPtr",
    class_table = "Ogre.MeshPtr",
    custom_indexer = false,
    methods = {
        { name = "get", static = false },
        { name = "getPointer", static = false },
        { name = "isNull", static = false },
        { name = "setNull", static = false },
        { name = "unique", static = false },
        { name = "useCount", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/MeshPtr/baseline", function(ctx)
    ctx.test("Ogre.MeshPtr.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.MeshPtr.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.MeshPtr.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
