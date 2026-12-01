// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Log
// Source: ogre/OgreLog.h class Ogre::Log
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreLog.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/LogBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Log* LogBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Log>(L, idx, LogBinding::getMetatableName());
}

// Methods

// Ogre::Log::getName() const -> const Ogre::String &  [OgreLog.h:133, inline]
int LogBinding::getName(lua_State* L)
{
    Ogre::Log* self = LogBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Log::getName: %s", error.c_str());
}

// Ogre::Log::isDebugOutputEnabled() const -> bool  [OgreLog.h:135, inline]
int LogBinding::isDebugOutputEnabled(lua_State* L)
{
    Ogre::Log* self = LogBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isDebugOutputEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Log::isDebugOutputEnabled: %s", error.c_str());
}

// Ogre::Log::isFileOutputSuppressed() const -> bool  [OgreLog.h:137, inline]
int LogBinding::isFileOutputSuppressed(lua_State* L)
{
    Ogre::Log* self = LogBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isFileOutputSuppressed();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Log::isFileOutputSuppressed: %s", error.c_str());
}

// Ogre::Log::isTimeStampEnabled() const -> bool  [OgreLog.h:139, inline]
int LogBinding::isTimeStampEnabled(lua_State* L)
{
    Ogre::Log* self = LogBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isTimeStampEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Log::isTimeStampEnabled: %s", error.c_str());
}

// Ogre::Log::logMessage(const Ogre::String & message, Ogre::LogMessageLevel lml = LML_NORMAL, bool maskDebug = false) -> void  [OgreLog.h:144, exported]
int LogBinding::logMessage(lua_State* L)
{
    Ogre::Log* self = LogBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String message = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::LogMessageLevel lml = (Ogre::LogMessageLevel)luaL_checkinteger(L, 3);
            if (argc >= 3)
            {
                bool maskDebug = lua_toboolean(L, 4) != 0;
                self->logMessage(message, lml, maskDebug);
                return 0;
            }
            self->logMessage(message, lml);
            return 0;
        }
        self->logMessage(message);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Log::logMessage: %s", error.c_str());
}

// Ogre::Log::setDebugOutputEnabled(bool debugOutput) -> void  [OgreLog.h:153, exported]
int LogBinding::setDebugOutputEnabled(lua_State* L)
{
    Ogre::Log* self = LogBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool debugOutput = lua_toboolean(L, 2) != 0;
        self->setDebugOutputEnabled(debugOutput);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Log::setDebugOutputEnabled: %s", error.c_str());
}

// Ogre::Log::setLogDetail(Ogre::LoggingLevel ll) -> void  [OgreLog.h:158, exported]
int LogBinding::setLogDetail(lua_State* L)
{
    Ogre::Log* self = LogBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::LoggingLevel ll = (Ogre::LoggingLevel)luaL_checkinteger(L, 2);
        self->setLogDetail(ll);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Log::setLogDetail: %s", error.c_str());
}

// Ogre::Log::setTimeStampEnabled(bool timeStamp) -> void  [OgreLog.h:163, exported]
int LogBinding::setTimeStampEnabled(lua_State* L)
{
    Ogre::Log* self = LogBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool timeStamp = lua_toboolean(L, 2) != 0;
        self->setTimeStampEnabled(timeStamp);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Log::setTimeStampEnabled: %s", error.c_str());
}

// Ogre::Log::getLogDetail() const -> Ogre::LoggingLevel  [OgreLog.h:166, inline]
int LogBinding::getLogDetail(lua_State* L)
{
    Ogre::Log* self = LogBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::LoggingLevel result = self->getLogDetail();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Log::getLogDetail: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 147: Ogre::Log::Stream stream(...) - returns unbound Ogre type Ogre::Log::Stream (tier 3)
  line 173: void addListener(...) - requires a C++ listener implementation
  line 181: void removeListener(...) - requires a C++ listener implementation
*/

/*
Skipped properties needing manual binding:
  line 119: mutex (boost::recursive_mutex) - unsupported type
*/

// Registration

int LogBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Log", (void*)getInstance(L, 1));
}

void LogBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", LogBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getName", LogBinding::getName },
        { "isDebugOutputEnabled", LogBinding::isDebugOutputEnabled },
        { "isFileOutputSuppressed", LogBinding::isFileOutputSuppressed },
        { "isTimeStampEnabled", LogBinding::isTimeStampEnabled },
        { "logMessage", LogBinding::logMessage },
        { "setDebugOutputEnabled", LogBinding::setDebugOutputEnabled },
        { "setLogDetail", LogBinding::setLogDetail },
        { "setTimeStampEnabled", LogBinding::setTimeStampEnabled },
        { "getLogDetail", LogBinding::getLogDetail },
        { 0, 0 }
    };

    registerClass(
        L,
        LogBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, LogBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
