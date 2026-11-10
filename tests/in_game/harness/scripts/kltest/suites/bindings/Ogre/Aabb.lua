local runner = require("kltest.runner")

-- The cases run in game, where a nil engine object fails the case, so LuaLS's nil checks on
-- each engine call are left to the runner (as in harness_self_test.lua).
---@diagnostic disable: need-check-nil

-- Hand-written cases for Ogre.Aabb: the owned snapshot a Kenshi consumer returns (Character:getAABB
-- used to be a live lightuserdata pointer), its fields and the minimum/maximum helpers.
runner.register_game_suite("bindings/Ogre/Aabb/cases", function(ctx)
    ctx.test("Ogre.Aabb.mCenter: Character:getAABB() is an owned snapshot near the character", function(t)
        local character = getPlayerInterface().playerCharacters[1]
        local box = character:getAABB()
        t.assert_equal(type(box), "userdata", "getAABB returns userdata")
        t.assert_match(tostring(box), "Ogre.Aabb", "typed Aabb")
        local centre = box.mCenter
        t.assert_equal(type(centre), "table", "mCenter is a Vector3 table")
        local position = character:getAppearance():getSceneNode():getPosition()
        local half = box.mHalfSize
        t.assert_true(math.abs(centre.x - position.x) <= half.x + 1.0, "x near the node")
        t.assert_true(math.abs(centre.z - position.z) <= half.z + 1.0, "z near the node")
        local again = character:getAABB()
        t.assert_true(again ~= box, "every call returns a fresh copy")
        box.mCenter = Ogre.Vector3(0, 0, 0)
        t.assert_near(character:getAABB().mCenter.x, centre.x, 1e-3, "writing the copy does not touch the engine")
    end)

    ctx.test("Ogre.Aabb.getMinimum: minimum, maximum and containment", function(t)
        local box = getPlayerInterface().playerCharacters[1]:getAABB()
        local minimum = box:getMinimum()
        local maximum = box:getMaximum()
        t.assert_true(minimum.y <= maximum.y, "minimum below maximum")
        t.assert_true(box:contains(box.mCenter), "the box contains its centre")
        local size = box:getSize()
        t.assert_near(size.y, maximum.y - minimum.y, 1e-4, "size matches the extent")
    end)
end, { exclude_from = { "smoke" } })
