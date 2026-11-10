-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Ray: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Ray",
    short_name = "Ray",
    metatable = "KenshiLua.Ogre.Ray",
    class_table = "Ogre.Ray",
    custom_indexer = false,
    methods = {
        { name = "getDirection", static = false },
        { name = "getOrigin", static = false },
        { name = "getPoint", static = false },
        { name = "intersects", static = false },
        { name = "operator_mul", static = false },
        { name = "setDirection", static = false },
        { name = "setOrigin", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Ray/baseline", function(ctx)
    ctx.test("Ogre.Ray.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Ray.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Ray.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
