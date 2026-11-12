local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.IntCoord, generated from MyGUI's types::TCoord<int>
-- (OgreBindingsPlan.md step 5).
runner.register_menu_suite("bindings/MyGUI/IntCoord/cases", function(ctx)
    ctx.test("MyGUI.IntCoord.point: constructors, fields and derived values as in C++", function(t)
        local c = MyGUI.IntCoord(10, 20, 30, 40)
        t.assert_equal(c.left, 10, "left")
        t.assert_equal(c.top, 20, "top")
        t.assert_equal(c.width, 30, "width")
        t.assert_equal(c.height, 40, "height")
        t.assert_equal(c:right(), 40, "right is left + width")
        t.assert_equal(c:bottom(), 60, "bottom is top + height")
        t.assert_true(c:point() == MyGUI.IntPoint(10, 20), "point")
        t.assert_true(c:size() == MyGUI.IntSize(30, 40), "size")
        t.assert_true(MyGUI.IntCoord(MyGUI.IntPoint(10, 20), MyGUI.IntSize(30, 40)) == c, "from a point and a size")
        t.assert_true(c:inside(MyGUI.IntPoint(15, 25)), "a point inside")
        t.assert_true(not c:inside(MyGUI.IntPoint(0, 0)), "a point outside")
    end)

    ctx.test("MyGUI.IntCoord.operator_add: + and - take a coord, a point or a size", function(t)
        local c = MyGUI.IntCoord(10, 20, 30, 40)
        t.assert_true(c + MyGUI.IntPoint(1, 2) == MyGUI.IntCoord(11, 22, 30, 40), "a point moves the coord")
        t.assert_true(c + MyGUI.IntSize(1, 2) == MyGUI.IntCoord(10, 20, 31, 42), "a size grows it")
        t.assert_true(c - MyGUI.IntPoint(1, 2) == MyGUI.IntCoord(9, 18, 30, 40), "a point moves it back")
        t.assert_true((c - c):empty(), "a coord subtracts field by field")
    end)

    ctx.test("MyGUI.IntCoord.left: Widget:setCoord takes the value and getCoord returns it", function(t)
        local widget = assert(MyGUI.Gui.getInstance():createWidgetT("Widget", "PanelEmpty", 0, 0, 16, 16,
            MyGUI.Align.Default, "Window", "kltest_intcoord_widget"), "widget created")
        local ok, err = pcall(function()
            widget:setCoord(MyGUI.IntCoord(5, 6, 70, 80))
            local coord = widget:getCoord()
            t.assert_equal(coord.left, 5, "left")
            t.assert_equal(coord.top, 6, "top")
            t.assert_equal(coord.width, 70, "width")
            t.assert_equal(coord.height, 80, "height")
        end)
        MyGUI.Gui.getInstance():destroyWidget(widget)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.IntCoord.width: the deprecated new, x, y, w and h aliases still work", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        local c = MyGUI.IntCoord.new(1, 2)
        t.assert_true(c == MyGUI.IntCoord(1, 2, 0, 0), "new defaults missing arguments to 0")
        t.assert_equal(c.x, 1, "x reads left")
        t.assert_equal(c.y, 2, "y reads top")
        c.w, c.h = 3, 4
        t.assert_true(c == MyGUI.IntCoord(1, 2, 3, 4), "w and h write width and height")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)
end, { exclude_from = { "smoke" } })
