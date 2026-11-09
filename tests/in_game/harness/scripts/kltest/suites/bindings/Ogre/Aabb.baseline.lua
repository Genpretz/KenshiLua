-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Aabb: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Aabb",
    short_name = "Aabb",
    metatable = "KenshiLua.Ogre.Aabb",
    class_table = "Ogre.Aabb",
    custom_indexer = false,
    methods = {
        { name = "contains", static = false },
        { name = "distance", static = false },
        { name = "getMaximum", static = false },
        { name = "getMinimum", static = false },
        { name = "getRadius", static = false },
        { name = "getRadiusOrigin", static = false },
        { name = "getSize", static = false },
        { name = "intersects", static = false },
        { name = "merge", static = false },
        { name = "newFromExtents", static = true },
        { name = "setExtents", static = false },
        { name = "transformAffine", static = false },
        { name = "volume", static = false },
    },
    properties = {
        { name = "mCenter", readable = true, writable = true },
        { name = "mHalfSize", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_menu_suite("bindings/Ogre/Aabb/baseline", function(ctx)
    ctx.test("Ogre.Aabb.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Aabb.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Aabb.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.Aabb.mCenter: Ogre.Vector3 or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["mCenter"], { kind = "class", name = "Ogre.Vector3", metatable = "KenshiLua.Ogre.Vector3" }, "Ogre.Aabb.mCenter")
        end)
    end)

    ctx.test("Ogre.Aabb.mHalfSize: Ogre.Vector3 or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["mHalfSize"], { kind = "class", name = "Ogre.Vector3", metatable = "KenshiLua.Ogre.Vector3" }, "Ogre.Aabb.mHalfSize")
        end)
    end)
end, { exclude_from = { "smoke" } })
