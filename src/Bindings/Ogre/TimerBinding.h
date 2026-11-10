#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Timer
// Source: ogre/WIN32/OgreTimerImp.h class Ogre::Timer
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/WIN32/OgreTimerImp.h>

struct lua_State;

namespace KenshiLua
{
class TimerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Timer"; }
    static void registerBinding(lua_State* L);
    static Ogre::Timer* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int reset(lua_State* L);
    static int getMilliseconds(lua_State* L);
    static int getMicroseconds(lua_State* L);
    static int getMillisecondsCPU(lua_State* L);
    static int getMicrosecondsCPU(lua_State* L);
};
} // namespace KenshiLua
