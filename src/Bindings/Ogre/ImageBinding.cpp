// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Image
// Source: ogre/OgreImage.h class Ogre::Image
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreImage.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/ImageBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Image* ImageBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Image>(L, idx, ImageBinding::getMetatableName());
}

/*
Skipped methods needing manual binding:
  line 79: Ogre::Image & operator_assign(...) - not in allow list
  line 100: Ogre::Image & flipAroundY(...) - not in allow list
  line 116: Ogre::Image & flipAroundX(...) - not in allow list
  line 164: Ogre::Image & loadDynamicImage(...) - not in allow list
  line 204: Ogre::Image & loadDynamicImage(...) - not in allow list
  line 228: Ogre::Image & loadRawData(...) - not in allow list
  line 252: Ogre::Image & loadRawData(...) - not in allow list
  line 275: Ogre::Image & load(...) - not in allow list
  line 297: Ogre::Image & load(...) - not in allow list
  line 309: Ogre::Image & loadTwoImagesAsRGBA(...) - not in allow list
  line 327: Ogre::Image & loadTwoImagesAsRGBA(...) - not in allow list
  line 339: Ogre::Image & combineTwoImagesAsRGBA(...) - not in allow list
  line 351: void save(...) - not in allow list
  line 357: Ogre::DataStreamPtr encode(...) - not in allow list
  line 365: Ogre::uchar * getData(...) - not in allow list
  line 373: const Ogre::uchar * getData(...) - not in allow list
  line 377: size_t getSize(...) - not in allow list
  line 381: Ogre::uint8 getNumMipmaps(...) - not in allow list
  line 385: bool hasFlag(...) - not in allow list
  line 389: Ogre::uint32 getWidth(...) - not in allow list
  line 393: Ogre::uint32 getHeight(...) - not in allow list
  line 397: Ogre::uint32 getDepth(...) - not in allow list
  line 402: size_t getNumFaces(...) - not in allow list
  line 406: size_t getRowSpan(...) - not in allow list
  line 410: Ogre::PixelFormat getFormat(...) - not in allow list
  line 414: Ogre::uchar getBPP(...) - not in allow list
  line 418: bool getHasAlpha(...) - not in allow list
  line 425: void applyGamma(...) - not in allow list
  line 432: Ogre::ColourValue getColourAt(...) - not in allow list
  line 439: void setColourAt(...) - not in allow list
  line 444: Ogre::PixelBox getPixelBox(...) - not in allow list
  line 447: void freeMemory(...) - not in allow list
  line 465: void scale(...) - not in allow list
  line 468: void resize(...) - not in allow list
  line 471: size_t calculateSize(...) - not in allow list
  line 474: Ogre::String getFileExtFromMagic(...) - not in allow list
*/

// Registration

int ImageBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Image", (void*)getInstance(L, 1));
}

void ImageBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ImageBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { 0, 0 }
    };

    registerClass(
        L,
        ImageBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ImageBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
