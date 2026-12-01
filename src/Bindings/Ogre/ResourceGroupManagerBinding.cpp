// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class ResourceGroupManager
// Source: ogre/OgreResourceGroupManager.h class Ogre::ResourceGroupManager
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreResourceGroupManager.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/ResourceGroupManagerBinding.h"
#include "Bindings/Ogre/SceneManagerBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::ResourceGroupManager* ResourceGroupManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::ResourceGroupManager>(L, idx, ResourceGroupManagerBinding::getMetatableName());
}

// Methods

// Ogre::ResourceGroupManager::createResourceGroup(const Ogre::String & name, const bool inGlobalPool = true) -> void  [OgreResourceGroupManager.h:466, exported]
int ResourceGroupManagerBinding::createResourceGroup(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            bool inGlobalPool = lua_toboolean(L, 3) != 0;
            self->createResourceGroup(name, inGlobalPool);
            return 0;
        }
        self->createResourceGroup(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::createResourceGroup: %s", error.c_str());
}

// Ogre::ResourceGroupManager::initialiseResourceGroup(const Ogre::String & name) -> void  [OgreResourceGroupManager.h:508, exported]
int ResourceGroupManagerBinding::initialiseResourceGroup(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->initialiseResourceGroup(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::initialiseResourceGroup: %s", error.c_str());
}

// Ogre::ResourceGroupManager::initialiseAllResourceGroups() -> void  [OgreResourceGroupManager.h:513, exported]
int ResourceGroupManagerBinding::initialiseAllResourceGroups(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->initialiseAllResourceGroups();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::initialiseAllResourceGroups: %s", error.c_str());
}

// Ogre::ResourceGroupManager::prepareResourceGroup(const Ogre::String & name, bool prepareMainResources = true, bool prepareWorldGeom = true) -> void  [OgreResourceGroupManager.h:532, exported]
int ResourceGroupManagerBinding::prepareResourceGroup(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            bool prepareMainResources = lua_toboolean(L, 3) != 0;
            if (argc >= 3)
            {
                bool prepareWorldGeom = lua_toboolean(L, 4) != 0;
                self->prepareResourceGroup(name, prepareMainResources, prepareWorldGeom);
                return 0;
            }
            self->prepareResourceGroup(name, prepareMainResources);
            return 0;
        }
        self->prepareResourceGroup(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::prepareResourceGroup: %s", error.c_str());
}

// Ogre::ResourceGroupManager::loadResourceGroup(const Ogre::String & name, bool loadMainResources = true, bool loadWorldGeom = true) -> void  [OgreResourceGroupManager.h:552, exported]
int ResourceGroupManagerBinding::loadResourceGroup(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            bool loadMainResources = lua_toboolean(L, 3) != 0;
            if (argc >= 3)
            {
                bool loadWorldGeom = lua_toboolean(L, 4) != 0;
                self->loadResourceGroup(name, loadMainResources, loadWorldGeom);
                return 0;
            }
            self->loadResourceGroup(name, loadMainResources);
            return 0;
        }
        self->loadResourceGroup(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::loadResourceGroup: %s", error.c_str());
}

// Ogre::ResourceGroupManager::isResourceGroupInitialised(const Ogre::String & name) -> bool  [OgreResourceGroupManager.h:611, exported]
int ResourceGroupManagerBinding::isResourceGroupInitialised(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        bool result = self->isResourceGroupInitialised(name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::isResourceGroupInitialised: %s", error.c_str());
}

// Ogre::ResourceGroupManager::isResourceGroupLoaded(const Ogre::String & name) -> bool  [OgreResourceGroupManager.h:620, exported]
int ResourceGroupManagerBinding::isResourceGroupLoaded(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        bool result = self->isResourceGroupLoaded(name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::isResourceGroupLoaded: %s", error.c_str());
}

// Ogre::ResourceGroupManager::resourceGroupExists(const Ogre::String & name) -> bool  [OgreResourceGroupManager.h:625, exported]
int ResourceGroupManagerBinding::resourceGroupExists(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        bool result = self->resourceGroupExists(name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::resourceGroupExists: %s", error.c_str());
}

// Ogre::ResourceGroupManager::addResourceLocation(const Ogre::String & name, const Ogre::String & locType, const Ogre::String & resGroup = DEFAULT_RESOURCE_GROUP_NAME, bool recursive = false, bool readOnly = true) -> void  [OgreResourceGroupManager.h:648, exported]
int ResourceGroupManagerBinding::addResourceLocation(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String locType = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            Ogre::String resGroup = luaL_checkstring(L, 4);
            if (argc >= 4)
            {
                bool recursive = lua_toboolean(L, 5) != 0;
                if (argc >= 5)
                {
                    bool readOnly = lua_toboolean(L, 6) != 0;
                    self->addResourceLocation(name, locType, resGroup, recursive, readOnly);
                    return 0;
                }
                self->addResourceLocation(name, locType, resGroup, recursive);
                return 0;
            }
            self->addResourceLocation(name, locType, resGroup);
            return 0;
        }
        self->addResourceLocation(name, locType);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::addResourceLocation: %s", error.c_str());
}

// Ogre::ResourceGroupManager::resourceLocationExists(const Ogre::String & name, const Ogre::String & resGroup = DEFAULT_RESOURCE_GROUP_NAME) -> bool  [OgreResourceGroupManager.h:654, exported]
int ResourceGroupManagerBinding::resourceLocationExists(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::String resGroup = luaL_checkstring(L, 3);
            bool result = self->resourceLocationExists(name, resGroup);
            lua_pushboolean(L, result ? 1 : 0);
            return 1;
        }
        bool result = self->resourceLocationExists(name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::resourceLocationExists: %s", error.c_str());
}

// Ogre::ResourceGroupManager::undeclareResource(const Ogre::String & name, const Ogre::String & groupName) -> void  [OgreResourceGroupManager.h:746, exported]
int ResourceGroupManagerBinding::undeclareResource(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String groupName = luaL_checkstring(L, 3);
        self->undeclareResource(name, groupName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::undeclareResource: %s", error.c_str());
}

// Ogre::ResourceGroupManager::resourceExists(const Ogre::String & group, const Ogre::String & filename) -> bool  [OgreResourceGroupManager.h:821, exported]
int ResourceGroupManagerBinding::resourceExists(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String group = luaL_checkstring(L, 2);
        Ogre::String filename = luaL_checkstring(L, 3);
        bool result = self->resourceExists(group, filename);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::resourceExists: %s", error.c_str());
}

// Ogre::ResourceGroupManager::resourceExistsInAnyGroup(const Ogre::String & filename) -> bool  [OgreResourceGroupManager.h:826, exported]
int ResourceGroupManagerBinding::resourceExistsInAnyGroup(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String filename = luaL_checkstring(L, 2);
        bool result = self->resourceExistsInAnyGroup(filename);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::resourceExistsInAnyGroup: %s", error.c_str());
}

// Ogre::ResourceGroupManager::findGroupContainingResource(const Ogre::String & filename) -> const Ogre::String &  [OgreResourceGroupManager.h:834, exported]
int ResourceGroupManagerBinding::findGroupContainingResource(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String filename = luaL_checkstring(L, 2);
        const Ogre::String& result = self->findGroupContainingResource(filename);
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::findGroupContainingResource: %s", error.c_str());
}

// Ogre::ResourceGroupManager::resourceModifiedTime(const Ogre::String & group, const Ogre::String & filename) -> time_t  [OgreResourceGroupManager.h:849, exported]
int ResourceGroupManagerBinding::resourceModifiedTime(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String group = luaL_checkstring(L, 2);
        Ogre::String filename = luaL_checkstring(L, 3);
        time_t result = self->resourceModifiedTime(group, filename);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::resourceModifiedTime: %s", error.c_str());
}

// Ogre::ResourceGroupManager::deleteResource(const Ogre::String & filename, const Ogre::String & groupName = DEFAULT_RESOURCE_GROUP_NAME, const Ogre::String & locationPattern = BLANKSTRING) -> void  [OgreResourceGroupManager.h:890, exported]
int ResourceGroupManagerBinding::deleteResource(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String filename = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::String groupName = luaL_checkstring(L, 3);
            if (argc >= 3)
            {
                Ogre::String locationPattern = luaL_checkstring(L, 4);
                self->deleteResource(filename, groupName, locationPattern);
                return 0;
            }
            self->deleteResource(filename, groupName);
            return 0;
        }
        self->deleteResource(filename);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::deleteResource: %s", error.c_str());
}

// Ogre::ResourceGroupManager::deleteMatchingResources(const Ogre::String & filePattern, const Ogre::String & groupName = DEFAULT_RESOURCE_GROUP_NAME, const Ogre::String & locationPattern = BLANKSTRING) -> void  [OgreResourceGroupManager.h:902, exported]
int ResourceGroupManagerBinding::deleteMatchingResources(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String filePattern = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::String groupName = luaL_checkstring(L, 3);
            if (argc >= 3)
            {
                Ogre::String locationPattern = luaL_checkstring(L, 4);
                self->deleteMatchingResources(filePattern, groupName, locationPattern);
                return 0;
            }
            self->deleteMatchingResources(filePattern, groupName);
            return 0;
        }
        self->deleteMatchingResources(filePattern);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::deleteMatchingResources: %s", error.c_str());
}

// Ogre::ResourceGroupManager::setWorldResourceGroupName(const Ogre::String & groupName) -> void  [OgreResourceGroupManager.h:918, inline]
int ResourceGroupManagerBinding::setWorldResourceGroupName(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String groupName = luaL_checkstring(L, 2);
        self->setWorldResourceGroupName(groupName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::setWorldResourceGroupName: %s", error.c_str());
}

// Ogre::ResourceGroupManager::getWorldResourceGroupName() const -> const Ogre::String &  [OgreResourceGroupManager.h:921, inline]
int ResourceGroupManagerBinding::getWorldResourceGroupName(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getWorldResourceGroupName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::getWorldResourceGroupName: %s", error.c_str());
}

// Ogre::ResourceGroupManager::linkWorldGeometryToResourceGroup(const Ogre::String & group, const Ogre::String & worldGeometry, Ogre::SceneManager * sceneManager) -> void  [OgreResourceGroupManager.h:936, exported]
int ResourceGroupManagerBinding::linkWorldGeometryToResourceGroup(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String group = luaL_checkstring(L, 2);
        Ogre::String worldGeometry = luaL_checkstring(L, 3);
        Ogre::SceneManager* sceneManager = checkObject<Ogre::SceneManager>(L, 4, SceneManagerBinding::getMetatableName());
        self->linkWorldGeometryToResourceGroup(group, worldGeometry, sceneManager);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::linkWorldGeometryToResourceGroup: %s", error.c_str());
}

// Ogre::ResourceGroupManager::unlinkWorldGeometryFromResourceGroup(const Ogre::String & group) -> void  [OgreResourceGroupManager.h:943, exported]
int ResourceGroupManagerBinding::unlinkWorldGeometryFromResourceGroup(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String group = luaL_checkstring(L, 2);
        self->unlinkWorldGeometryFromResourceGroup(group);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::unlinkWorldGeometryFromResourceGroup: %s", error.c_str());
}

// Ogre::ResourceGroupManager::isResourceGroupInGlobalPool(const Ogre::String & name) -> bool  [OgreResourceGroupManager.h:952, exported]
int ResourceGroupManagerBinding::isResourceGroupInGlobalPool(lua_State* L)
{
    Ogre::ResourceGroupManager* self = ResourceGroupManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        bool result = self->isResourceGroupInGlobalPool(name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::isResourceGroupInGlobalPool: %s", error.c_str());
}

// Statics and constructors

// Ogre::ResourceGroupManager::getSingleton() -> Ogre::ResourceGroupManager &  [OgreResourceGroupManager.h:1081, exported]
int ResourceGroupManagerBinding::getSingleton(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::ResourceGroupManager& result = Ogre::ResourceGroupManager::getSingleton();
        pushObject<Ogre::ResourceGroupManager>(L, &result, ResourceGroupManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::getSingleton: %s", error.c_str());
}

// Ogre::ResourceGroupManager::getSingletonPtr() -> Ogre::ResourceGroupManager *  [OgreResourceGroupManager.h:1097, exported]
int ResourceGroupManagerBinding::getSingletonPtr(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::ResourceGroupManager* result = Ogre::ResourceGroupManager::getSingletonPtr();
        pushObject<Ogre::ResourceGroupManager>(L, result, ResourceGroupManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceGroupManager::getSingletonPtr: %s", error.c_str());
}

static int ResourceGroupManager_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "DEFAULT_RESOURCE_GROUP_NAME") == 0)
    {
        lua_pushlstring(L, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME.c_str(), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME.size());
        return 1;
    }
    if (strcmp(key, "INTERNAL_RESOURCE_GROUP_NAME") == 0)
    {
        lua_pushlstring(L, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME.c_str(), Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME.size());
        return 1;
    }
    if (strcmp(key, "AUTODETECT_RESOURCE_GROUP_NAME") == 0)
    {
        lua_pushlstring(L, Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME.c_str(), Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME.size());
        return 1;
    }
    if (strcmp(key, "RESOURCE_SYSTEM_NUM_REFERENCE_COUNTS") == 0)
    {
        lua_pushinteger(L, (lua_Integer)Ogre::ResourceGroupManager::RESOURCE_SYSTEM_NUM_REFERENCE_COUNTS);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 570: void unloadResourceGroup(...) - owned by the game's startup and shutdown
  line 583: void unloadUnreferencedResourcesInGroup(...) - owned by the game's startup and shutdown
  line 595: void clearResourceGroup(...) - owned by the game's startup and shutdown
  line 602: void destroyResourceGroup(...) - owned by the game's startup and shutdown
  line 651: void removeResourceLocation(...) - owned by the game's startup and shutdown
  line 691: void declareResource(...) - default argument needs unexported symbol std::map::map
  line 733: void declareResource(...) - returns unbound Ogre type Ogre::ManualResourceLoader (tier 3)
  line 767: Ogre::DataStreamPtr openResource(...) - unsupported return type (Ogre::DataStreamPtr)
  line 782: Ogre::DataStreamListPtr openResources(...) - unsupported return type (Ogre::DataStreamListPtr)
  line 793: Ogre::StringVectorPtr listResourceNames(...) - unsupported return type (Ogre::StringVectorPtr)
  line 801: Ogre::FileInfoListPtr listResourceFileInfo(...) - unsupported return type (Ogre::FileInfoListPtr)
  line 814: Ogre::StringVectorPtr findResourceNames(...) - unsupported return type (Ogre::StringVectorPtr)
  line 845: Ogre::FileInfoListPtr findResourceFileInfo(...) - unsupported return type (Ogre::FileInfoListPtr)
  line 854: Ogre::StringVectorPtr listResourceLocations(...) - unsupported return type (Ogre::StringVectorPtr)
  line 862: Ogre::StringVectorPtr findResourceLocation(...) - unsupported return type (Ogre::StringVectorPtr)
  line 878: Ogre::DataStreamPtr createResource(...) - unsupported return type (Ogre::DataStreamPtr)
  line 908: void addResourceGroupListener(...) - requires a C++ listener implementation
  line 910: void removeResourceGroupListener(...) - requires a C++ listener implementation
  line 955: void shutdownAll(...) - owned by the game's startup and shutdown
  line 967: void _registerResourceManager(...) - internal API (underscore prefix)
  line 975: void _unregisterResourceManager(...) - internal API (underscore prefix)
  line 979: Ogre::ResourceGroupManager::ResourceManagerIterator getResourceManagerIterator(...) - Ogre iterator type
  line 987: void _registerScriptLoader(...) - internal API (underscore prefix)
  line 992: void _unregisterScriptLoader(...) - internal API (underscore prefix)
  line 997: Ogre::ScriptLoader * _findScriptLoader(...) - internal API (underscore prefix)
  line 1002: Ogre::ResourceManager * _getResourceManager(...) - internal API (underscore prefix)
  line 1007: void _notifyResourceCreated(...) - internal API (underscore prefix)
  line 1012: void _notifyResourceRemoved(...) - internal API (underscore prefix)
  line 1016: void _notifyResourceGroupChanged(...) - internal API (underscore prefix)
  line 1022: void _notifyAllResourcesRemoved(...) - internal API (underscore prefix)
  line 1031: void _notifyWorldGeometryStageStarted(...) - internal API (underscore prefix)
  line 1039: void _notifyWorldGeometryStageEnded(...) - internal API (underscore prefix)
  line 1046: Ogre::StringVector getResourceGroups(...) - unsupported return type (Ogre::StringVector)
  line 1053: Ogre::ResourceGroupManager::ResourceDeclarationList getResourceDeclarationList(...) - unsupported return type (Ogre::ResourceGroupManager::ResourceDeclarationList)
  line 1059: const Ogre::ResourceGroupManager::LocationList & getResourceLocationList(...) - unsupported return type (Ogre::ResourceGroupManager::LocationList)
  line 1062: void setLoadingListener(...) - requires a C++ listener implementation
  line 1064: Ogre::ResourceLoadingListener * getLoadingListener(...) - requires a C++ listener implementation
*/

/*
Skipped properties needing manual binding:
  line 264: mutex (boost::recursive_mutex) - unsupported type
*/

// Registration

int ResourceGroupManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.ResourceGroupManager", (void*)getInstance(L, 1));
}

void ResourceGroupManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ResourceGroupManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "createResourceGroup", ResourceGroupManagerBinding::createResourceGroup },
        { "initialiseResourceGroup", ResourceGroupManagerBinding::initialiseResourceGroup },
        { "initialiseAllResourceGroups", ResourceGroupManagerBinding::initialiseAllResourceGroups },
        { "prepareResourceGroup", ResourceGroupManagerBinding::prepareResourceGroup },
        { "loadResourceGroup", ResourceGroupManagerBinding::loadResourceGroup },
        { "isResourceGroupInitialised", ResourceGroupManagerBinding::isResourceGroupInitialised },
        { "isResourceGroupLoaded", ResourceGroupManagerBinding::isResourceGroupLoaded },
        { "resourceGroupExists", ResourceGroupManagerBinding::resourceGroupExists },
        { "addResourceLocation", ResourceGroupManagerBinding::addResourceLocation },
        { "resourceLocationExists", ResourceGroupManagerBinding::resourceLocationExists },
        { "undeclareResource", ResourceGroupManagerBinding::undeclareResource },
        { "resourceExists", ResourceGroupManagerBinding::resourceExists },
        { "resourceExistsInAnyGroup", ResourceGroupManagerBinding::resourceExistsInAnyGroup },
        { "findGroupContainingResource", ResourceGroupManagerBinding::findGroupContainingResource },
        { "resourceModifiedTime", ResourceGroupManagerBinding::resourceModifiedTime },
        { "deleteResource", ResourceGroupManagerBinding::deleteResource },
        { "deleteMatchingResources", ResourceGroupManagerBinding::deleteMatchingResources },
        { "setWorldResourceGroupName", ResourceGroupManagerBinding::setWorldResourceGroupName },
        { "getWorldResourceGroupName", ResourceGroupManagerBinding::getWorldResourceGroupName },
        { "linkWorldGeometryToResourceGroup", ResourceGroupManagerBinding::linkWorldGeometryToResourceGroup },
        { "unlinkWorldGeometryFromResourceGroup", ResourceGroupManagerBinding::unlinkWorldGeometryFromResourceGroup },
        { "isResourceGroupInGlobalPool", ResourceGroupManagerBinding::isResourceGroupInGlobalPool },
        { 0, 0 }
    };

    registerClass(
        L,
        ResourceGroupManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ResourceGroupManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.ResourceGroupManager");
    registerStaticMethod(L, "getSingleton", ResourceGroupManagerBinding::getSingleton);
    registerStaticMethod(L, "getSingletonPtr", ResourceGroupManagerBinding::getSingletonPtr);
    lua_newtable(L);
    lua_pushcfunction(L, ResourceGroupManager_class_index);
    lua_setfield(L, -2, "__index");
    lua_setmetatable(L, -2);
    lua_pop(L, 1);
}

} // namespace KenshiLua
