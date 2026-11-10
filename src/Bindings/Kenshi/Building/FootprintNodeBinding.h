#pragma once

#include "kenshi/Building/Building.h"

extern "C" {
#include <lua.h>
#include <lauxlib.h>
}

namespace KenshiLua
{
class FootprintNodeBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.FootprintNode"; }
    static void registerBinding(lua_State* L);

    static int gc(lua_State* L);
    static int tostring(lua_State* L);

    static int getWorldAABB(lua_State* L);
    static int _NV_getWorldAABB(lua_State* L);
    static int getLocalAABB(lua_State* L);
    static int _NV_getLocalAABB(lua_State* L);
    static int updateBox(lua_State* L);
    static int _NV_updateBox(lua_State* L);
    static int setEnabled(lua_State* L);
    static int getNodeId(lua_State* L);
    static int operator_assign(lua_State* L);
};
}