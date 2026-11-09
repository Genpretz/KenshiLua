#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class LogManager
// Source: ogre/OgreLogManager.h class Ogre::LogManager
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreLogManager.h>

struct lua_State;

namespace KenshiLua
{
class LogManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.LogManager"; }
    static void registerBinding(lua_State* L);
    static Ogre::LogManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int createLog(lua_State* L);
    static int getLog(lua_State* L);
    static int getDefaultLog(lua_State* L);
    static int destroyLog(lua_State* L);
    static int setDefaultLog(lua_State* L);
    static int logMessage(lua_State* L);
    static int setLogDetail(lua_State* L);
    static int getSingleton(lua_State* L);
    static int getSingletonPtr(lua_State* L);
};
} // namespace KenshiLua
