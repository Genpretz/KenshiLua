-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.OldNode: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.OldNode",
    short_name = "OldNode",
    metatable = "KenshiLua.Ogre.OldNode",
    class_table = "Ogre.OldNode",
    custom_indexer = false,
    methods = {
        { name = "addChild", static = false },
        { name = "cancelUpdate", static = false },
        { name = "convertLocalToWorldOrientation", static = false },
        { name = "convertLocalToWorldPosition", static = false },
        { name = "convertWorldToLocalOrientation", static = false },
        { name = "convertWorldToLocalPosition", static = false },
        { name = "createChild", static = false },
        { name = "getChild", static = false },
        { name = "getInheritOrientation", static = false },
        { name = "getInheritScale", static = false },
        { name = "getInitialOrientation", static = false },
        { name = "getInitialPosition", static = false },
        { name = "getInitialScale", static = false },
        { name = "getLocalAxes", static = false },
        { name = "getName", static = false },
        { name = "getOrientation", static = false },
        { name = "getParent", static = false },
        { name = "getPosition", static = false },
        { name = "getScale", static = false },
        { name = "getSquaredViewDepth", static = false },
        { name = "needUpdate", static = false },
        { name = "numChildren", static = false },
        { name = "pitch", static = false },
        { name = "processQueuedUpdates", static = true },
        { name = "queueNeedUpdate", static = true },
        { name = "removeAllChildren", static = false },
        { name = "removeChild", static = false },
        { name = "requestUpdate", static = false },
        { name = "resetOrientation", static = false },
        { name = "resetToInitialState", static = false },
        { name = "roll", static = false },
        { name = "rotate", static = false },
        { name = "scale", static = false },
        { name = "setInheritOrientation", static = false },
        { name = "setInheritScale", static = false },
        { name = "setInitialState", static = false },
        { name = "setOrientation", static = false },
        { name = "setPosition", static = false },
        { name = "setScale", static = false },
        { name = "translate", static = false },
        { name = "yaw", static = false },
    },
    properties = {},
    chain = {},
    enums = {},
}

runner.register_game_suite("bindings/Ogre/OldNode/baseline", function(ctx)
    ctx.test("Ogre.OldNode.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.OldNode.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.OldNode.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
