#pragma once

#include <string>

struct lua_State;

namespace KenshiLua
{
    // The short source name of the nearest Lua function on the stack, for warnings.
    std::string callerScript(lua_State* L);

    // The chunk name of the script a call was made for: the nearest Lua function on the
    // stack outside KenshiLua's own lib directory, so that what a lib module or a C wrapper
    // creates belongs to the mod script that asked for it. The nearest Lua function when
    // every one is in lib, and empty with no Lua function on the stack.
    std::string callerScriptSource(lua_State* L);
}
