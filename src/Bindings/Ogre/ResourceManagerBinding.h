#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class ResourceManager
// Source: ogre/OgreResourceManager.h class Ogre::ResourceManager
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreResourceManager.h>

struct lua_State;

namespace KenshiLua
{
class ResourceManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.ResourceManager"; }
    static void registerBinding(lua_State* L);
    static Ogre::ResourceManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int createResource(lua_State* L);
    static int setMemoryBudget(lua_State* L);
    static int getMemoryBudget(lua_State* L);
    static int getMemoryUsage(lua_State* L);
    static int unload(lua_State* L);
    static int remove(lua_State* L);
    static int removeUnreferencedResources(lua_State* L);
    static int getResourceByName(lua_State* L);
    static int getByHandle(lua_State* L);
    static int resourceExists(lua_State* L);
    static int prepare(lua_State* L);
    static int load(lua_State* L);
    static int getLoadingOrder(lua_State* L);
    static int getResourceType(lua_State* L);
    static int setVerbose(lua_State* L);
    static int getVerbose(lua_State* L);
};
} // namespace KenshiLua
