local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.MultiListBox, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(name)
    return assert(MyGUI.Gui.getInstance():createWidgetT("MultiListBox", "Kenshi_MultiListBox", 0, 0, 200, 120,
        MyGUI.Align.Default, "Window", name)) --[[@as MyGUI.MultiListBox]]
end

runner.register_menu_suite("bindings/MyGUI/MultiListBox/cases", function(ctx)
    ctx.test("MyGUI.MultiListBox.addColumn: columns take a name and an optional width", function(t)
        local list = create("kltest_multilistbox_columns")
        local ok, err = pcall(function()
            list:addColumn("Name", 120)
            list:insertColumnAt(0, "ID")
            t.assert_equal(list:getColumnCount(), 2, "two columns")
            t.assert_equal(list:getColumnNameAt(0), "ID", "insertColumnAt")
            t.assert_equal(list:getColumnWidthAt(1), 120, "addColumn width")
            list:addItem("row")
            list:setSubItemNameAt(1, 0, "detail")
            t.assert_equal(list:getSubItemNameAt(1, 0), "detail", "sub item")
        end)
        MyGUI.Gui.getInstance():destroyWidget(list)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.MultiListBox.getColumnCount: the deprecated count properties still work", function(t)
        ---@diagnostic disable: inject-field, undefined-field -- deprecated names are left out of the definitions
        local list = create("kltest_multilistbox_old")
        local ok, err = pcall(function()
            list:addColumn("Name")
            list:addItem("row")
            t.assert_equal(list.columnCount, 1, "columnCount")
            t.assert_equal(list.count, 1, "count")
        end)
        MyGUI.Gui.getInstance():destroyWidget(list)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: inject-field, undefined-field
    end)

    ctx.test("MyGUI.MultiListBox.addColumn: a nil width is left out", function(t)
        ---@diagnostic disable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch -- deprecated argument forms
        local list = create("kltest_multilistbox_argument_forms")
        local ok, err = pcall(function()
            list:addColumn("Name", nil)
            t.assert_equal(list:getColumnWidthAt(0), 0, "MyGUI's default width, 0")
        end)
        MyGUI.Gui.getInstance():destroyWidget(list)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch
    end)
end, { exclude_from = { "smoke" } })
