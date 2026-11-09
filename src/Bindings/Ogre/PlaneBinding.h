#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Plane
// Source: ogre/OgrePlane.h class Ogre::Plane
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgrePlane.h>

struct lua_State;

namespace KenshiLua
{
class PlaneBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Plane"; }
    static void registerBinding(lua_State* L);
    static Ogre::Plane* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getSide(lua_State* L);
    static int getDistance(lua_State* L);
    static int redefine(lua_State* L);
    static int projectVector(lua_State* L);
    static int normalise(lua_State* L);
    static int operator_eq(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
