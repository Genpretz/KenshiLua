#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class MaterialManager
// Source: ogre/OgreMaterialManager.h class Ogre::MaterialManager
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMaterialManager.h>

struct lua_State;

namespace KenshiLua
{
class MaterialManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.MaterialManager"; }
    static void registerBinding(lua_State* L);
    static Ogre::MaterialManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int create(lua_State* L);
    static int getByName(lua_State* L);
    static int initialise(lua_State* L);
    static int setDefaultTextureFiltering(lua_State* L);
    static int getDefaultTextureFiltering(lua_State* L);
    static int setDefaultAnisotropy(lua_State* L);
    static int getDefaultAnisotropy(lua_State* L);
    static int getDefaultSettings(lua_State* L);
    static int getActiveScheme(lua_State* L);
    static int setActiveScheme(lua_State* L);
    static int getSingleton(lua_State* L);
    static int getSingletonPtr(lua_State* L);
};
} // namespace KenshiLua
