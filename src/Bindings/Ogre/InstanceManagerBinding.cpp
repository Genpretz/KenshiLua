// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class InstanceManager
// Source: ogre/OgreInstanceManager.h class Ogre::InstanceManager
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreInstanceManager.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/InstanceManagerBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::InstanceManager* InstanceManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::InstanceManager>(L, idx, InstanceManagerBinding::getMetatableName());
}

/*
Skipped methods needing manual binding:
  line 166: const Ogre::IdString getName(...) - not in allow list
  line 168: Ogre::SceneManager * getSceneManager(...) - not in allow list
  line 175: void setInstancesPerBatch(...) - not in allow list
  line 185: void setMaxLookupTableInstances(...) - not in allow list
  line 205: void setNumCustomParams(...) - not in allow list
  line 207: unsigned char getNumCustomParams(...) - not in allow list
  line 211: Ogre::InstanceManager::InstancingTechnique getInstancingTechnique(...) - not in allow list
  line 225: size_t getMaxOrBestNumInstancesPerBatch(...) - not in allow list
  line 229: Ogre::InstancedEntity * createInstancedEntity(...) - not in allow list
  line 238: void cleanupEmptyBatches(...) - not in allow list
  line 263: void defragmentBatches(...) - not in allow list
  line 280: void setSetting(...) - not in allow list
  line 283: bool getSetting(...) - not in allow list
  line 288: bool hasSettings(...) - not in allow list
  line 292: void setBatchesAsStatic(...) - not in allow list
  line 299: void _addToDynamicBatchList(...) - internal API (underscore prefix)
  line 306: void _removeFromDynamicBatchList(...) - internal API (underscore prefix)
  line 311: void _addDirtyStaticBatch(...) - internal API (underscore prefix)
  line 315: void _updateAnimations(...) - internal API (underscore prefix)
  line 319: void _updateDirtyBatchesThread(...) - internal API (underscore prefix)
  line 322: void _updateDirtyBatches(...) - internal API (underscore prefix)
  line 328: Ogre::InstanceManager::InstanceBatchMapIterator getInstanceBatchMapIterator(...) - not in allow list
  line 337: Ogre::InstanceManager::InstanceBatchIterator getInstanceBatchIterator(...) - not in allow list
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
