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
            -- (mode, usage, format) and (width, height, mode) are three integers each in Lua; the
            -- deprecated alias reads them as (width, height, mode), as earlier versions did.
            ---@diagnostic disable-next-line: param-type-mismatch
            canvas:createTexture(32, 16, mode.TRM_PT_CONST_SIZE)
            t.assert_equal(canvas:getTextureSrcSize().width, 32, "three integers are the old (width, height, mode)")
            canvas:destroyTexture()
        end)
        MyGUI.Gui.getInstance():destroyWidget(canvas)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.Canvas.getClassTypeName: class table statics", function(t)
        t.assert_equal(MyGUI.Canvas.getClassTypeName(), "Canvas", "getClassTypeName")
        t.assert_equal(type(MyGUI.Canvas.getDefaultTextureFormat()), "number", "getDefaultTextureFormat")
        t.assert_equal(type(MyGUI.Canvas.getDefaultTextureUsage()), "number", "getDefaultTextureUsage")
    end)

    ctx.test("MyGUI.Canvas.createTexture: no argument still uses TRM_PT_VIEW_ALL", function(t)
        ---@diagnostic disable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch -- deprecated argument forms
        local canvas = create("kltest_canvas_argument_forms")
        local ok, err = pcall(function()
            canvas:createTexture()
            t.assert_equal(canvas:getResizeMode(), MyGUI.Canvas.TextureResizeMode.TRM_PT_VIEW_ALL, "the old default mode")
            canvas:destroyTexture()
        end)
        MyGUI.Gui.getInstance():destroyWidget(canvas)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch
    end)
end, { exclude_from = { "smoke" } })
