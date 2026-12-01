// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class TextureManager
// Source: ogre/OgreTextureManager.h class Ogre::TextureManager
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreTextureManager.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/TextureManagerBinding.h"
#include "Bindings/Ogre/ImageBinding.h"
#include "Bindings/Ogre/ResourceManagerBinding.h"
#include "Bindings/Ogre/TexturePtrBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::TextureManager* TextureManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::TextureManager>(L, idx, TextureManagerBinding::getMetatableName());
}

// Methods

// Ogre::TextureManager::create(const Ogre::String & name, const Ogre::String & group, bool isManual = false, Ogre::ManualResourceLoader * loader = 0, const Ogre::NameValuePairList * createParams = 0) -> Ogre::TexturePtr  [OgreTextureManager.h:70, exported, args 3]
int TextureManagerBinding::create(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String group = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            bool isManual = lua_toboolean(L, 4) != 0;
            Ogre::SharedPtr<Ogre::Texture> result = self->create(name, group, isManual);
            pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Texture> result = self->create(name, group);
        pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::create: %s", error.c_str());
}

// Ogre::TextureManager::getByName(const Ogre::String & name, const Ogre::String & groupName = ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME) -> Ogre::TexturePtr  [OgreTextureManager.h:75, exported]
int TextureManagerBinding::getByName(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::String groupName = luaL_checkstring(L, 3);
            Ogre::SharedPtr<Ogre::Texture> result = self->getByName(name, groupName);
            pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Texture> result = self->getByName(name);
        pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::getByName: %s", error.c_str());
}

// Ogre::TextureManager::prepare(const Ogre::String & name, const Ogre::String & group, Ogre::TextureType texType = TEX_TYPE_2D, int numMipmaps = MIP_DEFAULT, Ogre::Real gamma = 1.0f, bool isAlpha = false, Ogre::PixelFormat desiredFormat = PF_UNKNOWN, bool hwGammaCorrection = false) -> Ogre::TexturePtr  [OgreTextureManager.h:136, exported]
int TextureManagerBinding::prepare(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String group = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            Ogre::TextureType texType = (Ogre::TextureType)luaL_checkinteger(L, 4);
            if (argc >= 4)
            {
                int numMipmaps = (int)luaL_checkinteger(L, 5);
                if (argc >= 5)
                {
                    Ogre::Real gamma = (Ogre::Real)luaL_checknumber(L, 6);
                    if (argc >= 6)
                    {
                        bool isAlpha = lua_toboolean(L, 7) != 0;
                        if (argc >= 7)
                        {
                            Ogre::PixelFormat desiredFormat = (Ogre::PixelFormat)luaL_checkinteger(L, 8);
                            if (argc >= 8)
                            {
                                bool hwGammaCorrection = lua_toboolean(L, 9) != 0;
                                Ogre::SharedPtr<Ogre::Texture> result = self->prepare(name, group, texType, numMipmaps, gamma, isAlpha, desiredFormat, hwGammaCorrection);
                                pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                                return 1;
                            }
                            Ogre::SharedPtr<Ogre::Texture> result = self->prepare(name, group, texType, numMipmaps, gamma, isAlpha, desiredFormat);
                            pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                            return 1;
                        }
                        Ogre::SharedPtr<Ogre::Texture> result = self->prepare(name, group, texType, numMipmaps, gamma, isAlpha);
                        pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                        return 1;
                    }
                    Ogre::SharedPtr<Ogre::Texture> result = self->prepare(name, group, texType, numMipmaps, gamma);
                    pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                    return 1;
                }
                Ogre::SharedPtr<Ogre::Texture> result = self->prepare(name, group, texType, numMipmaps);
                pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                return 1;
            }
            Ogre::SharedPtr<Ogre::Texture> result = self->prepare(name, group, texType);
            pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Texture> result = self->prepare(name, group);
        pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::prepare: %s", error.c_str());
}

