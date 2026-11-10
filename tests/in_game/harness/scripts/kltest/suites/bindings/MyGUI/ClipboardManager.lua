local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.ClipboardManager, the first class generated from MyGUI's C++ API
-- (OgreBindingsPlan.md step 5). The round trip uses a private data type, so the system
-- clipboard, which MyGUI syncs only for the "Text" type, is never changed.
runner.register_menu_suite("bindings/MyGUI/ClipboardManager/cases", function(ctx)
    ctx.test("MyGUI.ClipboardManager.getInstance: the singleton through the class table, as in C++", function(t)
        local manager = MyGUI.ClipboardManager.getInstance()
        t.assert_match(tostring(manager), "MyGUI.ClipboardManager", "typed manager")
        t.assert_equal(tostring(MyGUI.ClipboardManager.getInstancePtr()), tostring(manager), "getInstancePtr is the same object")
        t.assert_equal(MyGUI.ClipboardManager.getClassTypeName(), "ClipboardManager", "singleton class name")
    end)

    ctx.test("MyGUI.ClipboardManager.setClipboardData: round trip and clear for a private data type", function(t)
        local manager = MyGUI.ClipboardManager.getInstance()
        manager:setClipboardData("kltest", "clipboard round trip")
        t.assert_equal(manager:getClipboardData("kltest"), "clipboard round trip", "data stored for the type")
        manager:clearClipboardData("kltest")
        t.assert_equal(manager:getClipboardData("kltest"), "", "cleared data reads back empty")
        ---@diagnostic disable-next-line: missing-parameter -- the missing argument is the point of the case
        local ok = pcall(function() return manager:getClipboardData() end)
        t.assert_true(not ok, "the data type is required, as in C++")
    end)

    ctx.test("MyGUI.ClipboardManager.getClipboardData: the deprecated setText and getText aliases still work", function(t)
        ---@diagnostic disable: undefined-field, missing-parameter -- deprecated names are left out of the definitions
        local manager = MyGUI.ClipboardManager.getInstance()
        local original = manager:getClipboardData("Text")
        t.assert_equal(manager:getText(), original, "getText reads the Text type")
        t.assert_equal(MyGUI.getClipboardText(), original, "the global helper reads the same text")
        if original ~= "" then
            -- Writing the current text back leaves the system clipboard as it was.
            manager:setText(original)
            MyGUI.setClipboardText(original)
            t.assert_equal(manager:getClipboardData("Text"), original, "setText writes the Text type")
        end
        t.assert_equal(type(manager.setText), "function", "setText stays for one release")
        ---@diagnostic enable: undefined-field, missing-parameter
    end)
end, { exclude_from = { "smoke" } })
