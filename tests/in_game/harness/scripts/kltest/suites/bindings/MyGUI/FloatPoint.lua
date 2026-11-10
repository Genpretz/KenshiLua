local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.FloatPoint, generated from MyGUI's types::TPoint<float>
-- (OgreBindingsPlan.md step 5). The fields keep fractions, unlike the integer types.
runner.register_menu_suite("bindings/MyGUI/FloatPoint/cases", function(ctx)
    ctx.test("MyGUI.FloatPoint.left: fractional fields and operators", function(t)
        local p = MyGUI.FloatPoint(0.25, 0.5)
        t.assert_near(p.left, 0.25, 1e-6, "left")
        t.assert_near(p.top, 0.5, 1e-6, "top")
        t.assert_true(p + p == MyGUI.FloatPoint(0.5, 1), "operator+")
    end)

    ctx.test("MyGUI.FloatPoint.top: the deprecated new, x and y aliases still work", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        local p = MyGUI.FloatPoint.new(0.5)
        t.assert_near(p.x, 0.5, 1e-6, "x reads left")
        p.y = 0.25
        t.assert_near(p.top, 0.25, 1e-6, "y writes top")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)
end, { exclude_from = { "smoke" } })
