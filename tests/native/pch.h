#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>
#include <vector>
#include <map>
#include <cstdio>
#include <cstdlib>
#include <cstdarg>
#include <cstring>
#include <algorithm>
#include <functional>
#include <iostream>

#include <lua.hpp>

#include "Compatibility/TypeShims.h"

#if LUA_VERSION_NUM < 502

#ifndef LUA_OK
#define LUA_OK 0
#endif

#define lua_rawlen(L, idx) lua_objlen(L, idx)
#define lua_pushglobaltable(L) lua_pushvalue(L, LUA_GLOBALSINDEX)
#define lua_isinteger(L, idx) (lua_type(L, idx) == LUA_TNUMBER && lua_tonumber(L, idx) == (lua_Number)(lua_Integer)lua_tonumber(L, idx))

inline const char* luaL_tolstring(lua_State* L, int idx, size_t* len) {
    if (luaL_callmeta(L, idx, "__tostring")) {
        if (!lua_isstring(L, -1))
            luaL_error(L, "'__tostring' must return a string");
        if (len) *len = lua_objlen(L, -1);
        return lua_tostring(L, -1);
    }
    switch (lua_type(L, idx)) {
        case LUA_TNUMBER: {
            lua_pushvalue(L, idx);
            const char* s = lua_tostring(L, -1);
            if (len) *len = lua_objlen(L, -1);
            return s;
        }
        case LUA_TSTRING: {
            lua_pushvalue(L, idx);
            if (len) *len = lua_objlen(L, -1);
            return lua_tostring(L, -1);
        }
        case LUA_TBOOLEAN: {
            lua_pushstring(L, lua_toboolean(L, idx) ? "true" : "false");
            if (len) *len = lua_objlen(L, -1);
            return lua_tostring(L, -1);
        }
        case LUA_TNIL: {
            lua_pushliteral(L, "nil");
            if (len) *len = 3;
            return "nil";
        }
        default: {
            const void* p = lua_topointer(L, idx);
            char buffer[64];
            sprintf(buffer, "%s: %p", luaL_typename(L, idx), p);
            lua_pushstring(L, buffer);
            if (len) *len = strlen(buffer);
            return lua_tostring(L, -1);
        }
    }
}

#endif
