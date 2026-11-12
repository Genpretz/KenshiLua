local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.ProgressBar, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(name)
    return assert(MyGUI.Gui.getInstance():createWidgetT("ProgressBar", "Kenshi_ProgressBarSkin", 0, 0, 120, 16,
        MyGUI.Align.Default, "Window", name)) --[[@as MyGUI.ProgressBar]]
end

runner.register_menu_suite("bindings/MyGUI/ProgressBar/cases", function(ctx)
    ctx.test("MyGUI.ProgressBar.getProgressPosition: range and position round trip", function(t)
        local bar = create("kltest_progressbar_values")
        local ok, err = pcall(function()
            bar:setProgressRange(100)
            bar:setProgressPosition(40)
            t.assert_equal(bar:getProgressRange(), 100, "range")
            t.assert_equal(bar:getProgressPosition(), 40, "position")
            bar:setFlowDirection(MyGUI.FlowDirection.RightToLeft)
            t.assert_equal(bar:getFlowDirection(), MyGUI.FlowDirection.RightToLeft, "enum struct round trip")
        end)
        MyGUI.Gui.getInstance():destroyWidget(bar)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.ProgressBar.setProgressPosition: the deprecated range and position properties still work", function(t)
        ---@diagnostic disable: inject-field, undefined-field -- deprecated names are left out of the definitions
        local bar = create("kltest_progressbar_old")
        local ok, err = pcall(function()
            bar.range = 50
            bar.position = 10
            t.assert_equal(bar:getProgressRange(), 50, "range writes")
            t.assert_equal(bar.progressPosition, 10, "progressPosition reads")
        end)
        MyGUI.Gui.getInstance():destroyWidget(bar)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: inject-field, undefined-field
    end)
end, { exclude_from = { "smoke" } })
