#pragma once

#include "kenshi/ResourceLoader.h"

extern "C" {
#include <lua.h>
#include <lauxlib.h>
}

namespace KenshiLua
{
class TextureArrayLoadDataBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.TextureArrayLoadData"; }
    static void registerBinding(lua_State* L);

    static int gc(lua_State* L);
    static int tostring(lua_State* L);

    static int loadImage(lua_State* L);
    static int _NV_loadImage(lua_State* L);
    static int getTexture(lua_State* L);
    static int _NV_getTexture(lua_State* L);
};
}