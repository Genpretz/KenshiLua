local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.TextureUsage, an enum struct of flags (OgreBindingsPlan.md step 5).
runner.register_menu_suite("bindings/MyGUI/TextureUsage/cases", function(ctx)
    ctx.test("MyGUI.TextureUsage.isValue: true when any flag of the argument is set", function(t)
        local usage = bit.bor(MyGUI.TextureUsage.Static, MyGUI.TextureUsage.Write)
        t.assert_true(MyGUI.TextureUsage.isValue(usage, MyGUI.TextureUsage.Write), "Write is set")
        t.assert_true(not MyGUI.TextureUsage.isValue(usage, MyGUI.TextureUsage.Read), "Read is not set")
        t.assert_equal(MyGUI.TextureUsage.getValue(usage), usage, "getValue is the value itself")
    end)
end, { exclude_from = { "smoke" } })
