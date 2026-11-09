-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Node: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Node",
    short_name = "Node",
    metatable = "KenshiLua.Ogre.Node",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "addChild", static = false },
        { name = "convertLocalToWorldOrientation", static = false },
        { name = "convertLocalToWorldPosition", static = false },
        { name = "convertWorldToLocalOrientation", static = false },
        { name = "convertWorldToLocalPosition", static = false },
        { name = "createChild", static = false },
        { name = "getChild", static = false },
        { name = "getDepthLevel", static = false },
        { name = "getId", static = false },
        { name = "getInheritOrientation", static = false },
        { name = "getInheritScale", static = false },
        { name = "getLocalAxes", static = false },
        { name = "getName", static = false },
        { name = "getOrientation", static = false },
        { name = "getParent", static = false },
        { name = "getPosition", static = false },
        { name = "getScale", static = false },
        { name = "getSquaredViewDepth", static = false },
        { name = "isStatic", static = false },
        { name = "numChildren", static = false },
        { name = "pitch", static = false },
        { name = "removeAllChildren", static = false },
        { name = "removeChild", static = false },
        { name = "resetOrientation", static = false },
        { name = "roll", static = false },
        { name = "rotate", static = false },
        { name = "scale", static = false },
        { name = "setInheritOrientation", static = false },
        { name = "setInheritScale", static = false },
        { name = "setName", static = false },
        { name = "setOrientation", static = false },
        { name = "setPosition", static = false },
        { name = "setScale", static = false },
        { name = "setStatic", static = false },
        { name = "translate", static = false },
        { name = "yaw", static = false },
    },
    properties = {
        { name = "mGlobalIndex", readable = true, writable = true },
        { name = "mParentIndex", readable = true, writable = true },
    },
    chain = {},
    enums = {
        {
            name = "Ogre.Node.TransformSpace",
            constants = { { "TS_LOCAL", 0 }, { "TS_PARENT", 1 }, { "TS_WORLD", 2 } },
        },
    },
}

runner.register_menu_suite("bindings/Ogre/Node/baseline", function(ctx)
    ctx.test("Ogre.Node.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Node.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Node.enums: values match the headers", function(t)
        baseline.expect_enum(t, class)
    end)

    ctx.test("Ogre.Node.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.Node.mGlobalIndex: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["mGlobalIndex"], { kind = "primitive", name = "number" }, "Ogre.Node.mGlobalIndex")
        end)
    end)

    ctx.test("Ogre.Node.mParentIndex: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["mParentIndex"], { kind = "primitive", name = "number" }, "Ogre.Node.mParentIndex")
        end)
    end)
end, { exclude_from = { "smoke" } })
