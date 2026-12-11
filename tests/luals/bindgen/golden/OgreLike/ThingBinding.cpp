// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --class Thing
// Source: fx/Fx.h class Fx::Thing
// Model: tools/bindings/models/OgreLike.json
#include "pch.h"
#include <fx/Fx.h>
#include "Bindings/OgreLike/ThingBinding.h"
#include "Bindings/OgreLike/FxBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Fx::Thing* ThingBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Fx::Thing>(L, idx, ThingBinding::getMetatableName());
}

/*
Skipped methods needing manual binding:
  line 76: Fx::uint32 getId(...) - not in allow list
*/

// Registration

int ThingBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Fx.Thing", (void*)getInstance(L, 1));
}

void ThingBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ThingBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { 0, 0 }
    };

    registerClass(
        L,
        ThingBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ThingBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
