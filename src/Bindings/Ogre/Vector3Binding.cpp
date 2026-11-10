// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Vector3
// Source: ogre/OgreVector3.h class Ogre::Vector3
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreVector3.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/Vector3Binding.h"
#include "Bindings/Ogre/DegreeBinding.h"
#include "Bindings/Ogre/RadianBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (table math type; the receiver is read into a stack temporary)

static void Vector3_store(lua_State* L, int idx, const Ogre::Vector3& value)
{
    lua_pushnumber(L, (lua_Number)value.x); lua_setfield(L, idx, "x");
    lua_pushnumber(L, (lua_Number)value.y); lua_setfield(L, idx, "y");
    lua_pushnumber(L, (lua_Number)value.z); lua_setfield(L, idx, "z");
}

static int Vector3_index(lua_State* L)
{
    if (lua_type(L, 2) == LUA_TNUMBER)
    {
        Ogre::Vector3 self;
        checkVector3(L, 1, self);
        int i = (int)lua_tointeger(L, 2);
        if (i < 1 || i > 3) return luaL_error(L, "Ogre.Vector3 index out of range (1-3)");
        lua_pushnumber(L, (lua_Number)self[(size_t)(i - 1)]);
        return 1;
    }
    return genericPropertyIndex(L);
}

static int Vector3_newindex(lua_State* L)
{
    if (lua_type(L, 2) == LUA_TNUMBER)
    {
        Ogre::Vector3 self;
        checkVector3(L, 1, self);
        int i = (int)lua_tointeger(L, 2);
        if (i < 1 || i > 3) return luaL_error(L, "Ogre.Vector3 index out of range (1-3)");
        self[(size_t)(i - 1)] = (Ogre::Real)luaL_checknumber(L, 3);
        Vector3_store(L, 1, self);
        return 0;
    }
    return tablePropertyNewIndex(L);
}

// Getters and setters

// Ogre::Vector3::x: Ogre::Real  [OgreVector3.h:53]
static int Vector3_get_x(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.x);
    return 1;
}

static int Vector3_set_x(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self.x = value;
    Vector3_store(L, 1, self);
    return 0;
}

// Ogre::Vector3::y: Ogre::Real  [OgreVector3.h:53]
static int Vector3_get_y(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.y);
    return 1;
}

static int Vector3_set_y(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self.y = value;
    Vector3_store(L, 1, self);
    return 0;
}

// Ogre::Vector3::z: Ogre::Real  [OgreVector3.h:53]
static int Vector3_get_z(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.z);
    return 1;
}

static int Vector3_set_z(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self.z = value;
    Vector3_store(L, 1, self);
    return 0;
}

// Methods

// Ogre::Vector3::swap(Ogre::Vector3 & other) -> void  [OgreVector3.h:98, inline]
int Vector3Binding::swap(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 other;
        checkVector3(L, 2, other);
        self.swap(other);
        Vector3_store(L, 1, self);
        storeVector3(L, 2, other);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::swap: %s", error.c_str());
}

// Ogre::Vector3::operator[](const size_t i) const -> Ogre::Real  [OgreVector3.h:105, inline]
int Vector3Binding::operator_index(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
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
    return luaL_error(L, "Ogre::Vector3::operator[]: %s", error.c_str());
}

// Ogre::Vector3::operator==(const Ogre::Vector3 & rkVector) const -> bool  [OgreVector3.h:151, inline]
int Vector3Binding::operator_eq(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 rkVector;
        checkVector3(L, 2, rkVector);
        bool result = self == rkVector;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator==: %s", error.c_str());
}

// Ogre::Vector3::operator+(const Ogre::Vector3 & rkVector) const -> Ogre::Vector3  [OgreVector3.h:162, inline]
int Vector3Binding::operator_add(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 rkVector;
        checkVector3(L, 2, rkVector);
        Ogre::Vector3 result = self + rkVector;
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator+: %s", error.c_str());
}

