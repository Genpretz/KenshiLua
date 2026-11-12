local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.ScrollBar, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(name)
    return assert(MyGUI.Gui.getInstance():createWidgetT("ScrollBar", "Kenshi_ScrollBarH", 0, 0, 120, 16,
        MyGUI.Align.Default, "Window", name)) --[[@as MyGUI.ScrollBar]]
end

runner.register_menu_suite("bindings/MyGUI/ScrollBar/cases", function(ctx)
    ctx.test("MyGUI.ScrollBar.getScrollPosition: range and position round trip", function(t)
        local bar = create("kltest_scrollbar_values")
        local ok, err = pcall(function()
            bar:setScrollRange(100)
            bar:setScrollPosition(25)
            t.assert_equal(bar:getScrollRange(), 100, "range")
            t.assert_equal(bar:getScrollPosition(), 25, "position")
            t.assert_equal(bar:getTypeName(), "ScrollBar", "getTypeName")
        end)
        MyGUI.Gui.getInstance():destroyWidget(bar)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.ScrollBar.setScrollPosition: the deprecated range and position properties still work", function(t)
        ---@diagnostic disable: inject-field, undefined-field -- deprecated names are left out of the definitions
        local bar = create("kltest_scrollbar_old")
        local ok, err = pcall(function()
            bar.scrollRange = 60
            bar.position = 30
            t.assert_equal(bar:getScrollRange(), 60, "scrollRange writes")
            t.assert_equal(bar.scrollPosition, 30, "scrollPosition reads")
            t.assert_equal(bar.range, 60, "range reads")
        end)
        MyGUI.Gui.getInstance():destroyWidget(bar)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: inject-field, undefined-field
    end)
end, { exclude_from = { "smoke" } })
