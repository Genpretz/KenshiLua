-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Material: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Material",
    short_name = "Material",
    metatable = "KenshiLua.Ogre.Material",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "clone", static = false },
        { name = "compile", static = false },
        { name = "copyDetailsTo", static = false },
        { name = "getCompilationRequired", static = false },
        { name = "getNumLodLevels", static = false },
        { name = "getNumSupportedTechniques", static = false },
        { name = "getNumTechniques", static = false },
        { name = "getReceiveShadows", static = false },
        { name = "getTransparencyCastsShadows", static = false },
        { name = "getUnsupportedTechniquesExplanation", static = false },
        { name = "isTransparent", static = false },
        { name = "removeAllTechniques", static = false },
        { name = "removeTechnique", static = false },
        { name = "setAmbient", static = false },
        { name = "setCullingMode", static = false },
        { name = "setDepthBias", static = false },
        { name = "setDepthCheckEnabled", static = false },
        { name = "setDepthFunction", static = false },
        { name = "setDepthWriteEnabled", static = false },
        { name = "setDiffuse", static = false },
        { name = "setFog", static = false },
        { name = "setLightingEnabled", static = false },
        { name = "setManualCullingMode", static = false },
        { name = "setPointSize", static = false },
        { name = "setReceiveShadows", static = false },
        { name = "setSceneBlending", static = false },
        { name = "setSelfIllumination", static = false },
        { name = "setSeparateSceneBlending", static = false },
        { name = "setShadingMode", static = false },
        { name = "setShininess", static = false },
        { name = "setSpecular", static = false },
        { name = "setTextureAnisotropy", static = false },
        { name = "setTextureFiltering", static = false },
        { name = "setTransparencyCastsShadows", static = false },
        { name = "touch", static = false },
    },
    properties = {},
    chain = {
        {
            lua_type = "Ogre.Resource",
            metatable = "KenshiLua.Ogre.Resource",
            custom_indexer = false,
            methods = { "calculateSize", "changeGroupOwnership", "escalateLoading", "getCreator", "getGroup", "getHandle", "getLoadingState", "getName", "getOrigin", "getParameter", "getSize", "getStateCount", "isBackgroundLoaded", "isLoaded", "isLoading", "isManuallyLoaded", "isPrepared", "isReloadable", "load", "prepare", "reload", "setBackgroundLoaded", "setManuallyLoaded", "setParameter", "setToLoaded", "touch", "unload" },
            properties = {},
        },
    },
    enums = {},
}

runner.register_game_suite("bindings/Ogre/Material/baseline", function(ctx)
    ctx.test("Ogre.Material.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Material.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Material.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.Material.tostring: names the class", function(t)
        baseline.with_instance(t, class, function(inst)
            baseline.expect_tostring(t, inst, class)
        end)
    end)
end, { exclude_from = { "smoke" } })
