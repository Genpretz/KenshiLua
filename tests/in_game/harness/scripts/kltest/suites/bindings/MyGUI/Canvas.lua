local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.Canvas, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(name)
    return assert(MyGUI.Gui.getInstance():createWidgetT("Canvas", "Canvas", 0, 0, 64, 64,
        MyGUI.Align.Default, "Window", name)) --[[@as MyGUI.Canvas]]
end

runner.register_menu_suite("bindings/MyGUI/Canvas/cases", function(ctx)
    ctx.test("MyGUI.Canvas.createTexture: the overloads Lua can tell apart dispatch as in C++", function(t)
        local canvas = create("kltest_canvas_texture")
        local mode = MyGUI.Canvas.TextureResizeMode
        local ok, err = pcall(function()
            canvas:createTexture(32, 16, mode.TRM_PT_CONST_SIZE, MyGUI.Canvas.getDefaultTextureUsage())
            t.assert_true(canvas:isTextureCreated(), "createTexture(width, height, mode, usage)")
            t.assert_equal(canvas:getTextureSrcSize().width, 32, "requested width")
            t.assert_equal(canvas:getResizeMode(), mode.TRM_PT_CONST_SIZE, "resize mode")
            canvas:destroyTexture()
            canvas:createTexture(MyGUI.IntSize(24, 8), mode.TRM_PT_CONST_SIZE)
            t.assert_equal(canvas:getTextureSrcSize().height, 8, "createTexture(IntSize, mode)")
            canvas:destroyTexture()
            canvas:createTexture(mode.TRM_PT_VIEW_ALL)
            t.assert_true(canvas:isTextureCreated(), "createTexture(mode)")
            canvas:destroyTexture()
            -- (mode, usage, format) and (width, height, mode) are three integers each in Lua.
            local three, message = pcall(canvas.createTexture, canvas, 32, 16, mode.TRM_PT_CONST_SIZE)
            t.assert_true(not three, "three integers are ambiguous and raise")
            t.assert_match(tostring(message), "no matching overload", "names the forms")
        end)
        MyGUI.Gui.getInstance():destroyWidget(canvas)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.Canvas.getClassTypeName: class table statics", function(t)
        t.assert_equal(MyGUI.Canvas.getClassTypeName(), "Canvas", "getClassTypeName")
        t.assert_equal(type(MyGUI.Canvas.getDefaultTextureFormat()), "number", "getDefaultTextureFormat")
        t.assert_equal(type(MyGUI.Canvas.getDefaultTextureUsage()), "number", "getDefaultTextureUsage")
    end)
end, { exclude_from = { "smoke" } })
