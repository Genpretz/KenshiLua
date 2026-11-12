-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library Ogre
-- Read-only baseline for Ogre.Texture: inventory luals/generated/binding_inventory.json, provider map tests/in_game/harness/providers/Ogre.json.

local runner = require("kltest.runner")
local baseline = require("kltest.baseline")

local class = {
    lua_type = "Ogre.Texture",
    short_name = "Texture",
    metatable = "KenshiLua.Ogre.Texture",
    class_table = nil,
    custom_indexer = false,
    methods = {
        { name = "convertToImage", static = false },
        { name = "copyToTexture", static = false },
        { name = "createInternalResources", static = false },
        { name = "createShaderAccessPoint", static = false },
        { name = "freeInternalResources", static = false },
        { name = "getDepth", static = false },
        { name = "getDesiredFloatBitDepth", static = false },
        { name = "getDesiredFormat", static = false },
        { name = "getDesiredIntegerBitDepth", static = false },
        { name = "getFSAA", static = false },
        { name = "getFSAAHint", static = false },
        { name = "getFormat", static = false },
        { name = "getGamma", static = false },
        { name = "getHeight", static = false },
        { name = "getMipmapsHardwareGenerated", static = false },
        { name = "getNumFaces", static = false },
        { name = "getNumMipmaps", static = false },
        { name = "getSrcDepth", static = false },
        { name = "getSrcFormat", static = false },
        { name = "getSrcHeight", static = false },
        { name = "getSrcWidth", static = false },
        { name = "getTextureType", static = false },
        { name = "getTreatLuminanceAsAlpha", static = false },
        { name = "getUsage", static = false },
        { name = "getWidth", static = false },
        { name = "hasAlpha", static = false },
        { name = "isHardwareGammaEnabled", static = false },
        { name = "loadImage", static = false },
        { name = "setDepth", static = false },
        { name = "setDesiredBitDepths", static = false },
        { name = "setDesiredFloatBitDepth", static = false },
        { name = "setDesiredIntegerBitDepth", static = false },
        { name = "setFSAA", static = false },
        { name = "setFormat", static = false },
        { name = "setGamma", static = false },
        { name = "setHardwareGammaEnabled", static = false },
        { name = "setHeight", static = false },
        { name = "setNumMipmaps", static = false },
        { name = "setTextureType", static = false },
        { name = "setTreatLuminanceAsAlpha", static = false },
        { name = "setUsage", static = false },
        { name = "setWidth", static = false },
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

runner.register_menu_suite("bindings/Ogre/Texture/baseline", function(ctx)
    ctx.test("Ogre.Texture.metatable: registered with __name", function(t)
        baseline.expect_metatable(t, class)
    end)

    ctx.test("Ogre.Texture.methods: every bound member resolves", function(t)
        baseline.expect_methods(t, class)
    end)

    ctx.test("Ogre.Texture.inherited: parent chain resolves inherited members", function(t)
        baseline.expect_inherited(t, class)
    end)

    ctx.test("Ogre.Texture.tostring: names the class", function(t)
        t.skip("unreachable: needs TextureManager (tier 2)")
    end)
end, { exclude_from = { "smoke" } })
