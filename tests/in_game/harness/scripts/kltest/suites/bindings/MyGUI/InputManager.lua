local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.InputManager, generated from MyGUI's C++ API (OgreBindingsPlan.md
-- step 5). Injected input targets a point far off screen, where no widget can take it, and the
-- mouse is moved back to where it was.
local OFF_SCREEN = -10000

runner.register_menu_suite("bindings/MyGUI/InputManager/cases", function(ctx)
    ctx.test("MyGUI.InputManager.getMousePosition: an IntPoint, as in C++", function(t)
        local input = MyGUI.InputManager.getInstance()
        t.assert_equal(MyGUI.InputManager.getClassTypeName(), "InputManager", "singleton class name")
        local position = input:getMousePosition()
        t.assert_match(tostring(position), "MyGUI.IntPoint", "returns an IntPoint")
        t.assert_equal(type(input:isShiftPressed()), "boolean", "isShiftPressed")
        t.assert_equal(type(input:isModalAny()), "boolean", "isModalAny")
    end)

    ctx.test("MyGUI.InputManager.injectMousePress: MouseButton and KeyCode are integers", function(t)
        local input = MyGUI.InputManager.getInstance()
        local position = input:getMousePosition()
        local ok, err = pcall(function()
            input:injectMouseMove(OFF_SCREEN, OFF_SCREEN, 0)
            t.assert_true(not input:injectMousePress(OFF_SCREEN, OFF_SCREEN, MyGUI.MouseButton.Left), "no widget takes the press")
            t.assert_true(not input:injectMouseRelease(OFF_SCREEN, OFF_SCREEN, MyGUI.MouseButton.Left), "nor the release")
            t.assert_equal(type(input:injectKeyRelease(MyGUI.KeyCode.LeftShift)), "boolean", "injectKeyRelease")
            t.assert_true(not pcall(input.injectMousePress, input, OFF_SCREEN, OFF_SCREEN, "Left"), "the button must be a number")
        end)
        input:injectMouseMove(position.left, position.top, 0)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.InputManager.injectMouseMove: the deprecated forms still work", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        local input = MyGUI.InputManager.getInstance()
        local position = input:getMousePosition()
        local x, y = MyGUI.getMousePosition()
        t.assert_true(x == position.left and y == position.top, "MyGUI.getMousePosition returns two integers")
        local ok, err = pcall(function()
            input:injectMouseMove(OFF_SCREEN, OFF_SCREEN)
            t.assert_true(not input:injectMousePress(OFF_SCREEN, OFF_SCREEN), "press without a button defaults to Left")
            t.assert_true(not input:injectMouseRelease(OFF_SCREEN, OFF_SCREEN), "release without a button defaults to Left")
        end)
        input:injectMouseMove(position.left, position.top)
        t.assert_true(ok, tostring(err))
        t.assert_equal(tostring(input:getInstance()), tostring(input), "getInstance on the instance")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)

    ctx.test("MyGUI.InputManager.setKeyFocusWidget: nil still clears the key focus", function(t)
        ---@diagnostic disable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch -- deprecated argument forms
        local input = MyGUI.InputManager.getInstance()
        input:setKeyFocusWidget(nil)
        t.assert_nil(input:getKeyFocusWidget(), "no key focus")
        ---@diagnostic enable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch
    end)

    ctx.test("MyGUI.InputManager.isShiftPressed: the old calls without a receiver still work", function(t)
        ---@diagnostic disable: missing-parameter, param-type-mismatch -- the deprecated dot form
        local input = MyGUI.InputManager.getInstance()
        t.assert_equal(input.isShiftPressed(), input:isShiftPressed(), "a dot call on the instance")
        t.assert_true(input.getMousePosition() == input:getMousePosition(), "a dot call returning a value")
        ---@diagnostic enable: missing-parameter, param-type-mismatch
    end)
end, { exclude_from = { "smoke" } })
