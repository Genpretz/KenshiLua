// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class InstanceManager
// Source: ogre/OgreInstanceManager.h class Ogre::InstanceManager
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreInstanceManager.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/InstanceManagerBinding.h"
#include "Bindings/Ogre/IdStringBinding.h"
#include "Bindings/Ogre/InstancedEntityBinding.h"
#include "Bindings/Ogre/SceneManagerBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::InstanceManager* InstanceManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::InstanceManager>(L, idx, InstanceManagerBinding::getMetatableName());
}

// Methods

// Ogre::InstanceManager::getName() const -> const Ogre::IdString  [OgreInstanceManager.h:174, inline]
int InstanceManagerBinding::getName(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::IdString result = self->getName();
        pushValue<Ogre::IdString>(L, result, IdStringBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::getName: %s", error.c_str());
}

// Ogre::InstanceManager::getSceneManager() const -> Ogre::SceneManager *  [OgreInstanceManager.h:176, inline]
int InstanceManagerBinding::getSceneManager(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneManager* result = self->getSceneManager();
        pushObject<Ogre::SceneManager>(L, result, SceneManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::getSceneManager: %s", error.c_str());
}

// Ogre::InstanceManager::setInstancesPerBatch(size_t instancesPerBatch) -> void  [OgreInstanceManager.h:183, exported]
int InstanceManagerBinding::setInstancesPerBatch(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t instancesPerBatch = (size_t)luaL_checkinteger(L, 2);
        self->setInstancesPerBatch(instancesPerBatch);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::setInstancesPerBatch: %s", error.c_str());
}

// Ogre::InstanceManager::setMaxLookupTableInstances(size_t maxLookupTableInstances) -> void  [OgreInstanceManager.h:193, exported]
int InstanceManagerBinding::setMaxLookupTableInstances(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t maxLookupTableInstances = (size_t)luaL_checkinteger(L, 2);
        self->setMaxLookupTableInstances(maxLookupTableInstances);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::setMaxLookupTableInstances: %s", error.c_str());
}

// Ogre::InstanceManager::setNumCustomParams(unsigned char numCustomParams) -> void  [OgreInstanceManager.h:213, exported]
int InstanceManagerBinding::setNumCustomParams(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned char numCustomParams = (unsigned char)luaL_checkinteger(L, 2);
        self->setNumCustomParams(numCustomParams);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::setNumCustomParams: %s", error.c_str());
}

// Ogre::InstanceManager::getNumCustomParams() const -> unsigned char  [OgreInstanceManager.h:215, inline]
int InstanceManagerBinding::getNumCustomParams(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned char result = self->getNumCustomParams();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::getNumCustomParams: %s", error.c_str());
}

// Ogre::InstanceManager::getInstancingTechnique() const -> Ogre::InstanceManager::InstancingTechnique  [OgreInstanceManager.h:219, inline]
int InstanceManagerBinding::getInstancingTechnique(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::InstanceManager::InstancingTechnique result = self->getInstancingTechnique();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::getInstancingTechnique: %s", error.c_str());
}

// Ogre::InstanceManager::getMaxOrBestNumInstancesPerBatch(const Ogre::String & materialName, size_t suggestedSize, Ogre::uint16 flags) -> size_t  [OgreInstanceManager.h:233, exported]
int InstanceManagerBinding::getMaxOrBestNumInstancesPerBatch(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String materialName = luaL_checkstring(L, 2);
        size_t suggestedSize = (size_t)luaL_checkinteger(L, 3);
        Ogre::uint16 flags = (Ogre::uint16)luaL_checkinteger(L, 4);
        size_t result = self->getMaxOrBestNumInstancesPerBatch(materialName, suggestedSize, flags);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::getMaxOrBestNumInstancesPerBatch: %s", error.c_str());
}

// Ogre::InstanceManager::createInstancedEntity(const Ogre::String & materialName, Ogre::SceneMemoryMgrTypes sceneType = SCENE_DYNAMIC) -> Ogre::InstancedEntity *  [OgreInstanceManager.h:237, exported]
int InstanceManagerBinding::createInstancedEntity(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String materialName = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::SceneMemoryMgrTypes sceneType = (Ogre::SceneMemoryMgrTypes)luaL_checkinteger(L, 3);
            Ogre::InstancedEntity* result = self->createInstancedEntity(materialName, sceneType);
            pushObject<Ogre::InstancedEntity>(L, result, InstancedEntityBinding::getMetatableName());
            return 1;
        }
        Ogre::InstancedEntity* result = self->createInstancedEntity(materialName);
        pushObject<Ogre::InstancedEntity>(L, result, InstancedEntityBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::createInstancedEntity: %s", error.c_str());
}

// Ogre::InstanceManager::cleanupEmptyBatches() -> void  [OgreInstanceManager.h:246, exported]
int InstanceManagerBinding::cleanupEmptyBatches(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->cleanupEmptyBatches();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::cleanupEmptyBatches: %s", error.c_str());
}

// Ogre::InstanceManager::defragmentBatches(bool optimizeCulling) -> void  [OgreInstanceManager.h:271, exported]
int InstanceManagerBinding::defragmentBatches(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool optimizeCulling = lua_toboolean(L, 2) != 0;
        self->defragmentBatches(optimizeCulling);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::defragmentBatches: %s", error.c_str());
}

// Ogre::InstanceManager::setSetting(Ogre::InstanceManager::BatchSettingId id, bool enabled, Ogre::IdString materialName = IdString()) -> void  [OgreInstanceManager.h:288, exported]
int InstanceManagerBinding::setSetting(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::InstanceManager::BatchSettingId id = (Ogre::InstanceManager::BatchSettingId)luaL_checkinteger(L, 2);
        bool enabled = lua_toboolean(L, 3) != 0;
        if (argc >= 3)
        {
            Ogre::IdString materialName;
            if (!IdStringBinding::read(L, 4, materialName)) return luaL_argerror(L, 4, "Ogre.IdString or string or number expected");
            OgreBindings::checkBatchSettingId(L, (int)id, "Ogre::InstanceManager::setSetting");
            self->setSetting(id, enabled, materialName);
            return 0;
        }
        OgreBindings::checkBatchSettingId(L, (int)id, "Ogre::InstanceManager::setSetting");
        self->setSetting(id, enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::setSetting: %s", error.c_str());
}

// Ogre::InstanceManager::getSetting(Ogre::InstanceManager::BatchSettingId id, Ogre::IdString materialName) const -> bool  [OgreInstanceManager.h:291, exported]
int InstanceManagerBinding::getSetting(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::InstanceManager::BatchSettingId id = (Ogre::InstanceManager::BatchSettingId)luaL_checkinteger(L, 2);
        Ogre::IdString materialName;
        if (!IdStringBinding::read(L, 3, materialName)) return luaL_argerror(L, 3, "Ogre.IdString or string or number expected");
        OgreBindings::checkBatchSettingId(L, (int)id, "Ogre::InstanceManager::getSetting");
        bool result = self->getSetting(id, materialName);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::getSetting: %s", error.c_str());
}

// Ogre::InstanceManager::hasSettings(Ogre::IdString materialName) const -> bool  [OgreInstanceManager.h:296, inline]
int InstanceManagerBinding::hasSettings(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::IdString materialName;
        if (!IdStringBinding::read(L, 2, materialName)) return luaL_argerror(L, 2, "Ogre.IdString or string or number expected");
        bool result = self->hasSettings(materialName);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::hasSettings: %s", error.c_str());
}

// Ogre::InstanceManager::setBatchesAsStatic(bool bStatic) -> void  [OgreInstanceManager.h:300, exported]
int InstanceManagerBinding::setBatchesAsStatic(lua_State* L)
{
    Ogre::InstanceManager* self = InstanceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool bStatic = lua_toboolean(L, 2) != 0;
        self->setBatchesAsStatic(bStatic);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstanceManager::setBatchesAsStatic: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 309: void setRenderQueueGroup(...) - not exported from OgreMain_x64
  line 316: void _addToDynamicBatchList(...) - internal API (underscore prefix)
  line 323: void _removeFromDynamicBatchList(...) - internal API (underscore prefix)
  line 328: void _addDirtyStaticBatch(...) - internal API (underscore prefix)
  line 332: void _updateAnimations(...) - internal API (underscore prefix)
  line 336: void _updateDirtyBatchesThread(...) - internal API (underscore prefix)
  line 339: void _updateDirtyBatches(...) - internal API (underscore prefix)
  line 345: Ogre::InstanceManager::InstanceBatchMapIterator getInstanceBatchMapIterator(...) - Ogre iterator type
  line 354: Ogre::InstanceManager::InstanceBatchIterator getInstanceBatchIterator(...) - Ogre iterator type
*/

// Registration

int InstanceManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.InstanceManager", (void*)getInstance(L, 1));
}

void InstanceManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", InstanceManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getName", InstanceManagerBinding::getName },
        { "getSceneManager", InstanceManagerBinding::getSceneManager },
        { "setInstancesPerBatch", InstanceManagerBinding::setInstancesPerBatch },
        { "setMaxLookupTableInstances", InstanceManagerBinding::setMaxLookupTableInstances },
        { "setNumCustomParams", InstanceManagerBinding::setNumCustomParams },
        { "getNumCustomParams", InstanceManagerBinding::getNumCustomParams },
        { "getInstancingTechnique", InstanceManagerBinding::getInstancingTechnique },
        { "getMaxOrBestNumInstancesPerBatch", InstanceManagerBinding::getMaxOrBestNumInstancesPerBatch },
        { "createInstancedEntity", InstanceManagerBinding::createInstancedEntity },
        { "cleanupEmptyBatches", InstanceManagerBinding::cleanupEmptyBatches },
        { "defragmentBatches", InstanceManagerBinding::defragmentBatches },
        { "setSetting", InstanceManagerBinding::setSetting },
        { "getSetting", InstanceManagerBinding::getSetting },
        { "hasSettings", InstanceManagerBinding::hasSettings },
        { "setBatchesAsStatic", InstanceManagerBinding::setBatchesAsStatic },
        { 0, 0 }
    };

    registerClass(
        L,
        InstanceManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, InstanceManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
