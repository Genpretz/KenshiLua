// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Degree
// Source: ogre/OgreMath.h class Ogre::Degree
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMath.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/DegreeBinding.h"
#include "Bindings/Ogre/RadianBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Degree* DegreeBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Degree>(L, idx, DegreeBinding::getMetatableName());
}

bool DegreeBinding::read(lua_State* L, int idx, Ogre::Degree& out)
{
    Ogre::Degree* own = testObject<Ogre::Degree>(L, idx, DegreeBinding::getMetatableName());
    if (own) { out = *own; return true; }
    Ogre::Radian* radian = testObject<Ogre::Radian>(L, idx, RadianBinding::getMetatableName());
    if (radian) { out = Ogre::Degree(*radian); return true; }
    return false;
}

// Methods

// Ogre::Degree::valueDegrees() const -> Ogre::Real  [OgreMath.h:111, inline]
int DegreeBinding::valueDegrees(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->valueDegrees();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::valueDegrees: %s", error.c_str());
}

// Ogre::Degree::valueRadians() const -> Ogre::Real  [OgreMath.h:112, inline]
int DegreeBinding::valueRadians(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->valueRadians();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::valueRadians: %s", error.c_str());
}

// Ogre::Degree::valueAngleUnits() const -> Ogre::Real  [OgreMath.h:113, inline]
int DegreeBinding::valueAngleUnits(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->valueAngleUnits();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::valueAngleUnits: %s", error.c_str());
}

// Ogre::Degree::operator+(const Ogre::Degree & d) const -> Ogre::Degree  [OgreMath.h:116, inline]
static int Degree_operator_add_0(lua_State* L, Ogre::Degree* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree d;
        if (!DegreeBinding::read(L, 2, d)) return luaL_argerror(L, 2, "Ogre.Degree or Ogre.Radian expected");
        Ogre::Degree result = (*self) + d;
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator+: %s", error.c_str());
}

// Ogre::Degree::operator+(const Ogre::Radian & r) const -> Ogre::Degree  [OgreMath.h:117, inline]
static int Degree_operator_add_1(lua_State* L, Ogre::Degree* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian r;
        if (!RadianBinding::read(L, 2, r)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Degree result = (*self) + r;
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator+: %s", error.c_str());
}

// Overloads: operator_add(Degree d) and operator_add(Radian r).
int DegreeBinding::operator_add(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr) return Degree_operator_add_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr) return Degree_operator_add_1(L, self, argc);
    return luaL_error(L, "Ogre::Degree::operator+: no matching overload; expected operator_add(Degree d) or operator_add(Radian r)");
}

// Ogre::Degree::operator+=(const Ogre::Degree & d) -> Ogre::Degree &  [OgreMath.h:118, inline]
static int Degree_operator_add_assign_0(lua_State* L, Ogre::Degree* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree d;
        if (!DegreeBinding::read(L, 2, d)) return luaL_argerror(L, 2, "Ogre.Degree or Ogre.Radian expected");
        Ogre::Degree& result = (*self) += d;
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator+=: %s", error.c_str());
}

// Ogre::Degree::operator+=(const Ogre::Radian & r) -> Ogre::Degree &  [OgreMath.h:119, inline]
static int Degree_operator_add_assign_1(lua_State* L, Ogre::Degree* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian r;
        if (!RadianBinding::read(L, 2, r)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Degree& result = (*self) += r;
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator+=: %s", error.c_str());
}

// Overloads: operator_add_assign(Degree d) and operator_add_assign(Radian r).
int DegreeBinding::operator_add_assign(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr) return Degree_operator_add_assign_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr) return Degree_operator_add_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Degree::operator+=: no matching overload; expected operator_add_assign(Degree d) or operator_add_assign(Radian r)");
}

// Ogre::Degree::operator-() const -> Ogre::Degree  [OgreMath.h:120, inline]
int DegreeBinding::operator_unm(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Degree result = -(*self);
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator-: %s", error.c_str());
}

// Ogre::Degree::operator-(const Ogre::Degree & d) const -> Ogre::Degree  [OgreMath.h:121, inline]
static int Degree_operator_sub_0(lua_State* L, Ogre::Degree* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree d;
        if (!DegreeBinding::read(L, 2, d)) return luaL_argerror(L, 2, "Ogre.Degree or Ogre.Radian expected");
        Ogre::Degree result = (*self) - d;
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator-: %s", error.c_str());
}

// Ogre::Degree::operator-(const Ogre::Radian & r) const -> Ogre::Degree  [OgreMath.h:122, inline]
static int Degree_operator_sub_1(lua_State* L, Ogre::Degree* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian r;
        if (!RadianBinding::read(L, 2, r)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Degree result = (*self) - r;
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator-: %s", error.c_str());
}

// Overloads: operator_sub(Degree d) and operator_sub(Radian r).
int DegreeBinding::operator_sub(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr) return Degree_operator_sub_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr) return Degree_operator_sub_1(L, self, argc);
    return luaL_error(L, "Ogre::Degree::operator-: no matching overload; expected operator_sub(Degree d) or operator_sub(Radian r)");
}

