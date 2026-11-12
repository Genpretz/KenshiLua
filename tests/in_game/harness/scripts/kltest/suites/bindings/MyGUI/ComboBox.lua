local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.ComboBox, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(name)
    return assert(MyGUI.Gui.getInstance():createWidgetT("ComboBox", "Kenshi_ComboBox", 0, 0, 120, 24,
        MyGUI.Align.Default, "Window", name)) --[[@as MyGUI.ComboBox]]
end

runner.register_menu_suite("bindings/MyGUI/ComboBox/cases", function(ctx)
    ctx.test("MyGUI.ComboBox.addItem: items and the EditBox parent from C++", function(t)
        local combo = create("kltest_combobox_items")
        local ok, err = pcall(function()
            combo:addItem("first")
            combo:insertItemAt(0, "inserted")
            combo:setIndexSelected(1)
            t.assert_equal(combo:getItemNameAt(combo:getIndexSelected()), "first", "selection")
            t.assert_equal(combo:getTypeName(), "ComboBox", "getTypeName")
            t.assert_equal(type(combo:getEditReadOnly()), "boolean", "EditBox member inherited, as ComboBox : EditBox")
        end)
        MyGUI.Gui.getInstance():destroyWidget(combo)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.ComboBox.getComboModeDrop: the deprecated properties still work", function(t)
        ---@diagnostic disable: inject-field, undefined-field -- deprecated names are left out of the definitions
        local combo = create("kltest_combobox_old")
        local ok, err = pcall(function()
            combo:addItem("first")
            combo.modeDrop = true
            t.assert_true(combo:getComboModeDrop(), "modeDrop writes through setComboModeDrop")
            t.assert_equal(combo.comboModeDrop, true, "comboModeDrop reads")
            t.assert_equal(combo.itemCount, 1, "itemCount")
        end)
        MyGUI.Gui.getInstance():destroyWidget(combo)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: inject-field, undefined-field
    end)
end, { exclude_from = { "smoke" } })
