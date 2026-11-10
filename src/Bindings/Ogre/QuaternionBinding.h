#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Quaternion
// Source: ogre/OgreQuaternion.h class Ogre::Quaternion
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreQuaternion.h>

struct lua_State;

namespace KenshiLua
{
class QuaternionBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Quaternion"; }
    static void registerBinding(lua_State* L);

    static int tostring(lua_State* L);

    static int swap(lua_State* L);
    static int operator_index(lua_State* L);
    static int FromRotationMatrix(lua_State* L);
    static int ToRotationMatrix(lua_State* L);
    static int FromAngleAxis(lua_State* L);
    static int ToAngleAxis(lua_State* L);
    static int FromAxes(lua_State* L);
    static int ToAxes(lua_State* L);
    static int xAxis(lua_State* L);
    static int yAxis(lua_State* L);
    static int zAxis(lua_State* L);
    static int operator_add(lua_State* L);
    static int operator_sub(lua_State* L);
    static int operator_mul(lua_State* L);
    static int operator_unm(lua_State* L);
    static int operator_eq(lua_State* L);
    static int Dot(lua_State* L);
    static int Norm(lua_State* L);
    static int normalise(lua_State* L);
    static int Inverse(lua_State* L);
    static int UnitInverse(lua_State* L);
    static int Exp(lua_State* L);
    static int Log(lua_State* L);
    static int getRoll(lua_State* L);
    static int getPitch(lua_State* L);
    static int getYaw(lua_State* L);
    static int equals(lua_State* L);
    static int orientationEquals(lua_State* L);
    static int isNaN(lua_State* L);
    static int Slerp(lua_State* L);
    static int SlerpExtraSpins(lua_State* L);
    static int Intermediate(lua_State* L);
    static int Squad(lua_State* L);
    static int nlerp(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