// Ogre::Degree::operator-=(const Ogre::Degree & d) -> Ogre::Degree &  [OgreMath.h:123, inline]
static int Degree_operator_sub_assign_0(lua_State* L, Ogre::Degree* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree d;
        if (!DegreeBinding::read(L, 2, d)) return luaL_argerror(L, 2, "Ogre.Degree or Ogre.Radian expected");
        Ogre::Degree& result = (*self) -= d;
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator-=: %s", error.c_str());
}

// Ogre::Degree::operator-=(const Ogre::Radian & r) -> Ogre::Degree &  [OgreMath.h:124, inline]
static int Degree_operator_sub_assign_1(lua_State* L, Ogre::Degree* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian r;
        if (!RadianBinding::read(L, 2, r)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Degree& result = (*self) -= r;
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator-=: %s", error.c_str());
}

// Overloads: operator_sub_assign(Degree d) and operator_sub_assign(Radian r).
int DegreeBinding::operator_sub_assign(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr) return Degree_operator_sub_assign_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr) return Degree_operator_sub_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Degree::operator-=: no matching overload; expected operator_sub_assign(Degree d) or operator_sub_assign(Radian r)");
}

// Ogre::Degree::operator*(const Ogre::Degree & f) const -> Ogre::Degree  [OgreMath.h:126, inline]
static int Degree_operator_mul_0(lua_State* L, Ogre::Degree* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree f;
        if (!DegreeBinding::read(L, 2, f)) return luaL_argerror(L, 2, "Ogre.Degree or Ogre.Radian expected");
        Ogre::Degree result = (*self) * f;
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator*: %s", error.c_str());
}

// Ogre::Degree::operator*(Ogre::Real f) const -> Ogre::Degree  [OgreMath.h:125, inline]
static int Degree_operator_mul_1(lua_State* L, Ogre::Degree* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real f = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Degree result = (*self) * f;
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator*: %s", error.c_str());
}

// Overloads: operator_mul(Degree f) and operator_mul(number f).
int DegreeBinding::operator_mul(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr) return Degree_operator_mul_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Degree_operator_mul_1(L, self, argc);
    if (argc == 1 && (testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr || testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr)) return Degree_operator_mul_0(L, self, argc);
    return luaL_error(L, "Ogre::Degree::operator*: no matching overload; expected operator_mul(Degree f) or operator_mul(number f)");
}

// __mul with the Ogre.Degree on the right: Ogre::operator*(Ogre::Real, const Ogre::Degree &)
static int Degree_meta_mul(lua_State* L)
{
    if (testObject<Ogre::Degree>(L, 1, DegreeBinding::getMetatableName()) != nullptr) return DegreeBinding::operator_mul(L);
    if (lua_type(L, 1) == LUA_TNUMBER && testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr)
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Degree* rhs = DegreeBinding::getInstance(L, 2);
        Ogre::Degree result = lhs * (*rhs);
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    return luaL_error(L, "Ogre.Degree: unsupported operands for *");
}

// Ogre::Degree::operator*=(Ogre::Real f) -> Ogre::Degree &  [OgreMath.h:127, inline]
int DegreeBinding::operator_mul_assign(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real f = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Degree& result = (*self) *= f;
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator*=: %s", error.c_str());
}

// Ogre::Degree::operator/(Ogre::Real f) const -> Ogre::Degree  [OgreMath.h:128, inline]
int DegreeBinding::operator_div(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real f = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Degree result = (*self) / f;
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator/: %s", error.c_str());
}

// __div with the Ogre.Degree on the right: Ogre::operator/(Ogre::Real, const Ogre::Degree &)
static int Degree_meta_div(lua_State* L)
{
    if (testObject<Ogre::Degree>(L, 1, DegreeBinding::getMetatableName()) != nullptr) return DegreeBinding::operator_div(L);
    if (lua_type(L, 1) == LUA_TNUMBER && testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr)
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Degree* rhs = DegreeBinding::getInstance(L, 2);
        Ogre::Degree result = lhs / (*rhs);
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    return luaL_error(L, "Ogre.Degree: unsupported operands for /");
}

// Ogre::Degree::operator/=(Ogre::Real f) -> Ogre::Degree &  [OgreMath.h:129, inline]
int DegreeBinding::operator_div_assign(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real f = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Degree& result = (*self) /= f;
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator/=: %s", error.c_str());
}

// Ogre::Degree::operator<(const Ogre::Degree & d) const -> bool  [OgreMath.h:131, inline]
int DegreeBinding::operator_lt(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Degree d;
        if (!DegreeBinding::read(L, 2, d)) return luaL_argerror(L, 2, "Ogre.Degree or Ogre.Radian expected");
        bool result = (*self) < d;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator<: %s", error.c_str());
}

