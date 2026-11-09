-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.RenderSystem: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.RenderSystem",
    short_name = "RenderSystem",
    metatable = "KenshiLua.Ogre.RenderSystem",
    class_table = nil,
    custom_indexer = false,
    methods = {},
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/RenderSystem/baseline", function(ctx)
    ctx.test("Ogre.RenderSystem.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.RenderSystem.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.RenderSystem.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
