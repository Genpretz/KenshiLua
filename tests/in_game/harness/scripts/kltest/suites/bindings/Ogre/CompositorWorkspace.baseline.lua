-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.CompositorWorkspace: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.CompositorWorkspace",
    short_name = "CompositorWorkspace",
    metatable = "KenshiLua.Ogre.CompositorWorkspace",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "findCamera", static = false },
        { name = "getDefaultCamera", static = false },
        { name = "getEnabled", static = false },
        { name = "getFinalTarget", static = false },
        { name = "getSceneManager", static = false },
        { name = "isValid", static = false },
        { name = "setEnabled", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/CompositorWorkspace/baseline", function(ctx)
    ctx.test("Ogre.CompositorWorkspace.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.CompositorWorkspace.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.CompositorWorkspace.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
