-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.AnimationStateSet: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.AnimationStateSet",
    short_name = "AnimationStateSet",
    metatable = "KenshiLua.Ogre.AnimationStateSet",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "copyMatchingState", static = false },
        { name = "getDirtyFrameNumber", static = false },
        { name = "hasEnabledAnimationState", static = false },
        { name = "removeAllAnimationStates", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_game_suite("bindings/Ogre/AnimationStateSet/baseline", function(ctx)
    ctx.test("Ogre.AnimationStateSet.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.AnimationStateSet.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.AnimationStateSet.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