// __add with the Ogre.Vector3 on the right: Ogre::operator+(const Ogre::Real, const Ogre::Vector3 &)
static int Vector3_meta_add(lua_State* L)
{
    if (lua_istable(L, 1)) return Vector3Binding::operator_add(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Vector3 rhs;
        checkVector3(L, 2, rhs);
        Ogre::Vector3 result = lhs + rhs;
        pushVector3(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.Vector3: unsupported operands for +");
}

// Ogre::Vector3::operator-(const Ogre::Vector3 & rkVector) const -> Ogre::Vector3  [OgreVector3.h:170, inline]
int Vector3Binding::operator_sub(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 rkVector;
        checkVector3(L, 2, rkVector);
        Ogre::Vector3 result = self - rkVector;
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator-: %s", error.c_str());
}

// __sub with the Ogre.Vector3 on the right: Ogre::operator-(const Ogre::Real, const Ogre::Vector3 &)
static int Vector3_meta_sub(lua_State* L)
{
    if (lua_istable(L, 1)) return Vector3Binding::operator_sub(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Vector3 rhs;
        checkVector3(L, 2, rhs);
        Ogre::Vector3 result = lhs - rhs;
        pushVector3(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.Vector3: unsupported operands for -");
}

// Ogre::Vector3::operator*(const Ogre::Vector3 & rhs) const -> Ogre::Vector3  [OgreVector3.h:186, inline]
static int Vector3_operator_mul_0(lua_State* L, Ogre::Vector3& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rhs;
        checkVector3(L, 2, rhs);
        Ogre::Vector3 result = self * rhs;
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator*: %s", error.c_str());
}

// Ogre::Vector3::operator*(const Ogre::Real fScalar) const -> Ogre::Vector3  [OgreVector3.h:178, inline]
static int Vector3_operator_mul_1(lua_State* L, Ogre::Vector3& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector3 result = self * fScalar;
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator*: %s", error.c_str());
}

// Overloads: operator_mul(Vector3 rhs) and operator_mul(number fScalar).
int Vector3Binding::operator_mul(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector3_operator_mul_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector3_operator_mul_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector3::operator*: no matching overload; expected operator_mul(Vector3 rhs) or operator_mul(number fScalar)");
}

// __mul with the Ogre.Vector3 on the right: Ogre::operator*(const Ogre::Real, const Ogre::Vector3 &)
static int Vector3_meta_mul(lua_State* L)
{
    if (lua_istable(L, 1)) return Vector3Binding::operator_mul(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Vector3 rhs;
        checkVector3(L, 2, rhs);
        Ogre::Vector3 result = lhs * rhs;
        pushVector3(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.Vector3: unsupported operands for *");
}

// Ogre::Vector3::operator/(const Ogre::Vector3 & rhs) const -> Ogre::Vector3  [OgreVector3.h:206, inline]
static int Vector3_operator_div_0(lua_State* L, Ogre::Vector3& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rhs;
        checkVector3(L, 2, rhs);
        Ogre::Vector3 result = self / rhs;
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator/: %s", error.c_str());
}

// Ogre::Vector3::operator/(const Ogre::Real fScalar) const -> Ogre::Vector3  [OgreVector3.h:194, inline]
static int Vector3_operator_div_1(lua_State* L, Ogre::Vector3& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector3 result = self / fScalar;
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator/: %s", error.c_str());
}

// Overloads: operator_div(Vector3 rhs) and operator_div(number fScalar).
int Vector3Binding::operator_div(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector3_operator_div_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector3_operator_div_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector3::operator/: no matching overload; expected operator_div(Vector3 rhs) or operator_div(number fScalar)");
}

// __div with the Ogre.Vector3 on the right: Ogre::operator/(const Ogre::Real, const Ogre::Vector3 &)
static int Vector3_meta_div(lua_State* L)
{
    if (lua_istable(L, 1)) return Vector3Binding::operator_div(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Vector3 rhs;
        checkVector3(L, 2, rhs);
        Ogre::Vector3 result = lhs / rhs;
        pushVector3(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.Vector3: unsupported operands for /");
}

// Ogre::Vector3::operator-() const -> Ogre::Vector3  [OgreVector3.h:219, inline]
int Vector3Binding::operator_unm(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 result = -self;
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator-: %s", error.c_str());
}

// Ogre::Vector3::operator+=(const Ogre::Vector3 & rkVector) -> Ogre::Vector3 &  [OgreVector3.h:274, inline]
static int Vector3_operator_add_assign_0(lua_State* L, Ogre::Vector3& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rkVector;
        checkVector3(L, 2, rkVector);
        Ogre::Vector3& result = self += rkVector;
        pushVector3(L, result);
        Vector3_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator+=: %s", error.c_str());
}

// Ogre::Vector3::operator+=(const Ogre::Real fScalar) -> Ogre::Vector3 &  [OgreVector3.h:283, inline]
static int Vector3_operator_add_assign_1(lua_State* L, Ogre::Vector3& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector3& result = self += fScalar;
        pushVector3(L, result);
        Vector3_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator+=: %s", error.c_str());
}

// Overloads: operator_add_assign(Vector3 rkVector) and operator_add_assign(number fScalar).
int Vector3Binding::operator_add_assign(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector3_operator_add_assign_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector3_operator_add_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector3::operator+=: no matching overload; expected operator_add_assign(Vector3 rkVector) or operator_add_assign(number fScalar)");
}

// Ogre::Vector3::operator-=(const Ogre::Vector3 & rkVector) -> Ogre::Vector3 &  [OgreVector3.h:291, inline]
static int Vector3_operator_sub_assign_0(lua_State* L, Ogre::Vector3& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rkVector;
        checkVector3(L, 2, rkVector);
        Ogre::Vector3& result = self -= rkVector;
        pushVector3(L, result);
        Vector3_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator-=: %s", error.c_str());
}

// Ogre::Vector3::operator-=(const Ogre::Real fScalar) -> Ogre::Vector3 &  [OgreVector3.h:300, inline]
static int Vector3_operator_sub_assign_1(lua_State* L, Ogre::Vector3& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector3& result = self -= fScalar;
        pushVector3(L, result);
        Vector3_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator-=: %s", error.c_str());
}

// Overloads: operator_sub_assign(Vector3 rkVector) and operator_sub_assign(number fScalar).
int Vector3Binding::operator_sub_assign(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector3_operator_sub_assign_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector3_operator_sub_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector3::operator-=: no matching overload; expected operator_sub_assign(Vector3 rkVector) or operator_sub_assign(number fScalar)");
}

// Ogre::Vector3::operator*=(const Ogre::Vector3 & rkVector) -> Ogre::Vector3 &  [OgreVector3.h:316, inline]
static int Vector3_operator_mul_assign_0(lua_State* L, Ogre::Vector3& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rkVector;
        checkVector3(L, 2, rkVector);
        Ogre::Vector3& result = self *= rkVector;
        pushVector3(L, result);
        Vector3_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator*=: %s", error.c_str());
}

// Ogre::Vector3::operator*=(const Ogre::Real fScalar) -> Ogre::Vector3 &  [OgreVector3.h:308, inline]
static int Vector3_operator_mul_assign_1(lua_State* L, Ogre::Vector3& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector3& result = self *= fScalar;
        pushVector3(L, result);
        Vector3_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator*=: %s", error.c_str());
}

// Overloads: operator_mul_assign(Vector3 rkVector) and operator_mul_assign(number fScalar).
int Vector3Binding::operator_mul_assign(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector3_operator_mul_assign_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector3_operator_mul_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector3::operator*=: no matching overload; expected operator_mul_assign(Vector3 rkVector) or operator_mul_assign(number fScalar)");
}

// Ogre::Vector3::operator/=(const Ogre::Vector3 & rkVector) -> Ogre::Vector3 &  [OgreVector3.h:338, inline]
static int Vector3_operator_div_assign_0(lua_State* L, Ogre::Vector3& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rkVector;
        checkVector3(L, 2, rkVector);
        Ogre::Vector3& result = self /= rkVector;
        pushVector3(L, result);
        Vector3_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator/=: %s", error.c_str());
}

// Ogre::Vector3::operator/=(const Ogre::Real fScalar) -> Ogre::Vector3 &  [OgreVector3.h:325, inline]
static int Vector3_operator_div_assign_1(lua_State* L, Ogre::Vector3& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector3& result = self /= fScalar;
        pushVector3(L, result);
        Vector3_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator/=: %s", error.c_str());
}

// Overloads: operator_div_assign(Vector3 rkVector) and operator_div_assign(number fScalar).
int Vector3Binding::operator_div_assign(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector3_operator_div_assign_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector3_operator_div_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector3::operator/=: no matching overload; expected operator_div_assign(Vector3 rkVector) or operator_div_assign(number fScalar)");
}

// Ogre::Vector3::length() const -> Ogre::Real  [OgreVector3.h:355, inline]
int Vector3Binding::length(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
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
    return luaL_error(L, "Ogre::Vector3::length: %s", error.c_str());
}

// Ogre::Vector3::squaredLength() const -> Ogre::Real  [OgreVector3.h:370, inline]
int Vector3Binding::squaredLength(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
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
    return luaL_error(L, "Ogre::Vector3::squaredLength: %s", error.c_str());
}

// Ogre::Vector3::distance(const Ogre::Vector3 & rhs) const -> Ogre::Real  [OgreVector3.h:382, inline]
int Vector3Binding::distance(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 rhs;
        checkVector3(L, 2, rhs);
        Ogre::Real result = self.distance(rhs);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::distance: %s", error.c_str());
}

// Ogre::Vector3::squaredDistance(const Ogre::Vector3 & rhs) const -> Ogre::Real  [OgreVector3.h:397, inline]
int Vector3Binding::squaredDistance(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 rhs;
        checkVector3(L, 2, rhs);
        Ogre::Real result = self.squaredDistance(rhs);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::squaredDistance: %s", error.c_str());
}

// Ogre::Vector3::dotProduct(const Ogre::Vector3 & vec) const -> Ogre::Real  [OgreVector3.h:416, inline]
int Vector3Binding::dotProduct(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 vec;
        checkVector3(L, 2, vec);
        Ogre::Real result = self.dotProduct(vec);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::dotProduct: %s", error.c_str());
}

// Ogre::Vector3::absDotProduct(const Ogre::Vector3 & vec) const -> Ogre::Real  [OgreVector3.h:431, inline]
int Vector3Binding::absDotProduct(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 vec;
        checkVector3(L, 2, vec);
        Ogre::Real result = self.absDotProduct(vec);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::absDotProduct: %s", error.c_str());
}

// Ogre::Vector3::normalise() -> Ogre::Real  [OgreVector3.h:445, inline]
int Vector3Binding::normalise(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Real result = self.normalise();
        lua_pushnumber(L, (lua_Number)result);
        Vector3_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::normalise: %s", error.c_str());
}

// Ogre::Vector3::crossProduct(const Ogre::Vector3 & rkVector) const -> Ogre::Vector3  [OgreVector3.h:491, inline]
int Vector3Binding::crossProduct(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 rkVector;
        checkVector3(L, 2, rkVector);
        Ogre::Vector3 result = self.crossProduct(rkVector);
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::crossProduct: %s", error.c_str());
}

// Ogre::Vector3::midPoint(const Ogre::Vector3 & vec) const -> Ogre::Vector3  [OgreVector3.h:502, inline]
int Vector3Binding::midPoint(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 vec;
        checkVector3(L, 2, vec);
        Ogre::Vector3 result = self.midPoint(vec);
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::midPoint: %s", error.c_str());
}

// Ogre::Vector3::operator<(const Ogre::Vector3 & rhs) const -> bool  [OgreVector3.h:513, inline]
int Vector3Binding::operator_lt(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 rhs;
        checkVector3(L, 2, rhs);
        bool result = self < rhs;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::operator<: %s", error.c_str());
}

// Ogre::Vector3::makeFloor(const Ogre::Vector3 & cmp) -> void  [OgreVector3.h:537, inline]
int Vector3Binding::makeFloor(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 cmp;
        checkVector3(L, 2, cmp);
        self.makeFloor(cmp);
        Vector3_store(L, 1, self);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::makeFloor: %s", error.c_str());
}

// Ogre::Vector3::makeCeil(const Ogre::Vector3 & cmp) -> void  [OgreVector3.h:551, inline]
int Vector3Binding::makeCeil(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 cmp;
        checkVector3(L, 2, cmp);
        self.makeCeil(cmp);
        Vector3_store(L, 1, self);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::makeCeil: %s", error.c_str());
}

// Ogre::Vector3::makeAbs() -> void  [OgreVector3.h:559, inline]
int Vector3Binding::makeAbs(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        self.makeAbs();
        Vector3_store(L, 1, self);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::makeAbs: %s", error.c_str());
}

// Ogre::Vector3::perpendicular() const -> Ogre::Vector3  [OgreVector3.h:573, inline]
int Vector3Binding::perpendicular(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 result = self.perpendicular();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::perpendicular: %s", error.c_str());
}

// Ogre::Vector3::randomDeviant(const Ogre::Radian & angle, const Ogre::Vector3 & up = Vector3::ZERO) const -> Ogre::Vector3  [OgreVector3.h:610, inline]
int Vector3Binding::randomDeviant(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::Radian angle;
        if (!RadianBinding::read(L, 2, angle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        if (argc >= 2)
        {
            Ogre::Vector3 up;
            checkVector3(L, 3, up);
            Ogre::Vector3 result = self.randomDeviant(angle, up);
            pushVector3(L, result);
            return 1;
        }
        Ogre::Vector3 result = self.randomDeviant(angle);
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::randomDeviant: %s", error.c_str());
}

// Ogre::Vector3::angleBetween(const Ogre::Vector3 & dest) const -> Ogre::Radian  [OgreVector3.h:640, inline]
int Vector3Binding::angleBetween(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 dest;
        checkVector3(L, 2, dest);
        Ogre::Radian result = self.angleBetween(dest);
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::angleBetween: %s", error.c_str());
}

// Ogre::Vector3::getRotationTo(const Ogre::Vector3 & dest, const Ogre::Vector3 & fallbackAxis = Vector3::ZERO) const -> Ogre::Quaternion  [OgreVector3.h:662, inline]
int Vector3Binding::getRotationTo(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::Vector3 dest;
        checkVector3(L, 2, dest);
        if (argc >= 2)
        {
            Ogre::Vector3 fallbackAxis;
            checkVector3(L, 3, fallbackAxis);
            Ogre::Quaternion result = self.getRotationTo(dest, fallbackAxis);
            pushQuaternion(L, result);
            return 1;
        }
        Ogre::Quaternion result = self.getRotationTo(dest);
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::getRotationTo: %s", error.c_str());
}

// Ogre::Vector3::isZeroLength() const -> bool  [OgreVector3.h:713, inline]
int Vector3Binding::isZeroLength(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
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
    return luaL_error(L, "Ogre::Vector3::isZeroLength: %s", error.c_str());
}

// Ogre::Vector3::normalisedCopy() const -> Ogre::Vector3  [OgreVector3.h:722, inline]
int Vector3Binding::normalisedCopy(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 result = self.normalisedCopy();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::normalisedCopy: %s", error.c_str());
}

// Ogre::Vector3::reflect(const Ogre::Vector3 & normal) const -> Ogre::Vector3  [OgreVector3.h:732, inline]
int Vector3Binding::reflect(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 normal;
        checkVector3(L, 2, normal);
        Ogre::Vector3 result = self.reflect(normal);
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::reflect: %s", error.c_str());
}

// Ogre::Vector3::positionEquals(const Ogre::Vector3 & rhs, Ogre::Real tolerance = 1e-03) const -> bool  [OgreVector3.h:743, inline]
int Vector3Binding::positionEquals(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::Vector3 rhs;
        checkVector3(L, 2, rhs);
        if (argc >= 2)
        {
            Ogre::Real tolerance = (Ogre::Real)luaL_checknumber(L, 3);
            bool result = self.positionEquals(rhs, tolerance);
            lua_pushboolean(L, result ? 1 : 0);
            return 1;
        }
        bool result = self.positionEquals(rhs);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::positionEquals: %s", error.c_str());
}

// Ogre::Vector3::positionCloses(const Ogre::Vector3 & rhs, Ogre::Real tolerance = 1e-03f) const -> bool  [OgreVector3.h:757, inline]
int Vector3Binding::positionCloses(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::Vector3 rhs;
        checkVector3(L, 2, rhs);
        if (argc >= 2)
        {
            Ogre::Real tolerance = (Ogre::Real)luaL_checknumber(L, 3);
            bool result = self.positionCloses(rhs, tolerance);
            lua_pushboolean(L, result ? 1 : 0);
            return 1;
        }
        bool result = self.positionCloses(rhs);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::positionCloses: %s", error.c_str());
}

// Ogre::Vector3::directionEquals(const Ogre::Vector3 & rhs, const Ogre::Radian & tolerance) const -> bool  [OgreVector3.h:770, inline]
int Vector3Binding::directionEquals(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 rhs;
        checkVector3(L, 2, rhs);
        Ogre::Radian tolerance;
        if (!RadianBinding::read(L, 3, tolerance)) return luaL_argerror(L, 3, "Ogre.Radian or Ogre.Degree expected");
        bool result = self.directionEquals(rhs, tolerance);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::directionEquals: %s", error.c_str());
}

// Ogre::Vector3::isNaN() const -> bool  [OgreVector3.h:781, inline]
int Vector3Binding::isNaN(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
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
    return luaL_error(L, "Ogre::Vector3::isNaN: %s", error.c_str());
}

// Ogre::Vector3::primaryAxis() const -> Ogre::Vector3  [OgreVector3.h:787, inline]
int Vector3Binding::primaryAxis(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 result = self.primaryAxis();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector3::primaryAxis: %s", error.c_str());
}

// Statics and constructors

// Ogre::Vector3::Vector3() -> void  [OgreVector3.h:60, inline]
static int Vector3_Vector3_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 constructed = Ogre::Vector3();
        pushVector3(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Vector3: %s", error.c_str());
}

// Ogre::Vector3::Vector3(const Ogre::Vector3 & other) -> void  [OgreVector3.h:50, inline]
static int Vector3_Vector3_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 other;
        checkVector3(L, 2, other);
        Ogre::Vector3 constructed = Ogre::Vector3(other);
        pushVector3(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Vector3: %s", error.c_str());
}

// Ogre::Vector3::Vector3(const Ogre::Real scaler) -> void  [OgreVector3.h:88, inline]
static int Vector3_Vector3_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real scaler = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector3 constructed = Ogre::Vector3(scaler);
        pushVector3(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Vector3: %s", error.c_str());
}

// Ogre::Vector3::Vector3(const Ogre::Real fX, const Ogre::Real fY, const Ogre::Real fZ) -> void  [OgreVector3.h:64, inline]
static int Vector3_Vector3_3(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fX = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real fY = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real fZ = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Vector3 constructed = Ogre::Vector3(fX, fY, fZ);
        pushVector3(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Vector3: %s", error.c_str());
}

// Overloads: Vector3(), Vector3(Vector3 other), Vector3(number scaler) and Vector3(number fX, number fY, number fZ).
int Vector3Binding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Vector3_Vector3_0(L, argc);
    if (argc == 1 && lua_istable(L, 2)) return Vector3_Vector3_1(L, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector3_Vector3_2(L, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Vector3_Vector3_3(L, argc);
    return luaL_error(L, "Ogre.Vector3: no matching constructor; expected Vector3() or Vector3(Vector3 other) or Vector3(number scaler) or Vector3(number fX, number fY, number fZ)");
}

static int Vector3_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "ZERO") == 0)
    {
        pushVector3(L, Ogre::Vector3::ZERO);
        return 1;
    }
    if (strcmp(key, "UNIT_X") == 0)
    {
        pushVector3(L, Ogre::Vector3::UNIT_X);
        return 1;
    }
    if (strcmp(key, "UNIT_Y") == 0)
    {
        pushVector3(L, Ogre::Vector3::UNIT_Y);
        return 1;
    }
    if (strcmp(key, "UNIT_Z") == 0)
    {
        pushVector3(L, Ogre::Vector3::UNIT_Z);
        return 1;
    }
    if (strcmp(key, "NEGATIVE_UNIT_X") == 0)
    {
        pushVector3(L, Ogre::Vector3::NEGATIVE_UNIT_X);
        return 1;
    }
    if (strcmp(key, "NEGATIVE_UNIT_Y") == 0)
    {
        pushVector3(L, Ogre::Vector3::NEGATIVE_UNIT_Y);
        return 1;
    }
    if (strcmp(key, "NEGATIVE_UNIT_Z") == 0)
    {
        pushVector3(L, Ogre::Vector3::NEGATIVE_UNIT_Z);
        return 1;
    }
    if (strcmp(key, "UNIT_SCALE") == 0)
    {
        pushVector3(L, Ogre::Vector3::UNIT_SCALE);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 69: void Vector3(...) - raw pointer argument or return
  line 76: void Vector3(...) - raw pointer argument or return
  line 83: void Vector3(...) - pointer not confirmed as one value (Ogre::Real *const r)
  line 112: Ogre::Real & operator_index(...) - operator
  line 119: Ogre::Real * ptr(...) - raw pointer argument or return
  line 124: const Ogre::Real * ptr(...) - raw pointer argument or return
  line 133: Ogre::Vector3 & operator_assign(...) - operator
  line 142: Ogre::Vector3 & operator_assign(...) - operator
  line 156: bool operator_ne(...) - operator
  line 214: const Ogre::Vector3 & operator_plus(...) - operator
  line 523: bool operator_gt(...) - operator
*/

// Registration

int Vector3Binding::tostring(lua_State* L)
{
    Ogre::Vector3 self;
    checkVector3(L, 1, self);
    char buf[160];
    _snprintf(buf, sizeof(buf), "Ogre.Vector3(%g, %g, %g)", (double)self.x, (double)self.y, (double)self.z);
    lua_pushstring(L, buf);
    return 1;
}

void Vector3Binding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__tostring", Vector3Binding::tostring },
        { "__eq", Vector3Binding::operator_eq },
        { "__add", Vector3_meta_add },
        { "__sub", Vector3_meta_sub },
        { "__mul", Vector3_meta_mul },
        { "__div", Vector3_meta_div },
        { "__unm", Vector3Binding::operator_unm },
        { "__lt", Vector3Binding::operator_lt },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "swap", Vector3Binding::swap },
        { "operator_index", Vector3Binding::operator_index },
        { "operator_eq", Vector3Binding::operator_eq },
        { "operator_add", Vector3Binding::operator_add },
        { "operator_sub", Vector3Binding::operator_sub },
        { "operator_mul", Vector3Binding::operator_mul },
        { "operator_div", Vector3Binding::operator_div },
        { "operator_unm", Vector3Binding::operator_unm },
        { "operator_add_assign", Vector3Binding::operator_add_assign },
        { "operator_sub_assign", Vector3Binding::operator_sub_assign },
        { "operator_mul_assign", Vector3Binding::operator_mul_assign },
        { "operator_div_assign", Vector3Binding::operator_div_assign },
        { "length", Vector3Binding::length },
        { "squaredLength", Vector3Binding::squaredLength },
        { "distance", Vector3Binding::distance },
        { "squaredDistance", Vector3Binding::squaredDistance },
        { "dotProduct", Vector3Binding::dotProduct },
        { "absDotProduct", Vector3Binding::absDotProduct },
        { "normalise", Vector3Binding::normalise },
        { "crossProduct", Vector3Binding::crossProduct },
        { "midPoint", Vector3Binding::midPoint },
        { "operator_lt", Vector3Binding::operator_lt },
        { "makeFloor", Vector3Binding::makeFloor },
        { "makeCeil", Vector3Binding::makeCeil },
        { "makeAbs", Vector3Binding::makeAbs },
        { "perpendicular", Vector3Binding::perpendicular },
        { "randomDeviant", Vector3Binding::randomDeviant },
        { "angleBetween", Vector3Binding::angleBetween },
        { "getRotationTo", Vector3Binding::getRotationTo },
        { "isZeroLength", Vector3Binding::isZeroLength },
        { "normalisedCopy", Vector3Binding::normalisedCopy },
        { "reflect", Vector3Binding::reflect },
        { "positionEquals", Vector3Binding::positionEquals },
        { "positionCloses", Vector3Binding::positionCloses },
        { "directionEquals", Vector3Binding::directionEquals },
        { "isNaN", Vector3Binding::isNaN },
        { "primaryAxis", Vector3Binding::primaryAxis },
        { 0, 0 }
    };

    registerClass(
        L,
        Vector3Binding::getMetatableName(),
        meta,
        methods,
        Vector3_index,
        Vector3_newindex
    );

    luaL_getmetatable(L, Vector3Binding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "x", Vector3_get_x);
    registerGetter(L, "y", Vector3_get_y);
    registerGetter(L, "z", Vector3_get_z);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "x", Vector3_set_x);
    registerSetter(L, "y", Vector3_set_y);
    registerSetter(L, "z", Vector3_set_z);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Vector3");
    registerConstructor(L, Vector3Binding::construct);
    lua_getmetatable(L, -1);
    lua_pushcfunction(L, Vector3_class_index);
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);
    lua_pop(L, 1);
}

} // namespace KenshiLua
