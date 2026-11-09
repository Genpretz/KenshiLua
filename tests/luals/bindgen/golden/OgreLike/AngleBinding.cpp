// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --class Angle
// Source: fx/Fx.h class Fx::Angle
// Model: tools/bindings/models/OgreLike.json
#include "pch.h"
#include <fx/Fx.h>
#include "Bindings/OgreLike/AngleBinding.h"
#include "Bindings/OgreLike/TurnBinding.h"
#include "Bindings/OgreLike/FxBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Fx::Angle* AngleBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Fx::Angle>(L, idx, AngleBinding::getMetatableName());
}

bool AngleBinding::read(lua_State* L, int idx, Fx::Angle& out)
{
    Fx::Angle* own = testObject<Fx::Angle>(L, idx, AngleBinding::getMetatableName());
    if (own) { out = *own; return true; }
    Fx::Turn* turn = testObject<Fx::Turn>(L, idx, TurnBinding::getMetatableName());
    if (turn) { out = Fx::Angle(*turn); return true; }
    return false;
}

// Methods

// Fx::Angle::value() const -> Fx::Real  [Fx.h:43, inline]
int AngleBinding::value(lua_State* L)
{
    Fx::Angle* self = AngleBinding::getInstance(L, 1);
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
    return luaL_error(L, "Fx::Angle::value: %s", error.c_str());
}

// Fx::Angle::operator+(const Fx::Angle & a) const -> Fx::Angle  [Fx.h:44, inline]
static int Angle_operator_add_0(lua_State* L, Fx::Angle* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Fx::Angle a;
        if (!AngleBinding::read(L, 2, a)) return luaL_argerror(L, 2, "Fx.Angle or Fx.Turn expected");
        Fx::Angle result = (*self) + a;
        pushValue<Fx::Angle>(L, result, AngleBinding::getMetatableName());
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Angle::operator+: %s", error.c_str());
}

// Fx::Angle::operator+(const Fx::Turn & t) const -> Fx::Angle  [Fx.h:45, exported]
static int Angle_operator_add_1(lua_State* L, Fx::Angle* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Fx::Turn t;
        if (!TurnBinding::read(L, 2, t)) return luaL_argerror(L, 2, "Fx.Turn or number expected");
        Fx::Angle result = (*self) + t;
        pushValue<Fx::Angle>(L, result, AngleBinding::getMetatableName());
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Angle::operator+: %s", error.c_str());
}

// Overloads: operator_add(Angle a) and operator_add(Turn t).
int AngleBinding::operator_add(lua_State* L)
{
    Fx::Angle* self = AngleBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Fx::Angle>(L, 2, AngleBinding::getMetatableName()) != nullptr) return Angle_operator_add_0(L, self, argc);
    if (argc == 1 && testObject<Fx::Turn>(L, 2, TurnBinding::getMetatableName()) != nullptr) return Angle_operator_add_1(L, self, argc);
    if (argc == 1 && (testObject<Fx::Turn>(L, 2, TurnBinding::getMetatableName()) != nullptr || lua_type(L, 2) == LUA_TNUMBER)) return Angle_operator_add_1(L, self, argc);
    return luaL_error(L, "Fx::Angle::operator+: no matching overload; expected operator_add(Angle a) or operator_add(Turn t)");
}

// Fx::Angle::operator+=(const Fx::Angle & a) -> Fx::Angle &  [Fx.h:46, inline]
int AngleBinding::operator_add_assign(lua_State* L)
{
    Fx::Angle* self = AngleBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Angle a;
        if (!AngleBinding::read(L, 2, a)) return luaL_argerror(L, 2, "Fx.Angle or Fx.Turn expected");
        Fx::Angle& result = (*self) += a;
        pushValue<Fx::Angle>(L, result, AngleBinding::getMetatableName());
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Angle::operator+=: %s", error.c_str());
}

// Fx::Angle::operator*(Fx::Real f) const -> Fx::Angle  [Fx.h:47, inline]
int AngleBinding::operator_mul(lua_State* L)
{
    Fx::Angle* self = AngleBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Real f = (Fx::Real)luaL_checknumber(L, 2);
        Fx::Angle result = (*self) * f;
        pushValue<Fx::Angle>(L, result, AngleBinding::getMetatableName());
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Angle::operator*: %s", error.c_str());
}

