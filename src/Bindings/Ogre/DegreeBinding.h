#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Degree
// Source: ogre/OgreMath.h class Ogre::Degree
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMath.h>

struct lua_State;

namespace KenshiLua
{
class DegreeBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Degree"; }
    static void registerBinding(lua_State* L);
    static Ogre::Degree* getInstance(lua_State* L, int idx);
    static bool read(lua_State* L, int idx, Ogre::Degree& out);

    static int tostring(lua_State* L);

    static int valueDegrees(lua_State* L);
    static int valueRadians(lua_State* L);
    static int valueAngleUnits(lua_State* L);
    static int operator_add(lua_State* L);
    static int operator_add_assign(lua_State* L);
    static int operator_unm(lua_State* L);
    static int operator_sub(lua_State* L);
    static int operator_sub_assign(lua_State* L);
    static int operator_mul(lua_State* L);
    static int operator_mul_assign(lua_State* L);
    static int operator_div(lua_State* L);
    static int operator_div_assign(lua_State* L);
    static int operator_lt(lua_State* L);
    static int operator_le(lua_State* L);
    static int operator_eq(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
