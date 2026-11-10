local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.RenderManager, generated from MyGUI's C++ API (OgreBindingsPlan.md
-- step 5). getViewSize is pure virtual in MyGUI; the call goes through the game's Ogre render
-- manager's vtable.
runner.register_menu_suite("bindings/MyGUI/RenderManager/cases", function(ctx)
    ctx.test("MyGUI.RenderManager.getViewSize: an IntSize, as in C++", function(t)
        local manager = MyGUI.RenderManager.getInstance()
        t.assert_equal(MyGUI.RenderManager.getClassTypeName(), "RenderManager", "singleton class name")
        local size = manager:getViewSize()
        t.assert_match(tostring(size), "MyGUI.IntSize", "returns an IntSize")
        t.assert_true(size.width > 0 and size.height > 0, "the view has a size")
    end)

    ctx.test("MyGUI.RenderManager.isFormatSupported: enum struct arguments and results are integers", function(t)
        local manager = MyGUI.RenderManager.getInstance()
        local supported = manager:isFormatSupported(MyGUI.PixelFormat.R8G8B8A8, MyGUI.TextureUsage.Default)
        t.assert_equal(type(supported), "boolean", "isFormatSupported")
        local format = manager:getVertexFormat()
        t.assert_true(format == MyGUI.VertexColourType.ColourARGB or format == MyGUI.VertexColourType.ColourABGR,
            "getVertexFormat compares with the constants")
    end)

    ctx.test("MyGUI.RenderManager.getViewSize: the deprecated names still work", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        local manager = MyGUI.RenderManager.getInstance()
        local size = manager:getViewSize()
        t.assert_equal(manager:getViewWidth(), size.width, "getViewWidth")
        t.assert_equal(manager:getViewHeight(), size.height, "getViewHeight")
        local width, height = MyGUI.getViewSize()
        t.assert_true(width == size.width and height == size.height, "MyGUI.getViewSize returns two integers")
        t.assert_equal(MyGUI.getViewWidth(), size.width, "MyGUI.getViewWidth")
        t.assert_equal(MyGUI.getViewHeight(), size.height, "MyGUI.getViewHeight")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)
end, { exclude_from = { "smoke" } })
