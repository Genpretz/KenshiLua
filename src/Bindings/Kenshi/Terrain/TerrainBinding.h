#pragma once

#include "kenshi/Terrain.h"

extern "C" {
#include <lua.h>
#include <lauxlib.h>
}

namespace KenshiLua
{
class TerrainBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Terrain"; }
    static void registerBinding(lua_State* L);

    static int gc(lua_State* L);
    static int tostring(lua_State* L);

    static int getBoundingBox(lua_State* L);
    static int getBoundingRadius(lua_State* L);
    static int getMovableType(lua_State* L);
    static int _notifyCurrentCamera(lua_State* L);
};
}