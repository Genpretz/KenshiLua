local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.IntRect, generated from MyGUI's types::TRect<int>
-- (OgreBindingsPlan.md step 5). width and height are methods in C++, not fields.
runner.register_menu_suite("bindings/MyGUI/IntRect/cases", function(ctx)
    ctx.test("MyGUI.IntRect.width: constructors, edges, width and height as in C++", function(t)
        local r = MyGUI.IntRect(10, 20, 40, 60)
        t.assert_equal(r.left, 10, "left")
        t.assert_equal(r.top, 20, "top")
        t.assert_equal(r.right, 40, "right")
        t.assert_equal(r.bottom, 60, "bottom")
        t.assert_equal(r:width(), 30, "width is right - left")
        t.assert_equal(r:height(), 40, "height is bottom - top")
        t.assert_true(MyGUI.IntRect():empty(), "the default constructor gives zeros")
        t.assert_true(MyGUI.IntRect.parse(r:print()) == r, "parse reads the form print writes")
    end)

    ctx.test("MyGUI.IntRect.inside: takes a point or a rectangle; intersect takes a rectangle", function(t)
        local r = MyGUI.IntRect(0, 0, 100, 100)
        t.assert_true(r:inside(MyGUI.IntPoint(50, 50)), "a point inside")
        t.assert_true(not r:inside(MyGUI.IntPoint(150, 50)), "a point outside")
        t.assert_true(r:inside(MyGUI.IntRect(10, 10, 20, 20)), "a rectangle inside")
        t.assert_true(not r:inside(MyGUI.IntRect(90, 90, 120, 120)), "a rectangle crossing the edge")
        t.assert_true(r:intersect(MyGUI.IntRect(90, 90, 120, 120)), "that rectangle intersects")
        t.assert_true(not r:intersect(MyGUI.IntRect(200, 200, 300, 300)), "a rectangle apart")
    end)

    ctx.test("MyGUI.IntRect.left: the deprecated new alias still works", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        t.assert_true(MyGUI.IntRect.new(1, 2, 3) == MyGUI.IntRect(1, 2, 3, 0), "new defaults a missing argument to 0")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)
end, { exclude_from = { "smoke" } })
