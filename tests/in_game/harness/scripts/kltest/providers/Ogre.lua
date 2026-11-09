-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Runtime form of tests/in_game/harness/providers/Ogre.json.

local M = {}
M.library = "Ogre"

M.roots = {
    ogre_root = {
        phase = "menu",
        type = "Ogre.Root",
        get = function(_ctx, _providers)
            return Ogre.Root.getSingletonPtr()
        end,
    },
    player_character = {
        phase = "game",
        type = "Character",
        get = function(_ctx, _providers)
            return getPlayerInterface().playerCharacters[1]
        end,
    },
    renderer = {
        phase = "menu",
        type = "Renderer",
        get = function(_ctx, _providers)
            return getKingOfRenderThread().render
        end,
    },
}

M.types = {
    ["Ogre.Aabb"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.Aabb()
        end,
    },
    ["Ogre.Animation"] = {
        kind = "unreachable",
        reason = "needs a Skeleton or a SceneManager animation (plan step 3)",
    },
    ["Ogre.AnimationState"] = {
        kind = "unreachable",
        reason = "needs an Entity with animations (plan step 3)",
    },
    ["Ogre.AnimationStateSet"] = {
        kind = "unreachable",
        reason = "needs an Entity with animations (plan step 3)",
    },
    ["Ogre.AxisAlignedBox"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.AxisAlignedBox()
        end,
    },
    ["Ogre.Camera"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return getKingOfRenderThread().render:getCamera()
        end,
    },
    ["Ogre.ColourValue"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.ColourValue(0.25, 0.5, 0.75, 1)
        end,
    },
    ["Ogre.CompositorWorkspace"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return getKingOfRenderThread().render:getWorkspace()
        end,
    },
    ["Ogre.Degree"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.Degree(90)
        end,
    },
    ["Ogre.Entity"] = {
        kind = "unreachable",
        reason = "typed Entity instances arrive with the retyped Kenshi character and item consumers (plan step 3)",
    },
    ["Ogre.Frustum"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return getKingOfRenderThread().render:getCamera()
        end,
    },
    ["Ogre.IdString"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.IdString("kltest")
        end,
    },
    ["Ogre.Image"] = {
        kind = "unreachable",
        reason = "needs an image load (tier 3)",
    },
    ["Ogre.InstanceManager"] = {
        kind = "unreachable",
        reason = "the game creates no instance managers the harness can find",
    },
    ["Ogre.InstancedEntity"] = {
        kind = "unreachable",
        reason = "needs an InstanceManager",
    },
    ["Ogre.Light"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return getKingOfRenderThread().render:getSceneManager():createLight()
        end,
        cleanup = function(_ctx, _providers, instance)
            getKingOfRenderThread().render:getSceneManager():destroyLight(instance)
        end,
    },
    ["Ogre.LodStrategy"] = {
        kind = "unreachable",
        reason = "needs LodStrategyManager (tier 3)",
    },
    ["Ogre.Log"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return Ogre.LogManager.getSingletonPtr():getDefaultLog()
        end,
    },
    ["Ogre.LogManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return Ogre.LogManager.getSingletonPtr()
        end,
    },
    ["Ogre.ManualObject"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return getKingOfRenderThread().render:getSceneManager():createManualObject()
        end,
        cleanup = function(_ctx, _providers, instance)
            getKingOfRenderThread().render:getSceneManager():destroyManualObject(instance)
        end,
    },
    ["Ogre.ManualObject_ManualObjectSection"] = {
        kind = "unreachable",
        reason = "needs a ManualObject with a begun section; covered by hand-written cases",
    },
    ["Ogre.Material"] = {
        kind = "unreachable",
        reason = "needs MaterialManager (tier 2)",
    },
    ["Ogre.MaterialPtr"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.MaterialPtr()
        end,
    },
    ["Ogre.Matrix3"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.Matrix3()
        end,
    },
    ["Ogre.Matrix4"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.Matrix4()
        end,
    },
    ["Ogre.Mesh"] = {
        kind = "unreachable",
        reason = "needs MeshManager (tier 2) or an Entity (plan step 3)",
    },
    ["Ogre.MeshPtr"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.MeshPtr()
        end,
    },
    ["Ogre.MovableObject"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return getKingOfRenderThread().render:getCamera()
        end,
    },
    ["Ogre.Node"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return getKingOfRenderThread().render:getRootSceneNode()
        end,
    },
    ["Ogre.ObjectMemoryManager"] = {
        kind = "unreachable",
        reason = "internal to SceneManager; no bound accessor returns it yet",
    },
    ["Ogre.OldBone"] = {
        kind = "unreachable",
        reason = "needs an Entity with a skeleton (plan step 3)",
    },
    ["Ogre.OldNode"] = {
        kind = "unreachable",
        reason = "needs an Entity with a skeleton (plan step 3)",
    },
    ["Ogre.OldSkeletonInstance"] = {
        kind = "unreachable",
        reason = "needs an Entity with a skeleton (plan step 3)",
    },
    ["Ogre.Plane"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.Plane()
        end,
    },
    ["Ogre.Pose"] = {
        kind = "unreachable",
        reason = "needs a Mesh with poses",
    },
    ["Ogre.Quaternion"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.Quaternion(1, 0, 0, 0)
        end,
    },
    ["Ogre.Radian"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.Radian(1.5)
        end,
    },
    ["Ogre.Ray"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.Ray()
        end,
    },
    ["Ogre.RenderQueue"] = {
        kind = "unreachable",
        reason = "SceneManager::getRenderQueue is reached only during rendering",
    },
    ["Ogre.RenderSystem"] = {
        kind = "steps",
        phase = "menu",
        root = "ogre_root",
        steps = {
            { name = "getRenderSystem", call = true },
        },
    },
    ["Ogre.RenderTarget"] = {
        kind = "steps",
        phase = "menu",
        root = "ogre_root",
        steps = {
            { name = "getAutoCreatedWindow", call = true },
        },
    },
    ["Ogre.RenderWindow"] = {
        kind = "steps",
        phase = "menu",
        root = "ogre_root",
        steps = {
            { name = "getAutoCreatedWindow", call = true },
        },
    },
    ["Ogre.Resource"] = {
        kind = "unreachable",
        reason = "needs MaterialManager or another resource manager (tier 2)",
    },
    ["Ogre.ResourcePtr"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.ResourcePtr()
        end,
    },
    ["Ogre.Root"] = {
        kind = "steps",
        phase = "menu",
        root = "ogre_root",
        steps = {},
    },
    ["Ogre.SceneManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return getKingOfRenderThread().render:getSceneManager()
        end,
    },
    ["Ogre.SceneNode"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return getKingOfRenderThread().render:getRootSceneNode()
        end,
    },
    ["Ogre.Skeleton"] = {
        kind = "unreachable",
        reason = "needs an Entity with a skeleton (plan step 3)",
    },
    ["Ogre.SkeletonPtr"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.SkeletonPtr()
        end,
    },
    ["Ogre.Sphere"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.Sphere()
        end,
    },
    ["Ogre.SubEntity"] = {
        kind = "unreachable",
        reason = "needs an Entity (plan step 3)",
    },
    ["Ogre.Texture"] = {
        kind = "unreachable",
        reason = "needs TextureManager (tier 2)",
    },
    ["Ogre.TexturePtr"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.TexturePtr()
        end,
    },
    ["Ogre.TextureUnitState"] = {
        kind = "unreachable",
        reason = "needs Material technique and pass access (tier 3)",
    },
    ["Ogre.Vector2"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.Vector2(1, 2)
        end,
    },
    ["Ogre.Vector3"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.Vector3(1, 2, 3)
        end,
    },
    ["Ogre.Vector4"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.Vector4(1, 2, 3, 4)
        end,
    },
    ["Ogre.Viewport"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return getKingOfRenderThread().render:getViewport()
        end,
    },
}

return M
