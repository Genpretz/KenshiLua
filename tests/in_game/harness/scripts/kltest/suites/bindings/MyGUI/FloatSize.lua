local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.FloatSize, generated from MyGUI's types::TSize<float>
-- (OgreBindingsPlan.md step 5). The fields keep fractions, unlike the integer types.
runner.register_menu_suite("bindings/MyGUI/FloatSize/cases", function(ctx)
    ctx.test("MyGUI.FloatSize.width: fractional fields and operators", function(t)
        local s = MyGUI.FloatSize(0.25, 0.5)
        t.assert_near(s.width, 0.25, 1e-6, "width")
        t.assert_near(s.height, 0.5, 1e-6, "height")
        t.assert_true(s - s == MyGUI.FloatSize(), "operator-")
    end)

    ctx.test("MyGUI.FloatSize.height: the deprecated new, w and h aliases still work", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        local s = MyGUI.FloatSize.new(0.25, 0.75)
        t.assert_near(s.h, 0.75, 1e-6, "h reads height")
        s.w = 0.5
        t.assert_near(s.width, 0.5, 1e-6, "w writes width")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)
end, { exclude_from = { "smoke" } })
