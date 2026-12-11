#pragma once

#include <string>

struct lua_State;

namespace KenshiLua
{
    // The short source name of the nearest Lua function on the stack, for warnings.
    std::string callerScript(lua_State* L);
}
