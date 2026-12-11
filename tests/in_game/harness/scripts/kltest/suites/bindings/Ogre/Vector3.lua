local runner = require("kltest.runner")

-- Hand-written cases for Ogre.Vector3: the table representation with the Ogre metatable, operators,
-- write-back of mutating members, plain-table arguments and class-table constants.
runner.register_menu_suite("bindings/Ogre/Vector3/cases", function(ctx)
    ctx.test("Ogre.Vector3.length: constructor forms and length", function(t)
        local v = Ogre.Vector3(3, 4, 0)
        t.assert_equal(type(v), "table", "Vector3 is a table")
        t.assert_equal(v.x, 3, "x")
        t.assert_equal(v.y, 4, "y")
        t.assert_equal(v.z, 0, "z")
        t.assert_near(v:length(), 5, 1e-5, "length")
        local scalar = Ogre.Vector3(2)
        t.assert_equal(scalar.z, 2, "scalar constructor fills every field")
        local copy = Ogre.Vector3(v)
        t.assert_equal(copy.y, 4, "copy constructor")
        local empty = Ogre.Vector3()
        t.assert_equal(type(empty.x), "number", "default constructor yields numbers")
    end)

    ctx.test("Ogre.Vector3.operator_add: metamethods and explicit operators agree", function(t)
        local a = Ogre.Vector3(1, 2, 3)
        local b = Ogre.Vector3(10, 20, 30)
        local sum = a + b
        t.assert_near(sum.x, 11, 1e-6, "sum.x")
        t.assert_near(sum.z, 33, 1e-6, "sum.z")
        local explicit = a:operator_add(b)
        t.assert_true(sum == explicit, "__eq compares the fields of two pushed vectors")
        local diff = b - a
        t.assert_near(diff.y, 18, 1e-6, "difference")
        local neg = -a
        t.assert_near(neg.x, -1, 1e-6, "unary minus")
    end)

    ctx.test("Ogre.Vector3.operator_add_assign: adds into the table itself and returns that table", function(t)
        local v = Ogre.Vector3(1, 2, 3)
        ---@diagnostic disable-next-line: inject-field -- a vector is a plain table; scripts may add fields
        v.tag = "marker"
        local result = v:operator_add_assign(Ogre.Vector3(10, 20, 30))
        t.assert_true(v == Ogre.Vector3(11, 22, 33), "the table changed")
        t.assert_true(rawequal(result, v), "returns the table it was called on, as C++ returns *this")
        ---@diagnostic disable-next-line: undefined-field -- the script's own field, not one of Ogre's
        t.assert_equal(result.tag, "marker", "the script's own fields are kept")
        v:operator_sub_assign(Ogre.Vector3(1, 2, 3)):operator_mul_assign(2)
        t.assert_true(v == Ogre.Vector3(20, 40, 60), "a chained call changes the table each time")
    end)

    ctx.test("Ogre.Vector3.operator_mul: scalar on either side and component-wise", function(t)
        local v = Ogre.Vector3(1, 2, 3)
        local twice = v * 2
        t.assert_near(twice.y, 4, 1e-6, "vector * number")
        local again = 2 * v
        t.assert_near(again.z, 6, 1e-6, "number * vector")
        local scaled = v * Ogre.Vector3(2, 2, 2)
        t.assert_near(scaled.x, 2, 1e-6, "vector * vector")
        local half = v / 2
        t.assert_near(half.z, 1.5, 1e-6, "vector / number")
    end)

    ctx.test("Ogre.Vector3.normalise: mutating members write back into the table", function(t)
        local v = Ogre.Vector3(0, 0, 2)
        local previous = v:normalise()
        t.assert_near(previous, 2, 1e-6, "normalise returns the previous length")
        t.assert_near(v.z, 1, 1e-6, "the table now holds the normalised value")
        local w = Ogre.Vector3(1.7, -1.2, 0.5)
        w:makeFloor(Ogre.Vector3(1, -2, 0))
        t.assert_near(w.x, 1, 1e-6, "makeFloor x")
        t.assert_near(w.y, -2, 1e-6, "makeFloor y")
    end)

    ctx.test("Ogre.Vector3.crossProduct: unit axes from the class table", function(t)
        local x = Ogre.Vector3.UNIT_X
        local y = Ogre.Vector3.UNIT_Y
        local z = x:crossProduct(y)
        t.assert_true(z:positionEquals(Ogre.Vector3.UNIT_Z, 1e-6), "UNIT_X x UNIT_Y is UNIT_Z")
        local zero = Ogre.Vector3.ZERO
        zero.x = 5
        t.assert_equal(Ogre.Vector3.ZERO.x, 0, "class-table constants are fresh copies")
    end)

    ctx.test("Ogre.Vector3.dotProduct: plain tables are accepted as arguments", function(t)
        local v = Ogre.Vector3(1, 2, 3)
        t.assert_near(v:dotProduct({ x = 1, y = 1, z = 1 }), 6, 1e-6, "named fields")
        t.assert_near(v:dotProduct({ 1, 1, 1 }), 6, 1e-6, "array form")
        t.assert_true(v:positionEquals({ x = 1, y = 2, z = 3 }, 1e-6), "positionEquals with a literal")
    end)

    ctx.test("Ogre.Vector3.operator_index: 1-based numeric index reads and writes", function(t)
        local v = Ogre.Vector3(7, 8, 9)
        t.assert_equal(v[2], 8, "v[2]")
        v[3] = 1
        t.assert_equal(v.z, 1, "v[3] assignment writes z")
        local ok = pcall(function() return v[4] end)
        t.assert_true(not ok, "index 4 is out of range")
    end)

    ctx.test("Ogre.Vector3.angleBetween: returns an Ogre.Radian", function(t)
        local angle = Ogre.Vector3.UNIT_X:angleBetween(Ogre.Vector3.UNIT_Y)
        t.assert_equal(type(angle), "userdata", "Radian is userdata")
        t.assert_near(angle:valueDegrees(), 90, 1e-3, "right angle")
    end)

    ctx.test("Ogre.Vector3.swap: exchanges the contents of both tables, as in C++", function(t)
        local a, b = Ogre.Vector3(1, 2, 3), Ogre.Vector3(4, 5, 6)
        a:swap(b)
        t.assert_true(a:positionEquals(Ogre.Vector3(4, 5, 6), 1e-6), "the receiver holds the other value")
        t.assert_true(b:positionEquals(Ogre.Vector3(1, 2, 3), 1e-6), "the argument table is written back")
    end)

    ctx.test("Ogre.Vector3.positionEquals: extra fields on the table keep working", function(t)
        local v = Ogre.Vector3(1, 2, 3)
        ---@diagnostic disable-next-line: inject-field -- a vector is a plain table; scripts may add fields
        v.tag = "marker"
        t.assert_equal(v.tag, "marker", "scripts can annotate the value")
        t.assert_true(v:positionEquals(Ogre.Vector3(1, 2, 3), 1e-6), "annotation does not affect the value")
        t.assert_match(tostring(v), "Ogre.Vector3", "tostring names the class")
    end)
end, { exclude_from = { "smoke" } })
