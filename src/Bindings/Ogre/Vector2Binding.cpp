// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Vector2
// Source: ogre/OgreVector2.h class Ogre::Vector2
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreVector2.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/Vector2Binding.h"
#include "Bindings/Ogre/DegreeBinding.h"
#include "Bindings/Ogre/RadianBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (table math type; the receiver is read into a stack temporary)

static void Vector2_store(lua_State* L, int idx, const Ogre::Vector2& value)
{
    lua_pushnumber(L, (lua_Number)value.x); lua_setfield(L, idx, "x");
    lua_pushnumber(L, (lua_Number)value.y); lua_setfield(L, idx, "y");
}

static int Vector2_index(lua_State* L)
{
    if (lua_type(L, 2) == LUA_TNUMBER)
    {
        Ogre::Vector2 self;
        checkVector2(L, 1, self);
        int i = (int)lua_tointeger(L, 2);
        if (i < 1 || i > 2) return luaL_error(L, "Ogre.Vector2 index out of range (1-2)");
        lua_pushnumber(L, (lua_Number)self[(size_t)(i - 1)]);
        return 1;
    }
    return genericPropertyIndex(L);
}

static int Vector2_newindex(lua_State* L)
{
    if (lua_type(L, 2) == LUA_TNUMBER)
    {
        Ogre::Vector2 self;
        checkVector2(L, 1, self);
        int i = (int)lua_tointeger(L, 2);
        if (i < 1 || i > 2) return luaL_error(L, "Ogre.Vector2 index out of range (1-2)");
        self[(size_t)(i - 1)] = (Ogre::Real)luaL_checknumber(L, 3);
        Vector2_store(L, 1, self);
        return 0;
    }
    return tablePropertyNewIndex(L);
}

// Getters and setters

// Ogre::Vector2::x: Ogre::Real  [OgreVector2.h:54]
static int Vector2_get_x(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.x);
    return 1;
}

static int Vector2_set_x(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self.x = value;
    Vector2_store(L, 1, self);
    return 0;
}

// Ogre::Vector2::y: Ogre::Real  [OgreVector2.h:54]
static int Vector2_get_y(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.y);
    return 1;
}

static int Vector2_set_y(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self.y = value;
    Vector2_store(L, 1, self);
    return 0;
}

// Methods

// Ogre::Vector2::swap(Ogre::Vector2 & other) -> void  [OgreVector2.h:94, inline]
int Vector2Binding::swap(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 other;
        checkVector2(L, 2, other);
        self.swap(other);
        Vector2_store(L, 1, self);
        storeVector2(L, 2, other);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::swap: %s", error.c_str());
}

// Ogre::Vector2::operator[](const size_t i) const -> Ogre::Real  [OgreVector2.h:100, inline]
int Vector2Binding::operator_index(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        size_t i = (size_t)luaL_checkinteger(L, 2);
        Ogre::Real result = self[i];
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator[]: %s", error.c_str());
}

// Ogre::Vector2::operator==(const Ogre::Vector2 & rkVector) const -> bool  [OgreVector2.h:145, inline]
int Vector2Binding::operator_eq(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 rkVector;
        checkVector2(L, 2, rkVector);
        bool result = self == rkVector;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator==: %s", error.c_str());
}

