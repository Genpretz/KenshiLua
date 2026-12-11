local runner = require("kltest.runner")

-- The cases run in game, where a nil engine object fails the case, so LuaLS's nil checks on
-- each engine call are left to the runner (as in harness_self_test.lua).
---@diagnostic disable: need-check-nil

-- Hand-written cases for Ogre.Camera, reached through the renderer: a Ray* argument the call
-- fills, and number and enum arguments Lua receives as extra results.
local function camera()
    return getKingOfRenderThread().render:getCamera()
end

runner.register_menu_suite("bindings/Ogre/Camera/cases", function(ctx)

    ctx.test("Ogre.Camera.getCameraToViewportRay: fills the Ray passed in, matching the returning overload", function(t)
        local cam = camera()
        local filled = Ogre.Ray()
        t.assert_equal(select("#", cam:getCameraToViewportRay(0.5, 0.5, filled)), 0, "the filling overload returns nothing")
        local returned = cam:getCameraToViewportRay(0.5, 0.5)
        t.assert_true(filled:getOrigin():positionEquals(returned:getOrigin(), 1e-3), "same origin")
        t.assert_true(filled:getDirection():positionEquals(returned:getDirection(), 1e-4), "same direction")
    end)

    ctx.test("Ogre.Camera.isVisible: returns the culling plane after the visibility result", function(t)
        local cam = camera()
        local ahead = cam:getDerivedPosition() + cam:getDerivedDirection() * (cam:getNearClipDistance() + 1)
        local visible, culledBy = cam:isVisible(ahead)
        t.assert_equal(visible, true, "a point just past the near plane is visible")
        t.assert_equal(type(culledBy), "number", "the plane comes back as an enum value")
        local aside = ahead + cam:getDerivedRight() * 100000
        local hidden, plane = cam:isVisible(aside)
        t.assert_equal(hidden, false, "a point far to the right is culled")
        t.assert_equal(plane, Ogre.FrustumPlane.FRUSTUM_PLANE_RIGHT, "culled by the right plane")
    end)

    ctx.test("Ogre.Camera.getFrustumExtents: returns the four extents in C++ order", function(t)
        local left, right, top, bottom = camera():getFrustumExtents()
        t.assert_true(left < right, "left is less than right")
        t.assert_true(bottom < top, "bottom is less than top")
    end)
end, { exclude_from = { "smoke" } })
