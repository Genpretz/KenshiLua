local runner = require("kltest.runner")

-- Hand-written cases for Ogre.Quaternion: construction, rotation of vectors, axis extraction and
-- the Vector3-versus-Quaternion discrimination in overloads that take either table type.
runner.register_menu_suite("bindings/Ogre/Quaternion/cases", function(ctx)
    ctx.test("Ogre.Quaternion.Norm: identity and constructor forms", function(t)
        local q = Ogre.Quaternion(1, 0, 0, 0)
        t.assert_equal(type(q), "table", "Quaternion is a table")
        t.assert_equal(q.w, 1, "w")
        t.assert_near(q:Norm(), 1, 1e-6, "unit norm")
        local identity = Ogre.Quaternion.IDENTITY
        t.assert_equal(identity.w, 1, "IDENTITY from the class table")
        t.assert_match(tostring(q), "Ogre.Quaternion", "tostring names the class")
    end)

    ctx.test("Ogre.Quaternion.FromAngleAxis: writes back and rotates vectors", function(t)
        local q = Ogre.Quaternion()
        q:FromAngleAxis(Ogre.Degree(90), Ogre.Vector3.UNIT_Y)
        t.assert_true(math.abs(q.w - math.cos(math.pi / 4)) < 1e-5, "w after FromAngleAxis")
        local rotated = q * Ogre.Vector3.UNIT_X
        t.assert_near(rotated.x, 0, 1e-5, "x rotates away")
        t.assert_near(rotated.z, -1, 1e-5, "x rotates onto -z for a 90 degree yaw")
        local roundTrip = q:Inverse() * rotated
        t.assert_true(roundTrip:positionEquals(Ogre.Vector3.UNIT_X, 1e-5), "inverse undoes the rotation")
    end)

    ctx.test("Ogre.Quaternion.operator_mul: quaternion composition and scalar scaling", function(t)
        local yaw = Ogre.Quaternion()
        yaw:FromAngleAxis(Ogre.Degree(45), Ogre.Vector3.UNIT_Y)
        local twice = yaw * yaw
        t.assert_near(twice:getYaw():valueDegrees(), 90, 1e-3, "two 45 degree yaws compose to 90")
        local scaled = yaw * 2
        t.assert_near(scaled.w, yaw.w * 2, 1e-6, "scalar multiplication")
        local explicit = yaw:operator_mul(Ogre.Vector3.UNIT_Z)
        t.assert_equal(type(explicit), "table", "explicit operator with a vector operand")
    end)

    ctx.test("Ogre.Quaternion.xAxis: axis extraction and equality", function(t)
        local q = Ogre.Quaternion()
        q:FromAngleAxis(Ogre.Degree(90), Ogre.Vector3.UNIT_Z)
        local x = q:xAxis()
        t.assert_true(x:positionEquals(Ogre.Vector3.UNIT_Y, 1e-5), "x axis rotates onto y")
        t.assert_true(q == Ogre.Quaternion(q), "equal quaternions compare equal")
        t.assert_true(q:equals(Ogre.Quaternion(q), Ogre.Radian(0.001)), "equals with a tolerance")
    end)

    ctx.test("Ogre.Quaternion.ToAngleAxis: fills the Radian and Vector3 passed in, as in C++", function(t)
        local q = Ogre.Quaternion()
        q:FromAngleAxis(Ogre.Degree(90), Ogre.Vector3.UNIT_Y)
        local angle, axis = Ogre.Radian(), Ogre.Vector3(0, 0, 0)
        t.assert_equal(select("#", q:ToAngleAxis(angle, axis)), 0, "nothing is returned, as the C++ function returns void")
        t.assert_near(angle:valueDegrees(), 90, 1e-3, "the Radian is filled")
        t.assert_true(axis:positionEquals(Ogre.Vector3.UNIT_Y, 1e-5), "the Vector3 table is filled in place")
        local degrees = Ogre.Degree()
        q:ToAngleAxis(degrees, axis)
        t.assert_near(degrees:valueDegrees(), 90, 1e-3, "the Degree overload fills a Degree")
        ---@diagnostic disable-next-line: missing-parameter -- the missing arguments are the point of the case
        local ok = pcall(function() return q:ToAngleAxis() end)
        t.assert_true(not ok, "the objects to fill are required, as in C++")
    end)

    ctx.test("Ogre.Quaternion.ToAxes: the three-vector form fills each axis", function(t)
        local q = Ogre.Quaternion()
        q:FromAngleAxis(Ogre.Degree(90), Ogre.Vector3.UNIT_Z)
        local x, y, z = Ogre.Vector3(0, 0, 0), Ogre.Vector3(0, 0, 0), Ogre.Vector3(0, 0, 0)
        q:ToAxes(x, y, z)
        t.assert_true(x:positionEquals(q:xAxis(), 1e-5), "x axis")
        t.assert_true(y:positionEquals(q:yAxis(), 1e-5), "y axis")
        t.assert_true(z:positionEquals(q:zAxis(), 1e-5), "z axis")
    end)

    ctx.test("Ogre.Quaternion.Dot: plain tables are accepted", function(t)
        local q = Ogre.Quaternion(1, 0, 0, 0)
        t.assert_near(q:Dot({ w = 1, x = 0, y = 0, z = 0 }), 1, 1e-6, "dot with a literal quaternion")
    end)
end, { exclude_from = { "smoke" } })
