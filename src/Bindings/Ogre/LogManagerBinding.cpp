// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class LogManager
// Source: ogre/OgreLogManager.h class Ogre::LogManager
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreLogManager.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/LogManagerBinding.h"
#include "Bindings/Ogre/LogBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::LogManager* LogManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::LogManager>(L, idx, LogManagerBinding::getMetatableName());
}

// Methods

// Ogre::LogManager::createLog(const Ogre::String & name, bool defaultLog = false, bool debuggerOutput = true, bool suppressFileOutput = false) -> Ogre::Log *  [OgreLogManager.h:97, exported]
int LogManagerBinding::createLog(lua_State* L)
{
    Ogre::LogManager* self = LogManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            bool defaultLog = lua_toboolean(L, 3) != 0;
            if (argc >= 3)
            {
                bool debuggerOutput = lua_toboolean(L, 4) != 0;
                if (argc >= 4)
                {
                    bool suppressFileOutput = lua_toboolean(L, 5) != 0;
                    Ogre::Log* result = self->createLog(name, defaultLog, debuggerOutput, suppressFileOutput);
                    pushObject<Ogre::Log>(L, result, LogBinding::getMetatableName());
                    return 1;
                }
                Ogre::Log* result = self->createLog(name, defaultLog, debuggerOutput);
                pushObject<Ogre::Log>(L, result, LogBinding::getMetatableName());
                return 1;
            }
            Ogre::Log* result = self->createLog(name, defaultLog);
            pushObject<Ogre::Log>(L, result, LogBinding::getMetatableName());
            return 1;
        }
        Ogre::Log* result = self->createLog(name);
        pushObject<Ogre::Log>(L, result, LogBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::LogManager::createLog: %s", error.c_str());
}

// Ogre::LogManager::getLog(const Ogre::String & name) -> Ogre::Log *  [OgreLogManager.h:102, exported]
int LogManagerBinding::getLog(lua_State* L)
{
    Ogre::LogManager* self = LogManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::Log* result = self->getLog(name);
        pushObject<Ogre::Log>(L, result, LogBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::LogManager::getLog: %s", error.c_str());
}

// Ogre::LogManager::getDefaultLog() -> Ogre::Log *  [OgreLogManager.h:106, exported]
int LogManagerBinding::getDefaultLog(lua_State* L)
{
    Ogre::LogManager* self = LogManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Log* result = self->getDefaultLog();
        pushObject<Ogre::Log>(L, result, LogBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::LogManager::getDefaultLog: %s", error.c_str());
}

// Ogre::LogManager::destroyLog(Ogre::Log * log) -> void  [OgreLogManager.h:111, exported]
static int LogManager_destroyLog_0(lua_State* L, Ogre::LogManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Log* log = checkObject<Ogre::Log>(L, 2, LogBinding::getMetatableName());
        self->destroyLog(log);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::LogManager::destroyLog: %s", error.c_str());
}

// Ogre::LogManager::destroyLog(const Ogre::String & name) -> void  [OgreLogManager.h:109, exported]
static int LogManager_destroyLog_1(lua_State* L, Ogre::LogManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->destroyLog(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::LogManager::destroyLog: %s", error.c_str());
}

// Overloads: destroyLog(Ogre.Log log) and destroyLog(string name).
int LogManagerBinding::destroyLog(lua_State* L)
{
    Ogre::LogManager* self = LogManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Log>(L, 2, LogBinding::getMetatableName()) != nullptr) return LogManager_destroyLog_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return LogManager_destroyLog_1(L, self, argc);
    return luaL_error(L, "Ogre::LogManager::destroyLog: no matching overload; expected destroyLog(Ogre.Log log) or destroyLog(string name)");
}

// Ogre::LogManager::setDefaultLog(Ogre::Log * newLog) -> Ogre::Log *  [OgreLogManager.h:116, exported]
int LogManagerBinding::setDefaultLog(lua_State* L)
{
    Ogre::LogManager* self = LogManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Log* newLog = checkObject<Ogre::Log>(L, 2, LogBinding::getMetatableName());
        Ogre::Log* result = self->setDefaultLog(newLog);
        pushObject<Ogre::Log>(L, result, LogBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::LogManager::setDefaultLog: %s", error.c_str());
}

// Ogre::LogManager::logMessage(const Ogre::String & message, Ogre::LogMessageLevel lml = LML_NORMAL, bool maskDebug = false) -> void  [OgreLogManager.h:120, exported]
static int LogManager_logMessage_0(lua_State* L, Ogre::LogManager* self, int argc)
{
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
    return luaL_error(L, "Ogre::LogManager::logMessage: %s", error.c_str());
}

// Ogre::LogManager::logMessage(Ogre::LogMessageLevel lml, const Ogre::String & message, bool maskDebug = false) -> void  [OgreLogManager.h:125, inline]
static int LogManager_logMessage_1(lua_State* L, Ogre::LogManager* self, int argc)
{
    std::string error;
    try
    {
        Ogre::LogMessageLevel lml = (Ogre::LogMessageLevel)luaL_checkinteger(L, 2);
        Ogre::String message = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            bool maskDebug = lua_toboolean(L, 4) != 0;
            self->logMessage(lml, message, maskDebug);
            return 0;
        }
        self->logMessage(lml, message);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::LogManager::logMessage: %s", error.c_str());
}

// Overloads: logMessage(string message, [LogMessageLevel lml], [boolean maskDebug]) and logMessage(LogMessageLevel lml, string message, [boolean maskDebug]).
int LogManagerBinding::logMessage(lua_State* L)
{
    Ogre::LogManager* self = LogManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return LogManager_logMessage_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TNUMBER) return LogManager_logMessage_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TBOOLEAN) return LogManager_logMessage_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TSTRING) return LogManager_logMessage_1(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TBOOLEAN) return LogManager_logMessage_1(L, self, argc);
    return luaL_error(L, "Ogre::LogManager::logMessage: no matching overload; expected logMessage(string message, [LogMessageLevel lml], [boolean maskDebug]) or logMessage(LogMessageLevel lml, string message, [boolean maskDebug])");
}

