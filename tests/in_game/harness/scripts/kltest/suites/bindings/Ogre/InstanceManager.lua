local runner = require("kltest.runner")

-- The cases run in game, where a nil engine object fails the case, so LuaLS's nil checks on
-- each engine call are left to the runner (as in harness_self_test.lua).
---@diagnostic disable: need-check-nil

-- Hand-written cases for Ogre.InstanceManager. The game's OgreMain keeps a render queue group byte
-- after mSharedRenderOperation that upstream Ogre 2.0 does not have (mRenderQueueGroup in
-- OgreInstanceManager.h). Without it the inline getters read 8 bytes early: getInstancingTechnique
-- returned mInstancesPerBatch, getNumCustomParams the low byte of mMaxLookupTableInstances (16) and
-- getSceneManager a word inside mBatchSettings. Each case makes its own manager on a one-triangle
-- mesh no game object uses, with values that tell the two layouts apart. setSetting and getSetting
-- index a two-element array by id without a range check in the game's OgreMain; the binding raises
-- for any other id (OgreBindings::checkBatchSettingId).
local MESH = "kltest_instancing"
local GROUP = "General"
local MATERIAL = "BaseWhiteNoLighting"
local Technique = Ogre.InstanceManager.InstancingTechnique
local Setting = Ogre.InstanceManager.BatchSettingId

local function sceneManager()
    return getKingOfRenderThread().render:getSceneManager()
end

local function ensureMesh()
    if Ogre.MeshManager.getSingletonPtr():resourceExists(MESH) then
        return
    end
    local sm = sceneManager()
    local mo = assert(sm:createManualObject())
    mo:begin(MATERIAL, Ogre.RenderOperation.OperationType.OT_TRIANGLE_LIST)
    mo:position(0, 0, 0)
    mo:position(1, 0, 0)
    mo:position(0, 1, 0)
    mo:triangle(0, 1, 2)
    mo["end"](mo)
    mo:convertToMesh(MESH, GROUP)
    sm:destroyManualObject(mo)
end

-- Runs body(manager, sm) and destroys the manager afterwards, also when body fails.
local function withManager(name, technique, instancesPerBatch, body)
    ensureMesh()
    local sm = sceneManager()
    local manager = assert(sm:createInstanceManager(name, MESH, GROUP, technique, instancesPerBatch))
    local ok, err = pcall(body, manager, sm)
    sm:destroyInstanceManager(manager)
    if not ok then
        error(err, 0)
    end
end

