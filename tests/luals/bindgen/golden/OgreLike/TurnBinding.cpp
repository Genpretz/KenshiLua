// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --class Turn
// Source: fx/Fx.h class Fx::Turn
// Model: tools/bindings/models/OgreLike.json
#include "pch.h"
#include <fx/Fx.h>
#include "Bindings/OgreLike/TurnBinding.h"
#include "Bindings/OgreLike/FxBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Fx::Turn* TurnBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Fx::Turn>(L, idx, TurnBinding::getMetatableName());
}

bool TurnBinding::read(lua_State* L, int idx, Fx::Turn& out)
{
    Fx::Turn* own = testObject<Fx::Turn>(L, idx, TurnBinding::getMetatableName());
    if (own) { out = *own; return true; }
    if (lua_type(L, idx) == LUA_TNUMBER) { out = Fx::Turn((Fx::Real)lua_tonumber(L, idx)); return true; }
    return false;
}

// Methods

// Fx::Turn::value() const -> Fx::Real  [Fx.h:58, inline]
int TurnBinding::value(lua_State* L)
{
    Fx::Turn* self = TurnBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Real result = self->value();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Turn::value: %s", error.c_str());
}

// Statics and constructors

// Fx::Turn::Turn(Fx::Real d = 0) -> void  [Fx.h:57, inline]
static int Turn_Turn_0(lua_State* L, int argc)
{
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Fx::Real d = (Fx::Real)luaL_checknumber(L, 2);
            Fx::Turn constructed = Fx::Turn(d);
            pushValue<Fx::Turn>(L, constructed, TurnBinding::getMetatableName());
            return 1;
        }
        Fx::Turn constructed = Fx::Turn();
        pushValue<Fx::Turn>(L, constructed, TurnBinding::getMetatableName());
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx.Turn: %s", error.c_str());
}

// Fx::Turn::Turn(const Fx::Turn & other) -> void  [Fx.h:53, inline]
static int Turn_Turn_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Fx::Turn other;
        if (!TurnBinding::read(L, 2, other)) return luaL_argerror(L, 2, "Fx.Turn or number expected");
        Fx::Turn constructed = Fx::Turn(other);
        pushValue<Fx::Turn>(L, constructed, TurnBinding::getMetatableName());
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx.Turn: %s", error.c_str());
}

// Overloads: Turn([number d]) and Turn(Turn other).
int TurnBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Turn_Turn_0(L, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Turn_Turn_0(L, argc);
    if (argc == 1 && testObject<Fx::Turn>(L, 2, TurnBinding::getMetatableName()) != nullptr) return Turn_Turn_1(L, argc);
    return luaL_error(L, "Fx.Turn: no matching constructor; expected Turn([number d]) or Turn(Turn other)");
}

// Registration

int TurnBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Fx.Turn", (void*)getInstance(L, 1));
}

void TurnBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Fx::Turn> },
        { "__tostring", TurnBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "value", TurnBinding::value },
        { 0, 0 }
    };

    registerClass(
        L,
        TurnBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, TurnBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Fx.Turn");
    registerConstructor(L, TurnBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
