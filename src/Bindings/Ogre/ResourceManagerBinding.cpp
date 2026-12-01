// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class ResourceManager
// Source: ogre/OgreResourceManager.h class Ogre::ResourceManager
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreResourceManager.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/ResourceManagerBinding.h"
#include "Bindings/Ogre/ResourcePtrBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::ResourceManager* ResourceManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::ResourceManager>(L, idx, ResourceManagerBinding::getMetatableName());
}

// Methods

// Ogre::ResourceManager::createResource(const Ogre::String & name, const Ogre::String & group, bool isManual = false, Ogre::ManualResourceLoader * loader = 0, const Ogre::NameValuePairList * createParams = 0) -> Ogre::ResourcePtr  [OgreResourceManager.h:146, exported, args 3]
int ResourceManagerBinding::createResource(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String group = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            bool isManual = lua_toboolean(L, 4) != 0;
            Ogre::SharedPtr<Ogre::Resource> result = self->createResource(name, group, isManual);
            pushValue<Ogre::SharedPtr<Ogre::Resource> >(L, result, ResourcePtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Resource> result = self->createResource(name, group);
        pushValue<Ogre::SharedPtr<Ogre::Resource> >(L, result, ResourcePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::createResource: %s", error.c_str());
}

// Ogre::ResourceManager::setMemoryBudget(size_t bytes) -> void  [OgreResourceManager.h:176, exported]
int ResourceManagerBinding::setMemoryBudget(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t bytes = (size_t)luaL_checkinteger(L, 2);
        self->setMemoryBudget(bytes);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::setMemoryBudget: %s", error.c_str());
}

// Ogre::ResourceManager::getMemoryBudget() const -> size_t  [OgreResourceManager.h:180, exported]
int ResourceManagerBinding::getMemoryBudget(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getMemoryBudget();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::getMemoryBudget: %s", error.c_str());
}

// Ogre::ResourceManager::getMemoryUsage() const -> size_t  [OgreResourceManager.h:183, inline]
int ResourceManagerBinding::getMemoryUsage(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getMemoryUsage();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::getMemoryUsage: %s", error.c_str());
}

// Ogre::ResourceManager::unload(const Ogre::String & name) -> void  [OgreResourceManager.h:191, exported]
static int ResourceManager_unload_0(lua_State* L, Ogre::ResourceManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->unload(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::unload: %s", error.c_str());
}

// Ogre::ResourceManager::unload(Ogre::ResourceHandle handle) -> void  [OgreResourceManager.h:199, exported]
static int ResourceManager_unload_1(lua_State* L, Ogre::ResourceManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ResourceHandle handle = (Ogre::ResourceHandle)luaL_checkinteger(L, 2);
        self->unload(handle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::unload: %s", error.c_str());
}

// Overloads: unload(string name) and unload(integer handle).
int ResourceManagerBinding::unload(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return ResourceManager_unload_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return ResourceManager_unload_1(L, self, argc);
    return luaL_error(L, "Ogre::ResourceManager::unload: no matching overload; expected unload(string name) or unload(integer handle)");
}

// Ogre::ResourceManager::remove(Ogre::ResourcePtr & r) -> void  [OgreResourceManager.h:276, exported]
static int ResourceManager_remove_0(lua_State* L, Ogre::ResourceManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Resource>* r = checkObject<Ogre::SharedPtr<Ogre::Resource> >(L, 2, ResourcePtrBinding::getMetatableName());
        self->remove(*r);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::remove: %s", error.c_str());
}

// Ogre::ResourceManager::remove(const Ogre::String & name) -> void  [OgreResourceManager.h:295, exported]
static int ResourceManager_remove_1(lua_State* L, Ogre::ResourceManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->remove(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::remove: %s", error.c_str());
}

// Ogre::ResourceManager::remove(Ogre::ResourceHandle handle) -> void  [OgreResourceManager.h:314, exported]
static int ResourceManager_remove_2(lua_State* L, Ogre::ResourceManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ResourceHandle handle = (Ogre::ResourceHandle)luaL_checkinteger(L, 2);
        self->remove(handle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::remove: %s", error.c_str());
}

// Overloads: remove(ResourcePtr r), remove(string name) and remove(integer handle).
int ResourceManagerBinding::remove(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::SharedPtr<Ogre::Resource> >(L, 2, ResourcePtrBinding::getMetatableName()) != nullptr) return ResourceManager_remove_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return ResourceManager_remove_1(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return ResourceManager_remove_2(L, self, argc);
    return luaL_error(L, "Ogre::ResourceManager::remove: no matching overload; expected remove(ResourcePtr r) or remove(string name) or remove(integer handle)");
}

// Ogre::ResourceManager::removeUnreferencedResources(bool reloadableOnly = true) -> void  [OgreResourceManager.h:345, exported]
int ResourceManagerBinding::removeUnreferencedResources(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool reloadableOnly = lua_toboolean(L, 2) != 0;
            self->removeUnreferencedResources(reloadableOnly);
            return 0;
        }
        self->removeUnreferencedResources();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::removeUnreferencedResources: %s", error.c_str());
}

// Ogre::ResourceManager::getResourceByName(const Ogre::String & name, const Ogre::String & groupName = ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME) -> Ogre::ResourcePtr  [OgreResourceManager.h:349, exported]
int ResourceManagerBinding::getResourceByName(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::String groupName = luaL_checkstring(L, 3);
            Ogre::SharedPtr<Ogre::Resource> result = self->getResourceByName(name, groupName);
            pushValue<Ogre::SharedPtr<Ogre::Resource> >(L, result, ResourcePtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Resource> result = self->getResourceByName(name);
        pushValue<Ogre::SharedPtr<Ogre::Resource> >(L, result, ResourcePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::getResourceByName: %s", error.c_str());
}

// Ogre::ResourceManager::getByHandle(Ogre::ResourceHandle handle) -> Ogre::ResourcePtr  [OgreResourceManager.h:352, exported]
int ResourceManagerBinding::getByHandle(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ResourceHandle handle = (Ogre::ResourceHandle)luaL_checkinteger(L, 2);
        Ogre::SharedPtr<Ogre::Resource> result = self->getByHandle(handle);
        pushValue<Ogre::SharedPtr<Ogre::Resource> >(L, result, ResourcePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::getByHandle: %s", error.c_str());
}

// Ogre::ResourceManager::resourceExists(const Ogre::String & name) -> bool  [OgreResourceManager.h:355, inline]
static int ResourceManager_resourceExists_0(lua_State* L, Ogre::ResourceManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        bool result = self->resourceExists(name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::resourceExists: %s", error.c_str());
}

// Ogre::ResourceManager::resourceExists(Ogre::ResourceHandle handle) -> bool  [OgreResourceManager.h:360, inline]
static int ResourceManager_resourceExists_1(lua_State* L, Ogre::ResourceManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ResourceHandle handle = (Ogre::ResourceHandle)luaL_checkinteger(L, 2);
        bool result = self->resourceExists(handle);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::resourceExists: %s", error.c_str());
}

// Overloads: resourceExists(string name) and resourceExists(integer handle).
int ResourceManagerBinding::resourceExists(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return ResourceManager_resourceExists_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return ResourceManager_resourceExists_1(L, self, argc);
    return luaL_error(L, "Ogre::ResourceManager::resourceExists: no matching overload; expected resourceExists(string name) or resourceExists(integer handle)");
}

// Ogre::ResourceManager::prepare(const Ogre::String & name, const Ogre::String & group, bool isManual = false, Ogre::ManualResourceLoader * loader = 0, const Ogre::NameValuePairList * loadParams = 0, bool backgroundThread = false) -> Ogre::ResourcePtr  [OgreResourceManager.h:395, exported, args 3]
int ResourceManagerBinding::prepare(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String group = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            bool isManual = lua_toboolean(L, 4) != 0;
            Ogre::SharedPtr<Ogre::Resource> result = self->prepare(name, group, isManual);
            pushValue<Ogre::SharedPtr<Ogre::Resource> >(L, result, ResourcePtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Resource> result = self->prepare(name, group);
        pushValue<Ogre::SharedPtr<Ogre::Resource> >(L, result, ResourcePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::prepare: %s", error.c_str());
}

// Ogre::ResourceManager::load(const Ogre::String & name, const Ogre::String & group, bool isManual = false, Ogre::ManualResourceLoader * loader = 0, const Ogre::NameValuePairList * loadParams = 0, bool backgroundThread = false) -> Ogre::ResourcePtr  [OgreResourceManager.h:415, exported, args 3]
int ResourceManagerBinding::load(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String group = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            bool isManual = lua_toboolean(L, 4) != 0;
            Ogre::SharedPtr<Ogre::Resource> result = self->load(name, group, isManual);
            pushValue<Ogre::SharedPtr<Ogre::Resource> >(L, result, ResourcePtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Resource> result = self->load(name, group);
        pushValue<Ogre::SharedPtr<Ogre::Resource> >(L, result, ResourcePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::load: %s", error.c_str());
}

// Ogre::ResourceManager::getLoadingOrder() const -> Ogre::Real  [OgreResourceManager.h:459, inline]
int ResourceManagerBinding::getLoadingOrder(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getLoadingOrder();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::getLoadingOrder: %s", error.c_str());
}

// Ogre::ResourceManager::getResourceType() const -> const Ogre::String &  [OgreResourceManager.h:462, inline]
int ResourceManagerBinding::getResourceType(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getResourceType();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::getResourceType: %s", error.c_str());
}

// Ogre::ResourceManager::setVerbose(bool v) -> void  [OgreResourceManager.h:465, inline]
int ResourceManagerBinding::setVerbose(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool v = lua_toboolean(L, 2) != 0;
        self->setVerbose(v);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::setVerbose: %s", error.c_str());
}

// Ogre::ResourceManager::getVerbose() -> bool  [OgreResourceManager.h:468, inline]
int ResourceManagerBinding::getVerbose(lua_State* L)
{
    Ogre::ResourceManager* self = ResourceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getVerbose();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ResourceManager::getVerbose: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 71: const Ogre::StringVector & getScriptPatterns(...) - unsupported return type (Ogre::StringVector)
  line 78: void parseScript(...) - unsupported arg type (Ogre::DataStreamPtr)
  line 164: Ogre::ResourceManager::ResourceCreateOrRetrieveResult createOrRetrieve(...) - unsupported return type (Ogre::ResourceManager::ResourceCreateOrRetrieveResult)
  line 213: void unloadAll(...) - owned by the game's startup and shutdown
  line 226: void reloadAll(...) - owned by the game's startup and shutdown
  line 242: void unloadUnreferencedResources(...) - owned by the game's startup and shutdown
  line 257: void reloadUnreferencedResources(...) - owned by the game's startup and shutdown
  line 329: void removeAll(...) - owned by the game's startup and shutdown
  line 368: void _notifyResourceTouched(...) - internal API (underscore prefix)
  line 373: void _notifyResourceLoaded(...) - internal API (underscore prefix)
  line 378: void _notifyResourceUnloaded(...) - internal API (underscore prefix)
  line 435: const Ogre::StringVector & getScriptPatterns(...) - unsupported return type (Ogre::StringVector)
  line 450: void parseScript(...) - unsupported arg type (Ogre::DataStreamPtr)
  line 489: Ogre::ResourceManager::ResourcePool * getResourcePool(...) - returns unbound Ogre type Ogre::ResourceManager::ResourcePool (tier 3)
  line 491: void destroyResourcePool(...) - owned by the game's startup and shutdown
  line 493: void destroyResourcePool(...) - owned by the game's startup and shutdown
  line 495: void destroyAllResourcePools(...) - owned by the game's startup and shutdown
  line 567: Ogre::ResourceManager::ResourceMapIterator getResourceIterator(...) - Ogre iterator type
  line 146: Ogre::ResourcePtr createResource(...) - returns unbound Ogre type Ogre::ManualResourceLoader (tier 3)
  line 395: Ogre::ResourcePtr prepare(...) - returns unbound Ogre type Ogre::ManualResourceLoader (tier 3)
  line 415: Ogre::ResourcePtr load(...) - returns unbound Ogre type Ogre::ManualResourceLoader (tier 3)
*/

/*
Skipped properties needing manual binding:
  line 123: mutex (boost::recursive_mutex) - unsupported type
*/

// Registration

int ResourceManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.ResourceManager", (void*)getInstance(L, 1));
}

void ResourceManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ResourceManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "createResource", ResourceManagerBinding::createResource },
        { "setMemoryBudget", ResourceManagerBinding::setMemoryBudget },
        { "getMemoryBudget", ResourceManagerBinding::getMemoryBudget },
        { "getMemoryUsage", ResourceManagerBinding::getMemoryUsage },
        { "unload", ResourceManagerBinding::unload },
        { "remove", ResourceManagerBinding::remove },
        { "removeUnreferencedResources", ResourceManagerBinding::removeUnreferencedResources },
        { "getResourceByName", ResourceManagerBinding::getResourceByName },
        { "getByHandle", ResourceManagerBinding::getByHandle },
        { "resourceExists", ResourceManagerBinding::resourceExists },
        { "prepare", ResourceManagerBinding::prepare },
        { "load", ResourceManagerBinding::load },
        { "getLoadingOrder", ResourceManagerBinding::getLoadingOrder },
        { "getResourceType", ResourceManagerBinding::getResourceType },
        { "setVerbose", ResourceManagerBinding::setVerbose },
        { "getVerbose", ResourceManagerBinding::getVerbose },
        { 0, 0 }
    };

    registerClass(
        L,
        ResourceManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ResourceManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