// Ogre::LogManager::setLogDetail(Ogre::LoggingLevel ll) -> void  [OgreLogManager.h:134, exported]
int LogManagerBinding::setLogDetail(lua_State* L)
{
    Ogre::LogManager* self = LogManagerBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::LogManager::setLogDetail: %s", error.c_str());
}

// Statics and constructors

// Ogre::LogManager::getSingleton() -> Ogre::LogManager &  [OgreLogManager.h:150, exported]
int LogManagerBinding::getSingleton(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::LogManager& result = Ogre::LogManager::getSingleton();
        pushObject<Ogre::LogManager>(L, &result, LogManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::LogManager::getSingleton: %s", error.c_str());
}

// Ogre::LogManager::getSingletonPtr() -> Ogre::LogManager *  [OgreLogManager.h:166, exported]
int LogManagerBinding::getSingletonPtr(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::LogManager* result = Ogre::LogManager::getSingletonPtr();
        pushObject<Ogre::LogManager>(L, result, LogManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::LogManager::getSingletonPtr: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 129: Ogre::Log::Stream stream(...) - returns unbound Ogre type Ogre::Log::Stream (tier 3)
*/

/*
Skipped properties needing manual binding:
  line 76: mutex (boost::recursive_mutex) - unsupported type
*/

// Registration

int LogManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.LogManager", (void*)getInstance(L, 1));
}

void LogManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", LogManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "createLog", LogManagerBinding::createLog },
        { "getLog", LogManagerBinding::getLog },
        { "getDefaultLog", LogManagerBinding::getDefaultLog },
        { "destroyLog", LogManagerBinding::destroyLog },
        { "setDefaultLog", LogManagerBinding::setDefaultLog },
        { "logMessage", LogManagerBinding::logMessage },
        { "setLogDetail", LogManagerBinding::setLogDetail },
        { 0, 0 }
    };

    registerClass(
        L,
        LogManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, LogManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.LogManager");
    registerStaticMethod(L, "getSingleton", LogManagerBinding::getSingleton);
    registerStaticMethod(L, "getSingletonPtr", LogManagerBinding::getSingletonPtr);
    lua_pop(L, 1);
}

} // namespace KenshiLua
