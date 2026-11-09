#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class IdString
// Source: ogre/OgreIdString.h struct Ogre::IdString
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreIdString.h>

struct lua_State;

namespace KenshiLua
{
class IdStringBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.IdString"; }
    static void registerBinding(lua_State* L);
    static Ogre::IdString* getInstance(lua_State* L, int idx);
    static bool read(lua_State* L, int idx, Ogre::IdString& out);

    static int tostring(lua_State* L);

    static int operator_add_assign(lua_State* L);
    static int operator_add(lua_State* L);
    static int operator_lt(lua_State* L);
    static int operator_eq(lua_State* L);
    static int getFriendlyText(lua_State* L);
    static int getReleaseText(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
