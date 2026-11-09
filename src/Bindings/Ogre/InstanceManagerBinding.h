#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class InstanceManager
// Source: ogre/OgreInstanceManager.h class Ogre::InstanceManager
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreInstanceManager.h>

struct lua_State;

namespace KenshiLua
{
class InstanceManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.InstanceManager"; }
    static void registerBinding(lua_State* L);
    static Ogre::InstanceManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);
};
} // namespace KenshiLua
