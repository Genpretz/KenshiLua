#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Vector3
// Source: ogre/OgreVector3.h class Ogre::Vector3
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreVector3.h>

struct lua_State;

namespace KenshiLua
{
class Vector3Binding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Vector3"; }
    static void registerBinding(lua_State* L);

    static int tostring(lua_State* L);

    static int swap(lua_State* L);
    static int operator_index(lua_State* L);
    static int operator_eq(lua_State* L);
    static int operator_add(lua_State* L);
    static int operator_sub(lua_State* L);
    static int operator_mul(lua_State* L);
    static int operator_div(lua_State* L);
    static int operator_unm(lua_State* L);
    static int operator_add_assign(lua_State* L);
    static int operator_sub_assign(lua_State* L);
    static int operator_mul_assign(lua_State* L);
    static int operator_div_assign(lua_State* L);
    static int length(lua_State* L);
    static int squaredLength(lua_State* L);
    static int distance(lua_State* L);
    static int squaredDistance(lua_State* L);
    static int dotProduct(lua_State* L);
    static int absDotProduct(lua_State* L);
    static int normalise(lua_State* L);
    static int crossProduct(lua_State* L);
    static int midPoint(lua_State* L);
    static int operator_lt(lua_State* L);
    static int makeFloor(lua_State* L);
    static int makeCeil(lua_State* L);
    static int makeAbs(lua_State* L);
    static int perpendicular(lua_State* L);
    static int randomDeviant(lua_State* L);
    static int angleBetween(lua_State* L);
    static int getRotationTo(lua_State* L);
    static int isZeroLength(lua_State* L);
    static int normalisedCopy(lua_State* L);
    static int reflect(lua_State* L);
    static int positionEquals(lua_State* L);
    static int positionCloses(lua_State* L);
    static int directionEquals(lua_State* L);
    static int isNaN(lua_State* L);
    static int primaryAxis(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
