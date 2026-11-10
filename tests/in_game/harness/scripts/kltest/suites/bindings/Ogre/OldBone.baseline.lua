-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.OldBone: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.OldBone",
    short_name = "OldBone",
    metatable = "KenshiLua.Ogre.OldBone",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "createChild", static = false },
        { name = "getHandle", static = false },
        { name = "isManuallyControlled", static = false },
        { name = "needUpdate", static = false },
        { name = "reset", static = false },
        { name = "setBindingPose", static = false },
        { name = "setManuallyControlled", static = false },
    },
    properties = {},
    chain = {
        {
            lua_type = "Ogre.OldNode",
            metatable = "KenshiLua.Ogre.OldNode",
            custom_indexer = false,
            methods = { "addChild", "cancelUpdate", "convertLocalToWorldOrientation", "convertLocalToWorldPosition", "convertWorldToLocalOrientation", "convertWorldToLocalPosition", "createChild", "getChild", "getInheritOrientation", "getInheritScale", "getInitialOrientation", "getInitialPosition", "getInitialScale", "getLocalAxes", "getName", "getOrientation", "getParent", "getPosition", "getScale", "getSquaredViewDepth", "needUpdate", "numChildren", "pitch", "removeAllChildren", "removeChild", "requestUpdate", "resetOrientation", "resetToInitialState", "roll", "rotate", "scale", "setInheritOrientation", "setInheritScale", "setInitialState", "setOrientation", "setPosition", "setScale", "translate", "yaw" },
            properties = {},
        },
    },
    enums = {},
}

runner.register_game_suite("bindings/Ogre/OldBone/baseline", function(ctx)
    ctx.test("Ogre.OldBone.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.OldBone.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.OldBone.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.OldBone.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
