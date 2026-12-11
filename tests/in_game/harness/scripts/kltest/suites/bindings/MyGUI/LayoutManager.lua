local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.LayoutManager, generated from MyGUI's C++ API (OgreBindingsPlan.md
-- step 5). The game's item drop label layout is loaded with a unique prefix and unloaded again.
local LAYOUT = "Kenshi_ItemDropLabel.layout"

runner.register_menu_suite("bindings/MyGUI/LayoutManager/cases", function(ctx)
    ctx.test("MyGUI.LayoutManager.loadLayout: an array of the root widgets, unloadLayout takes it back", function(t)
        local layouts = MyGUI.LayoutManager.getInstance()
        t.assert_equal(MyGUI.LayoutManager.getClassTypeName(), "LayoutManager", "singleton class name")
        local widgets = layouts:loadLayout(LAYOUT, "kltest_layout_")
        local ok, err = pcall(function()
            t.assert_equal(type(widgets), "table", "a Lua array")
            t.assert_true(#widgets >= 1, "the layout has a root widget")
            t.assert_equal(widgets[1]:getName(), "kltest_layout_Root", "names get the prefix")
            t.assert_not_nil(MyGUI.Gui.getInstance():findWidgetT("kltest_layout_ItemNameText", false), "the widgets exist")
        end)
        layouts:unloadLayout(widgets)
        t.assert_true(ok, tostring(err))
        t.assert_nil(MyGUI.Gui.getInstance():findWidgetT("kltest_layout_Root", false), "unloadLayout destroyed them")
        t.assert_equal(layouts:getCurrentLayout(), "", "no layout is loading")
    end)

    ctx.test("MyGUI.LayoutManager.unloadLayout: the deprecated globals still work", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        local widgets = MyGUI.loadLayout(LAYOUT, "kltest_layout_old_")
        local ok, err = pcall(function()
            t.assert_equal(widgets[1]:getName(), "kltest_layout_old_Root", "MyGUI.loadLayout")
        end)
        MyGUI.unloadLayout(widgets)
        t.assert_true(ok, tostring(err))
        t.assert_nil(MyGUI.Gui.getInstance():findWidgetT("kltest_layout_old_Root", false), "MyGUI.unloadLayout")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)

    ctx.test("MyGUI.LayoutManager.unloadLayout: the old argument forms still work", function(t)
        ---@diagnostic disable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch -- deprecated argument forms
        MyGUI.LayoutManager.getInstance():unloadLayout("not a table")
        t.assert_true(true, "an argument that is not a table is ignored")
        ---@diagnostic enable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch
    end)
end, { exclude_from = { "smoke" } })
