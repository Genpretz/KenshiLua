// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Texture
// Source: ogre/OgreTexture.h class Ogre::Texture
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreTexture.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/TextureBinding.h"
#include "Bindings/Ogre/ImageBinding.h"
#include "Bindings/Ogre/ResourceBinding.h"
#include "Bindings/Ogre/TexturePtrBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Texture* TextureBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Texture>(L, idx, TextureBinding::getMetatableName());
}

// Methods

// Ogre::Texture::setTextureType(Ogre::TextureType ttype) -> void  [OgreTexture.h:122, inline]
int TextureBinding::setTextureType(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::TextureType ttype = (Ogre::TextureType)luaL_checkinteger(L, 2);
        self->setTextureType(ttype);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::setTextureType: %s", error.c_str());
}

// Ogre::Texture::getTextureType() const -> Ogre::TextureType  [OgreTexture.h:126, inline]
int TextureBinding::getTextureType(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::TextureType result = self->getTextureType();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getTextureType: %s", error.c_str());
}

// Ogre::Texture::getNumMipmaps() const -> Ogre::uint8  [OgreTexture.h:130, inline]
int TextureBinding::getNumMipmaps(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint8 result = self->getNumMipmaps();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getNumMipmaps: %s", error.c_str());
}

// Ogre::Texture::setNumMipmaps(Ogre::uint8 num) -> void  [OgreTexture.h:136, inline]
int TextureBinding::setNumMipmaps(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint8 num = (Ogre::uint8)luaL_checkinteger(L, 2);
        self->setNumMipmaps(num);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::setNumMipmaps: %s", error.c_str());
}

// Ogre::Texture::getMipmapsHardwareGenerated() const -> bool  [OgreTexture.h:142, inline]
int TextureBinding::getMipmapsHardwareGenerated(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getMipmapsHardwareGenerated();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getMipmapsHardwareGenerated: %s", error.c_str());
}

// Ogre::Texture::getGamma() const -> float  [OgreTexture.h:146, inline]
int TextureBinding::getGamma(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float result = self->getGamma();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getGamma: %s", error.c_str());
}

// Ogre::Texture::setGamma(float g) -> void  [OgreTexture.h:156, inline]
int TextureBinding::setGamma(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float g = (float)luaL_checknumber(L, 2);
        self->setGamma(g);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::setGamma: %s", error.c_str());
}