// Ogre::TextureManager::load(const Ogre::String & name, const Ogre::String & group, Ogre::TextureType texType = TEX_TYPE_2D, int numMipmaps = MIP_DEFAULT, Ogre::Real gamma = 1.0f, bool isAlpha = false, Ogre::PixelFormat desiredFormat = PF_UNKNOWN, bool hwGammaCorrection = false) -> Ogre::TexturePtr  [OgreTextureManager.h:171, exported]
int TextureManagerBinding::load(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String group = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            Ogre::TextureType texType = (Ogre::TextureType)luaL_checkinteger(L, 4);
            if (argc >= 4)
            {
                int numMipmaps = (int)luaL_checkinteger(L, 5);
                if (argc >= 5)
                {
                    Ogre::Real gamma = (Ogre::Real)luaL_checknumber(L, 6);
                    if (argc >= 6)
                    {
                        bool isAlpha = lua_toboolean(L, 7) != 0;
                        if (argc >= 7)
                        {
                            Ogre::PixelFormat desiredFormat = (Ogre::PixelFormat)luaL_checkinteger(L, 8);
                            if (argc >= 8)
                            {
                                bool hwGammaCorrection = lua_toboolean(L, 9) != 0;
                                Ogre::SharedPtr<Ogre::Texture> result = self->load(name, group, texType, numMipmaps, gamma, isAlpha, desiredFormat, hwGammaCorrection);
                                pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                                return 1;
                            }
                            Ogre::SharedPtr<Ogre::Texture> result = self->load(name, group, texType, numMipmaps, gamma, isAlpha, desiredFormat);
                            pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                            return 1;
                        }
                        Ogre::SharedPtr<Ogre::Texture> result = self->load(name, group, texType, numMipmaps, gamma, isAlpha);
                        pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                        return 1;
                    }
                    Ogre::SharedPtr<Ogre::Texture> result = self->load(name, group, texType, numMipmaps, gamma);
                    pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                    return 1;
                }
                Ogre::SharedPtr<Ogre::Texture> result = self->load(name, group, texType, numMipmaps);
                pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                return 1;
            }
            Ogre::SharedPtr<Ogre::Texture> result = self->load(name, group, texType);
            pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Texture> result = self->load(name, group);
        pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::load: %s", error.c_str());
}

