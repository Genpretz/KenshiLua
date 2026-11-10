-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.SubMesh: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.SubMesh",
    short_name = "SubMesh",
    metatable = "KenshiLua.Ogre.SubMesh",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "addTextureAlias", static = false },
        { name = "clearBoneAssignments", static = false },
        { name = "clone", static = false },
        { name = "generateExtremes", static = false },
        { name = "getMaterialName", static = false },
        { name = "getTextureAliasCount", static = false },
        { name = "getVertexAnimationIncludesNormals", static = false },
        { name = "getVertexAnimationType", static = false },
        { name = "hasTextureAliases", static = false },
        { name = "isBuildEdgesEnabled", static = false },
        { name = "isMatInitialised", static = false },
        { name = "removeAllTextureAliases", static = false },
        { name = "removeTextureAlias", static = false },
        { name = "setBuildEdgesEnabled", static = false },
        { name = "setMaterialName", static = false },
        { name = "updateMaterialUsingTextureAliases", static = false },
    },
    properties = {
        { name = "operationType", readable = true, writable = true },
        { name = "parent", readable = true, writable = true },
        { name = "useSharedVertices", readable = true, writable = true },
    },
    chain = {},
    enums = {},
}

runner.register_game_suite("bindings/Ogre/SubMesh/baseline", function(ctx)
    ctx.test("Ogre.SubMesh.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.SubMesh.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.SubMesh.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)

    ctx.test("Ogre.SubMesh.operationType: readable (declared type Ogre.RenderOperation.OperationType) or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["operationType"], { kind = "any" }, "Ogre.SubMesh.operationType")
        end)
    end)

    ctx.test("Ogre.SubMesh.parent: Ogre.Mesh or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["parent"], { kind = "class", name = "Ogre.Mesh", metatable = "KenshiLua.Ogre.Mesh" }, "Ogre.SubMesh.parent")
        end)
    end)

    ctx.test("Ogre.SubMesh.useSharedVertices: boolean or nil", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_lua_type(t, inst["useSharedVertices"], { kind = "primitive", name = "boolean" }, "Ogre.SubMesh.useSharedVertices")
        end)
    end)
end, { exclude_from = { "smoke" } })
