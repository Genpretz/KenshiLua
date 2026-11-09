-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Pose: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Pose",
    short_name = "Pose",
    metatable = "KenshiLua.Ogre.Pose",
    class_table = nil,
    custom_indexer = false,
    methods = {},
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Pose/baseline", function(ctx)
    ctx.test("Ogre.Pose.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Pose.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Pose.tostring: names the class", function(t)
        t.skip("unreachable: needs a Mesh with poses")
    end)
end, { exclude_from = { "smoke" } })
