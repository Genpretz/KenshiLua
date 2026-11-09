// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Radian
// Source: ogre/OgreMath.h class Ogre::Radian
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMath.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/RadianBinding.h"
#include "Bindings/Ogre/DegreeBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Radian* RadianBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Radian>(L, idx, RadianBinding::getMetatableName());
}

bool RadianBinding::read(lua_State* L, int idx, Ogre::Radian& out)
{
    Ogre::Radian* own = testObject<Ogre::Radian>(L, idx, RadianBinding::getMetatableName());
    if (own) { out = *own; return true; }
    Ogre::Degree* degree = testObject<Ogre::Degree>(L, idx, DegreeBinding::getMetatableName());
    if (degree) { out = Ogre::Radian(*degree); return true; }
    return false;
}

// Methods

// Ogre::Radian::valueDegrees() const -> Ogre::Real  [OgreMath.h:60, inline]
int RadianBinding::valueDegrees(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Radian::valueDegrees: %s", error.c_str());
}

// Ogre::Radian::valueRadians() const -> Ogre::Real  [OgreMath.h:61, inline]
int RadianBinding::valueRadians(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Radian::valueRadians: %s", error.c_str());
}

// Ogre::Radian::valueAngleUnits() const -> Ogre::Real  [OgreMath.h:62, inline]
int RadianBinding::valueAngleUnits(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Radian::valueAngleUnits: %s", error.c_str());
}

// Ogre::Radian::operator+(const Ogre::Radian & r) const -> Ogre::Radian  [OgreMath.h:65, inline]
static int Radian_operator_add_0(lua_State* L, Ogre::Radian* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian r;
        if (!RadianBinding::read(L, 2, r)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian result = (*self) + r;
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator+: %s", error.c_str());
}

// Ogre::Radian::operator+(const Ogre::Degree & d) const -> Ogre::Radian  [OgreMath.h:66, inline]
static int Radian_operator_add_1(lua_State* L, Ogre::Radian* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree d;
        if (!DegreeBinding::read(L, 2, d)) return luaL_argerror(L, 2, "Ogre.Degree or Ogre.Radian expected");
        Ogre::Radian result = (*self) + d;
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator+: %s", error.c_str());
}

// Overloads: operator_add(Radian r) and operator_add(Degree d).
int RadianBinding::operator_add(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr) return Radian_operator_add_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr) return Radian_operator_add_1(L, self, argc);
    return luaL_error(L, "Ogre::Radian::operator+: no matching overload; expected operator_add(Radian r) or operator_add(Degree d)");
}

// Ogre::Radian::operator+=(const Ogre::Radian & r) -> Ogre::Radian &  [OgreMath.h:67, inline]
static int Radian_operator_add_assign_0(lua_State* L, Ogre::Radian* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian r;
        if (!RadianBinding::read(L, 2, r)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian& result = (*self) += r;
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator+=: %s", error.c_str());
}

// Ogre::Radian::operator+=(const Ogre::Degree & d) -> Ogre::Radian &  [OgreMath.h:68, inline]
static int Radian_operator_add_assign_1(lua_State* L, Ogre::Radian* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree d;
        if (!DegreeBinding::read(L, 2, d)) return luaL_argerror(L, 2, "Ogre.Degree or Ogre.Radian expected");
        Ogre::Radian& result = (*self) += d;
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator+=: %s", error.c_str());
}

// Overloads: operator_add_assign(Radian r) and operator_add_assign(Degree d).
int RadianBinding::operator_add_assign(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr) return Radian_operator_add_assign_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr) return Radian_operator_add_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Radian::operator+=: no matching overload; expected operator_add_assign(Radian r) or operator_add_assign(Degree d)");
}

// Ogre::Radian::operator-() const -> Ogre::Radian  [OgreMath.h:69, inline]
int RadianBinding::operator_unm(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian result = -(*self);
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator-: %s", error.c_str());
}

// Ogre::Radian::operator-(const Ogre::Radian & r) const -> Ogre::Radian  [OgreMath.h:70, inline]
static int Radian_operator_sub_0(lua_State* L, Ogre::Radian* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian r;
        if (!RadianBinding::read(L, 2, r)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian result = (*self) - r;
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator-: %s", error.c_str());
}

// Ogre::Radian::operator-(const Ogre::Degree & d) const -> Ogre::Radian  [OgreMath.h:71, inline]
static int Radian_operator_sub_1(lua_State* L, Ogre::Radian* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree d;
        if (!DegreeBinding::read(L, 2, d)) return luaL_argerror(L, 2, "Ogre.Degree or Ogre.Radian expected");
        Ogre::Radian result = (*self) - d;
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator-: %s", error.c_str());
}

// Overloads: operator_sub(Radian r) and operator_sub(Degree d).
int RadianBinding::operator_sub(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr) return Radian_operator_sub_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr) return Radian_operator_sub_1(L, self, argc);
    return luaL_error(L, "Ogre::Radian::operator-: no matching overload; expected operator_sub(Radian r) or operator_sub(Degree d)");
}