// Ogre::TextureManager::loadImage(const Ogre::String & name, const Ogre::String & group, const Ogre::Image & img, Ogre::TextureType texType = TEX_TYPE_2D, int numMipmaps = MIP_DEFAULT, Ogre::Real gamma = 1.0f, bool isAlpha = false, Ogre::PixelFormat desiredFormat = PF_UNKNOWN, bool hwGammaCorrection = false) -> Ogre::TexturePtr  [OgreTextureManager.h:209, exported]
int TextureManagerBinding::loadImage(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String group = luaL_checkstring(L, 3);
        Ogre::Image* img = checkObject<Ogre::Image>(L, 4, ImageBinding::getMetatableName());
        if (argc >= 4)
        {
            Ogre::TextureType texType = (Ogre::TextureType)luaL_checkinteger(L, 5);
            if (argc >= 5)
            {
                int numMipmaps = (int)luaL_checkinteger(L, 6);
                if (argc >= 6)
                {
                    Ogre::Real gamma = (Ogre::Real)luaL_checknumber(L, 7);
                    if (argc >= 7)
                    {
                        bool isAlpha = lua_toboolean(L, 8) != 0;
                        if (argc >= 8)
                        {
                            Ogre::PixelFormat desiredFormat = (Ogre::PixelFormat)luaL_checkinteger(L, 9);
                            if (argc >= 9)
                            {
                                bool hwGammaCorrection = lua_toboolean(L, 10) != 0;
                                Ogre::SharedPtr<Ogre::Texture> result = self->loadImage(name, group, *img, texType, numMipmaps, gamma, isAlpha, desiredFormat, hwGammaCorrection);
                                pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                                return 1;
                            }
                            Ogre::SharedPtr<Ogre::Texture> result = self->loadImage(name, group, *img, texType, numMipmaps, gamma, isAlpha, desiredFormat);
                            pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                            return 1;
                        }
                        Ogre::SharedPtr<Ogre::Texture> result = self->loadImage(name, group, *img, texType, numMipmaps, gamma, isAlpha);
                        pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                        return 1;
                    }
                    Ogre::SharedPtr<Ogre::Texture> result = self->loadImage(name, group, *img, texType, numMipmaps, gamma);
                    pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                    return 1;
                }
                Ogre::SharedPtr<Ogre::Texture> result = self->loadImage(name, group, *img, texType, numMipmaps);
                pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
                return 1;
            }
            Ogre::SharedPtr<Ogre::Texture> result = self->loadImage(name, group, *img, texType);
            pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Texture> result = self->loadImage(name, group, *img);
        pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::loadImage: %s", error.c_str());
}

// Ogre::TextureManager::createManual(const Ogre::String & name, const Ogre::String & group, Ogre::TextureType texType, Ogre::uint width, Ogre::uint height, int numMipmaps, Ogre::PixelFormat format, int usage = TU_DEFAULT, Ogre::ManualResourceLoader * loader = 0, bool hwGammaCorrection = false, Ogre::uint fsaa = 0, const Ogre::String & fsaaHint = BLANKSTRING, bool explicitResolve = false) -> Ogre::TexturePtr  [OgreTextureManager.h:355, inline, args 8]
static int TextureManager_createManual_0(lua_State* L, Ogre::TextureManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String group = luaL_checkstring(L, 3);
        Ogre::TextureType texType = (Ogre::TextureType)luaL_checkinteger(L, 4);
        Ogre::uint width = (Ogre::uint)luaL_checkinteger(L, 5);
        Ogre::uint height = (Ogre::uint)luaL_checkinteger(L, 6);
        int numMipmaps = (int)luaL_checkinteger(L, 7);
        Ogre::PixelFormat format = (Ogre::PixelFormat)luaL_checkinteger(L, 8);
        Ogre::SharedPtr<Ogre::Texture> result = self->createManual(name, group, texType, width, height, numMipmaps, format);
        pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::createManual: %s", error.c_str());
}

// Ogre::TextureManager::createManual(const Ogre::String & name, const Ogre::String & group, Ogre::TextureType texType, Ogre::uint width, Ogre::uint height, Ogre::uint depth, int numMipmaps, Ogre::PixelFormat format, int usage = TU_DEFAULT, Ogre::ManualResourceLoader * loader = 0, bool hwGammaCorrection = false, Ogre::uint fsaa = 0, const Ogre::String & fsaaHint = BLANKSTRING, bool explicitResolve = false) -> Ogre::TexturePtr  [OgreTextureManager.h:302, exported, args 9]
static int TextureManager_createManual_1(lua_State* L, Ogre::TextureManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String group = luaL_checkstring(L, 3);
        Ogre::TextureType texType = (Ogre::TextureType)luaL_checkinteger(L, 4);
        Ogre::uint width = (Ogre::uint)luaL_checkinteger(L, 5);
        Ogre::uint height = (Ogre::uint)luaL_checkinteger(L, 6);
        Ogre::uint depth = (Ogre::uint)luaL_checkinteger(L, 7);
        int numMipmaps = (int)luaL_checkinteger(L, 8);
        Ogre::PixelFormat format = (Ogre::PixelFormat)luaL_checkinteger(L, 9);
        int usage = (int)luaL_checkinteger(L, 10);
        Ogre::SharedPtr<Ogre::Texture> result = self->createManual(name, group, texType, width, height, depth, numMipmaps, format, usage);
        pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::createManual: %s", error.c_str());
}

// Overloads: createManual(string name, string group, TextureType texType, integer width, integer height, integer numMipmaps, PixelFormat format, [integer usage]) and createManual(string name, string group, TextureType texType, integer width, integer height, integer depth, integer numMipmaps, PixelFormat format, [integer usage]).
int TextureManagerBinding::createManual(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 7 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TNUMBER && lua_type(L, 8) == LUA_TNUMBER) return TextureManager_createManual_0(L, self, argc);
    if (argc == 9 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TNUMBER && lua_type(L, 8) == LUA_TNUMBER && lua_type(L, 9) == LUA_TNUMBER && lua_type(L, 10) == LUA_TNUMBER) return TextureManager_createManual_1(L, self, argc);
    return luaL_error(L, "Ogre::TextureManager::createManual: no matching overload; expected createManual(string name, string group, TextureType texType, integer width, integer height, integer numMipmaps, PixelFormat format, [integer usage]) or createManual(string name, string group, TextureType texType, integer width, integer height, integer depth, integer numMipmaps, PixelFormat format, [integer usage])");
}

// Ogre::TextureManager::setPreferredIntegerBitDepth(Ogre::ushort bits, bool reloadTextures = true) -> void  [OgreTextureManager.h:372, exported]
int TextureManagerBinding::setPreferredIntegerBitDepth(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::ushort bits = (Ogre::ushort)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            bool reloadTextures = lua_toboolean(L, 3) != 0;
            self->setPreferredIntegerBitDepth(bits, reloadTextures);
            return 0;
        }
        self->setPreferredIntegerBitDepth(bits);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::setPreferredIntegerBitDepth: %s", error.c_str());
}

// Ogre::TextureManager::getPreferredIntegerBitDepth() const -> Ogre::ushort  [OgreTextureManager.h:376, exported]
int TextureManagerBinding::getPreferredIntegerBitDepth(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ushort result = self->getPreferredIntegerBitDepth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::getPreferredIntegerBitDepth: %s", error.c_str());
}

