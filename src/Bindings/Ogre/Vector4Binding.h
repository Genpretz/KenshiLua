#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Vector4
// Source: ogre/OgreVector4.h class Ogre::Vector4
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreVector4.h>

struct lua_State;

namespace KenshiLua
{
class Vector4Binding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Vector4"; }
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
    static int dotProduct(lua_State* L);
    static int isNaN(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
