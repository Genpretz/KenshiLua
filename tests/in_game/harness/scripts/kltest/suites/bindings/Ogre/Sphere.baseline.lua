-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Sphere: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Sphere",
    short_name = "Sphere",
    metatable = "KenshiLua.Ogre.Sphere",
    class_table = "Ogre.Sphere",
    custom_indexer = false,
    methods = {
        { name = "getCenter", static = false },
        { name = "getRadius", static = false },
        { name = "intersects", static = false },
        { name = "merge", static = false },
        { name = "setCenter", static = false },
        { name = "setRadius", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Sphere/baseline", function(ctx)
    ctx.test("Ogre.Sphere.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Sphere.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Sphere.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
