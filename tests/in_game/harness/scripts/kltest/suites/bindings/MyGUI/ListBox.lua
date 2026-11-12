local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.ListBox, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(name)
    return assert(MyGUI.Gui.getInstance():createWidgetT("ListBox", "Kenshi_ListBox", 0, 0, 120, 80,
        MyGUI.Align.Default, "Window", name)) --[[@as MyGUI.ListBox]]
end

runner.register_menu_suite("bindings/MyGUI/ListBox/cases", function(ctx)
    ctx.test("MyGUI.ListBox.addItem: items are added without the C++ item data argument", function(t)
        local list = create("kltest_listbox_items")
        local ok, err = pcall(function()
            list:addItem("first")
            list:insertItemAt(0, "inserted")
            t.assert_equal(list:getItemCount(), 2, "two items")
            t.assert_equal(list:getItemNameAt(0), "inserted", "insertItemAt")
            t.assert_equal(list:getItemNameAt(1), "first", "addItem")
            t.assert_equal(list:findItemIndexWith("first"), 1, "findItemIndexWith")
            t.assert_true(not pcall(list.getItemNameAt, list, 5), "an index out of range raises, as MyGUI asserts")
        end)
        MyGUI.Gui.getInstance():destroyWidget(list)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.ListBox.getIndexSelected: ITEM_NONE reads and writes as -1", function(t)
        local list = create("kltest_listbox_select")
        local ok, err = pcall(function()
            list:addItem("first")
            t.assert_equal(list:getIndexSelected(), -1, "nothing selected")
            list:setIndexSelected(0)
            t.assert_equal(list:getIndexSelected(), 0, "selected")
            list:setIndexSelected(-1)
            t.assert_equal(list:getIndexSelected(), -1, "-1 clears the selection")
        end)
        MyGUI.Gui.getInstance():destroyWidget(list)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.ListBox.getItemCount: the deprecated count and selection properties still work", function(t)
        ---@diagnostic disable: inject-field, undefined-field -- deprecated names are left out of the definitions
        local list = create("kltest_listbox_old")
        local ok, err = pcall(function()
            list:addItem("first")
            t.assert_equal(list.count, 1, "count")
            t.assert_equal(list.itemCount, 1, "itemCount")
            list.selectedIndex = 0
            t.assert_equal(list.indexSelected, 0, "selectedIndex writes, indexSelected reads")
            t.assert_true(not pcall(function() list.count = 3 end), "count stays read-only")
        end)
        MyGUI.Gui.getInstance():destroyWidget(list)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: inject-field, undefined-field
    end)
end, { exclude_from = { "smoke" } })
