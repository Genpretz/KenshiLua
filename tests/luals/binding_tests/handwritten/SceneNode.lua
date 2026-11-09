-- Fixture for tests/luals/test_binding_tests.py: a valid hand-written case file.
local runner = require("kltest.runner")

runner.register_menu_suite("bindings/Ogre/SceneNode/cases", function(ctx)
    ctx.test("Ogre.SceneNode.attachObject: rejects a nil object", function(t)
        t.assert_true(true, "fixture")
    end)

    ctx.test("Ogre.SceneNode.getName: inherited getter returns a string", function(t)
        t.assert_true(true, "fixture")
    end)
end)