// Ogre::Radian::operator-=(const Ogre::Radian & r) -> Ogre::Radian &  [OgreMath.h:72, inline]
static int Radian_operator_sub_assign_0(lua_State* L, Ogre::Radian* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian r;
        if (!RadianBinding::read(L, 2, r)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian& result = (*self) -= r;
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator-=: %s", error.c_str());
}

// Ogre::Radian::operator-=(const Ogre::Degree & d) -> Ogre::Radian &  [OgreMath.h:73, inline]
static int Radian_operator_sub_assign_1(lua_State* L, Ogre::Radian* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree d;
        if (!DegreeBinding::read(L, 2, d)) return luaL_argerror(L, 2, "Ogre.Degree or Ogre.Radian expected");
        Ogre::Radian& result = (*self) -= d;
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator-=: %s", error.c_str());
}

// Overloads: operator_sub_assign(Radian r) and operator_sub_assign(Degree d).
int RadianBinding::operator_sub_assign(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr) return Radian_operator_sub_assign_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr) return Radian_operator_sub_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Radian::operator-=: no matching overload; expected operator_sub_assign(Radian r) or operator_sub_assign(Degree d)");
}

// Ogre::Radian::operator*(const Ogre::Radian & f) const -> Ogre::Radian  [OgreMath.h:75, inline]
static int Radian_operator_mul_0(lua_State* L, Ogre::Radian* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian f;
        if (!RadianBinding::read(L, 2, f)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian result = (*self) * f;
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator*: %s", error.c_str());
}

// Ogre::Radian::operator*(Ogre::Real f) const -> Ogre::Radian  [OgreMath.h:74, inline]
static int Radian_operator_mul_1(lua_State* L, Ogre::Radian* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real f = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Radian result = (*self) * f;
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator*: %s", error.c_str());
}

// Overloads: operator_mul(Radian f) and operator_mul(number f).
int RadianBinding::operator_mul(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr) return Radian_operator_mul_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Radian_operator_mul_1(L, self, argc);
    if (argc == 1 && (testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr || testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr)) return Radian_operator_mul_0(L, self, argc);
    return luaL_error(L, "Ogre::Radian::operator*: no matching overload; expected operator_mul(Radian f) or operator_mul(number f)");
}

// __mul with the Ogre.Radian on the right: Ogre::operator*(Ogre::Real, const Ogre::Radian &)
static int Radian_meta_mul(lua_State* L)
{
    if (testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr) return RadianBinding::operator_mul(L);
    if (lua_type(L, 1) == LUA_TNUMBER && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr)
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Radian* rhs = RadianBinding::getInstance(L, 2);
        Ogre::Radian result = lhs * (*rhs);
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    return luaL_error(L, "Ogre.Radian: unsupported operands for *");
}

// Ogre::Radian::operator*=(Ogre::Real f) -> Ogre::Radian &  [OgreMath.h:76, inline]
int RadianBinding::operator_mul_assign(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real f = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Radian& result = (*self) *= f;
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator*=: %s", error.c_str());
}

// Ogre::Radian::operator/(Ogre::Real f) const -> Ogre::Radian  [OgreMath.h:77, inline]
int RadianBinding::operator_div(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real f = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Radian result = (*self) / f;
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator/: %s", error.c_str());
}

// __div with the Ogre.Radian on the right: Ogre::operator/(Ogre::Real, const Ogre::Radian &)
static int Radian_meta_div(lua_State* L)
{
    if (testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr) return RadianBinding::operator_div(L);
    if (lua_type(L, 1) == LUA_TNUMBER && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr)
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Radian* rhs = RadianBinding::getInstance(L, 2);
        Ogre::Radian result = lhs / (*rhs);
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    return luaL_error(L, "Ogre.Radian: unsupported operands for /");
}

// Ogre::Radian::operator/=(Ogre::Real f) -> Ogre::Radian &  [OgreMath.h:78, inline]
int RadianBinding::operator_div_assign(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real f = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Radian& result = (*self) /= f;
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator/=: %s", error.c_str());
}

