local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.Window, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(name)
    return assert(MyGUI.Gui.getInstance():createWidgetT("Window", "Kenshi_WindowCX", 0, 0, 200, 150,
        MyGUI.Align.Default, "Window", name)) --[[@as MyGUI.Window]]
end

runner.register_menu_suite("bindings/MyGUI/Window/cases", function(ctx)
    ctx.test("MyGUI.Window.getMinSize: sizes are IntSize values and both setter overloads work", function(t)
        local window = create("kltest_window_sizes")
        local ok, err = pcall(function()
            window:setMinSize(MyGUI.IntSize(50, 40))
            window:setMaxSize(800, 600)
            t.assert_match(tostring(window:getMinSize()), "MyGUI.IntSize", "getMinSize")
            t.assert_equal(window:getMinSize().width, 50, "setMinSize(IntSize)")
            t.assert_equal(window:getMaxSize().height, 600, "setMaxSize(width, height)")
            t.assert_equal(window:getTypeName(), "Window", "getTypeName")
        end)
        MyGUI.Gui.getInstance():destroyWidget(window)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.Window.getMovable: the deprecated movable, autoAlpha and snap properties still work", function(t)
        ---@diagnostic disable: inject-field, undefined-field -- deprecated names are left out of the definitions
        local window = create("kltest_window_old")
        local ok, err = pcall(function()
            window.movable = false
            window.snap = true
            t.assert_true(not window:getMovable() and window:getSnap(), "written through the C++ setters")
            t.assert_equal(window.autoAlpha, window:getAutoAlpha(), "autoAlpha reads")
        end)
        MyGUI.Gui.getInstance():destroyWidget(window)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: inject-field, undefined-field
    end)

    ctx.test("MyGUI.Window.setMinSize: the old argument forms still work", function(t)
        ---@diagnostic disable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch -- deprecated argument forms
        local window = create("kltest_window_argument_forms")
        local ok, err = pcall(function()
            window:setMinSize({ width = 50, height = 60 })
            t.assert_true(window:getMinSize() == MyGUI.IntSize(50, 60), "a table")
            window:setMaxSize(400, 300, 1)
            t.assert_true(window:getMaxSize() == MyGUI.IntSize(400, 300), "an extra number")
        end)
        MyGUI.Gui.getInstance():destroyWidget(window)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch
    end)
end, { exclude_from = { "smoke" } })
