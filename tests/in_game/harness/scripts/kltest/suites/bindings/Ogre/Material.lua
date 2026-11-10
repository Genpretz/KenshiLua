local runner = require("kltest.runner")

-- The cases run in game, where a nil engine object fails the case, so LuaLS's nil checks on
-- each engine call are left to the runner (as in harness_self_test.lua).
---@diagnostic disable: need-check-nil

-- Hand-written cases for Ogre.Material: copyDetailsTo fills a MaterialPtr argument, as in C++.
-- The case clones Ogre's built-in material and removes the clone again.
runner.register_menu_suite("bindings/Ogre/Material/cases", function(ctx)
    ctx.test("Ogre.Material.copyDetailsTo: fills the MaterialPtr passed in", function(t)
        local manager = Ogre.MaterialManager.getSingletonPtr()
        local base = manager:getByName("BaseWhiteNoLighting"):get()
        local name = "kltest_copy_details_target"
        local target = base:clone(name)
        t.assert_match(tostring(target), "Ogre.MaterialPtr", "clone returns an owned MaterialPtr")
        local ok, err = pcall(function()
            target:get():removeAllTechniques()
            t.assert_equal(target:get():getNumTechniques(), 0, "the clone starts without techniques")
            base:copyDetailsTo(target)
            t.assert_equal(target:get():getNumTechniques(), base:getNumTechniques(), "techniques copied into the target")
            t.assert_equal(target:get():getName(), name, "copyDetailsTo keeps the target's own name")
        end)
        manager:remove(name)
        t.assert_equal(manager:resourceExists(name), false, "the clone is removed")
        if not ok then error(err, 0) end
    end)
end, { exclude_from = { "smoke" } })
