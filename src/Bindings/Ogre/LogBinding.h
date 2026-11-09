#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Log
// Source: ogre/OgreLog.h class Ogre::Log
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreLog.h>

struct lua_State;

namespace KenshiLua
{
class LogBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Log"; }
    static void registerBinding(lua_State* L);
    static Ogre::Log* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getName(lua_State* L);
    static int isDebugOutputEnabled(lua_State* L);
    static int isFileOutputSuppressed(lua_State* L);
    static int isTimeStampEnabled(lua_State* L);
    static int logMessage(lua_State* L);
    static int setDebugOutputEnabled(lua_State* L);
    static int setLogDetail(lua_State* L);
    static int setTimeStampEnabled(lua_State* L);
    static int getLogDetail(lua_State* L);
};
} // namespace KenshiLua
