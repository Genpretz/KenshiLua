-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Runtime form of tests/in_game/harness/providers/Ogre.json.
-- Provider chains run in game, where a nil engine object fails the case.
---@diagnostic disable: need-check-nil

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
        kind = "lua",
        phase = "game",
        get = function(_ctx, _providers)
            local skeleton = getPlayerInterface().playerCharacters[1]:getAppearance():getSkeleton() if skeleton:getNumAnimations() == 0 then return nil end return skeleton:getAnimation(0)
        end,
    },
    ["Ogre.AnimationState"] = {
        kind = "lua",
        phase = "game",
        get = function(_ctx, _providers)
            local character = getPlayerInterface().playerCharacters[1] local skeleton = character:getAppearance():getSkeleton() if skeleton:getNumAnimations() == 0 then return nil end return character.animation:getAnimationState(skeleton:getAnimation(0):getName())
        end,
    },
    ["Ogre.AnimationStateSet"] = {
        kind = "lua",
        phase = "game",
        get = function(_ctx, _providers)
            return getPlayerInterface().playerCharacters[1]:getAppearance():getBody():getAllAnimationStates()
        end,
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
        kind = "steps",
        phase = "game",
        root = "player_character",
        steps = {
            { name = "getAppearance", call = true },
            { name = "getBody", call = true },
        },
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
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            local sm = getKingOfRenderThread().render:getSceneManager() if not Ogre.MeshManager.getSingletonPtr():resourceExists('kltest_instancing') then local mo = assert(sm:createManualObject()) mo:begin('BaseWhiteNoLighting', Ogre.RenderOperation.OperationType.OT_TRIANGLE_LIST) mo:position(0, 0, 0) mo:position(1, 0, 0) mo:position(0, 1, 0) mo:triangle(0, 1, 2) mo['end'](mo) mo:convertToMesh('kltest_instancing', 'General') sm:destroyManualObject(mo) end return sm:createInstanceManager('kltest_provider_manager', 'kltest_instancing', 'General', Ogre.InstanceManager.InstancingTechnique.HWInstancingBasic, 4)
        end,
        cleanup = function(_ctx, _providers, instance)
            getKingOfRenderThread().render:getSceneManager():destroyInstanceManager(instance)
        end,
    },
    ["Ogre.InstancedEntity"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            local sm = getKingOfRenderThread().render:getSceneManager() if not Ogre.MeshManager.getSingletonPtr():resourceExists('kltest_instancing') then local mo = assert(sm:createManualObject()) mo:begin('BaseWhiteNoLighting', Ogre.RenderOperation.OperationType.OT_TRIANGLE_LIST) mo:position(0, 0, 0) mo:position(1, 0, 0) mo:position(0, 1, 0) mo:triangle(0, 1, 2) mo['end'](mo) mo:convertToMesh('kltest_instancing', 'General') sm:destroyManualObject(mo) end local manager = sm:createInstanceManager('kltest_provider_entity_manager', 'kltest_instancing', 'General', Ogre.InstanceManager.InstancingTechnique.HWInstancingBasic, 4) return manager:createInstancedEntity('BaseWhiteNoLighting')
        end,
        cleanup = function(_ctx, _providers, _instance)
            getKingOfRenderThread().render:getSceneManager():destroyInstanceManager('kltest_provider_entity_manager')
        end,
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
        kind = "lua",
        phase = "game",
        get = function(_ctx, _providers)
            return getPlayerInterface().playerCharacters[1]:getAppearance():getBody():getSubEntity(0):getMaterial():get()
        end,
    },
    ["Ogre.MaterialManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return Ogre.MaterialManager.getSingletonPtr()
        end,
    },
    ["Ogre.MaterialPtr"] = {
        kind = "lua",
        phase = "game",
        get = function(_ctx, _providers)
            return getPlayerInterface().playerCharacters[1]:getAppearance():getBody():getSubEntity(0):getMaterial()
        end,
    },
    ["Ogre.Math"] = {
        kind = "unreachable",
        reason = "static-only class; its members live on the Ogre.Math class table and the hand-written cases call them",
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
        kind = "lua",
        phase = "game",
        get = function(_ctx, _providers)
            return getPlayerInterface().playerCharacters[1]:getAppearance():getBody():getMesh():get()
        end,
    },
    ["Ogre.MeshManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return Ogre.MeshManager.getSingletonPtr()
        end,
    },
    ["Ogre.MeshPtr"] = {
        kind = "lua",
        phase = "game",
        get = function(_ctx, _providers)
            return getPlayerInterface().playerCharacters[1]:getAppearance():getBody():getMesh()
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
        kind = "lua",
        phase = "game",
        get = function(_ctx, _providers)
            return getPlayerInterface().playerCharacters[1]:getAppearance():getSkeleton():getBone(0)
        end,
    },
    ["Ogre.OldNode"] = {
        kind = "lua",
        phase = "game",
        get = function(_ctx, _providers)
            return getPlayerInterface().playerCharacters[1]:getAppearance():getSkeleton():getBone(0)
        end,
    },
    ["Ogre.OldSkeletonInstance"] = {
        kind = "steps",
        phase = "game",
        root = "player_character",
        steps = {
            { name = "getAppearance", call = true },
            { name = "getSkeleton", call = true },
        },
    },
    ["Ogre.Plane"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.Plane()
        end,
    },
    ["Ogre.PlaneBoundedVolume"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return Ogre.PlaneBoundedVolume()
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
    ["Ogre.RenderTarget_FrameStats"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return Ogre.Root.getSingletonPtr():getAutoCreatedWindow():getStatistics()
        end,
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
        kind = "lua",
        phase = "game",
        get = function(_ctx, _providers)
            return getPlayerInterface().playerCharacters[1]:getAppearance():getBody():getMesh():get()
        end,
    },
    ["Ogre.ResourceGroupManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return Ogre.ResourceGroupManager.getSingletonPtr()
        end,
    },
    ["Ogre.ResourceManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return Ogre.MaterialManager.getSingletonPtr()
        end,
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
        kind = "steps",
        phase = "game",
        root = "player_character",
        steps = {
            { name = "getAppearance", call = true },
            { name = "getSkeleton", call = true },
        },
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
        kind = "lua",
        phase = "game",
        get = function(_ctx, _providers)
            return getPlayerInterface().playerCharacters[1]:getAppearance():getBody():getSubEntity(0)
        end,
    },
    ["Ogre.SubMesh"] = {
        kind = "lua",
        phase = "game",
        get = function(_ctx, _providers)
            return getPlayerInterface().playerCharacters[1]:getAppearance():getBody():getMesh():get():getSubMesh(0)
        end,
    },
    ["Ogre.Texture"] = {
        kind = "unreachable",
        reason = "needs TextureManager (tier 2)",
    },
    ["Ogre.TextureManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return Ogre.TextureManager.getSingletonPtr()
        end,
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
    ["Ogre.Timer"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return Ogre.Root.getSingletonPtr():getTimer()
        end,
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
