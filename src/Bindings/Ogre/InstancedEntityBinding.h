#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class InstancedEntity
// Source: ogre/OgreInstancedEntity.h class Ogre::InstancedEntity
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreInstancedEntity.h>

struct lua_State;

namespace KenshiLua
{
class InstancedEntityBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.InstancedEntity"; }
    static void registerBinding(lua_State* L);
    static Ogre::InstancedEntity* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int setCustomParam(lua_State* L);
    static int getCustomParam(lua_State* L);
};
} // namespace KenshiLua
