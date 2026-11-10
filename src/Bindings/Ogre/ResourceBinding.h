#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Resource
// Source: ogre/OgreResource.h class Ogre::Resource
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreResource.h>

struct lua_State;

namespace KenshiLua
{
class ResourceBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Resource"; }
    static void registerBinding(lua_State* L);
    static Ogre::Resource* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int prepare(lua_State* L);
    static int load(lua_State* L);
    static int reload(lua_State* L);
    static int isReloadable(lua_State* L);
    static int isManuallyLoaded(lua_State* L);
    static int setManuallyLoaded(lua_State* L);
    static int unload(lua_State* L);
    static int getSize(lua_State* L);
    static int touch(lua_State* L);
    static int getName(lua_State* L);
    static int getHandle(lua_State* L);
    static int isPrepared(lua_State* L);
    static int isLoaded(lua_State* L);
    static int setToLoaded(lua_State* L);
    static int isLoading(lua_State* L);
    static int getLoadingState(lua_State* L);
    static int isBackgroundLoaded(lua_State* L);
    static int setBackgroundLoaded(lua_State* L);
    static int escalateLoading(lua_State* L);
    static int getGroup(lua_State* L);
    static int changeGroupOwnership(lua_State* L);
    static int getCreator(lua_State* L);
    static int getOrigin(lua_State* L);
    static int getStateCount(lua_State* L);
    static int calculateSize(lua_State* L);
    static int setParameter(lua_State* L);
    static int getParameter(lua_State* L);
    static int cleanupDictionary(lua_State* L);
};
} // namespace KenshiLua
