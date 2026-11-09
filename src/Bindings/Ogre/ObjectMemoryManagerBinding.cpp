// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class ObjectMemoryManager
// Source: ogre/Math/Array/OgreObjectMemoryManager.h class Ogre::ObjectMemoryManager
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/Math/Array/OgreObjectMemoryManager.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/ObjectMemoryManagerBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::ObjectMemoryManager* ObjectMemoryManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::ObjectMemoryManager>(L, idx, ObjectMemoryManagerBinding::getMetatableName());
}

/*
Skipped methods needing manual binding:
  line 88: void _setTwin(...) - internal API (underscore prefix)
  line 91: Ogre::ObjectMemoryManager * getTwin(...) - not in allow list
  line 92: Ogre::SceneMemoryMgrTypes getMemoryManagerType(...) - not in allow list
  line 100: void objectCreated(...) - not in allow list
  line 111: void objectMoved(...) - not in allow list
  line 119: void objectDestroyed(...) - not in allow list
  line 121: void buildDiffList(...) - not in allow list
  line 132: void migrateTo(...) - not in allow list
  line 138: void applyRebase(...) - not in allow list
  line 140: size_t getNumRenderQueues(...) - not in allow list
  line 142: size_t _getTotalRenderQueues(...) - internal API (underscore prefix)
  line 155: size_t getTotalNumObjects(...) - not in allow list
  line 158: Ogre::SceneNode * _getDummyNode(...) - internal API (underscore prefix)
  line 164: void performCleanup(...) - not in allow list
  line 168: size_t getFirstObjectData(...) - not in allow list
  line 171: void buildDiffList(...) - not in allow list
  line 174: void applyRebase(...) - not in allow list
  line 177: void performCleanup(...) - not in allow list
*/

// Registration

int ObjectMemoryManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.ObjectMemoryManager", (void*)getInstance(L, 1));
}

void ObjectMemoryManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ObjectMemoryManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { 0, 0 }
    };

    registerClass(
        L,
        ObjectMemoryManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ObjectMemoryManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