// Ogre::Vector2::operator+(const Ogre::Vector2 & rkVector) const -> Ogre::Vector2  [OgreVector2.h:156, inline]
int Vector2Binding::operator_add(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 rkVector;
        checkVector2(L, 2, rkVector);
        Ogre::Vector2 result = self + rkVector;
        pushVector2(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator+: %s", error.c_str());
}

// __add with the Ogre.Vector2 on the right: Ogre::operator+(const Ogre::Real, const Ogre::Vector2 &)
static int Vector2_meta_add(lua_State* L)
{
    if (lua_istable(L, 1)) return Vector2Binding::operator_add(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Vector2 rhs;
        checkVector2(L, 2, rhs);
        Ogre::Vector2 result = lhs + rhs;
        pushVector2(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.Vector2: unsupported operands for +");
}

// Ogre::Vector2::operator-(const Ogre::Vector2 & rkVector) const -> Ogre::Vector2  [OgreVector2.h:163, inline]
int Vector2Binding::operator_sub(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 rkVector;
        checkVector2(L, 2, rkVector);
        Ogre::Vector2 result = self - rkVector;
        pushVector2(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator-: %s", error.c_str());
}

// __sub with the Ogre.Vector2 on the right: Ogre::operator-(const Ogre::Real, const Ogre::Vector2 &)
static int Vector2_meta_sub(lua_State* L)
{
    if (lua_istable(L, 1)) return Vector2Binding::operator_sub(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Vector2 rhs;
        checkVector2(L, 2, rhs);
        Ogre::Vector2 result = lhs - rhs;
        pushVector2(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.Vector2: unsupported operands for -");
}

// Ogre::Vector2::operator*(const Ogre::Vector2 & rhs) const -> Ogre::Vector2  [OgreVector2.h:177, inline]
static int Vector2_operator_mul_0(lua_State* L, Ogre::Vector2& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector2 rhs;
        checkVector2(L, 2, rhs);
        Ogre::Vector2 result = self * rhs;
        pushVector2(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator*: %s", error.c_str());
}

// Ogre::Vector2::operator*(const Ogre::Real fScalar) const -> Ogre::Vector2  [OgreVector2.h:170, inline]
static int Vector2_operator_mul_1(lua_State* L, Ogre::Vector2& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector2 result = self * fScalar;
        pushVector2(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator*: %s", error.c_str());
}

// Overloads: operator_mul(Vector2 rhs) and operator_mul(number fScalar).
int Vector2Binding::operator_mul(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector2_operator_mul_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector2_operator_mul_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector2::operator*: no matching overload; expected operator_mul(Vector2 rhs) or operator_mul(number fScalar)");
}

// __mul with the Ogre.Vector2 on the right: Ogre::operator*(const Ogre::Real, const Ogre::Vector2 &)
static int Vector2_meta_mul(lua_State* L)
{
    if (lua_istable(L, 1)) return Vector2Binding::operator_mul(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Vector2 rhs;
        checkVector2(L, 2, rhs);
        Ogre::Vector2 result = lhs * rhs;
        pushVector2(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.Vector2: unsupported operands for *");
}

// Ogre::Vector2::operator/(const Ogre::Vector2 & rhs) const -> Ogre::Vector2  [OgreVector2.h:195, inline]
static int Vector2_operator_div_0(lua_State* L, Ogre::Vector2& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector2 rhs;
        checkVector2(L, 2, rhs);
        Ogre::Vector2 result = self / rhs;
        pushVector2(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator/: %s", error.c_str());
}

// Ogre::Vector2::operator/(const Ogre::Real fScalar) const -> Ogre::Vector2  [OgreVector2.h:184, inline]
static int Vector2_operator_div_1(lua_State* L, Ogre::Vector2& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector2 result = self / fScalar;
        pushVector2(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator/: %s", error.c_str());
}

// Overloads: operator_div(Vector2 rhs) and operator_div(number fScalar).
int Vector2Binding::operator_div(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector2_operator_div_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector2_operator_div_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector2::operator/: no matching overload; expected operator_div(Vector2 rhs) or operator_div(number fScalar)");
}

// __div with the Ogre.Vector2 on the right: Ogre::operator/(const Ogre::Real, const Ogre::Vector2 &)
static int Vector2_meta_div(lua_State* L)
{
    if (lua_istable(L, 1)) return Vector2Binding::operator_div(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Vector2 rhs;
        checkVector2(L, 2, rhs);
        Ogre::Vector2 result = lhs / rhs;
        pushVector2(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.Vector2: unsupported operands for /");
}

// Ogre::Vector2::operator-() const -> Ogre::Vector2  [OgreVector2.h:207, inline]
int Vector2Binding::operator_unm(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 result = -self;
        pushVector2(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator-: %s", error.c_str());
}

// Ogre::Vector2::operator+=(const Ogre::Vector2 & rkVector) -> Ogre::Vector2 &  [OgreVector2.h:256, inline]
static int Vector2_operator_add_assign_0(lua_State* L, Ogre::Vector2& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector2 rkVector;
        checkVector2(L, 2, rkVector);
        Ogre::Vector2& result = self += rkVector;
        pushVector2(L, result);
        Vector2_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator+=: %s", error.c_str());
}

// Ogre::Vector2::operator+=(const Ogre::Real fScaler) -> Ogre::Vector2 &  [OgreVector2.h:264, inline]
static int Vector2_operator_add_assign_1(lua_State* L, Ogre::Vector2& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScaler = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector2& result = self += fScaler;
        pushVector2(L, result);
        Vector2_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator+=: %s", error.c_str());
}

// Overloads: operator_add_assign(Vector2 rkVector) and operator_add_assign(number fScaler).
int Vector2Binding::operator_add_assign(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector2_operator_add_assign_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector2_operator_add_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector2::operator+=: no matching overload; expected operator_add_assign(Vector2 rkVector) or operator_add_assign(number fScaler)");
}

// Ogre::Vector2::operator-=(const Ogre::Vector2 & rkVector) -> Ogre::Vector2 &  [OgreVector2.h:272, inline]
static int Vector2_operator_sub_assign_0(lua_State* L, Ogre::Vector2& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector2 rkVector;
        checkVector2(L, 2, rkVector);
        Ogre::Vector2& result = self -= rkVector;
        pushVector2(L, result);
        Vector2_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator-=: %s", error.c_str());
}

// Ogre::Vector2::operator-=(const Ogre::Real fScaler) -> Ogre::Vector2 &  [OgreVector2.h:280, inline]
static int Vector2_operator_sub_assign_1(lua_State* L, Ogre::Vector2& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScaler = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector2& result = self -= fScaler;
        pushVector2(L, result);
        Vector2_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator-=: %s", error.c_str());
}

// Overloads: operator_sub_assign(Vector2 rkVector) and operator_sub_assign(number fScaler).
int Vector2Binding::operator_sub_assign(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector2_operator_sub_assign_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector2_operator_sub_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector2::operator-=: no matching overload; expected operator_sub_assign(Vector2 rkVector) or operator_sub_assign(number fScaler)");
}

// Ogre::Vector2::operator*=(const Ogre::Vector2 & rkVector) -> Ogre::Vector2 &  [OgreVector2.h:296, inline]
static int Vector2_operator_mul_assign_0(lua_State* L, Ogre::Vector2& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector2 rkVector;
        checkVector2(L, 2, rkVector);
        Ogre::Vector2& result = self *= rkVector;
        pushVector2(L, result);
        Vector2_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator*=: %s", error.c_str());
}

// Ogre::Vector2::operator*=(const Ogre::Real fScalar) -> Ogre::Vector2 &  [OgreVector2.h:288, inline]
static int Vector2_operator_mul_assign_1(lua_State* L, Ogre::Vector2& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector2& result = self *= fScalar;
        pushVector2(L, result);
        Vector2_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator*=: %s", error.c_str());
}

// Overloads: operator_mul_assign(Vector2 rkVector) and operator_mul_assign(number fScalar).
int Vector2Binding::operator_mul_assign(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector2_operator_mul_assign_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector2_operator_mul_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector2::operator*=: no matching overload; expected operator_mul_assign(Vector2 rkVector) or operator_mul_assign(number fScalar)");
}

// Ogre::Vector2::operator/=(const Ogre::Vector2 & rkVector) -> Ogre::Vector2 &  [OgreVector2.h:316, inline]
static int Vector2_operator_div_assign_0(lua_State* L, Ogre::Vector2& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector2 rkVector;
        checkVector2(L, 2, rkVector);
        Ogre::Vector2& result = self /= rkVector;
        pushVector2(L, result);
        Vector2_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator/=: %s", error.c_str());
}

// Ogre::Vector2::operator/=(const Ogre::Real fScalar) -> Ogre::Vector2 &  [OgreVector2.h:304, inline]
static int Vector2_operator_div_assign_1(lua_State* L, Ogre::Vector2& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector2& result = self /= fScalar;
        pushVector2(L, result);
        Vector2_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator/=: %s", error.c_str());
}

// Overloads: operator_div_assign(Vector2 rkVector) and operator_div_assign(number fScalar).
int Vector2Binding::operator_div_assign(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector2_operator_div_assign_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector2_operator_div_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector2::operator/=: no matching overload; expected operator_div_assign(Vector2 rkVector) or operator_div_assign(number fScalar)");
}

// Ogre::Vector2::length() const -> Ogre::Real  [OgreVector2.h:331, inline]
int Vector2Binding::length(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Real result = self.length();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::length: %s", error.c_str());
}

// Ogre::Vector2::squaredLength() const -> Ogre::Real  [OgreVector2.h:346, inline]
int Vector2Binding::squaredLength(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Real result = self.squaredLength();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::squaredLength: %s", error.c_str());
}

// Ogre::Vector2::distance(const Ogre::Vector2 & rhs) const -> Ogre::Real  [OgreVector2.h:358, inline]
int Vector2Binding::distance(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 rhs;
        checkVector2(L, 2, rhs);
        Ogre::Real result = self.distance(rhs);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::distance: %s", error.c_str());
}

// Ogre::Vector2::squaredDistance(const Ogre::Vector2 & rhs) const -> Ogre::Real  [OgreVector2.h:373, inline]
int Vector2Binding::squaredDistance(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 rhs;
        checkVector2(L, 2, rhs);
        Ogre::Real result = self.squaredDistance(rhs);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::squaredDistance: %s", error.c_str());
}

// Ogre::Vector2::dotProduct(const Ogre::Vector2 & vec) const -> Ogre::Real  [OgreVector2.h:392, inline]
int Vector2Binding::dotProduct(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 vec;
        checkVector2(L, 2, vec);
        Ogre::Real result = self.dotProduct(vec);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::dotProduct: %s", error.c_str());
}

// Ogre::Vector2::normalise() -> Ogre::Real  [OgreVector2.h:407, inline]
int Vector2Binding::normalise(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Real result = self.normalise();
        lua_pushnumber(L, (lua_Number)result);
        Vector2_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::normalise: %s", error.c_str());
}

// Ogre::Vector2::midPoint(const Ogre::Vector2 & vec) const -> Ogre::Vector2  [OgreVector2.h:427, inline]
int Vector2Binding::midPoint(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 vec;
        checkVector2(L, 2, vec);
        Ogre::Vector2 result = self.midPoint(vec);
        pushVector2(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::midPoint: %s", error.c_str());
}

// Ogre::Vector2::operator<(const Ogre::Vector2 & rhs) const -> bool  [OgreVector2.h:437, inline]
int Vector2Binding::operator_lt(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 rhs;
        checkVector2(L, 2, rhs);
        bool result = self < rhs;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::operator<: %s", error.c_str());
}

// Ogre::Vector2::makeFloor(const Ogre::Vector2 & cmp) -> void  [OgreVector2.h:461, inline]
int Vector2Binding::makeFloor(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 cmp;
        checkVector2(L, 2, cmp);
        self.makeFloor(cmp);
        Vector2_store(L, 1, self);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::makeFloor: %s", error.c_str());
}

// Ogre::Vector2::makeCeil(const Ogre::Vector2 & cmp) -> void  [OgreVector2.h:474, inline]
int Vector2Binding::makeCeil(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 cmp;
        checkVector2(L, 2, cmp);
        self.makeCeil(cmp);
        Vector2_store(L, 1, self);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::makeCeil: %s", error.c_str());
}

// Ogre::Vector2::perpendicular() const -> Ogre::Vector2  [OgreVector2.h:487, inline]
int Vector2Binding::perpendicular(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 result = self.perpendicular();
        pushVector2(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::perpendicular: %s", error.c_str());
}

// Ogre::Vector2::crossProduct(const Ogre::Vector2 & rkVector) const -> Ogre::Real  [OgreVector2.h:495, inline]
int Vector2Binding::crossProduct(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 rkVector;
        checkVector2(L, 2, rkVector);
        Ogre::Real result = self.crossProduct(rkVector);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::crossProduct: %s", error.c_str());
}

// Ogre::Vector2::randomDeviant(Ogre::Radian angle) const -> Ogre::Vector2  [OgreVector2.h:512, inline]
int Vector2Binding::randomDeviant(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Radian angle;
        if (!RadianBinding::read(L, 2, angle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Vector2 result = self.randomDeviant(angle);
        pushVector2(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::randomDeviant: %s", error.c_str());
}

// Ogre::Vector2::isZeroLength() const -> bool  [OgreVector2.h:522, inline]
int Vector2Binding::isZeroLength(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        bool result = self.isZeroLength();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::isZeroLength: %s", error.c_str());
}

// Ogre::Vector2::normalisedCopy() const -> Ogre::Vector2  [OgreVector2.h:531, inline]
int Vector2Binding::normalisedCopy(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 result = self.normalisedCopy();
        pushVector2(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::normalisedCopy: %s", error.c_str());
}

// Ogre::Vector2::reflect(const Ogre::Vector2 & normal) const -> Ogre::Vector2  [OgreVector2.h:541, inline]
int Vector2Binding::reflect(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 normal;
        checkVector2(L, 2, normal);
        Ogre::Vector2 result = self.reflect(normal);
        pushVector2(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::reflect: %s", error.c_str());
}

// Ogre::Vector2::isNaN() const -> bool  [OgreVector2.h:547, inline]
int Vector2Binding::isNaN(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        bool result = self.isNaN();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::isNaN: %s", error.c_str());
}

// Ogre::Vector2::angleBetween(const Ogre::Vector2 & other) const -> Ogre::Radian  [OgreVector2.h:556, inline]
int Vector2Binding::angleBetween(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 other;
        checkVector2(L, 2, other);
        Ogre::Radian result = self.angleBetween(other);
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::angleBetween: %s", error.c_str());
}

// Ogre::Vector2::angleTo(const Ogre::Vector2 & other) const -> Ogre::Radian  [OgreVector2.h:574, inline]
int Vector2Binding::angleTo(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector2 other;
        checkVector2(L, 2, other);
        Ogre::Radian result = self.angleTo(other);
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector2::angleTo: %s", error.c_str());
}

// Statics and constructors

// Ogre::Vector2::Vector2() -> void  [OgreVector2.h:61, inline]
static int Vector2_Vector2_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector2 constructed = Ogre::Vector2();
        pushVector2(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Vector2: %s", error.c_str());
}

// Ogre::Vector2::Vector2(const Ogre::Vector2 & other) -> void  [OgreVector2.h:51, inline]
static int Vector2_Vector2_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector2 other;
        checkVector2(L, 2, other);
        Ogre::Vector2 constructed = Ogre::Vector2(other);
        pushVector2(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Vector2: %s", error.c_str());
}

// Ogre::Vector2::Vector2(const Ogre::Real scaler) -> void  [OgreVector2.h:70, inline]
static int Vector2_Vector2_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real scaler = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector2 constructed = Ogre::Vector2(scaler);
        pushVector2(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Vector2: %s", error.c_str());
}

// Ogre::Vector2::Vector2(const Ogre::Real fX, const Ogre::Real fY) -> void  [OgreVector2.h:65, inline]
static int Vector2_Vector2_3(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fX = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real fY = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Vector2 constructed = Ogre::Vector2(fX, fY);
        pushVector2(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Vector2: %s", error.c_str());
}

// Overloads: Vector2(), Vector2(Vector2 other), Vector2(number scaler) and Vector2(number fX, number fY).
int Vector2Binding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Vector2_Vector2_0(L, argc);
    if (argc == 1 && lua_istable(L, 2)) return Vector2_Vector2_1(L, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector2_Vector2_2(L, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Vector2_Vector2_3(L, argc);
    return luaL_error(L, "Ogre.Vector2: no matching constructor; expected Vector2() or Vector2(Vector2 other) or Vector2(number scaler) or Vector2(number fX, number fY)");
}

static int Vector2_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "ZERO") == 0)
    {
        pushVector2(L, Ogre::Vector2::ZERO);
        return 1;
    }
    if (strcmp(key, "UNIT_X") == 0)
    {
        pushVector2(L, Ogre::Vector2::UNIT_X);
        return 1;
    }
    if (strcmp(key, "UNIT_Y") == 0)
    {
        pushVector2(L, Ogre::Vector2::UNIT_Y);
        return 1;
    }
    if (strcmp(key, "NEGATIVE_UNIT_X") == 0)
    {
        pushVector2(L, Ogre::Vector2::NEGATIVE_UNIT_X);
        return 1;
    }
    if (strcmp(key, "NEGATIVE_UNIT_Y") == 0)
    {
        pushVector2(L, Ogre::Vector2::NEGATIVE_UNIT_Y);
        return 1;
    }
    if (strcmp(key, "UNIT_SCALE") == 0)
    {
        pushVector2(L, Ogre::Vector2::UNIT_SCALE);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 75: void Vector2(...) - raw pointer argument or return
  line 81: void Vector2(...) - raw pointer argument or return
  line 87: void Vector2(...) - pointer not confirmed as one value (Ogre::Real *const r)
  line 107: Ogre::Real & operator_index(...) - operator
  line 115: Ogre::Real * ptr(...) - raw pointer argument or return
  line 120: const Ogre::Real * ptr(...) - raw pointer argument or return
  line 129: Ogre::Vector2 & operator_assign(...) - operator
  line 137: Ogre::Vector2 & operator_assign(...) - operator
  line 150: bool operator_ne(...) - operator
  line 202: const Ogre::Vector2 & operator_plus(...) - operator
  line 447: bool operator_gt(...) - operator
*/

// Registration

int Vector2Binding::tostring(lua_State* L)
{
    Ogre::Vector2 self;
    checkVector2(L, 1, self);
    char buf[160];
    _snprintf(buf, sizeof(buf), "Ogre.Vector2(%g, %g)", (double)self.x, (double)self.y);
    lua_pushstring(L, buf);
    return 1;
}

void Vector2Binding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__tostring", Vector2Binding::tostring },
        { "__eq", Vector2Binding::operator_eq },
        { "__add", Vector2_meta_add },
        { "__sub", Vector2_meta_sub },
        { "__mul", Vector2_meta_mul },
        { "__div", Vector2_meta_div },
        { "__unm", Vector2Binding::operator_unm },
        { "__lt", Vector2Binding::operator_lt },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "swap", Vector2Binding::swap },
        { "operator_index", Vector2Binding::operator_index },
        { "operator_eq", Vector2Binding::operator_eq },
        { "operator_add", Vector2Binding::operator_add },
        { "operator_sub", Vector2Binding::operator_sub },
        { "operator_mul", Vector2Binding::operator_mul },
        { "operator_div", Vector2Binding::operator_div },
        { "operator_unm", Vector2Binding::operator_unm },
        { "operator_add_assign", Vector2Binding::operator_add_assign },
        { "operator_sub_assign", Vector2Binding::operator_sub_assign },
        { "operator_mul_assign", Vector2Binding::operator_mul_assign },
        { "operator_div_assign", Vector2Binding::operator_div_assign },
        { "length", Vector2Binding::length },
        { "squaredLength", Vector2Binding::squaredLength },
        { "distance", Vector2Binding::distance },
        { "squaredDistance", Vector2Binding::squaredDistance },
        { "dotProduct", Vector2Binding::dotProduct },
        { "normalise", Vector2Binding::normalise },
        { "midPoint", Vector2Binding::midPoint },
        { "operator_lt", Vector2Binding::operator_lt },
        { "makeFloor", Vector2Binding::makeFloor },
        { "makeCeil", Vector2Binding::makeCeil },
        { "perpendicular", Vector2Binding::perpendicular },
        { "crossProduct", Vector2Binding::crossProduct },
        { "randomDeviant", Vector2Binding::randomDeviant },
        { "isZeroLength", Vector2Binding::isZeroLength },
        { "normalisedCopy", Vector2Binding::normalisedCopy },
        { "reflect", Vector2Binding::reflect },
        { "isNaN", Vector2Binding::isNaN },
        { "angleBetween", Vector2Binding::angleBetween },
        { "angleTo", Vector2Binding::angleTo },
        { 0, 0 }
    };

    registerClass(
        L,
        Vector2Binding::getMetatableName(),
        meta,
        methods,
        Vector2_index,
        Vector2_newindex
    );

    luaL_getmetatable(L, Vector2Binding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "x", Vector2_get_x);
    registerGetter(L, "y", Vector2_get_y);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "x", Vector2_set_x);
    registerSetter(L, "y", Vector2_set_y);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Vector2");
    registerConstructor(L, Vector2Binding::construct);
    lua_getmetatable(L, -1);
    lua_pushcfunction(L, Vector2_class_index);
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);
    lua_pop(L, 1);
}

} // namespace KenshiLua