runner.register_menu_suite("bindings/Ogre/InstanceManager/cases", function(ctx)
    ctx.test("Ogre.InstanceManager.getInstancingTechnique: the technique passed to createInstanceManager", function(t)
        withManager("kltest_im_technique_hw", Technique.HWInstancingBasic, 7, function(manager)
            t.assert_equal(manager:getInstancingTechnique(), Technique.HWInstancingBasic, "HWInstancingBasic, not mInstancesPerBatch (7)")
        end)
        withManager("kltest_im_technique_shader", Technique.ShaderBased, 9, function(manager)
            t.assert_equal(manager:getInstancingTechnique(), Technique.ShaderBased, "ShaderBased, not mInstancesPerBatch (9)")
        end)
    end)

    ctx.test("Ogre.InstanceManager.getSceneManager: the scene manager that created it", function(t)
        withManager("kltest_im_scene_manager", Technique.HWInstancingBasic, 4, function(manager, sm)
            t.assert_equal(manager:getSceneManager(), sm, "creator")
        end)
    end)

    ctx.test("Ogre.InstanceManager.getNumCustomParams: 0 for a new manager, then what setNumCustomParams set", function(t)
        withManager("kltest_im_custom_params", Technique.HWInstancingBasic, 4, function(manager)
            t.assert_equal(manager:getNumCustomParams(), 0, "a new manager has none, not mMaxLookupTableInstances (16)")
            manager:setNumCustomParams(3)
            manager:setMaxLookupTableInstances(40)
            t.assert_equal(manager:getNumCustomParams(), 3, "round trip")
        end)
    end)

    ctx.test("Ogre.InstanceManager.getName: the IdString of the custom name", function(t)
        withManager("kltest_im_name", Technique.HWInstancingBasic, 4, function(manager, sm)
            t.assert_equal(manager:getName(), Ogre.IdString("kltest_im_name"), "name")
            t.assert_equal(sm:getInstanceManager("kltest_im_name"), manager, "found by name")
        end)
    end)

    ctx.test("Ogre.InstanceManager.createInstancedEntity: first batch, settings and the setters that need no batch", function(t)
        withManager("kltest_im_entities", Technique.HWInstancingBasic, 4, function(manager, sm)
            t.assert_true(manager:getMaxOrBestNumInstancesPerBatch(MATERIAL, 4, Ogre.InstanceManagerFlags.IM_USE16BIT) > 0,
                "a hardware batch holds instances")
            t.assert_true(not manager:hasSettings(MATERIAL), "no settings before the first batch")
            local entity = assert(manager:createInstancedEntity(MATERIAL))
            t.assert_match(tostring(entity), "Ogre.InstancedEntity", "typed")
            t.assert_equal(entity:getMovableType(), "InstancedEntity", "movable type")
            t.assert_true(manager:hasSettings(MATERIAL), "the first batch adds the material's settings")
            for _, setter in ipairs({ "setInstancesPerBatch", "setMaxLookupTableInstances", "setNumCustomParams" }) do
                local ok, err = pcall(manager[setter], manager, 2)
                t.assert_true(not ok, setter .. " raises once a batch exists")
                t.assert_match(tostring(err), setter, "the error names " .. setter)
            end
            manager:setBatchesAsStatic(false)
            manager:defragmentBatches(false)
            sm:destroyInstancedEntity(entity)
            manager:cleanupEmptyBatches()
        end)
    end)

    -- Without a material, the game's setSetting walks the batch map rather than the stored
    -- settings, and buildNewBatch keys that map by the material name followed by the scene type
    -- (materialName + StringConverter::toString(sceneType)). The setting is stored under that key,
    -- so getSetting with the material name alone does not see it.
    ctx.test("Ogre.InstanceManager.getSetting: the defaults, then what setSetting stored for one material or every batch key", function(t)
        withManager("kltest_im_settings", Technique.HWInstancingBasic, 4, function(manager, sm)
            t.assert_equal(manager:getSetting(Setting.CAST_SHADOWS, MATERIAL), true, "CAST_SHADOWS defaults to true")
            t.assert_equal(manager:getSetting(Setting.SHOW_BOUNDINGBOX, MATERIAL), false, "SHOW_BOUNDINGBOX defaults to false")
            manager:setSetting(Setting.CAST_SHADOWS, false, MATERIAL)
            t.assert_true(manager:hasSettings(MATERIAL), "a named material gets settings before its first batch")
            t.assert_equal(manager:getSetting(Setting.CAST_SHADOWS, MATERIAL), false, "stored for the material")
            t.assert_equal(manager:getSetting(Setting.SHOW_BOUNDINGBOX, MATERIAL), false, "the other setting is unchanged")
            t.assert_equal(manager:getSetting(Setting.CAST_SHADOWS, Ogre.IdString(MATERIAL)), false, "an IdString names the same material")
            local batchKey = MATERIAL .. tostring(Ogre.SceneMemoryMgrTypes.SCENE_DYNAMIC)
            manager:setSetting(Setting.SHOW_BOUNDINGBOX, true)
            t.assert_true(not manager:hasSettings(batchKey), "no material and no batch: nothing stored")
            local entity = assert(manager:createInstancedEntity(MATERIAL))
            manager:setSetting(Setting.SHOW_BOUNDINGBOX, true)
            t.assert_equal(manager:getSetting(Setting.SHOW_BOUNDINGBOX, batchKey), true, "no material: stored under the batch key")
            t.assert_equal(manager:getSetting(Setting.CAST_SHADOWS, batchKey), true, "the batch key's other setting is the default")
            t.assert_equal(manager:getSetting(Setting.SHOW_BOUNDINGBOX, MATERIAL), false, "the material's own settings are unchanged")
            sm:destroyInstancedEntity(entity)
        end)
    end)

    ctx.test("Ogre.InstanceManager.setSetting: an id outside BatchSettingId raises and stores nothing (regression: unchecked setting[id])", function(t)
        withManager("kltest_im_setting_ids", Technique.HWInstancingBasic, 4, function(manager)
            manager:setSetting(Setting.CAST_SHADOWS, false, MATERIAL)
            for _, id in ipairs({ Setting.NUM_SETTINGS, 3, 200, -1 }) do
                for _, call in ipairs({
                    { "setSetting", function() manager:setSetting(id, true, MATERIAL) end },
                    { "setSetting", function() manager:setSetting(id, true) end },
                    { "getSetting", function() return manager:getSetting(id, MATERIAL) end },
                }) do
                    local ok, err = pcall(call[2])
                    local label = string.format("%s(%d)", call[1], id)
                    t.assert_true(not ok, label .. " raises")
                    t.assert_match(tostring(err), "Ogre::InstanceManager::" .. call[1] .. ": id " .. id .. " is not a setting", label .. " names the member and id")
                end
            end
            t.assert_equal(manager:getSetting(Setting.CAST_SHADOWS, MATERIAL), false, "CAST_SHADOWS unchanged")
            t.assert_equal(manager:getSetting(Setting.SHOW_BOUNDINGBOX, MATERIAL), false, "SHOW_BOUNDINGBOX unchanged")
        end)
    end)
end, { exclude_from = { "smoke" } })
