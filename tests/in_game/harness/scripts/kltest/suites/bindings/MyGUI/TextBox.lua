local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.TextBox, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(name)
    return assert(MyGUI.Gui.getInstance():createWidgetT("TextBox", "Kenshi_TextboxPaintedText", 0, 0, 120, 24,
        MyGUI.Align.Default, "Window", name)) --[[@as MyGUI.TextBox]]
end

runner.register_menu_suite("bindings/MyGUI/TextBox/cases", function(ctx)
    ctx.test("MyGUI.TextBox.getTextSize: returns an IntSize and getTextRegion an IntCoord, as in C++", function(t)
        local box = create("kltest_textbox_size")
        local ok, err = pcall(function()
            box:setCaption("kltest")
            t.assert_match(tostring(box:getTextSize()), "MyGUI.IntSize", "getTextSize")
            t.assert_true(box:getTextSize().width > 0, "measured caption")
            t.assert_match(tostring(box:getTextRegion()), "MyGUI.IntCoord", "getTextRegion")
            t.assert_equal(box:getCaption(), "kltest", "TextBox caption round trip")
        end)
        MyGUI.Gui.getInstance():destroyWidget(box)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.TextBox.getTypeName: the RTTI members name the class", function(t)
        local box = create("kltest_textbox_type")
        local ok, err = pcall(function()
            t.assert_equal(box:getTypeName(), "TextBox", "getTypeName")
            t.assert_equal(MyGUI.TextBox.getClassTypeName(), "TextBox", "getClassTypeName on the class table")
            t.assert_match(tostring(box), "MyGUI.TextBox", "pushed with the TextBox metatable")
        end)
        MyGUI.Gui.getInstance():destroyWidget(box)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.TextBox.getFontHeight: the deprecated fontName and fontHeight properties still work", function(t)
        ---@diagnostic disable: inject-field, undefined-field -- deprecated names are left out of the definitions
        local box = create("kltest_textbox_old")
        local ok, err = pcall(function()
            box.fontHeight = 18
            t.assert_equal(box:getFontHeight(), 18, "fontHeight writes through setFontHeight")
            t.assert_equal(box.fontHeight, 18, "fontHeight reads through getFontHeight")
            t.assert_equal(box.fontName, box:getFontName(), "fontName reads through getFontName")
        end)
        MyGUI.Gui.getInstance():destroyWidget(box)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: inject-field, undefined-field
    end)
end, { exclude_from = { "smoke" } })
