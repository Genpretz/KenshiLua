// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Timer
// Source: ogre/WIN32/OgreTimerImp.h class Ogre::Timer
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/WIN32/OgreTimerImp.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/TimerBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Timer* TimerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Timer>(L, idx, TimerBinding::getMetatableName());
}

// Methods

// Ogre::Timer::reset() -> void  [WIN32/OgreTimerImp.h:95, exported]
int TimerBinding::reset(lua_State* L)
{
    Ogre::Timer* self = TimerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->reset();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Timer::reset: %s", error.c_str());
}

// Ogre::Timer::getMilliseconds() -> unsigned long  [WIN32/OgreTimerImp.h:98, exported]
int TimerBinding::getMilliseconds(lua_State* L)
{
    Ogre::Timer* self = TimerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned long result = self->getMilliseconds();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Timer::getMilliseconds: %s", error.c_str());
}

// Ogre::Timer::getMicroseconds() -> unsigned long  [WIN32/OgreTimerImp.h:101, exported]
int TimerBinding::getMicroseconds(lua_State* L)
{
    Ogre::Timer* self = TimerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned long result = self->getMicroseconds();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Timer::getMicroseconds: %s", error.c_str());
}

// Ogre::Timer::getMillisecondsCPU() -> unsigned long  [WIN32/OgreTimerImp.h:104, exported]
int TimerBinding::getMillisecondsCPU(lua_State* L)
{
    Ogre::Timer* self = TimerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned long result = self->getMillisecondsCPU();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Timer::getMillisecondsCPU: %s", error.c_str());
}

// Ogre::Timer::getMicrosecondsCPU() -> unsigned long  [WIN32/OgreTimerImp.h:107, exported]
int TimerBinding::getMicrosecondsCPU(lua_State* L)
{
    Ogre::Timer* self = TimerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned long result = self->getMicrosecondsCPU();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Timer::getMicrosecondsCPU: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 92: bool setOption(...) - raw pointer argument or return
*/

// Registration

int TimerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Timer", (void*)getInstance(L, 1));
}

void TimerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", TimerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "reset", TimerBinding::reset },
        { "getMilliseconds", TimerBinding::getMilliseconds },
        { "getMicroseconds", TimerBinding::getMicroseconds },
        { "getMillisecondsCPU", TimerBinding::getMillisecondsCPU },
        { "getMicrosecondsCPU", TimerBinding::getMicrosecondsCPU },
        { 0, 0 }
    };

    registerClass(
        L,
        TimerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, TimerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