// Ogre::Radian::operator<(const Ogre::Radian & r) const -> bool  [OgreMath.h:80, inline]
int RadianBinding::operator_lt(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian r;
        if (!RadianBinding::read(L, 2, r)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        bool result = (*self) < r;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator<: %s", error.c_str());
}

// Ogre::Radian::operator<=(const Ogre::Radian & r) const -> bool  [OgreMath.h:81, inline]
int RadianBinding::operator_le(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian r;
        if (!RadianBinding::read(L, 2, r)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        bool result = (*self) <= r;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator<=: %s", error.c_str());
}

// Ogre::Radian::operator==(const Ogre::Radian & r) const -> bool  [OgreMath.h:82, inline]
int RadianBinding::operator_eq(lua_State* L)
{
    Ogre::Radian* self = RadianBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian r;
        if (!RadianBinding::read(L, 2, r)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        bool result = (*self) == r;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Radian::operator==: %s", error.c_str());
}

// Statics and constructors

// Ogre::Radian::Radian(Ogre::Real r = 0) -> void  [OgreMath.h:54, inline]
static int Radian_Radian_0(lua_State* L, int argc)
{
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Ogre::Real r = (Ogre::Real)luaL_checknumber(L, 2);
            Ogre::Radian constructed = Ogre::Radian(r);
            pushValue<Ogre::Radian>(L, constructed, RadianBinding::getMetatableName());
            return 1;
        }
        Ogre::Radian constructed = Ogre::Radian();
        pushValue<Ogre::Radian>(L, constructed, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Radian: %s", error.c_str());
}

// Ogre::Radian::Radian(const Ogre::Degree & d) -> void  [OgreMath.h:55, inline]
static int Radian_Radian_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree d;
        if (!DegreeBinding::read(L, 2, d)) return luaL_argerror(L, 2, "Ogre.Degree or Ogre.Radian expected");
        Ogre::Radian constructed = Ogre::Radian(d);
        pushValue<Ogre::Radian>(L, constructed, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Radian: %s", error.c_str());
}

// Ogre::Radian::Radian(const Ogre::Radian & other) -> void  [OgreMath.h:49, inline]
static int Radian_Radian_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian other;
        if (!RadianBinding::read(L, 2, other)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian constructed = Ogre::Radian(other);
        pushValue<Ogre::Radian>(L, constructed, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Radian: %s", error.c_str());
}

// Overloads: Radian([number r]), Radian(Degree d) and Radian(Radian other).
int RadianBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Radian_Radian_0(L, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Radian_Radian_0(L, argc);
    if (argc == 1 && testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr) return Radian_Radian_1(L, argc);
    if (argc == 1 && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr) return Radian_Radian_2(L, argc);
    return luaL_error(L, "Ogre.Radian: no matching constructor; expected Radian([number r]) or Radian(Degree d) or Radian(Radian other)");
}

/*
Skipped methods needing manual binding:
  line 56: Ogre::Radian & operator_assign(...) - operator
  line 57: Ogre::Radian & operator_assign(...) - operator
  line 58: Ogre::Radian & operator_assign(...) - operator
  line 64: const Ogre::Radian & operator_plus(...) - operator
  line 83: bool operator_ne(...) - operator
  line 84: bool operator_ge(...) - operator
  line 85: bool operator_gt(...) - operator
*/

// Registration

int RadianBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Radian", (void*)getInstance(L, 1));
}

void RadianBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::Radian> },
        { "__tostring", RadianBinding::tostring },
        { "__add", RadianBinding::operator_add },
        { "__unm", RadianBinding::operator_unm },
        { "__sub", RadianBinding::operator_sub },
        { "__mul", Radian_meta_mul },
        { "__div", Radian_meta_div },
        { "__lt", RadianBinding::operator_lt },
        { "__le", RadianBinding::operator_le },
        { "__eq", RadianBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "valueDegrees", RadianBinding::valueDegrees },
        { "valueRadians", RadianBinding::valueRadians },
        { "valueAngleUnits", RadianBinding::valueAngleUnits },
        { "operator_add", RadianBinding::operator_add },
        { "operator_add_assign", RadianBinding::operator_add_assign },
        { "operator_unm", RadianBinding::operator_unm },
        { "operator_sub", RadianBinding::operator_sub },
        { "operator_sub_assign", RadianBinding::operator_sub_assign },
        { "operator_mul", RadianBinding::operator_mul },
        { "operator_mul_assign", RadianBinding::operator_mul_assign },
        { "operator_div", RadianBinding::operator_div },
        { "operator_div_assign", RadianBinding::operator_div_assign },
        { "operator_lt", RadianBinding::operator_lt },
        { "operator_le", RadianBinding::operator_le },
        { "operator_eq", RadianBinding::operator_eq },
        { 0, 0 }
    };

    registerClass(
        L,
        RadianBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, RadianBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Radian");
    registerConstructor(L, RadianBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
