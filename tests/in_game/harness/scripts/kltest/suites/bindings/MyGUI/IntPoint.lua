local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.IntPoint, generated from MyGUI's types::TPoint<int>
-- (OgreBindingsPlan.md step 5).
runner.register_menu_suite("bindings/MyGUI/IntPoint/cases", function(ctx)
    ctx.test("MyGUI.IntPoint.left: constructors and fields as in C++", function(t)
        local p = MyGUI.IntPoint(3, 4)
        t.assert_equal(p.left, 3, "left")
        t.assert_equal(p.top, 4, "top")
        t.assert_true(MyGUI.IntPoint():empty(), "the default constructor gives 0, 0")
        local copy = MyGUI.IntPoint(p)
        copy.left = 10
        t.assert_equal(p.left, 3, "the copy constructor makes a separate value")
        t.assert_true(not pcall(MyGUI.IntPoint, 1), "one number matches no C++ constructor")
    end)

    ctx.test("MyGUI.IntPoint.operator_add: operators, set, swap and clear", function(t)
        local a, b = MyGUI.IntPoint(1, 2), MyGUI.IntPoint(10, 20)
        t.assert_true(a + b == MyGUI.IntPoint(11, 22), "operator+ and operator==")
        t.assert_true(b - a == MyGUI.IntPoint(9, 18), "operator-")
        t.assert_true(a ~= b, "~= through operator==")
        a:operator_add_assign(b)
        t.assert_true(a == MyGUI.IntPoint(11, 22), "operator+= changes the receiver")
        a:set(5, 6)
        a:swap(b)
        t.assert_true(a == MyGUI.IntPoint(10, 20) and b == MyGUI.IntPoint(5, 6), "set then swap")
        a:clear()
        t.assert_true(a:empty(), "clear")
    end)

    ctx.test("MyGUI.IntPoint.parse: reads the form print writes", function(t)
        local p = MyGUI.IntPoint.parse("7 -8")
        t.assert_true(p == MyGUI.IntPoint(7, -8), "parsed fields")
        t.assert_equal(p:print(), "7 -8", "print")
        t.assert_true(MyGUI.IntPoint.parse("7 x"):empty(), "a string that does not parse gives 0, 0")
    end)

    ctx.test("MyGUI.IntPoint.top: the deprecated new, x and y aliases still work", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        local p = MyGUI.IntPoint.new(5)
        t.assert_true(p == MyGUI.IntPoint(5, 0), "new defaults a missing argument to 0")
        t.assert_equal(p.x, 5, "x reads left")
        p.y = 9
        t.assert_equal(p.top, 9, "y writes top")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)

    ctx.test("MyGUI.IntPoint.set: the old instance new still works", function(t)
        ---@diagnostic disable: undefined-field -- the deprecated instance form
        local p = MyGUI.IntPoint(1, 2)
        t.assert_true(p.new(3, 4) == MyGUI.IntPoint(3, 4), "point.new(left, top)")
        ---@diagnostic enable: undefined-field
    end)
end, { exclude_from = { "smoke" } })
