local runner = require("kltest.runner")

-- Hand-written cases for Ogre.ColourValue: getHSB fills three Real* arguments in C++, which Lua
-- returns after the call's own result (the documented number-slot rule).
runner.register_menu_suite("bindings/Ogre/ColourValue/cases", function(ctx)
    ctx.test("Ogre.ColourValue.getHSB: returns hue, saturation and brightness in C++ order", function(t)
        local h, s, b = Ogre.ColourValue(1, 0, 0, 1):getHSB()
        t.assert_near(h, 0, 1e-5, "hue of red")
        t.assert_near(s, 1, 1e-5, "saturation of red")
        t.assert_near(b, 1, 1e-5, "brightness of red")
        local green = Ogre.ColourValue(0, 0.5, 0, 1)
        local gh, gs, gb = green:getHSB()
        t.assert_near(gh, 1 / 3, 1e-4, "hue of green, scaled to [0, 1]")
        t.assert_near(gs, 1, 1e-5, "saturation of green")
        t.assert_near(gb, 0.5, 1e-5, "brightness of green")
        t.assert_equal(select("#", green:getHSB()), 3, "one result per C++ out argument")
    end)
end, { exclude_from = { "smoke" } })
