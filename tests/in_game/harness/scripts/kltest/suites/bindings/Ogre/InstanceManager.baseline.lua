-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.InstanceManager: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.InstanceManager",
    short_name = "InstanceManager",
    metatable = "KenshiLua.Ogre.InstanceManager",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "cleanupEmptyBatches", static = false },
        { name = "createInstancedEntity", static = false },
        { name = "defragmentBatches", static = false },
        { name = "getInstancingTechnique", static = false },
        { name = "getMaxOrBestNumInstancesPerBatch", static = false },
        { name = "getName", static = false },
        { name = "getNumCustomParams", static = false },
        { name = "getSceneManager", static = false },
        { name = "getSetting", static = false },
        { name = "hasSettings", static = false },
        { name = "setBatchesAsStatic", static = false },
        { name = "setInstancesPerBatch", static = false },
        { name = "setMaxLookupTableInstances", static = false },
        { name = "setNumCustomParams", static = false },
        { name = "setSetting", static = false },
    },
    properties = {},
    chain = {},
    enums = {
        {
            name = "Ogre.InstanceManager.BatchSettingId",
            constants = { { "CAST_SHADOWS", 0 }, { "SHOW_BOUNDINGBOX", 1 }, { "NUM_SETTINGS", 2 } },
        },
        {
            name = "Ogre.InstanceManager.InstancingTechnique",
            constants = {
                { "ShaderBased", 0 },
                { "TextureVTF", 1 },
                { "HWInstancingBasic", 2 },
                { "HWInstancingVTF", 3 },
                { "InstancingTechniquesCount", 4 },
            },
        },
    },
}

runner.register_menu_suite("bindings/Ogre/InstanceManager/baseline", function(ctx)
    ctx.test("Ogre.InstanceManager.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.InstanceManager.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.InstanceManager.enums: values match the headers", function(t)
        baseline.expect_enum(t, class)
    end)

    ctx.test("Ogre.InstanceManager.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
