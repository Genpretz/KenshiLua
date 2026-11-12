#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class TextureManager
// Source: ogre/OgreTextureManager.h class Ogre::TextureManager
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreTextureManager.h>

struct lua_State;

namespace KenshiLua
{
class TextureManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.TextureManager"; }
    static void registerBinding(lua_State* L);
    static Ogre::TextureManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int create(lua_State* L);
    static int getByName(lua_State* L);
    static int prepare(lua_State* L);
    static int load(lua_State* L);
    static int loadImage(lua_State* L);
    static int createManual(lua_State* L);
    static int setPreferredIntegerBitDepth(lua_State* L);
    static int getPreferredIntegerBitDepth(lua_State* L);
    static int setPreferredFloatBitDepth(lua_State* L);
    static int getPreferredFloatBitDepth(lua_State* L);
    static int setPreferredBitDepths(lua_State* L);
    static int isFormatSupported(lua_State* L);
    static int isEquivalentFormatSupported(lua_State* L);
    static int getNativeFormat(lua_State* L);
    static int isHardwareFilteringSupported(lua_State* L);
    static int setDefaultNumMipmaps(lua_State* L);
    static int getDefaultNumMipmaps(lua_State* L);
    static int getSingleton(lua_State* L);
    static int getSingletonPtr(lua_State* L);
};
} // namespace KenshiLua
