#include "pch.h"
#include "Lua/CallerScript.h"
#include "Util/PathUtils.h"

#include <lua.hpp>

#include <algorithm>
#include <cctype>
#include <cstring>
#include <vector>

namespace KenshiLua
{
    namespace
    {
        char lowerCharacter(char value)
        {
            return static_cast<char>(std::tolower(static_cast<unsigned char>(value)));
        }

        std::string lowerPath(std::string value)
        {
            normalizePathSlashes(value);
            std::transform(value.begin(), value.end(), value.begin(), lowerCharacter);
            return value;
        }

        bool startsWith(const std::string& value, const std::string& prefix)
        {
            return value.size() >= prefix.size() && value.compare(0, prefix.size(), prefix) == 0;
        }

        // KenshiLua's own Lua library, found through the package.path entries LuaState adds.
        const std::vector<std::string>& libraryPrefixes()
        {
            static std::vector<std::string> prefixes;
            if (prefixes.empty())
            {
                prefixes.push_back(lowerPath("@" + getDllDirectory() + "/../lib/"));
                prefixes.push_back("@./kenshilua/lib/");
                prefixes.push_back("@./lib/");
            }
            return prefixes;
        }

        // path is a chunk name in lowerPath form.
        bool inLibrary(const std::string& path)
        {
            const std::vector<std::string>& library = libraryPrefixes();
            for (size_t i = 0; i < library.size(); ++i)
            {
                if (startsWith(path, library[i]))
                    return true;
            }
            return false;
        }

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

    std::string callerScriptSource(lua_State* L)
    {
        std::string nearest;
        lua_Debug debugInfo;
        for (int level = 1; lua_getstack(L, level, &debugInfo); ++level)
        {
            if (!lua_getinfo(L, "S", &debugInfo))
                break;
            if (strcmp(debugInfo.what, "C") == 0 || !debugInfo.source)
                continue;
            if (!inLibrary(lowerPath(debugInfo.source)))
                return debugInfo.source;
            if (nearest.empty())
                nearest = debugInfo.source;
        }
        return nearest;
    }
}
