local runner = require("kltest.runner")

-- The cases run in game, where a nil engine object fails the case, so LuaLS's nil checks on
-- each engine call are left to the runner (as in harness_self_test.lua).
---@diagnostic disable: need-check-nil

-- Hand-written cases for Ogre.MaterialManager: the resource manager singletons, a lookup of Ogre's
-- built-in material and the ResourceManager members inherited by every manager.
runner.register_menu_suite("bindings/Ogre/MaterialManager/cases", function(ctx)
    ctx.test("Ogre.MaterialManager.getByName: built-in material through the singleton", function(t)
        local manager = Ogre.MaterialManager.getSingletonPtr()
        t.assert_match(tostring(manager), "Ogre.MaterialManager", "typed manager")
        t.assert_equal(manager:getResourceType(), "Material", "inherited ResourceManager member")
        local material = manager:getByName("BaseWhiteNoLighting")
        t.assert_match(tostring(material), "Ogre.MaterialPtr", "owned MaterialPtr")
        t.assert_true(not material:isNull(), "Ogre's built-in material exists")
        local resource = material:get()
        t.assert_match(tostring(resource), "Ogre.Material", "resource downcast to Material")
        t.assert_equal(resource:getName(), "BaseWhiteNoLighting", "name round trip")
        local missing = manager:getByName("kltest_no_such_material_ever")
        t.assert_true(missing:isNull(), "an unknown name yields a null pointer, not an error")
    end)

    ctx.test("Ogre.MaterialManager.resourceExists: existence checks and memory accounting", function(t)
        local manager = Ogre.MaterialManager.getSingletonPtr()
        t.assert_equal(manager:resourceExists("BaseWhiteNoLighting"), true, "exists")
        t.assert_equal(manager:resourceExists("kltest_no_such_material_ever"), false, "does not exist")
        t.assert_equal(type(manager:getMemoryBudget()), "number", "memory budget")
        t.assert_true(manager:getMemoryUsage() >= 0, "memory usage")
        t.assert_match(tostring(Ogre.TextureManager.getSingletonPtr()), "Ogre.TextureManager", "texture manager singleton")
        t.assert_match(tostring(Ogre.MeshManager.getSingletonPtr()), "Ogre.MeshManager", "mesh manager singleton")
        t.assert_match(tostring(Ogre.ResourceGroupManager.getSingletonPtr()), "Ogre.ResourceGroupManager", "group manager singleton")
    end)

    ctx.test("Ogre.MaterialManager.create: binds through its C++ defaults, without a loader or parameters", function(t)
        local manager = Ogre.MaterialManager.getSingletonPtr()
        local material = manager:create("kltest_created_material", "General")
        local ok, err = pcall(function()
            t.assert_true(not material:isNull(), "create(name, group)")
            t.assert_equal(material:get():getName(), "kltest_created_material", "named")
            t.assert_true(manager:resourceExists("kltest_created_material"), "registered with the manager")
        end)
        manager:remove("kltest_created_material")
        t.assert_true(ok, tostring(err))
        t.assert_true(not manager:resourceExists("kltest_created_material"), "removed")
    end)
end, { exclude_from = { "smoke" } })
