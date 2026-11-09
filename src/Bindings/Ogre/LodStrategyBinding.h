#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class LodStrategy
// Source: ogre/OgreLodStrategy.h class Ogre::LodStrategy
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreLodStrategy.h>

struct lua_State;

namespace KenshiLua
{
class LodStrategyBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.LodStrategy"; }
    static void registerBinding(lua_State* L);
    static Ogre::LodStrategy* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);
};
} // namespace KenshiLua
