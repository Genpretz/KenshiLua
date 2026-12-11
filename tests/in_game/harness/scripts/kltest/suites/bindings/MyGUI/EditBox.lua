local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.EditBox, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(name)
    return assert(MyGUI.Gui.getInstance():createWidgetT("EditBox", "Kenshi_EditBox", 0, 0, 160, 60,
        MyGUI.Align.Default, "Window", name)) --[[@as MyGUI.EditBox]]
end

runner.register_menu_suite("bindings/MyGUI/EditBox/cases", function(ctx)
    ctx.test("MyGUI.EditBox.setPasswordChar: the character and string overloads dispatch", function(t)
        local edit = create("kltest_editbox_password")
        local ok, err = pcall(function()
            edit:setPasswordChar("*")
            t.assert_equal(edit:getPasswordChar(), string.byte("*"), "UString overload, read back as a Char")
            edit:setPasswordChar(string.byte("#"))
            t.assert_equal(edit:getPasswordChar(), string.byte("#"), "Char overload")
            edit:setOnlyText("kltest")
            edit:setTextSelection(0, 2)
            t.assert_equal(edit:getTextSelectionLength(), 2, "selection")
        end)
        MyGUI.Gui.getInstance():destroyWidget(edit)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.EditBox.getEditReadOnly: the deprecated readOnly, multiLine and wordWrap properties still work", function(t)
        ---@diagnostic disable: inject-field, undefined-field -- deprecated names are left out of the definitions
        local edit = create("kltest_editbox_old")
        local ok, err = pcall(function()
            edit.readOnly = true
            edit.multiLine = true
            edit.wordWrap = true
            t.assert_true(edit:getEditReadOnly() and edit:getEditMultiLine() and edit:getEditWordWrap(), "written")
            t.assert_equal(edit.readOnly, true, "readOnly reads")
        end)
        MyGUI.Gui.getInstance():destroyWidget(edit)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: inject-field, undefined-field
    end)

    ctx.test("MyGUI.EditBox.insertText: the old argument forms still work", function(t)
        ---@diagnostic disable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch -- deprecated argument forms
        local edit = create("kltest_editbox_argument_forms")
        local ok, err = pcall(function()
            edit:setCaption("ab")
            edit:insertText("c", nil)
            t.assert_equal(edit:getCaption(), "abc", "a nil index appends")
            edit:setTextIntervalColour(0, 1, "1 0 0 1")
            edit:setTextSelectionColour({ red = 1, green = 1, blue = 1 })
        end)
        MyGUI.Gui.getInstance():destroyWidget(edit)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch
    end)
end, { exclude_from = { "smoke" } })