// Ogre::TextureManager::setPreferredFloatBitDepth(Ogre::ushort bits, bool reloadTextures = true) -> void  [OgreTextureManager.h:385, exported]
int TextureManagerBinding::setPreferredFloatBitDepth(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::ushort bits = (Ogre::ushort)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            bool reloadTextures = lua_toboolean(L, 3) != 0;
            self->setPreferredFloatBitDepth(bits, reloadTextures);
            return 0;
        }
        self->setPreferredFloatBitDepth(bits);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::setPreferredFloatBitDepth: %s", error.c_str());
}

// Ogre::TextureManager::getPreferredFloatBitDepth() const -> Ogre::ushort  [OgreTextureManager.h:389, exported]
int TextureManagerBinding::getPreferredFloatBitDepth(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ushort result = self->getPreferredFloatBitDepth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::getPreferredFloatBitDepth: %s", error.c_str());
}

// Ogre::TextureManager::setPreferredBitDepths(Ogre::ushort integerBits, Ogre::ushort floatBits, bool reloadTextures = true) -> void  [OgreTextureManager.h:401, exported]
int TextureManagerBinding::setPreferredBitDepths(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::ushort integerBits = (Ogre::ushort)luaL_checkinteger(L, 2);
        Ogre::ushort floatBits = (Ogre::ushort)luaL_checkinteger(L, 3);
        if (argc >= 3)
        {
            bool reloadTextures = lua_toboolean(L, 4) != 0;
            self->setPreferredBitDepths(integerBits, floatBits, reloadTextures);
            return 0;
        }
        self->setPreferredBitDepths(integerBits, floatBits);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::setPreferredBitDepths: %s", error.c_str());
}

// Ogre::TextureManager::isFormatSupported(Ogre::TextureType ttype, Ogre::PixelFormat format, int usage) -> bool  [OgreTextureManager.h:419, exported]
int TextureManagerBinding::isFormatSupported(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::TextureType ttype = (Ogre::TextureType)luaL_checkinteger(L, 2);
        Ogre::PixelFormat format = (Ogre::PixelFormat)luaL_checkinteger(L, 3);
        int usage = (int)luaL_checkinteger(L, 4);
        bool result = self->isFormatSupported(ttype, format, usage);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::isFormatSupported: %s", error.c_str());
}

// Ogre::TextureManager::isEquivalentFormatSupported(Ogre::TextureType ttype, Ogre::PixelFormat format, int usage) -> bool  [OgreTextureManager.h:424, exported]
int TextureManagerBinding::isEquivalentFormatSupported(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::TextureType ttype = (Ogre::TextureType)luaL_checkinteger(L, 2);
        Ogre::PixelFormat format = (Ogre::PixelFormat)luaL_checkinteger(L, 3);
        int usage = (int)luaL_checkinteger(L, 4);
        bool result = self->isEquivalentFormatSupported(ttype, format, usage);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::isEquivalentFormatSupported: %s", error.c_str());
}

// Ogre::TextureManager::getNativeFormat(Ogre::TextureType ttype, Ogre::PixelFormat format, int usage) -> Ogre::PixelFormat  [OgreTextureManager.h:429, virtual]
int TextureManagerBinding::getNativeFormat(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::TextureType ttype = (Ogre::TextureType)luaL_checkinteger(L, 2);
        Ogre::PixelFormat format = (Ogre::PixelFormat)luaL_checkinteger(L, 3);
        int usage = (int)luaL_checkinteger(L, 4);
        Ogre::PixelFormat result = self->getNativeFormat(ttype, format, usage);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::getNativeFormat: %s", error.c_str());
}

// Ogre::TextureManager::isHardwareFilteringSupported(Ogre::TextureType ttype, Ogre::PixelFormat format, int usage, bool preciseFormatOnly = false) -> bool  [OgreTextureManager.h:470, virtual]
int TextureManagerBinding::isHardwareFilteringSupported(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::TextureType ttype = (Ogre::TextureType)luaL_checkinteger(L, 2);
        Ogre::PixelFormat format = (Ogre::PixelFormat)luaL_checkinteger(L, 3);
        int usage = (int)luaL_checkinteger(L, 4);
        if (argc >= 4)
        {
            bool preciseFormatOnly = lua_toboolean(L, 5) != 0;
            bool result = self->isHardwareFilteringSupported(ttype, format, usage, preciseFormatOnly);
            lua_pushboolean(L, result ? 1 : 0);
            return 1;
        }
        bool result = self->isHardwareFilteringSupported(ttype, format, usage);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::isHardwareFilteringSupported: %s", error.c_str());
}

// Ogre::TextureManager::setDefaultNumMipmaps(size_t num) -> void  [OgreTextureManager.h:481, exported]
int TextureManagerBinding::setDefaultNumMipmaps(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t num = (size_t)luaL_checkinteger(L, 2);
        self->setDefaultNumMipmaps(num);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::setDefaultNumMipmaps: %s", error.c_str());
}

