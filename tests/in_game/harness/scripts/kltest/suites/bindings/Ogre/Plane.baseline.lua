-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Plane: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Plane",
    short_name = "Plane",
    metatable = "KenshiLua.Ogre.Plane",
    class_table = "Ogre.Plane",
    custom_indexer = false,
    methods = {
        { name = "getDistance", static = false },
        { name = "getSide", static = false },
        { name = "normalise", static = false },
        { name = "operator_eq", static = false },
        { name = "projectVector", static = false },
        { name = "redefine", static = false },
    },
    properties = {
        { name = "d", readable = true, writable = true },
        { name = "normal", readable = true, writable = true },
    },
    chain = {},
    enums = {
        {
            name = "Ogre.Plane.Side",
            constants = { { "NO_SIDE", 0 }, { "POSITIVE_SIDE", 1 }, { "NEGATIVE_SIDE", 2 }, { "BOTH_SIDE", 3 } },
        },
    },
}

runner.register_menu_suite("bindings/Ogre/Plane/baseline", function(ctx)
    ctx.test("Ogre.Plane.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Plane.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Plane.enums: values match the headers", function(t)
        baseline.expect_enum(t, class)
    end)

    ctx.test("Ogre.Plane.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.Plane.d: number or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["d"], { kind = "primitive", name = "number" }, "Ogre.Plane.d")
        end)
    end)

    ctx.test("Ogre.Plane.normal: Ogre.Vector3 or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["normal"], { kind = "class", name = "Ogre.Vector3", metatable = "KenshiLua.Ogre.Vector3" }, "Ogre.Plane.normal")
        end)
    end)
end, { exclude_from = { "smoke" } })
