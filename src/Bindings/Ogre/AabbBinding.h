#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Aabb
// Source: ogre/Math/Simple/C/OgreAabb.h struct Ogre::Aabb
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/Math/Simple/C/OgreAabb.h>

struct lua_State;

namespace KenshiLua
{
class AabbBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Aabb"; }
    static void registerBinding(lua_State* L);
    static Ogre::Aabb* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int setExtents(lua_State* L);
    static int getMinimum(lua_State* L);
    static int getMaximum(lua_State* L);
    static int getSize(lua_State* L);
    static int merge(lua_State* L);
    static int transformAffine(lua_State* L);
    static int intersects(lua_State* L);
    static int volume(lua_State* L);
    static int contains(lua_State* L);
    static int distance(lua_State* L);
    static int getRadius(lua_State* L);
    static int getRadiusOrigin(lua_State* L);
    static int newFromExtents(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
