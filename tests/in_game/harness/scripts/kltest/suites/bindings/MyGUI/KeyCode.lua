local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.KeyCode, an enum struct (OgreBindingsPlan.md step 5). The table
-- lists every MyGUI::KeyCode::Enum value of MyGUI_KeyCode.h.
runner.register_menu_suite("bindings/MyGUI/KeyCode/cases", function(ctx)
    ctx.test("MyGUI.KeyCode.getValue: every key of the header is a constant", function(t)
        local count = 0
        ---@diagnostic disable-next-line: param-type-mismatch -- the enum table is a table at run time
        for _, value in pairs(MyGUI.KeyCode) do
            if type(value) == "number" then
                count = count + 1
            end
        end
        t.assert_equal(count, 146, "MyGUI_KeyCode.h declares 146 keys")
        t.assert_equal(MyGUI.KeyCode.A, 30, "A")
        t.assert_equal(MyGUI.KeyCode.F1, 59, "F1")
        t.assert_equal(MyGUI.KeyCode.NumpadEnter, 156, "NumpadEnter")
        t.assert_equal(MyGUI.KeyCode.MediaSelect, 237, "MediaSelect")
        t.assert_equal(MyGUI.KeyCode.getValue(MyGUI.KeyCode.ArrowUp), 200, "getValue is the value itself")
    end)
end, { exclude_from = { "smoke" } })
