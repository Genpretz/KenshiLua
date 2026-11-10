local runner = require("kltest.runner")

-- The cases run in game, where a nil engine object fails the case, so LuaLS's nil checks on
-- each engine call are left to the runner (as in harness_self_test.lua).
---@diagnostic disable: need-check-nil

-- Hand-written cases for Ogre.SceneManager: create, attach, inspect and destroy scene objects, the
-- MovableObject downcast registry, the manual object section cycle and Ogre exception conversion.
local function renderer()
    return getKingOfRenderThread().render
end

runner.register_menu_suite("bindings/Ogre/SceneManager/cases", function(ctx)
    ctx.test("Ogre.SceneManager.createLight: light attach, downcast on read back, destroy", function(t)
        local sm = renderer():getSceneManager()
        t.assert_match(tostring(sm), "Ogre.SceneManager", "scene manager is typed")
        local node = assert(sm:getRootSceneNode():createChildSceneNode())
        local light = assert(sm:createLight())
        t.assert_match(tostring(light), "Ogre.Light", "created light is typed")
        -- Inline getters read fields at header offsets; these round trips catch a layout drift
        -- between the headers and the game's OgreMain DLL (plan 4.8).
        t.assert_equal(light:getType(), Ogre.Light.LightTypes.LT_POINT, "a new light is a point light")
        light:setType(Ogre.Light.LightTypes.LT_SPOTLIGHT)
        t.assert_equal(light:getType(), Ogre.Light.LightTypes.LT_SPOTLIGHT, "light type round trip")
        light:setPowerScale(2.5)
        t.assert_near(light:getPowerScale(), 2.5, 1e-6, "power scale round trip")
        light:setAttenuation(10, 1, 0, 0)
        t.assert_near(light:getAttenuationRange(), 10, 1e-6, "attenuation range round trip")
        light:setType(Ogre.Light.LightTypes.LT_POINT)
        light:setDiffuseColour(Ogre.ColourValue(1, 0.5, 0.25, 1))
        local colour = light:getDiffuseColour()
        t.assert_near(colour.g, 0.5, 1e-6, "diffuse colour round trip")
        node:attachObject(light)
        t.assert_equal(node:numAttachedObjects(), 1, "one attached object")
        local back = node:getAttachedObject(0)
        t.assert_match(tostring(back), "Ogre.Light", "MovableObject* is downcast through getMovableType()")
        t.assert_equal(back:getId(), light:getId(), "same light")
        t.assert_equal(light:getParentSceneNode():getId(), node:getId(), "parent scene node")
        node:detachObject(light)
        t.assert_equal(node:numAttachedObjects(), 0, "detached")
        sm:destroyLight(light)
        sm:destroySceneNode(node)
    end)

    ctx.test("Ogre.SceneManager.createManualObject: section cycle with the operation type enum", function(t)
        local sm = renderer():getSceneManager()
        local mo = assert(sm:createManualObject())
        t.assert_match(tostring(mo), "Ogre.ManualObject", "manual object is typed")
        mo:begin("BaseWhiteNoLighting", Ogre.RenderOperation.OperationType.OT_LINE_LIST)
        mo:position(0, 0, 0)
        mo:position(Ogre.Vector3(0, 1, 0))
        mo["end"](mo)
        t.assert_equal(mo:getNumSections(), 1, "one section")
        local node = assert(sm:getRootSceneNode():createChildSceneNode())
        node:attachObject(mo)
        local back = node:getAttachedObject(0)
        t.assert_match(tostring(back), "Ogre.ManualObject", "downcast to ManualObject")
        node:detachObject(mo)
        sm:destroyManualObject(mo)
        sm:destroySceneNode(node)
    end)

    ctx.test("Ogre.SceneManager.createEntity: Ogre exceptions become Lua errors", function(t)
        local sm = renderer():getSceneManager()
        local ok, err = pcall(function() return sm:createEntity("kltest_no_such_mesh_ever.mesh") end)
        t.assert_true(not ok, "a missing mesh raises")
        t.assert_match(tostring(err), "createEntity", "error names the method")
    end)
end, { exclude_from = { "smoke" } })
