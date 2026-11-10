local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.IntSize, generated from MyGUI's types::TSize<int>
-- (OgreBindingsPlan.md step 5).
runner.register_menu_suite("bindings/MyGUI/IntSize/cases", function(ctx)
    ctx.test("MyGUI.IntSize.width: constructors, fields and operators as in C++", function(t)
        local s = MyGUI.IntSize(30, 40)
        t.assert_equal(s.width, 30, "width")
        t.assert_equal(s.height, 40, "height")
        t.assert_true(MyGUI.IntSize():empty(), "the default constructor gives 0, 0")
        t.assert_true(s + MyGUI.IntSize(1, 2) == MyGUI.IntSize(31, 42), "operator+")
        t.assert_true(s - MyGUI.IntSize(1, 2) == MyGUI.IntSize(29, 38), "operator-")
        s:set(1, 2)
        t.assert_true(s == MyGUI.IntSize(1, 2), "set")
        t.assert_true(MyGUI.IntSize.parse(s:print()) == s, "parse reads the form print writes")
    end)

    ctx.test("MyGUI.IntSize.height: the deprecated new, w and h aliases still work", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        local s = MyGUI.IntSize.new(5, 6)
        t.assert_equal(s.w, 5, "w reads width")
        s.h = 9
        t.assert_equal(s.height, 9, "h writes height")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)
end, { exclude_from = { "smoke" } })