// Ogre::Degree::operator<=(const Ogre::Degree & d) const -> bool  [OgreMath.h:132, inline]
int DegreeBinding::operator_le(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Degree d;
        if (!DegreeBinding::read(L, 2, d)) return luaL_argerror(L, 2, "Ogre.Degree or Ogre.Radian expected");
        bool result = (*self) <= d;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator<=: %s", error.c_str());
}

// Ogre::Degree::operator==(const Ogre::Degree & d) const -> bool  [OgreMath.h:133, inline]
int DegreeBinding::operator_eq(lua_State* L)
{
    Ogre::Degree* self = DegreeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Degree d;
        if (!DegreeBinding::read(L, 2, d)) return luaL_argerror(L, 2, "Ogre.Degree or Ogre.Radian expected");
        bool result = (*self) == d;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Degree::operator==: %s", error.c_str());
}

// Statics and constructors

// Ogre::Degree::Degree(Ogre::Real d = 0) -> void  [OgreMath.h:105, inline]
static int Degree_Degree_0(lua_State* L, int argc)
{
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Ogre::Real d = (Ogre::Real)luaL_checknumber(L, 2);
            Ogre::Degree constructed = Ogre::Degree(d);
            pushValue<Ogre::Degree>(L, constructed, DegreeBinding::getMetatableName());
            return 1;
        }
        Ogre::Degree constructed = Ogre::Degree();
        pushValue<Ogre::Degree>(L, constructed, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Degree: %s", error.c_str());
}

// Ogre::Degree::Degree(const Ogre::Radian & r) -> void  [OgreMath.h:106, inline]
static int Degree_Degree_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian r;
        if (!RadianBinding::read(L, 2, r)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Degree constructed = Ogre::Degree(r);
        pushValue<Ogre::Degree>(L, constructed, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Degree: %s", error.c_str());
}

// Ogre::Degree::Degree(const Ogre::Degree & other) -> void  [OgreMath.h:100, inline]
static int Degree_Degree_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree other;
        if (!DegreeBinding::read(L, 2, other)) return luaL_argerror(L, 2, "Ogre.Degree or Ogre.Radian expected");
        Ogre::Degree constructed = Ogre::Degree(other);
        pushValue<Ogre::Degree>(L, constructed, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Degree: %s", error.c_str());
}

// Overloads: Degree([number d]), Degree(Radian r) and Degree(Degree other).
int DegreeBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Degree_Degree_0(L, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Degree_Degree_0(L, argc);
    if (argc == 1 && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr) return Degree_Degree_1(L, argc);
    if (argc == 1 && testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr) return Degree_Degree_2(L, argc);
    return luaL_error(L, "Ogre.Degree: no matching constructor; expected Degree([number d]) or Degree(Radian r) or Degree(Degree other)");
}

/*
Skipped methods needing manual binding:
  line 107: Ogre::Degree & operator_assign(...) - operator
  line 108: Ogre::Degree & operator_assign(...) - operator
  line 109: Ogre::Degree & operator_assign(...) - operator
  line 115: const Ogre::Degree & operator_plus(...) - operator
  line 134: bool operator_ne(...) - operator
  line 135: bool operator_ge(...) - operator
  line 136: bool operator_gt(...) - operator
*/

// Registration

int DegreeBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Degree", (void*)getInstance(L, 1));
}

void DegreeBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::Degree> },
        { "__tostring", DegreeBinding::tostring },
        { "__add", DegreeBinding::operator_add },
        { "__unm", DegreeBinding::operator_unm },
        { "__sub", DegreeBinding::operator_sub },
        { "__mul", Degree_meta_mul },
        { "__div", Degree_meta_div },
        { "__lt", DegreeBinding::operator_lt },
        { "__le", DegreeBinding::operator_le },
        { "__eq", DegreeBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "valueDegrees", DegreeBinding::valueDegrees },
        { "valueRadians", DegreeBinding::valueRadians },
        { "valueAngleUnits", DegreeBinding::valueAngleUnits },
        { "operator_add", DegreeBinding::operator_add },
        { "operator_add_assign", DegreeBinding::operator_add_assign },
        { "operator_unm", DegreeBinding::operator_unm },
        { "operator_sub", DegreeBinding::operator_sub },
        { "operator_sub_assign", DegreeBinding::operator_sub_assign },
        { "operator_mul", DegreeBinding::operator_mul },
        { "operator_mul_assign", DegreeBinding::operator_mul_assign },
        { "operator_div", DegreeBinding::operator_div },
        { "operator_div_assign", DegreeBinding::operator_div_assign },
        { "operator_lt", DegreeBinding::operator_lt },
        { "operator_le", DegreeBinding::operator_le },
        { "operator_eq", DegreeBinding::operator_eq },
        { 0, 0 }
    };

    registerClass(
        L,
        DegreeBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, DegreeBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Degree");
    registerConstructor(L, DegreeBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