// __mul with the Fx.Angle on the right: Fx::operator*(Fx::Real, const Fx::Angle &)
static int Angle_meta_mul(lua_State* L)
{
    if (testObject<Fx::Angle>(L, 1, AngleBinding::getMetatableName()) != nullptr) return AngleBinding::operator_mul(L);
    if (lua_type(L, 1) == LUA_TNUMBER && testObject<Fx::Angle>(L, 2, AngleBinding::getMetatableName()) != nullptr)
    {
        Fx::Real lhs = (Fx::Real)luaL_checknumber(L, 1);
        Fx::Angle* rhs = AngleBinding::getInstance(L, 2);
        Fx::Angle result = lhs * (*rhs);
        pushValue<Fx::Angle>(L, result, AngleBinding::getMetatableName());
        return 1;
    }
    return luaL_error(L, "Fx.Angle: unsupported operands for *");
}

// Fx::Angle::operator<(const Fx::Angle & a) const -> bool  [Fx.h:48, inline]
int AngleBinding::operator_lt(lua_State* L)
{
    Fx::Angle* self = AngleBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Angle a;
        if (!AngleBinding::read(L, 2, a)) return luaL_argerror(L, 2, "Fx.Angle or Fx.Turn expected");
        bool result = (*self) < a;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Angle::operator<: %s", error.c_str());
}

// Fx::Angle::operator==(const Fx::Angle & a) const -> bool  [Fx.h:49, inline]
int AngleBinding::operator_eq(lua_State* L)
{
    Fx::Angle* self = AngleBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Angle a;
        if (!AngleBinding::read(L, 2, a)) return luaL_argerror(L, 2, "Fx.Angle or Fx.Turn expected");
        bool result = (*self) == a;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Angle::operator==: %s", error.c_str());
}

// Statics and constructors

// Fx::Angle::Angle(Fx::Real r = 0) -> void  [Fx.h:41, inline]
static int Angle_Angle_0(lua_State* L, int argc)
{
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Fx::Real r = (Fx::Real)luaL_checknumber(L, 2);
            Fx::Angle constructed = Fx::Angle(r);
            pushValue<Fx::Angle>(L, constructed, AngleBinding::getMetatableName());
            return 1;
        }
        Fx::Angle constructed = Fx::Angle();
        pushValue<Fx::Angle>(L, constructed, AngleBinding::getMetatableName());
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx.Angle: %s", error.c_str());
}

// Fx::Angle::Angle(const Fx::Turn & t) -> void  [Fx.h:42, exported]
static int Angle_Angle_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Fx::Turn t;
        if (!TurnBinding::read(L, 2, t)) return luaL_argerror(L, 2, "Fx.Turn or number expected");
        Fx::Angle constructed = Fx::Angle(t);
        pushValue<Fx::Angle>(L, constructed, AngleBinding::getMetatableName());
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx.Angle: %s", error.c_str());
}

// Fx::Angle::Angle(const Fx::Angle & other) -> void  [Fx.h:37, inline]
static int Angle_Angle_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Fx::Angle other;
        if (!AngleBinding::read(L, 2, other)) return luaL_argerror(L, 2, "Fx.Angle or Fx.Turn expected");
        Fx::Angle constructed = Fx::Angle(other);
        pushValue<Fx::Angle>(L, constructed, AngleBinding::getMetatableName());
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx.Angle: %s", error.c_str());
}

// Overloads: Angle([number r]), Angle(Turn t) and Angle(Angle other).
int AngleBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Angle_Angle_0(L, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Angle_Angle_0(L, argc);
    if (argc == 1 && testObject<Fx::Turn>(L, 2, TurnBinding::getMetatableName()) != nullptr) return Angle_Angle_1(L, argc);
    if (argc == 1 && testObject<Fx::Angle>(L, 2, AngleBinding::getMetatableName()) != nullptr) return Angle_Angle_2(L, argc);
    return luaL_error(L, "Fx.Angle: no matching constructor; expected Angle([number r]) or Angle(Turn t) or Angle(Angle other)");
}

/*
Skipped methods needing manual binding:
  line 50: Fx::Angle & operator_assign(...) - operator
*/

// Registration

int AngleBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Fx.Angle", (void*)getInstance(L, 1));
}

void AngleBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Fx::Angle> },
        { "__tostring", AngleBinding::tostring },
        { "__add", AngleBinding::operator_add },
        { "__mul", Angle_meta_mul },
        { "__lt", AngleBinding::operator_lt },
        { "__eq", AngleBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "value", AngleBinding::value },
        { "operator_add", AngleBinding::operator_add },
        { "operator_add_assign", AngleBinding::operator_add_assign },
        { "operator_mul", AngleBinding::operator_mul },
        { "operator_lt", AngleBinding::operator_lt },
        { "operator_eq", AngleBinding::operator_eq },
        { 0, 0 }
    };

    registerClass(
        L,
        AngleBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, AngleBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Fx.Angle");
    registerConstructor(L, AngleBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
