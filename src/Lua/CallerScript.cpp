#include "pch.h"
#include "Lua/CallerScript.h"

#include <lua.hpp>

#include <cstring>

namespace KenshiLua
{
    namespace
    {
        bool nearestLuaFunction(lua_State* L, lua_Debug& debugInfo)
        {
            for (int level = 1; lua_getstack(L, level, &debugInfo); ++level)
            {
                if (!lua_getinfo(L, "S", &debugInfo))
                    return false;
                if (strcmp(debugInfo.what, "C") != 0)
                    return true;
            }
            return false;
        }
    }

    std::string callerScript(lua_State* L)
    {
        lua_Debug debugInfo;
        if (!nearestLuaFunction(L, debugInfo))
            return "unknown";
        if (debugInfo.short_src[0])
            return debugInfo.short_src;
        return debugInfo.source ? debugInfo.source : "unknown";
    }
}
