#pragma once
// One-release compatibility for Ogre pointer parameters (docs/in_progress/OgreBindingsPlan.md,
// section 8). Kenshi bindings used to hand Ogre objects to scripts as untyped lightuserdata, and
// scripts could only pass those values back to setters. Readers now take the typed Ogre userdata and,
// for one release, still accept the old lightuserdata with one warning per call site. Remove this
// header and its uses after the warning release.
#include "Lua/BindingHelpers.h"
#include "Logger.h"

#include <set>
#include <string>

namespace KenshiLua
{
    inline void warnOgreLightuserdataOnce(const char* site)
    {
        static std::set<std::string> reported;
        if (reported.insert(site).second)
        {
            logToFileWarn(std::string(site)
                + ": received an Ogre object as lightuserdata; this form is deprecated and will be"
                  " removed in the next release, pass the typed Ogre object instead");
        }
    }

    // Typed Ogre userdata (or a registered derived type) at idx, the deprecated lightuserdata form,
    // or nullptr when the slot is nil or absent. Any other type raises an argument error.
    template <class T>
    inline T* readOgreObjectCompat(lua_State* L, int idx, const char* metatableName, const char* site)
    {
        if (lua_isnoneornil(L, idx)) return nullptr;
        if (lua_type(L, idx) == LUA_TLIGHTUSERDATA)
        {
            warnOgreLightuserdataOnce(site);
            return (T*)lua_touserdata(L, idx);
        }
        T* object = testObject<T>(L, idx, metatableName);
        if (!object)
        {
            const char* msg = lua_pushfstring(L, "%s expected, got %s", metatableName, pushArgumentTypeName(L, idx));
            luaL_argerror(L, idx, msg);
        }
        return object;
    }
}