// Ogre::Texture::setHardwareGammaEnabled(bool enabled) -> void  [OgreTexture.h:176, inline]
int TextureBinding::setHardwareGammaEnabled(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        self->setHardwareGammaEnabled(enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::setHardwareGammaEnabled: %s", error.c_str());
}

// Ogre::Texture::isHardwareGammaEnabled() const -> bool  [OgreTexture.h:181, inline]
int TextureBinding::isHardwareGammaEnabled(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isHardwareGammaEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::isHardwareGammaEnabled: %s", error.c_str());
}

// Ogre::Texture::setFSAA(Ogre::uint fsaa, const Ogre::String & fsaaHint, bool explicitResolve) -> void  [OgreTexture.h:191, inline]
int TextureBinding::setFSAA(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint fsaa = (Ogre::uint)luaL_checkinteger(L, 2);
        Ogre::String fsaaHint = luaL_checkstring(L, 3);
        bool explicitResolve = lua_toboolean(L, 4) != 0;
        self->setFSAA(fsaa, fsaaHint, explicitResolve);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::setFSAA: %s", error.c_str());
}

// Ogre::Texture::getFSAA() const -> Ogre::uint  [OgreTexture.h:197, inline]
int TextureBinding::getFSAA(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint result = self->getFSAA();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getFSAA: %s", error.c_str());
}

// Ogre::Texture::getFSAAHint() const -> const Ogre::String &  [OgreTexture.h:201, inline]
int TextureBinding::getFSAAHint(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getFSAAHint();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getFSAAHint: %s", error.c_str());
}

// Ogre::Texture::getHeight() const -> Ogre::uint32  [OgreTexture.h:205, inline]
int TextureBinding::getHeight(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getHeight();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getHeight: %s", error.c_str());
}

// Ogre::Texture::getWidth() const -> Ogre::uint32  [OgreTexture.h:209, inline]
int TextureBinding::getWidth(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getWidth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getWidth: %s", error.c_str());
}

// Ogre::Texture::getDepth() const -> Ogre::uint32  [OgreTexture.h:213, inline]
int TextureBinding::getDepth(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getDepth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getDepth: %s", error.c_str());
}

// Ogre::Texture::getSrcHeight() const -> Ogre::uint32  [OgreTexture.h:217, inline]
int TextureBinding::getSrcHeight(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getSrcHeight();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getSrcHeight: %s", error.c_str());
}

// Ogre::Texture::getSrcWidth() const -> Ogre::uint32  [OgreTexture.h:221, inline]
int TextureBinding::getSrcWidth(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getSrcWidth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getSrcWidth: %s", error.c_str());
}

// Ogre::Texture::getSrcDepth() const -> Ogre::uint32  [OgreTexture.h:225, inline]
int TextureBinding::getSrcDepth(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getSrcDepth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getSrcDepth: %s", error.c_str());
}

// Ogre::Texture::setHeight(Ogre::uint32 h) -> void  [OgreTexture.h:229, inline]
int TextureBinding::setHeight(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 h = (Ogre::uint32)luaL_checkinteger(L, 2);
        self->setHeight(h);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::setHeight: %s", error.c_str());
}

// Ogre::Texture::setWidth(Ogre::uint32 w) -> void  [OgreTexture.h:233, inline]
int TextureBinding::setWidth(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 w = (Ogre::uint32)luaL_checkinteger(L, 2);
        self->setWidth(w);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::setWidth: %s", error.c_str());
}

// Ogre::Texture::setDepth(Ogre::uint32 d) -> void  [OgreTexture.h:238, inline]
int TextureBinding::setDepth(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 d = (Ogre::uint32)luaL_checkinteger(L, 2);
        self->setDepth(d);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::setDepth: %s", error.c_str());
}

// Ogre::Texture::getUsage() const -> int  [OgreTexture.h:242, inline]
int TextureBinding::getUsage(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getUsage();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getUsage: %s", error.c_str());
}

// Ogre::Texture::setUsage(int u) -> void  [OgreTexture.h:254, inline]
int TextureBinding::setUsage(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int u = (int)luaL_checkinteger(L, 2);
        self->setUsage(u);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::setUsage: %s", error.c_str());
}

// Ogre::Texture::createInternalResources() -> void  [OgreTexture.h:267, exported]
int TextureBinding::createInternalResources(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->createInternalResources();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::createInternalResources: %s", error.c_str());
}

// Ogre::Texture::freeInternalResources() -> void  [OgreTexture.h:271, exported]
int TextureBinding::freeInternalResources(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->freeInternalResources();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::freeInternalResources: %s", error.c_str());
}

// Ogre::Texture::copyToTexture(Ogre::TexturePtr & target) -> void  [OgreTexture.h:275, exported]
int TextureBinding::copyToTexture(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Texture>* target = checkObject<Ogre::SharedPtr<Ogre::Texture> >(L, 2, TexturePtrBinding::getMetatableName());
        self->copyToTexture(*target);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::copyToTexture: %s", error.c_str());
}

// Ogre::Texture::loadImage(const Ogre::Image & img) -> void  [OgreTexture.h:283, exported]
int TextureBinding::loadImage(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Image* img = checkObject<Ogre::Image>(L, 2, ImageBinding::getMetatableName());
        self->loadImage(*img);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::loadImage: %s", error.c_str());
}

// Ogre::Texture::getFormat() const -> Ogre::PixelFormat  [OgreTexture.h:306, inline]
int TextureBinding::getFormat(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::PixelFormat result = self->getFormat();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getFormat: %s", error.c_str());
}

// Ogre::Texture::getDesiredFormat() const -> Ogre::PixelFormat  [OgreTexture.h:312, inline]
int TextureBinding::getDesiredFormat(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::PixelFormat result = self->getDesiredFormat();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getDesiredFormat: %s", error.c_str());
}

// Ogre::Texture::getSrcFormat() const -> Ogre::PixelFormat  [OgreTexture.h:320, inline]
int TextureBinding::getSrcFormat(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::PixelFormat result = self->getSrcFormat();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getSrcFormat: %s", error.c_str());
}

// Ogre::Texture::setFormat(Ogre::PixelFormat pf) -> void  [OgreTexture.h:326, exported]
int TextureBinding::setFormat(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::PixelFormat pf = (Ogre::PixelFormat)luaL_checkinteger(L, 2);
        self->setFormat(pf);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::setFormat: %s", error.c_str());
}

// Ogre::Texture::hasAlpha() const -> bool  [OgreTexture.h:329, exported]
int TextureBinding::hasAlpha(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasAlpha();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::hasAlpha: %s", error.c_str());
}

// Ogre::Texture::setDesiredIntegerBitDepth(Ogre::ushort bits) -> void  [OgreTexture.h:336, exported]
int TextureBinding::setDesiredIntegerBitDepth(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ushort bits = (Ogre::ushort)luaL_checkinteger(L, 2);
        self->setDesiredIntegerBitDepth(bits);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::setDesiredIntegerBitDepth: %s", error.c_str());
}

// Ogre::Texture::getDesiredIntegerBitDepth() const -> Ogre::ushort  [OgreTexture.h:340, exported]
int TextureBinding::getDesiredIntegerBitDepth(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ushort result = self->getDesiredIntegerBitDepth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getDesiredIntegerBitDepth: %s", error.c_str());
}

// Ogre::Texture::setDesiredFloatBitDepth(Ogre::ushort bits) -> void  [OgreTexture.h:347, exported]
int TextureBinding::setDesiredFloatBitDepth(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ushort bits = (Ogre::ushort)luaL_checkinteger(L, 2);
        self->setDesiredFloatBitDepth(bits);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::setDesiredFloatBitDepth: %s", error.c_str());
}

// Ogre::Texture::getDesiredFloatBitDepth() const -> Ogre::ushort  [OgreTexture.h:351, exported]
int TextureBinding::getDesiredFloatBitDepth(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ushort result = self->getDesiredFloatBitDepth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getDesiredFloatBitDepth: %s", error.c_str());
}

// Ogre::Texture::setDesiredBitDepths(Ogre::ushort integerBits, Ogre::ushort floatBits) -> void  [OgreTexture.h:355, exported]
int TextureBinding::setDesiredBitDepths(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ushort integerBits = (Ogre::ushort)luaL_checkinteger(L, 2);
        Ogre::ushort floatBits = (Ogre::ushort)luaL_checkinteger(L, 3);
        self->setDesiredBitDepths(integerBits, floatBits);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::setDesiredBitDepths: %s", error.c_str());
}

// Ogre::Texture::setTreatLuminanceAsAlpha(bool asAlpha) -> void  [OgreTexture.h:359, exported]
int TextureBinding::setTreatLuminanceAsAlpha(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool asAlpha = lua_toboolean(L, 2) != 0;
        self->setTreatLuminanceAsAlpha(asAlpha);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::setTreatLuminanceAsAlpha: %s", error.c_str());
}

// Ogre::Texture::getTreatLuminanceAsAlpha() const -> bool  [OgreTexture.h:363, exported]
int TextureBinding::getTreatLuminanceAsAlpha(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getTreatLuminanceAsAlpha();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getTreatLuminanceAsAlpha: %s", error.c_str());
}

// Ogre::Texture::getNumFaces() const -> size_t  [OgreTexture.h:368, exported]
int TextureBinding::getNumFaces(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getNumFaces();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::getNumFaces: %s", error.c_str());
}

// Ogre::Texture::convertToImage(Ogre::Image & destImage, bool includeMipMaps = false) -> void  [OgreTexture.h:389, exported]
int TextureBinding::convertToImage(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::Image* destImage = checkObject<Ogre::Image>(L, 2, ImageBinding::getMetatableName());
        if (argc >= 2)
        {
            bool includeMipMaps = lua_toboolean(L, 3) != 0;
            self->convertToImage(*destImage, includeMipMaps);
            return 0;
        }
        self->convertToImage(*destImage);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::convertToImage: %s", error.c_str());
}

// Ogre::Texture::createShaderAccessPoint(Ogre::uint bindPoint, Ogre::TextureAccess access = TA_READ_WRITE, int mipmapLevel = 0, int textureArrayIndex = 0, Ogre::PixelFormat * format = NULL) -> void  [OgreTexture.h:406, inline, args 4]
int TextureBinding::createShaderAccessPoint(lua_State* L)
{
    Ogre::Texture* self = TextureBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::uint bindPoint = (Ogre::uint)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            Ogre::TextureAccess access = (Ogre::TextureAccess)luaL_checkinteger(L, 3);
            if (argc >= 3)
            {
                int mipmapLevel = (int)luaL_checkinteger(L, 4);
                if (argc >= 4)
                {
                    int textureArrayIndex = (int)luaL_checkinteger(L, 5);
                    self->createShaderAccessPoint(bindPoint, access, mipmapLevel, textureArrayIndex);
                    return 0;
                }
                self->createShaderAccessPoint(bindPoint, access, mipmapLevel);
                return 0;
            }
            self->createShaderAccessPoint(bindPoint, access);
            return 0;
        }
        self->createShaderAccessPoint(bindPoint);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Texture::createShaderAccessPoint: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 295: void loadRawData(...) - unsupported arg type (Ogre::DataStreamPtr)
  line 303: void _loadImages(...) - internal API (underscore prefix)
  line 382: Ogre::HardwarePixelBufferSharedPtr getBuffer(...) - returns unbound Ogre type Ogre::HardwarePixelBufferSharedPtr (tier 3)
  line 396: void getCustomAttribute(...) - raw pointer argument or return
  line 406: void createShaderAccessPoint(...) - pointer not confirmed as one value (Ogre::PixelFormat * format)
*/

// Registration

int TextureBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Texture", (void*)getInstance(L, 1));
}

void TextureBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", TextureBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setTextureType", TextureBinding::setTextureType },
        { "getTextureType", TextureBinding::getTextureType },
        { "getNumMipmaps", TextureBinding::getNumMipmaps },
        { "setNumMipmaps", TextureBinding::setNumMipmaps },
        { "getMipmapsHardwareGenerated", TextureBinding::getMipmapsHardwareGenerated },
        { "getGamma", TextureBinding::getGamma },
        { "setGamma", TextureBinding::setGamma },
        { "setHardwareGammaEnabled", TextureBinding::setHardwareGammaEnabled },
        { "isHardwareGammaEnabled", TextureBinding::isHardwareGammaEnabled },
        { "setFSAA", TextureBinding::setFSAA },
        { "getFSAA", TextureBinding::getFSAA },
        { "getFSAAHint", TextureBinding::getFSAAHint },
        { "getHeight", TextureBinding::getHeight },
        { "getWidth", TextureBinding::getWidth },
        { "getDepth", TextureBinding::getDepth },
        { "getSrcHeight", TextureBinding::getSrcHeight },
        { "getSrcWidth", TextureBinding::getSrcWidth },
        { "getSrcDepth", TextureBinding::getSrcDepth },
        { "setHeight", TextureBinding::setHeight },
        { "setWidth", TextureBinding::setWidth },
        { "setDepth", TextureBinding::setDepth },
        { "getUsage", TextureBinding::getUsage },
        { "setUsage", TextureBinding::setUsage },
        { "createInternalResources", TextureBinding::createInternalResources },
        { "freeInternalResources", TextureBinding::freeInternalResources },
        { "copyToTexture", TextureBinding::copyToTexture },
        { "loadImage", TextureBinding::loadImage },
        { "getFormat", TextureBinding::getFormat },
        { "getDesiredFormat", TextureBinding::getDesiredFormat },
        { "getSrcFormat", TextureBinding::getSrcFormat },
        { "setFormat", TextureBinding::setFormat },
        { "hasAlpha", TextureBinding::hasAlpha },
        { "setDesiredIntegerBitDepth", TextureBinding::setDesiredIntegerBitDepth },
        { "getDesiredIntegerBitDepth", TextureBinding::getDesiredIntegerBitDepth },
        { "setDesiredFloatBitDepth", TextureBinding::setDesiredFloatBitDepth },
        { "getDesiredFloatBitDepth", TextureBinding::getDesiredFloatBitDepth },
        { "setDesiredBitDepths", TextureBinding::setDesiredBitDepths },
        { "setTreatLuminanceAsAlpha", TextureBinding::setTreatLuminanceAsAlpha },
        { "getTreatLuminanceAsAlpha", TextureBinding::getTreatLuminanceAsAlpha },
        { "getNumFaces", TextureBinding::getNumFaces },
        { "convertToImage", TextureBinding::convertToImage },
        { "createShaderAccessPoint", TextureBinding::createShaderAccessPoint },
        { 0, 0 }
    };

    registerClass(
        L,
        TextureBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, TextureBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.Texture -> Ogre.Resource) is wired in Register.cpp
    // setMetatableParent(L, TextureBinding::getMetatableName(), ResourceBinding::getMetatableName());
    lua_pop(L, 1);
}

} // namespace KenshiLua
