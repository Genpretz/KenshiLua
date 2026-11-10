local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.ResourceManager, generated from MyGUI's C++ API (OgreBindingsPlan.md
-- step 5). The cases only read: load and removeByName change the game's resources.
runner.register_menu_suite("bindings/MyGUI/ResourceManager/cases", function(ctx)
    ctx.test("MyGUI.ResourceManager.getCount: the game's resources are loaded", function(t)
        local resources = MyGUI.ResourceManager.getInstance()
        t.assert_equal(tostring(MyGUI.ResourceManager.getInstancePtr()), tostring(resources), "getInstancePtr is the same object")
        t.assert_equal(MyGUI.ResourceManager.getClassTypeName(), "ResourceManager", "singleton class name")
        t.assert_true(resources:getCount() > 0, "resources are loaded")
        t.assert_equal(resources:getCategoryName(), "Resource", "MyGUI's resource category")
    end)

    ctx.test("MyGUI.ResourceManager.isExist: finds a skin, not an unknown name", function(t)
        local resources = MyGUI.ResourceManager.getInstance()
        t.assert_true(resources:isExist(MyGUI.SkinManager.getInstance():getDefaultSkin()), "the default skin")
        t.assert_true(not resources:isExist("kltest_no_such_resource"), "an unknown name")
        t.assert_true(not resources:removeByName("kltest_no_such_resource"), "removing an unknown name returns false")
    end)
end, { exclude_from = { "smoke" } })
