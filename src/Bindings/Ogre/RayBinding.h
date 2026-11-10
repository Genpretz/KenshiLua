#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Ray
// Source: ogre/OgreRay.h class Ogre::Ray
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreRay.h>

struct lua_State;

namespace KenshiLua
{
class RayBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Ray"; }
    static void registerBinding(lua_State* L);
    static Ogre::Ray* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int setOrigin(lua_State* L);
    static int getOrigin(lua_State* L);
    static int setDirection(lua_State* L);
    static int getDirection(lua_State* L);
    static int getPoint(lua_State* L);
    static int operator_mul(lua_State* L);
    static int intersects(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
