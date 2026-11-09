-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.SceneNode: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.SceneNode",
    short_name = "SceneNode",
    metatable = "KenshiLua.Ogre.SceneNode",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "attachObject", static = false },
        { name = "createChildSceneNode", static = false },
        { name = "detachAllObjects", static = false },
        { name = "detachObject", static = false },
        { name = "flipVisibility", static = false },
        { name = "getAttachedObject", static = false },
        { name = "getCreator", static = false },
        { name = "getParentSceneNode", static = false },
        { name = "isYawFixed", static = false },
        { name = "lookAt", static = false },
        { name = "numAttachedObjects", static = false },
        { name = "removeAndDestroyAllChildren", static = false },
        { name = "removeAndDestroyChild", static = false },
        { name = "setAutoTracking", static = false },
        { name = "setDebugDisplayEnabled", static = false },
        { name = "setDirection", static = false },
        { name = "setFixedYawAxis", static = false },
        { name = "setStatic", static = false },
        { name = "setVisible", static = false },
        { name = "yaw", static = false },
    },
    properties = {},
    chain = {
        {
            lua_type = "Ogre.Node",
            metatable = "KenshiLua.Ogre.Node",
            custom_indexer = false,
            methods = { "addChild", "convertLocalToWorldOrientation", "convertLocalToWorldPosition", "convertWorldToLocalOrientation", "convertWorldToLocalPosition", "createChild", "getChild", "getDepthLevel", "getId", "getInheritOrientation", "getInheritScale", "getLocalAxes", "getName", "getOrientation", "getParent", "getPosition", "getScale", "getSquaredViewDepth", "isStatic", "numChildren", "pitch", "removeAllChildren", "removeChild", "resetOrientation", "roll", "rotate", "scale", "setInheritOrientation", "setInheritScale", "setName", "setOrientation", "setPosition", "setScale", "setStatic", "translate", "yaw" },
            properties = { "mGlobalIndex", "mParentIndex" },
        },
    },
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/SceneNode/baseline", function(ctx)
    ctx.test("Ogre.SceneNode.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.SceneNode.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.SceneNode.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.SceneNode.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
