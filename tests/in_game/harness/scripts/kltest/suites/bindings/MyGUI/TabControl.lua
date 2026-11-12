local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.TabControl, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(name)
    return assert(MyGUI.Gui.getInstance():createWidgetT("TabControl", "Kenshi_TabControl", 0, 0, 200, 120,
        MyGUI.Align.Default, "Window", name)) --[[@as MyGUI.TabControl]]
end

runner.register_menu_suite("bindings/MyGUI/TabControl/cases", function(ctx)
    ctx.test("MyGUI.TabControl.addItem: returns the new TabItem with its own metatable", function(t)
        local tabs = create("kltest_tabcontrol_items")
        local ok, err = pcall(function()
            local first = assert(tabs:addItem("first"))
            local inserted = assert(tabs:insertItemAt(0, "inserted"))
            t.assert_match(tostring(first), "MyGUI.TabItem", "pushed as TabItem")
            t.assert_equal(first:getTypeName(), "TabItem", "getTypeName")
            t.assert_equal(tabs:getItemCount(), 2, "two tabs")
            t.assert_equal(tabs:getItemIndex(inserted), 0, "insertItemAt")
            tabs:setItemSelected(first)
            t.assert_equal(tostring(tabs:getItemSelected()), tostring(first), "setItemSelected")
            tabs:removeItem(inserted)
            t.assert_equal(tabs:getItemCount(), 1, "removeItem")
        end)
        MyGUI.Gui.getInstance():destroyWidget(tabs)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.TabControl.getIndexSelected: the deprecated properties still work", function(t)
        ---@diagnostic disable: inject-field, undefined-field -- deprecated names are left out of the definitions
        local tabs = create("kltest_tabcontrol_old")
        local ok, err = pcall(function()
            tabs:addItem("first")
            tabs:addItem("second")
            t.assert_equal(tabs.count, 2, "count")
            tabs.indexSelected = 1
            t.assert_equal(tabs:getIndexSelected(), 1, "indexSelected writes through setIndexSelected")
            t.assert_equal(tabs.selectedIndex, 1, "selectedIndex reads")
            -- A TabControl always has a selected tab, so the old clearIndexSelected raises, as it always did.
            local cleared, message = pcall(tabs.clearIndexSelected, tabs)
            t.assert_true(not cleared, "clearIndexSelected raises")
            t.assert_match(tostring(message), "clearIndexSelected", "as a Lua error naming the call")
            t.assert_equal(tabs:getIndexSelected(), 1, "the selection is unchanged")
        end)
        MyGUI.Gui.getInstance():destroyWidget(tabs)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: inject-field, undefined-field
    end)
end, { exclude_from = { "smoke" } })
