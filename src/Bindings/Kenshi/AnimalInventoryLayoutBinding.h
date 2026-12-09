#pragma once

#include "kenshi/CharacterAnimal.h"

extern "C" {
#include <lua.h>
#include <lauxlib.h>
}

namespace KenshiLua
{
class AnimalInventoryLayoutBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.AnimalInventoryLayout"; }
    static void registerBinding(lua_State* L);

    static int gc(lua_State* L);
    static int tostring(lua_State* L);

    static int setupSections(lua_State* L);
    static int _NV_setupSections(lua_State* L);
};
}