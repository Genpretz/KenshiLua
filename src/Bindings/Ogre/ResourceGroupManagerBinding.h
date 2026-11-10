#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class ResourceGroupManager
// Source: ogre/OgreResourceGroupManager.h class Ogre::ResourceGroupManager
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreResourceGroupManager.h>

struct lua_State;

namespace KenshiLua
{
class ResourceGroupManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.ResourceGroupManager"; }
    static void registerBinding(lua_State* L);
    static Ogre::ResourceGroupManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int createResourceGroup(lua_State* L);
    static int initialiseResourceGroup(lua_State* L);
    static int initialiseAllResourceGroups(lua_State* L);
    static int prepareResourceGroup(lua_State* L);
    static int loadResourceGroup(lua_State* L);
    static int isResourceGroupInitialised(lua_State* L);
    static int isResourceGroupLoaded(lua_State* L);
    static int resourceGroupExists(lua_State* L);
    static int addResourceLocation(lua_State* L);
    static int resourceLocationExists(lua_State* L);
    static int undeclareResource(lua_State* L);
    static int resourceExists(lua_State* L);
    static int resourceExistsInAnyGroup(lua_State* L);
    static int findGroupContainingResource(lua_State* L);
    static int resourceModifiedTime(lua_State* L);
    static int deleteResource(lua_State* L);
    static int deleteMatchingResources(lua_State* L);
    static int setWorldResourceGroupName(lua_State* L);
    static int getWorldResourceGroupName(lua_State* L);
    static int linkWorldGeometryToResourceGroup(lua_State* L);
    static int unlinkWorldGeometryFromResourceGroup(lua_State* L);
    static int isResourceGroupInGlobalPool(lua_State* L);
    static int getSingleton(lua_State* L);
    static int getSingletonPtr(lua_State* L);
};
} // namespace KenshiLua
