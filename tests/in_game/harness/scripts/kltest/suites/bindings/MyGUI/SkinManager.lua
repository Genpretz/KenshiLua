local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.SkinManager, generated from MyGUI's C++ API (OgreBindingsPlan.md
-- step 5). isExist is MyGUI's own: it finds skins, not other resources such as layout templates.
runner.register_menu_suite("bindings/MyGUI/SkinManager/cases", function(ctx)
    ctx.test("MyGUI.SkinManager.isExist: skins only; ResourceManager finds every resource", function(t)
        local skins = MyGUI.SkinManager.getInstance()
        local resources = MyGUI.ResourceManager.getInstance()
        t.assert_equal(MyGUI.SkinManager.getClassTypeName(), "SkinManager", "singleton class name")
        t.assert_true(not skins:isExist("kltest_no_such_skin"), "an unknown name")
        local default = skins:getDefaultSkin()
        t.assert_true(skins:isExist(default), "the default skin exists")
        t.assert_true(resources:isExist(default), "a skin is also a resource")
    end)

    ctx.test("MyGUI.SkinManager.setDefaultSkin: round trip", function(t)
        local skins = MyGUI.SkinManager.getInstance()
        local default = skins:getDefaultSkin()
        skins:setDefaultSkin(default)
        t.assert_equal(skins:getDefaultSkin(), default, "default skin unchanged")
    end)

    ctx.test("MyGUI.SkinManager.getDefaultSkin: the deprecated names still work", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        local skins = MyGUI.SkinManager.getInstance()
        local resources = MyGUI.ResourceManager.getInstance()
        local default = skins:getDefaultSkin()
        t.assert_equal(MyGUI.getDefaultSkin(), default, "MyGUI.getDefaultSkin")
        MyGUI.setDefaultSkin(default)
        for _, name in ipairs({ default, "PanelEmpty", "Kenshi_Button1", "kltest_no_such_skin" }) do
            t.assert_equal(MyGUI.isSkinExist(name), skins:isExist(name) or resources:isExist(name), "MyGUI.isSkinExist(" .. name .. ")")
        end
        t.assert_equal(tostring(skins:getInstance()), tostring(skins), "getInstance on the instance")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)

    ctx.test("MyGUI.SkinManager.getDefaultSkin: the old calls without a receiver still work", function(t)
        ---@diagnostic disable: missing-parameter, param-type-mismatch -- the deprecated dot form
        local skins = MyGUI.SkinManager.getInstance()
        t.assert_equal(skins.getDefaultSkin(), skins:getDefaultSkin(), "getDefaultSkin")
        t.assert_true(skins.isExist(skins:getDefaultSkin()), "isExist")
        ---@diagnostic enable: missing-parameter, param-type-mismatch
    end)
end, { exclude_from = { "smoke" } })
