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
