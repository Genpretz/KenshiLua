local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.Colour, generated from MyGUI's C++ API (OgreBindingsPlan.md
-- step 5). parse is MyGUI's own, without the 8-digit and bare hex forms the hand-written one added.
runner.register_menu_suite("bindings/MyGUI/Colour/cases", function(ctx)
    ctx.test("MyGUI.Colour.red: constructors and channels as in C++", function(t)
        local c = MyGUI.Colour(0.25, 0.5, 0.75)
        t.assert_near(c.red, 0.25, 1e-6, "red")
        t.assert_near(c.green, 0.5, 1e-6, "green")
        t.assert_near(c.blue, 0.75, 1e-6, "blue")
        t.assert_near(c.alpha, 1, 1e-6, "alpha defaults to 1")
        t.assert_true(MyGUI.Colour("0.25 0.5 0.75") == c, "the string constructor reads parse's form")
        c:set(1, 0, 0, 0.5)
        t.assert_near(c.alpha, 0.5, 1e-6, "set")
        t.assert_true(MyGUI.Colour.parse(c:print()) == c, "parse reads the form print writes")
        c:clear()
        t.assert_true(c == MyGUI.Colour.Zero, "clear gives Colour.Zero")
    end)

    ctx.test("MyGUI.Colour.parse: MyGUI's hex form", function(t)
        local c = MyGUI.Colour.parse("#FF0000")
        t.assert_near(c.red, 1, 0.005, "red byte")
        t.assert_near(c.green, 0, 1e-6, "green")
        t.assert_near(c.alpha, 1, 1e-6, "alpha")
        t.assert_true(MyGUI.Colour.parse("not a colour") == MyGUI.Colour.Zero, "a string that does not parse gives Zero")
    end)

    ctx.test("MyGUI.Colour.print: constants are fresh copies", function(t)
        local white = MyGUI.Colour.White
        t.assert_true(white == MyGUI.Colour(1, 1, 1, 1), "White")
        white.red = 0
        t.assert_near(MyGUI.Colour.White.red, 1, 1e-6, "changing a copy leaves the constant")
        t.assert_true(MyGUI.Colour.Red == MyGUI.Colour(1, 0, 0, 1), "Red")
    end)

    ctx.test("MyGUI.Colour.alpha: the deprecated new, r, g, b and a aliases still work", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        local c = MyGUI.Colour.new(0.5)
        t.assert_true(c == MyGUI.Colour(0.5, 1, 1, 1), "new defaults missing channels to 1")
        t.assert_near(c.r, 0.5, 1e-6, "r reads red")
        c.a = 0.25
        t.assert_near(c.alpha, 0.25, 1e-6, "a writes alpha")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)

    ctx.test("MyGUI.Colour.parse: the old instance parse still works", function(t)
        ---@diagnostic disable: undefined-field -- the deprecated instance form
        local c = MyGUI.Colour(0, 0, 0, 1)
        t.assert_true(c.parse("#FF0000") == MyGUI.Colour(1, 0, 0, 1), "colour.parse(text)")
        ---@diagnostic enable: undefined-field
    end)
end, { exclude_from = { "smoke" } })
