local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.Button, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(name)
    return assert(MyGUI.Gui.getInstance():createWidgetT("Button", "Kenshi_Button1", 0, 0, 100, 24,
        MyGUI.Align.Default, "Window", name)) --[[@as MyGUI.Button]]
end

runner.register_menu_suite("bindings/MyGUI/Button/cases", function(ctx)
    ctx.test("MyGUI.Button.getStateSelected: state round trip and the TextBox parent from C++", function(t)
        local button = create("kltest_button_state")
        local ok, err = pcall(function()
            button:setStateSelected(true)
            t.assert_true(button:getStateSelected(), "selected")
            button:setStateSelected(false)
            t.assert_true(not button:getStateSelected(), "cleared")
            t.assert_equal(button:getTypeName(), "Button", "getTypeName")
            t.assert_equal(type(button:getFontHeight()), "number", "TextBox member inherited, as Button : TextBox")
        end)
        MyGUI.Gui.getInstance():destroyWidget(button)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.Button.setStateSelected: the deprecated selected and stateSelected properties still work", function(t)
        ---@diagnostic disable: inject-field, undefined-field -- deprecated names are left out of the definitions
        local button = create("kltest_button_old")
        local ok, err = pcall(function()
            button.selected = true
            t.assert_true(button:getStateSelected(), "selected writes through setStateSelected")
            t.assert_equal(button.stateSelected, true, "stateSelected reads through getStateSelected")
            button.stateSelected = false
            t.assert_equal(button.selected, false, "stateSelected writes, selected reads")
            t.assert_true(not pcall(function() button.noSuchProperty = 1 end), "an unknown property still raises")
        end)
        MyGUI.Gui.getInstance():destroyWidget(button)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: inject-field, undefined-field
    end)
end, { exclude_from = { "smoke" } })
