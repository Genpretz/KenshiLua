local runner = require("kltest.runner")

-- The cases run in game, where a nil engine object fails the case, so LuaLS's nil checks on
-- each engine call are left to the runner (as in harness_self_test.lua).
---@diagnostic disable: need-check-nil

-- Hand-written cases for Ogre.Entity on the player character's body: typed results from the Kenshi
-- appearance consumers, shared pointers to resources, the resource downcast registry, the skeleton
-- and the world bounding box.
local function player_body()
    local character = getPlayerInterface().playerCharacters[1]
    return character, character:getAppearance()
end

runner.register_game_suite("bindings/Ogre/Entity/cases", function(ctx)
    ctx.test("Ogre.Entity.getMesh: body mesh pointer and typed resource", function(t)
        local _, appearance = player_body()
        local body = appearance:getBody()
        t.assert_match(tostring(body), "Ogre.Entity", "the body is a typed entity")
        local mesh = body:getMesh()
        t.assert_match(tostring(mesh), "Ogre.MeshPtr", "getMesh returns an owned MeshPtr")
        t.assert_true(not mesh:isNull(), "the body mesh is loaded")
        t.assert_true(mesh:useCount() >= 2, "the Lua copy holds its own reference")
        local resource = mesh:get()
        t.assert_match(tostring(resource), "Ogre.Mesh", "the pointee is downcast through its creator's resource type")
        t.assert_equal(type(resource:getName()), "string", "mesh name")
    end)

    ctx.test("Ogre.Entity.getSubEntity: material pointer round trip", function(t)
        local _, appearance = player_body()
        local body = appearance:getBody()
        t.assert_true(body:getNumSubEntities() > 0, "at least one sub-entity")
        local sub = body:getSubEntity(0)
        t.assert_match(tostring(sub), "Ogre.SubEntity", "typed sub-entity")
        local material = sub:getMaterial()
        t.assert_match(tostring(material), "Ogre.MaterialPtr", "owned MaterialPtr")
        if not material:isNull() then
            t.assert_match(tostring(material:get()), "Ogre.Material", "material downcast")
        end
        local ok = pcall(function() return body:getSubEntity(4000000000) end)
        t.assert_true(not ok, "an out-of-range sub-entity index raises an Ogre exception")
    end)

    ctx.test("Ogre.Entity.getSkeleton: skeleton instance with bones", function(t)
        local _, appearance = player_body()
        local body = appearance:getBody()
        t.assert_true(body:hasSkeleton(), "the body is skinned")
        local skeleton = body:getSkeleton()
        t.assert_match(tostring(skeleton), "Ogre.OldSkeletonInstance", "typed skeleton instance")
        t.assert_true(skeleton:getNumBones() > 0, "bones")
        local bone = skeleton:getBone(0)
        t.assert_match(tostring(bone), "Ogre.OldBone", "typed bone")
        t.assert_equal(type(bone:getName()), "string", "bone name")
        local fromAppearance = appearance:getSkeleton()
        t.assert_equal(fromAppearance:getNumBones(), skeleton:getNumBones(), "appearance exposes the same skeleton")
    end)

    ctx.test("Ogre.Entity.getParentSceneNode: matches the appearance scene node", function(t)
        local _, appearance = player_body()
        local body = appearance:getBody()
        local node = body:getParentSceneNode()
        t.assert_match(tostring(node), "Ogre.SceneNode", "typed parent node")
        t.assert_equal(node:getId(), appearance:getSceneNode():getId(), "same node as the appearance's")
        local generic = body:getParentNode()
        t.assert_match(tostring(generic), "Ogre.SceneNode", "Node* results are downcast")
    end)

    ctx.test("Ogre.Entity.getWorldAabb: world box encloses the node position", function(t)
        local _, appearance = player_body()
        local body = appearance:getBody()
        local box = body:getWorldAabb()
        t.assert_match(tostring(box), "Ogre.Aabb", "an owned Aabb snapshot")
        local centre = box.mCenter
        local half = box.mHalfSize
        -- getPosition is parent-relative; the box is in world space, so convert the node origin.
        local node = body:getParentSceneNode()
        local position = node:convertLocalToWorldPosition(Ogre.Vector3(0, 0, 0))
        t.assert_true(math.abs(centre.x - position.x) <= half.x + 1.0, "x within the box")
        t.assert_true(math.abs(centre.z - position.z) <= half.z + 1.0, "z within the box")
        t.assert_true(half.y > 0, "non-degenerate height")
    end)
end, { exclude_from = { "smoke" } })
