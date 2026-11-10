#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class ColourValue
// Source: ogre/OgreColourValue.h class Ogre::ColourValue
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreColourValue.h>

struct lua_State;

namespace KenshiLua
{
class ColourValueBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.ColourValue"; }
    static void registerBinding(lua_State* L);

    static int tostring(lua_State* L);

    static int operator_eq(lua_State* L);
    static int getAsRGBA(lua_State* L);
    static int getAsARGB(lua_State* L);
    static int getAsBGRA(lua_State* L);
    static int getAsABGR(lua_State* L);
    static int setAsRGBA(lua_State* L);
    static int setAsARGB(lua_State* L);
    static int setAsBGRA(lua_State* L);
    static int setAsABGR(lua_State* L);
    static int saturate(lua_State* L);
    static int saturateCopy(lua_State* L);
    static int operator_index(lua_State* L);
    static int operator_add(lua_State* L);
    static int operator_sub(lua_State* L);
    static int operator_mul(lua_State* L);
    static int operator_div(lua_State* L);
    static int operator_add_assign(lua_State* L);
    static int operator_sub_assign(lua_State* L);
    static int operator_mul_assign(lua_State* L);
    static int operator_div_assign(lua_State* L);
    static int setHSB(lua_State* L);
    static int getHSB(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
