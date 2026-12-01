local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.Gui, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(gui, name)
    return gui:createWidgetT("Widget", "PanelEmpty", MyGUI.IntCoord(0, 0, 16, 16), MyGUI.Align.Default, "Window", name)
end

runner.register_menu_suite("bindings/MyGUI/Gui/cases", function(ctx)
    ctx.test("MyGUI.Gui.createWidgetT: both C++ overloads create a root widget", function(t)
        local gui = MyGUI.Gui.getInstance()
        t.assert_equal(MyGUI.Gui.getClassTypeName(), "Gui", "singleton class name")
        local byCoord = assert(create(gui, "kltest_gui_coord"))
        local byInts = assert(gui:createWidgetT("Widget", "PanelEmpty", 0, 0, 16, 16, MyGUI.Align.Default, "Window",
            "kltest_gui_ints"))
        local relative = assert(gui:createWidgetRealT("Widget", "PanelEmpty", MyGUI.FloatCoord(0, 0, 0.1, 0.1),
            MyGUI.Align.Default, "Window", "kltest_gui_real"))
        local ok, err = pcall(function()
            t.assert_match(tostring(byCoord), "MyGUI.Widget", "IntCoord overload")
            t.assert_equal(byInts:getName(), "kltest_gui_ints", "left, top, width, height overload")
            t.assert_equal(relative:getName(), "kltest_gui_real", "createWidgetRealT")
        end)
        gui:destroyWidgets({ byCoord, byInts, relative })
        t.assert_true(ok, tostring(err))
        t.assert_nil(gui:findWidgetT("kltest_gui_coord", false), "destroyWidgets destroyed the array's widgets")
    end)

    ctx.test("MyGUI.Gui.findWidgetT: throw true raises for a missing widget, false returns nil", function(t)
        local gui = MyGUI.Gui.getInstance()
        local widget = create(gui, "kltest_gui_find")
        local ok, err = pcall(function()
            t.assert_equal(gui:findWidgetT("kltest_gui_find"):getName(), "kltest_gui_find", "found by name")
            t.assert_nil(gui:findWidgetT("kltest_gui_missing", false), "nil with throw false")
            t.assert_true(not pcall(gui.findWidgetT, gui, "kltest_gui_missing"), "an error with the default throw")
        end)
        gui:destroyWidget(widget)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.Gui.findWidgetT: the prefix overload searches for prefix .. name", function(t)
        local gui = MyGUI.Gui.getInstance()
        local widget = create(gui, "kltest_gui_prefix_target")
        local ok, err = pcall(function()
            local found = gui:findWidgetT("target", "kltest_gui_prefix_")
            t.assert_equal(found and found:getName(), "kltest_gui_prefix_target", "findWidgetT(name, prefix)")
            found = gui:findWidgetT("target", "kltest_gui_prefix_", false)
            t.assert_equal(found and found:getName(), "kltest_gui_prefix_target", "findWidgetT(name, prefix, false)")
            t.assert_nil(gui:findWidgetT("missing", "kltest_gui_prefix_", false), "nil with throw false")
        end)
        gui:destroyWidget(widget)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.Gui.getEnumerator: next and current walk the root widgets", function(t)
        local gui = MyGUI.Gui.getInstance()
        local widget = create(gui, "kltest_gui_enum")
        local found = false
        local enumerator = gui:getEnumerator()
        while enumerator:next() do
            if enumerator:current():getName() == "kltest_gui_enum" then
                found = true
            end
        end
        gui:destroyChildWidget(widget)
        t.assert_true(found, "the new root widget is enumerated")
    end)

    ctx.test("MyGUI.Gui.destroyWidget: the deprecated forms still work", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        local gui = MyGUI.Gui.getInstance()
        local widget = gui:createWidget("Widget", "PanelEmpty", 0, 0, 16, 16, MyGUI.Align.Default, "Window", "kltest_gui_old")
        t.assert_not_nil(widget, "Gui:createWidget")
        t.assert_equal(tostring(gui:findWidget("kltest_gui_old")), tostring(widget), "Gui:findWidget")
        t.assert_equal(tostring(MyGUI.findWidget("kltest_gui_old")), tostring(widget), "MyGUI.findWidget")
        t.assert_nil(MyGUI.findWidget("kltest_gui_missing"), "MyGUI.findWidget returns nil for a missing widget")
        MyGUI.destroyWidget(widget)
        t.assert_nil(gui:findWidgetT("kltest_gui_old", false), "MyGUI.destroyWidget")
        local visible = MyGUI.PointerManager.getInstance():isVisible()
        t.assert_equal(gui:isPointerVisible(), visible, "Gui:isPointerVisible")
        if visible then gui:showPointer() else gui:hidePointer() end
        t.assert_equal(MyGUI.isPointerVisible(), visible, "showing or hiding as it was changes nothing")
        t.assert_equal(tostring(gui:getInstance()), tostring(gui), "getInstance on the instance")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)

    ctx.test("MyGUI.Gui.destroyWidgets: the old argument forms still work", function(t)
        ---@diagnostic disable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch -- deprecated argument forms
        local gui = MyGUI.Gui.getInstance()
        local widget = assert(create(gui, "kltest_gui_argument_forms"))
        gui:destroyWidgets({ widget, "not a widget" })
        t.assert_nil(gui:findWidgetT("kltest_gui_argument_forms", false), "entries that are not widgets are skipped")
        gui:destroyWidgets("not a table")
        ---@diagnostic enable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch
    end)
end, { exclude_from = { "smoke" } })