// Ogre::TextureManager::getDefaultNumMipmaps() -> size_t  [OgreTextureManager.h:485, inline]
int TextureManagerBinding::getDefaultNumMipmaps(lua_State* L)
{
    Ogre::TextureManager* self = TextureManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getDefaultNumMipmaps();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::getDefaultNumMipmaps: %s", error.c_str());
}

// Statics and constructors

// Ogre::TextureManager::getSingleton() -> Ogre::TextureManager &  [OgreTextureManager.h:505, exported]
int TextureManagerBinding::getSingleton(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::TextureManager& result = Ogre::TextureManager::getSingleton();
        pushObject<Ogre::TextureManager>(L, &result, TextureManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::getSingleton: %s", error.c_str());
}

// Ogre::TextureManager::getSingletonPtr() -> Ogre::TextureManager *  [OgreTextureManager.h:521, exported]
int TextureManagerBinding::getSingletonPtr(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::TextureManager* result = Ogre::TextureManager::getSingletonPtr();
        pushObject<Ogre::TextureManager>(L, result, TextureManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::TextureManager::getSingletonPtr: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 102: Ogre::ResourceManager::ResourceCreateOrRetrieveResult createOrRetrieve(...) - unsupported return type (Ogre::ResourceManager::ResourceCreateOrRetrieveResult)
  line 248: Ogre::TexturePtr loadRawData(...) - unsupported arg type (Ogre::DataStreamPtr)
  line 70: Ogre::TexturePtr create(...) - returns unbound Ogre type Ogre::ManualResourceLoader (tier 3)
  line 302: Ogre::TexturePtr createManual(...) - returns unbound Ogre type Ogre::ManualResourceLoader (tier 3)
  line 302: Ogre::TexturePtr createManual(...) - ambiguous overload: createManual(string name, string group, TextureType texType, integer width, integer height, integer depth, integer numMipmaps, PixelFormat format) vs createManual(string name, string group, TextureType texType, integer width, integer height, integer numMipmaps, PixelFormat format, integer usage)
  line 355: Ogre::TexturePtr createManual(...) - returns unbound Ogre type Ogre::ManualResourceLoader (tier 3)
  line 355: Ogre::TexturePtr createManual(...) - ambiguous overload: createManual(string name, string group, TextureType texType, integer width, integer height, integer depth, integer numMipmaps, PixelFormat format) vs createManual(string name, string group, TextureType texType, integer width, integer height, integer numMipmaps, PixelFormat format, integer usage)
*/

// Registration

int TextureManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.TextureManager", (void*)getInstance(L, 1));
}

void TextureManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", TextureManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "create", TextureManagerBinding::create },
        { "getByName", TextureManagerBinding::getByName },
        { "prepare", TextureManagerBinding::prepare },
        { "load", TextureManagerBinding::load },
        { "loadImage", TextureManagerBinding::loadImage },
        { "createManual", TextureManagerBinding::createManual },
        { "setPreferredIntegerBitDepth", TextureManagerBinding::setPreferredIntegerBitDepth },
        { "getPreferredIntegerBitDepth", TextureManagerBinding::getPreferredIntegerBitDepth },
        { "setPreferredFloatBitDepth", TextureManagerBinding::setPreferredFloatBitDepth },
        { "getPreferredFloatBitDepth", TextureManagerBinding::getPreferredFloatBitDepth },
        { "setPreferredBitDepths", TextureManagerBinding::setPreferredBitDepths },
        { "isFormatSupported", TextureManagerBinding::isFormatSupported },
        { "isEquivalentFormatSupported", TextureManagerBinding::isEquivalentFormatSupported },
        { "getNativeFormat", TextureManagerBinding::getNativeFormat },
        { "isHardwareFilteringSupported", TextureManagerBinding::isHardwareFilteringSupported },
        { "setDefaultNumMipmaps", TextureManagerBinding::setDefaultNumMipmaps },
        { "getDefaultNumMipmaps", TextureManagerBinding::getDefaultNumMipmaps },
        { 0, 0 }
    };

    registerClass(
        L,
        TextureManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, TextureManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.TextureManager -> Ogre.ResourceManager) is wired in Register.cpp
    // setMetatableParent(L, TextureManagerBinding::getMetatableName(), ResourceManagerBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.TextureManager");
    registerStaticMethod(L, "getSingleton", TextureManagerBinding::getSingleton);
    registerStaticMethod(L, "getSingletonPtr", TextureManagerBinding::getSingletonPtr);
    lua_pop(L, 1);
}

} // namespace KenshiLua
