local runner = require("kltest.runner")

-- The cases run in game, where a nil engine object fails the case, so LuaLS's nil checks on
-- each engine call are left to the runner (as in harness_self_test.lua).
---@diagnostic disable: need-check-nil

-- Hand-written cases for Ogre.InstancedEntity. The game's OgreMain stores a batch's custom params
-- as getNumCustomParams() values per instance and indexes them at instanceId * count + idx with no
-- range check, so an idx at or above the count reads or writes another instance's values or past
-- the array; the binding raises instead (OgreBindings::checkCustomParamIndex). Each case makes its
-- own manager on a one-triangle mesh no game object uses.
local MESH = "kltest_instancing"
local GROUP = "General"
local MATERIAL = "BaseWhiteNoLighting"
local Technique = Ogre.InstanceManager.InstancingTechnique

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

-- Runs body(first, second) on two entities of one batch whose manager has numCustomParams
-- params each, and destroys the manager afterwards, also when body fails.
local function withEntities(name, numCustomParams, body)
    ensureMesh()
    local sm = sceneManager()
    local manager = assert(sm:createInstanceManager(name, MESH, GROUP, Technique.HWInstancingBasic, 4))
    local ok, err = pcall(function()
        manager:setNumCustomParams(numCustomParams)
        local first = assert(manager:createInstancedEntity(MATERIAL))
        local second = assert(manager:createInstancedEntity(MATERIAL))
        body(first, second)
    end)
    sm:destroyInstanceManager(manager)
    if not ok then
        error(err, 0)
    end
end

local function assertVector4(t, actual, x, y, z, w, label)
    t.assert_equal(type(actual), "table", label .. " is a Vector4 table")
    t.assert_near(actual.x, x, 1e-6, label .. " x")
    t.assert_near(actual.y, y, 1e-6, label .. " y")
    t.assert_near(actual.z, z, 1e-6, label .. " z")
    t.assert_near(actual.w, w, 1e-6, label .. " w")
end

local function expectIndexError(t, member, idx, count, call)
    local ok, err = pcall(call)
    local label = string.format("%s(%d)", member, idx)
    t.assert_true(not ok, label .. " raises")
    t.assert_match(tostring(err), string.format("Ogre::InstancedEntity::%s: idx %d is out of range; the entity's InstanceManager has %d custom params",
        member, idx, count), label .. " names the member, idx and count")
end

runner.register_menu_suite("bindings/Ogre/InstancedEntity/cases", function(ctx)
    ctx.test("Ogre.InstancedEntity.getCustomParam: zero until setCustomParam, kept for each instance", function(t)
        withEntities("kltest_ie_custom_params", 2, function(first, second)
            assertVector4(t, first:getCustomParam(0), 0, 0, 0, 0, "first param 0 starts at zero")
            assertVector4(t, first:getCustomParam(1), 0, 0, 0, 0, "first param 1 starts at zero")
            first:setCustomParam(1, Ogre.Vector4(1, 2, 3, 4))
            second:setCustomParam(0, { x = 5, y = 6, z = 7, w = 8 })
            assertVector4(t, first:getCustomParam(1), 1, 2, 3, 4, "first param 1")
            assertVector4(t, first:getCustomParam(0), 0, 0, 0, 0, "first param 0 unchanged")
            assertVector4(t, second:getCustomParam(0), 5, 6, 7, 8, "second param 0")
            assertVector4(t, second:getCustomParam(1), 0, 0, 0, 0, "second param 1 unchanged")
        end)
    end)

    -- With two params, idx 2 of one instance is param 0 of the next; whichever order the batch
    -- hands the entities out, one of the two out-of-range writes would land on the other entity.
    ctx.test("Ogre.InstancedEntity.setCustomParam: an idx at or above the manager's count raises and writes nothing (regression: unchecked index)", function(t)
        withEntities("kltest_ie_custom_param_range", 2, function(first, second)
            first:setCustomParam(0, Ogre.Vector4(1, 1, 1, 1))
            second:setCustomParam(0, Ogre.Vector4(2, 2, 2, 2))
            for _, entity in ipairs({ first, second }) do
                for _, idx in ipairs({ 2, 3, 255 }) do
                    expectIndexError(t, "setCustomParam", idx, 2, function() entity:setCustomParam(idx, Ogre.Vector4(9, 9, 9, 9)) end)
                    expectIndexError(t, "getCustomParam", idx, 2, function() return entity:getCustomParam(idx) end)
                end
            end
            assertVector4(t, first:getCustomParam(0), 1, 1, 1, 1, "first param 0 unchanged")
            assertVector4(t, second:getCustomParam(0), 2, 2, 2, 2, "second param 0 unchanged")
            assertVector4(t, first:getCustomParam(1), 0, 0, 0, 0, "first param 1 unchanged")
            assertVector4(t, second:getCustomParam(1), 0, 0, 0, 0, "second param 1 unchanged")
        end)
    end)

    ctx.test("Ogre.InstancedEntity.getCustomParam: a manager without custom params has no valid idx", function(t)
        withEntities("kltest_ie_no_custom_params", 0, function(first)
            expectIndexError(t, "getCustomParam", 0, 0, function() return first:getCustomParam(0) end)
            expectIndexError(t, "setCustomParam", 0, 0, function() first:setCustomParam(0, Ogre.Vector4(1, 2, 3, 4)) end)
        end)
    end)
end, { exclude_from = { "smoke" } })
