// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class LodStrategy
// Source: ogre/OgreLodStrategy.h class Ogre::LodStrategy
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreLodStrategy.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/LodStrategyBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::LodStrategy* LodStrategyBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::LodStrategy>(L, idx, LodStrategyBinding::getMetatableName());
}

/*
Skipped methods needing manual binding:
  line 70: Ogre::Real getBaseValue(...) - not in allow list
  line 73: Ogre::Real transformBias(...) - not in allow list
  line 75: void lodUpdateImpl(...) - not in allow list
  line 79: void lodSet(...) - not in allow list
  line 88: Ogre::Real transformUserValue(...) - not in allow list
  line 91: Ogre::Real getValue(...) - not in allow list
  line 94: Ogre::ushort getIndex(...) - not in allow list
  line 97: Ogre::ushort getIndex(...) - not in allow list
  line 100: void sort(...) - not in allow list
  line 103: bool isSorted(...) - not in allow list
  line 106: void assertSorted(...) - not in allow list
  line 109: const Ogre::String & getName(...) - not in allow list
*/

// Registration

int LodStrategyBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.LodStrategy", (void*)getInstance(L, 1));
}

void LodStrategyBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", LodStrategyBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { 0, 0 }
    };

    registerClass(
        L,
        LodStrategyBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, LodStrategyBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
