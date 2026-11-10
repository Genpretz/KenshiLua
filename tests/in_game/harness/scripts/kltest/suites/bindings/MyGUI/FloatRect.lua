local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.FloatRect, generated from MyGUI's types::TRect<float>
-- (OgreBindingsPlan.md step 5). The fields keep fractions, unlike the integer types.
runner.register_menu_suite("bindings/MyGUI/FloatRect/cases", function(ctx)
    ctx.test("MyGUI.FloatRect.width: fractional edges, width and height", function(t)
        local r = MyGUI.FloatRect(0.25, 0.25, 0.75, 1)
        t.assert_near(r:width(), 0.5, 1e-6, "width")
        t.assert_near(r:height(), 0.75, 1e-6, "height")
        t.assert_true(r:inside(MyGUI.FloatPoint(0.5, 0.5)), "a point inside")
    end)

    ctx.test("MyGUI.FloatRect.left: the deprecated new alias still works", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        t.assert_true(MyGUI.FloatRect.new(0.5) == MyGUI.FloatRect(0.5, 0, 0, 0), "new defaults missing arguments to 0")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)
end, { exclude_from = { "smoke" } })
