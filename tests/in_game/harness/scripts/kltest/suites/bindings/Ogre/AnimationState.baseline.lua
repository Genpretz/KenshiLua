-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.AnimationState: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.AnimationState",
    short_name = "AnimationState",
    metatable = "KenshiLua.Ogre.AnimationState",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "addTime", static = false },
        { name = "copyStateFrom", static = false },
        { name = "createBlendMask", static = false },
        { name = "destroyBlendMask", static = false },
        { name = "getAnimationName", static = false },
        { name = "getBlendMaskEntry", static = false },
        { name = "getEnabled", static = false },
        { name = "getLength", static = false },
        { name = "getLoop", static = false },
        { name = "getParent", static = false },
        { name = "getTimePosition", static = false },
        { name = "getWeight", static = false },
        { name = "hasBlendMask", static = false },
        { name = "hasEnded", static = false },
        { name = "setBlendMaskEntry", static = false },
        { name = "setEnabled", static = false },
        { name = "setLength", static = false },
        { name = "setLoop", static = false },
        { name = "setTimePosition", static = false },
        { name = "setWeight", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_game_suite("bindings/Ogre/AnimationState/baseline", function(ctx)
    ctx.test("Ogre.AnimationState.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.AnimationState.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.AnimationState.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
