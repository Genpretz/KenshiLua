local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.ItemBox, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(name)
    return assert(MyGUI.Gui.getInstance():createWidgetT("ItemBox", "Kenshi_ItemBoxEmpty", 0, 0, 120, 120,
        MyGUI.Align.Default, "Window", name)) --[[@as MyGUI.ItemBox]]
end

runner.register_menu_suite("bindings/MyGUI/ItemBox/cases", function(ctx)
    ctx.test("MyGUI.ItemBox.addItem: the game's update argument is optional, as in its MyGUI build", function(t)
        local box = create("kltest_itembox_items")
        local ok, err = pcall(function()
            box:addItem()
            box:insertItemAt(0)
            t.assert_equal(box:getItemCount(), 2, "addItem() and insertItemAt(index)")
            box:removeItemAt(0, false)
            box:redrawAllItems()
            t.assert_equal(box:getItemCount(), 1, "removeItemAt(index, update)")
            box:removeAllItems()
            t.assert_equal(box:getItemCount(), 0, "removeAllItems")
            t.assert_equal(box:getTypeName(), "ItemBox", "getTypeName")
            t.assert_equal(type(box:getNeedDragDrop()), "boolean", "DDContainer member inherited, as ItemBox : DDContainer")
        end)
        MyGUI.Gui.getInstance():destroyWidget(box)
        t.assert_true(ok, tostring(err))
    end)
end, { exclude_from = { "smoke" } })
