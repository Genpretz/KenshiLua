local runner = require("kltest.runner")

-- The cases run in game, where a nil engine object fails the case, so LuaLS's nil checks on
-- each engine call are left to the runner (as in harness_self_test.lua).
---@diagnostic disable: need-check-nil

-- Hand-written cases for Ogre.Timer, reached through the Root singleton.
runner.register_menu_suite("bindings/Ogre/Timer/cases", function(ctx)
    ctx.test("Ogre.Timer.getMilliseconds: the root timer advances across frames", function(t)
        local timer = Ogre.Root.getSingletonPtr():getTimer()
        t.assert_match(tostring(timer), "Ogre.Timer", "typed timer")
        local before = timer:getMilliseconds()
        t.assert_equal(type(before), "number", "milliseconds is a number")
        t.wait_frames(3)
        local after = timer:getMilliseconds()
        t.assert_true(after >= before, "time does not go backwards")
        t.assert_true(timer:getMicroseconds() >= after * 1000 - 1000, "microseconds agree with milliseconds")
        t.assert_equal(type(timer:getMillisecondsCPU()), "number", "CPU milliseconds")
    end)
end, { exclude_from = { "smoke" } })
