#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Sphere
// Source: ogre/OgreSphere.h class Ogre::Sphere
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSphere.h>

struct lua_State;

namespace KenshiLua
{
class SphereBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Sphere"; }
    static void registerBinding(lua_State* L);
    static Ogre::Sphere* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getRadius(lua_State* L);
    static int setRadius(lua_State* L);
    static int getCenter(lua_State* L);
    static int setCenter(lua_State* L);
    static int intersects(lua_State* L);
    static int merge(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
