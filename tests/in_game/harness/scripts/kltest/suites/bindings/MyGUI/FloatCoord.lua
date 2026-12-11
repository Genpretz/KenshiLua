local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.FloatCoord, generated from MyGUI's types::TCoord<float>
-- (OgreBindingsPlan.md step 5). The fields keep fractions, unlike the integer types.
runner.register_menu_suite("bindings/MyGUI/FloatCoord/cases", function(ctx)
    ctx.test("MyGUI.FloatCoord.point: fractional fields, point and size", function(t)
        local c = MyGUI.FloatCoord(0.25, 0.5, 0.125, 0.75)
        t.assert_near(c.left, 0.25, 1e-6, "left")
        t.assert_near(c.top, 0.5, 1e-6, "top")
        t.assert_near(c:right(), 0.375, 1e-6, "right")
        t.assert_near(c:bottom(), 1.25, 1e-6, "bottom")
        t.assert_true(c:point() == MyGUI.FloatPoint(0.25, 0.5), "point is a FloatPoint")
        t.assert_true(c:size() == MyGUI.FloatSize(0.125, 0.75), "size is a FloatSize")
        t.assert_true(c + MyGUI.FloatPoint(0.25, 0.25) == MyGUI.FloatCoord(0.5, 0.75, 0.125, 0.75), "a point moves it")
    end)

    ctx.test("MyGUI.FloatCoord.operator_add_assign: adds a coord into the coord itself and returns that coord", function(t)
        local c = MyGUI.FloatCoord(0.5, 1.5, 2.25, 3.75)
        local result = c:operator_add_assign(MyGUI.FloatCoord(0.25, 0.5, 0.75, 1.25))
        t.assert_true(c == MyGUI.FloatCoord(0.75, 2, 3, 5), "the coord changed")
        t.assert_true(rawequal(result, c), "returns the coord it was called on, as C++ returns *this")
    end)

    ctx.test("MyGUI.FloatCoord.operator_sub_assign: subtracts a coord from the coord itself and returns that coord", function(t)
        local c = MyGUI.FloatCoord(0.5, 1.5, 2.25, 3.75)
        local result = c:operator_sub_assign(MyGUI.FloatCoord(0.25, 0.5, 0.75, 1.25))
        t.assert_true(c == MyGUI.FloatCoord(0.25, 1, 1.5, 2.5), "the coord changed")
        t.assert_true(rawequal(result, c), "returns the coord it was called on, as C++ returns *this")
    end)

    ctx.test("MyGUI.FloatCoord.set: sets the four fields and keeps their fractions", function(t)
        local c = MyGUI.FloatCoord(1, 2, 3, 4)
        c:set(0.25, -0.5, 0.125, 0.75)
        t.assert_true(c == MyGUI.FloatCoord(0.25, -0.5, 0.125, 0.75), "fields set")
    end)

    ctx.test("MyGUI.FloatCoord.swap: exchanges the fields of two coords", function(t)
        local a = MyGUI.FloatCoord(0.25, 0.5, 0.75, 1)
        local b = MyGUI.FloatCoord(1.25, 1.5, 1.75, 2)
        a:swap(b)
        t.assert_true(a == MyGUI.FloatCoord(1.25, 1.5, 1.75, 2), "a has b's fields")
        t.assert_true(b == MyGUI.FloatCoord(0.25, 0.5, 0.75, 1), "b has a's fields")
    end)

    ctx.test("MyGUI.FloatCoord.clear: sets every field to 0", function(t)
        local c = MyGUI.FloatCoord(0.25, 0.5, 0.75, 1)
        c:clear()
        t.assert_true(c == MyGUI.FloatCoord(0, 0, 0, 0), "cleared")
    end)

    ctx.test("MyGUI.FloatCoord.empty: true only when every field is 0", function(t)
        t.assert_equal(MyGUI.FloatCoord():empty(), true, "the default coord")
        t.assert_equal(MyGUI.FloatCoord(0, 0, 0, 0.125):empty(), false, "a fraction in one field")
    end)

    ctx.test("MyGUI.FloatCoord.print: gives the four fields separated by spaces", function(t)
        t.assert_equal(MyGUI.FloatCoord(0.25, -0.5, 0.125, 0.75):print(), "0.25 -0.5 0.125 0.75", "print")
    end)

    ctx.test("MyGUI.FloatCoord.parse: reads four numbers, and gives an empty coord for anything else", function(t)
        t.assert_true(MyGUI.FloatCoord.parse("0.25 -0.5 0.125 0.75") == MyGUI.FloatCoord(0.25, -0.5, 0.125, 0.75),
            "four numbers")
        t.assert_true(MyGUI.FloatCoord.parse("1 2 3 4") == MyGUI.FloatCoord(1, 2, 3, 4), "whole numbers")
        t.assert_true(MyGUI.FloatCoord.parse("0.25 0.5 0.75"):empty(), "three numbers")
        t.assert_true(MyGUI.FloatCoord.parse("0.25 0.5 0.75 1 x"):empty(), "text after the numbers")
    end)

    ctx.test("MyGUI.FloatCoord.width: the deprecated new, x, y, w and h aliases still work", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        local c = MyGUI.FloatCoord.new(0.1, 0.2, 0.3, 0.4)
        t.assert_near(c.x, 0.1, 1e-6, "x reads left")
        t.assert_near(c.w, 0.3, 1e-6, "w reads width")
        c.h = 0.5
        t.assert_near(c.height, 0.5, 1e-6, "h writes height")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)
end, { exclude_from = { "smoke" } })
