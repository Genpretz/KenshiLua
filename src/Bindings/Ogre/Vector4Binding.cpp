// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Vector4
// Source: ogre/OgreVector4.h class Ogre::Vector4
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreVector4.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/Vector4Binding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (table math type; the receiver is read into a stack temporary)

static void Vector4_store(lua_State* L, int idx, const Ogre::Vector4& value)
{
    lua_pushnumber(L, (lua_Number)value.x); lua_setfield(L, idx, "x");
    lua_pushnumber(L, (lua_Number)value.y); lua_setfield(L, idx, "y");
    lua_pushnumber(L, (lua_Number)value.z); lua_setfield(L, idx, "z");
    lua_pushnumber(L, (lua_Number)value.w); lua_setfield(L, idx, "w");
}

static int Vector4_index(lua_State* L)
{
    if (lua_type(L, 2) == LUA_TNUMBER)
    {
        Ogre::Vector4 self;
        checkVector4(L, 1, self);
        int i = (int)lua_tointeger(L, 2);
        if (i < 1 || i > 4) return luaL_error(L, "Ogre.Vector4 index out of range (1-4)");
        lua_pushnumber(L, (lua_Number)self[(size_t)(i - 1)]);
        return 1;
    }
    return genericPropertyIndex(L);
}

static int Vector4_newindex(lua_State* L)
{
    if (lua_type(L, 2) == LUA_TNUMBER)
    {
        Ogre::Vector4 self;
        checkVector4(L, 1, self);
        int i = (int)lua_tointeger(L, 2);
        if (i < 1 || i > 4) return luaL_error(L, "Ogre.Vector4 index out of range (1-4)");
        self[(size_t)(i - 1)] = (Ogre::Real)luaL_checknumber(L, 3);
        Vector4_store(L, 1, self);
        return 0;
    }
    return tablePropertyNewIndex(L);
}

// Getters and setters

// Ogre::Vector4::x: Ogre::Real  [OgreVector4.h:48]
static int Vector4_get_x(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.x);
    return 1;
}

static int Vector4_set_x(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self.x = value;
    Vector4_store(L, 1, self);
    return 0;
}

// Ogre::Vector4::y: Ogre::Real  [OgreVector4.h:48]
static int Vector4_get_y(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.y);
    return 1;
}

static int Vector4_set_y(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self.y = value;
    Vector4_store(L, 1, self);
    return 0;
}

// Ogre::Vector4::z: Ogre::Real  [OgreVector4.h:48]
static int Vector4_get_z(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.z);
    return 1;
}

static int Vector4_set_z(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self.z = value;
    Vector4_store(L, 1, self);
    return 0;
}

// Ogre::Vector4::w: Ogre::Real  [OgreVector4.h:48]
static int Vector4_get_w(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.w);
    return 1;
}

static int Vector4_set_w(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self.w = value;
    Vector4_store(L, 1, self);
    return 0;
}

// Methods

// Ogre::Vector4::swap(Ogre::Vector4 & other) -> void  [OgreVector4.h:100, inline]
int Vector4Binding::swap(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector4 other;
        checkVector4(L, 2, other);
        self.swap(other);
        Vector4_store(L, 1, self);
        storeVector4(L, 2, other);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::swap: %s", error.c_str());
}

// Ogre::Vector4::operator[](const size_t i) const -> Ogre::Real  [OgreVector4.h:108, inline]
int Vector4Binding::operator_index(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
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
    return luaL_error(L, "Ogre::Vector4::operator[]: %s", error.c_str());
}

// Ogre::Vector4::operator==(const Ogre::Vector4 & rkVector) const -> bool  [OgreVector4.h:156, inline]
int Vector4Binding::operator_eq(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector4 rkVector;
        checkVector4(L, 2, rkVector);
        bool result = self == rkVector;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator==: %s", error.c_str());
}

// Ogre::Vector4::operator+(const Ogre::Vector4 & rkVector) const -> Ogre::Vector4  [OgreVector4.h:182, inline]
int Vector4Binding::operator_add(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector4 rkVector;
        checkVector4(L, 2, rkVector);
        Ogre::Vector4 result = self + rkVector;
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator+: %s", error.c_str());
}

// __add with the Ogre.Vector4 on the right: Ogre::operator+(const Ogre::Real, const Ogre::Vector4 &)
static int Vector4_meta_add(lua_State* L)
{
    if (lua_istable(L, 1)) return Vector4Binding::operator_add(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Vector4 rhs;
        checkVector4(L, 2, rhs);
        Ogre::Vector4 result = lhs + rhs;
        pushVector4(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.Vector4: unsupported operands for +");
}

// Ogre::Vector4::operator-(const Ogre::Vector4 & rkVector) const -> Ogre::Vector4  [OgreVector4.h:191, inline]
int Vector4Binding::operator_sub(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector4 rkVector;
        checkVector4(L, 2, rkVector);
        Ogre::Vector4 result = self - rkVector;
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator-: %s", error.c_str());
}

// __sub with the Ogre.Vector4 on the right: Ogre::operator-(const Ogre::Real, const Ogre::Vector4 &)
static int Vector4_meta_sub(lua_State* L)
{
    if (lua_istable(L, 1)) return Vector4Binding::operator_sub(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Vector4 rhs;
        checkVector4(L, 2, rhs);
        Ogre::Vector4 result = lhs - rhs;
        pushVector4(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.Vector4: unsupported operands for -");
}

// Ogre::Vector4::operator*(const Ogre::Vector4 & rhs) const -> Ogre::Vector4  [OgreVector4.h:209, inline]
static int Vector4_operator_mul_0(lua_State* L, Ogre::Vector4& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector4 rhs;
        checkVector4(L, 2, rhs);
        Ogre::Vector4 result = self * rhs;
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator*: %s", error.c_str());
}

// Ogre::Vector4::operator*(const Ogre::Real fScalar) const -> Ogre::Vector4  [OgreVector4.h:200, inline]
static int Vector4_operator_mul_1(lua_State* L, Ogre::Vector4& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector4 result = self * fScalar;
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator*: %s", error.c_str());
}

// Overloads: operator_mul(Vector4 rhs) and operator_mul(number fScalar).
int Vector4Binding::operator_mul(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector4_operator_mul_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector4_operator_mul_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector4::operator*: no matching overload; expected operator_mul(Vector4 rhs) or operator_mul(number fScalar)");
}

// __mul with the Ogre.Vector4 on the right: Ogre::operator*(const Ogre::Real, const Ogre::Vector4 &)
static int Vector4_meta_mul(lua_State* L)
{
    if (lua_istable(L, 1)) return Vector4Binding::operator_mul(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Vector4 rhs;
        checkVector4(L, 2, rhs);
        Ogre::Vector4 result = lhs * rhs;
        pushVector4(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.Vector4: unsupported operands for *");
}

// Ogre::Vector4::operator/(const Ogre::Vector4 & rhs) const -> Ogre::Vector4  [OgreVector4.h:231, inline]
static int Vector4_operator_div_0(lua_State* L, Ogre::Vector4& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector4 rhs;
        checkVector4(L, 2, rhs);
        Ogre::Vector4 result = self / rhs;
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator/: %s", error.c_str());
}

// Ogre::Vector4::operator/(const Ogre::Real fScalar) const -> Ogre::Vector4  [OgreVector4.h:218, inline]
static int Vector4_operator_div_1(lua_State* L, Ogre::Vector4& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector4 result = self / fScalar;
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator/: %s", error.c_str());
}

// Overloads: operator_div(Vector4 rhs) and operator_div(number fScalar).
int Vector4Binding::operator_div(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector4_operator_div_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector4_operator_div_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector4::operator/: no matching overload; expected operator_div(Vector4 rhs) or operator_div(number fScalar)");
}

// __div with the Ogre.Vector4 on the right: Ogre::operator/(const Ogre::Real, const Ogre::Vector4 &)
static int Vector4_meta_div(lua_State* L)
{
    if (lua_istable(L, 1)) return Vector4Binding::operator_div(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Vector4 rhs;
        checkVector4(L, 2, rhs);
        Ogre::Vector4 result = lhs / rhs;
        pushVector4(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.Vector4: unsupported operands for /");
}

// Ogre::Vector4::operator-() const -> Ogre::Vector4  [OgreVector4.h:245, inline]
int Vector4Binding::operator_unm(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector4 result = -self;
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator-: %s", error.c_str());
}

// Ogre::Vector4::operator+=(const Ogre::Vector4 & rkVector) -> Ogre::Vector4 &  [OgreVector4.h:305, inline]
static int Vector4_operator_add_assign_0(lua_State* L, Ogre::Vector4& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector4 rkVector;
        checkVector4(L, 2, rkVector);
        Ogre::Vector4& result = self += rkVector;
        pushVector4(L, result);
        Vector4_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator+=: %s", error.c_str());
}

// Ogre::Vector4::operator+=(const Ogre::Real fScalar) -> Ogre::Vector4 &  [OgreVector4.h:334, inline]
static int Vector4_operator_add_assign_1(lua_State* L, Ogre::Vector4& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector4& result = self += fScalar;
        pushVector4(L, result);
        Vector4_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator+=: %s", error.c_str());
}

// Overloads: operator_add_assign(Vector4 rkVector) and operator_add_assign(number fScalar).
int Vector4Binding::operator_add_assign(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector4_operator_add_assign_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector4_operator_add_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector4::operator+=: no matching overload; expected operator_add_assign(Vector4 rkVector) or operator_add_assign(number fScalar)");
}

// Ogre::Vector4::operator-=(const Ogre::Vector4 & rkVector) -> Ogre::Vector4 &  [OgreVector4.h:315, inline]
static int Vector4_operator_sub_assign_0(lua_State* L, Ogre::Vector4& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector4 rkVector;
        checkVector4(L, 2, rkVector);
        Ogre::Vector4& result = self -= rkVector;
        pushVector4(L, result);
        Vector4_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator-=: %s", error.c_str());
}

// Ogre::Vector4::operator-=(const Ogre::Real fScalar) -> Ogre::Vector4 &  [OgreVector4.h:343, inline]
static int Vector4_operator_sub_assign_1(lua_State* L, Ogre::Vector4& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector4& result = self -= fScalar;
        pushVector4(L, result);
        Vector4_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator-=: %s", error.c_str());
}

// Overloads: operator_sub_assign(Vector4 rkVector) and operator_sub_assign(number fScalar).
int Vector4Binding::operator_sub_assign(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector4_operator_sub_assign_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector4_operator_sub_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector4::operator-=: no matching overload; expected operator_sub_assign(Vector4 rkVector) or operator_sub_assign(number fScalar)");
}

// Ogre::Vector4::operator*=(const Ogre::Vector4 & rkVector) -> Ogre::Vector4 &  [OgreVector4.h:352, inline]
static int Vector4_operator_mul_assign_0(lua_State* L, Ogre::Vector4& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector4 rkVector;
        checkVector4(L, 2, rkVector);
        Ogre::Vector4& result = self *= rkVector;
        pushVector4(L, result);
        Vector4_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator*=: %s", error.c_str());
}

// Ogre::Vector4::operator*=(const Ogre::Real fScalar) -> Ogre::Vector4 &  [OgreVector4.h:325, inline]
static int Vector4_operator_mul_assign_1(lua_State* L, Ogre::Vector4& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector4& result = self *= fScalar;
        pushVector4(L, result);
        Vector4_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator*=: %s", error.c_str());
}

// Overloads: operator_mul_assign(Vector4 rkVector) and operator_mul_assign(number fScalar).
int Vector4Binding::operator_mul_assign(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector4_operator_mul_assign_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector4_operator_mul_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector4::operator*=: no matching overload; expected operator_mul_assign(Vector4 rkVector) or operator_mul_assign(number fScalar)");
}

// Ogre::Vector4::operator/=(const Ogre::Vector4 & rkVector) -> Ogre::Vector4 &  [OgreVector4.h:376, inline]
static int Vector4_operator_div_assign_0(lua_State* L, Ogre::Vector4& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector4 rkVector;
        checkVector4(L, 2, rkVector);
        Ogre::Vector4& result = self /= rkVector;
        pushVector4(L, result);
        Vector4_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator/=: %s", error.c_str());
}

// Ogre::Vector4::operator/=(const Ogre::Real fScalar) -> Ogre::Vector4 &  [OgreVector4.h:362, inline]
static int Vector4_operator_div_assign_1(lua_State* L, Ogre::Vector4& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector4& result = self /= fScalar;
        pushVector4(L, result);
        Vector4_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::operator/=: %s", error.c_str());
}

// Overloads: operator_div_assign(Vector4 rkVector) and operator_div_assign(number fScalar).
int Vector4Binding::operator_div_assign(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Vector4_operator_div_assign_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector4_operator_div_assign_1(L, self, argc);
    return luaL_error(L, "Ogre::Vector4::operator/=: no matching overload; expected operator_div_assign(Vector4 rkVector) or operator_div_assign(number fScalar)");
}

// Ogre::Vector4::dotProduct(const Ogre::Vector4 & vec) const -> Ogre::Real  [OgreVector4.h:393, inline]
int Vector4Binding::dotProduct(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector4 vec;
        checkVector4(L, 2, vec);
        Ogre::Real result = self.dotProduct(vec);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Vector4::dotProduct: %s", error.c_str());
}

// Ogre::Vector4::isNaN() const -> bool  [OgreVector4.h:398, inline]
int Vector4Binding::isNaN(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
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
    return luaL_error(L, "Ogre::Vector4::isNaN: %s", error.c_str());
}

// Statics and constructors

// Ogre::Vector4::Vector4() -> void  [OgreVector4.h:55, inline]
static int Vector4_Vector4_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector4 constructed = Ogre::Vector4();
        pushVector4(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Vector4: %s", error.c_str());
}

// Ogre::Vector4::Vector4(const Ogre::Vector3 & rhs) -> void  [OgreVector4.h:93, inline]
static int Vector4_Vector4_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rhs;
        checkVector3(L, 2, rhs);
        Ogre::Vector4 constructed = Ogre::Vector4(rhs);
        pushVector4(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Vector4: %s", error.c_str());
}

// Ogre::Vector4::Vector4(const Ogre::Vector4 & other) -> void  [OgreVector4.h:45, inline]
static int Vector4_Vector4_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector4 other;
        checkVector4(L, 2, other);
        Ogre::Vector4 constructed = Ogre::Vector4(other);
        pushVector4(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Vector4: %s", error.c_str());
}

// Ogre::Vector4::Vector4(const Ogre::Real scaler) -> void  [OgreVector4.h:85, inline]
static int Vector4_Vector4_3(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real scaler = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector4 constructed = Ogre::Vector4(scaler);
        pushVector4(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Vector4: %s", error.c_str());
}

// Ogre::Vector4::Vector4(const Ogre::Real fX, const Ogre::Real fY, const Ogre::Real fZ, const Ogre::Real fW) -> void  [OgreVector4.h:59, inline]
static int Vector4_Vector4_4(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fX = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real fY = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real fZ = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real fW = (Ogre::Real)luaL_checknumber(L, 5);
        Ogre::Vector4 constructed = Ogre::Vector4(fX, fY, fZ, fW);
        pushVector4(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Vector4: %s", error.c_str());
}

// Overloads: Vector4(), Vector4(Vector3 rhs), Vector4(Vector4 other), Vector4(number scaler) and Vector4(number fX, number fY, number fZ, number fW).
int Vector4Binding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Vector4_Vector4_0(L, argc);
    if (argc == 1 && lua_istable(L, 2) && !tableHasField(L, 2, "w")) return Vector4_Vector4_1(L, argc);
    if (argc == 1 && lua_istable(L, 2) && tableHasField(L, 2, "w")) return Vector4_Vector4_2(L, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Vector4_Vector4_3(L, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Vector4_Vector4_4(L, argc);
    return luaL_error(L, "Ogre.Vector4: no matching constructor; expected Vector4() or Vector4(Vector3 rhs) or Vector4(Vector4 other) or Vector4(number scaler) or Vector4(number fX, number fY, number fZ, number fW)");
}

static int Vector4_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "ZERO") == 0)
    {
        pushVector4(L, Ogre::Vector4::ZERO);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 64: void Vector4(...) - raw pointer argument or return
  line 72: void Vector4(...) - raw pointer argument or return
  line 80: void Vector4(...) - pointer not confirmed as one value (Ogre::Real *const r)
  line 115: Ogre::Real & operator_index(...) - operator
  line 123: Ogre::Real * ptr(...) - raw pointer argument or return
  line 128: const Ogre::Real * ptr(...) - raw pointer argument or return
  line 137: Ogre::Vector4 & operator_assign(...) - operator
  line 147: Ogre::Vector4 & operator_assign(...) - operator
  line 164: bool operator_ne(...) - operator
  line 172: Ogre::Vector4 & operator_assign(...) - operator
  line 240: const Ogre::Vector4 & operator_plus(...) - operator
*/

// Registration

int Vector4Binding::tostring(lua_State* L)
{
    Ogre::Vector4 self;
    checkVector4(L, 1, self);
    char buf[160];
    _snprintf(buf, sizeof(buf), "Ogre.Vector4(%g, %g, %g, %g)", (double)self.x, (double)self.y, (double)self.z, (double)self.w);
    lua_pushstring(L, buf);
    return 1;
}

void Vector4Binding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__tostring", Vector4Binding::tostring },
        { "__eq", Vector4Binding::operator_eq },
        { "__add", Vector4_meta_add },
        { "__sub", Vector4_meta_sub },
        { "__mul", Vector4_meta_mul },
        { "__div", Vector4_meta_div },
        { "__unm", Vector4Binding::operator_unm },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "swap", Vector4Binding::swap },
        { "operator_index", Vector4Binding::operator_index },
        { "operator_eq", Vector4Binding::operator_eq },
        { "operator_add", Vector4Binding::operator_add },
        { "operator_sub", Vector4Binding::operator_sub },
        { "operator_mul", Vector4Binding::operator_mul },
        { "operator_div", Vector4Binding::operator_div },
        { "operator_unm", Vector4Binding::operator_unm },
        { "operator_add_assign", Vector4Binding::operator_add_assign },
        { "operator_sub_assign", Vector4Binding::operator_sub_assign },
        { "operator_mul_assign", Vector4Binding::operator_mul_assign },
        { "operator_div_assign", Vector4Binding::operator_div_assign },
        { "dotProduct", Vector4Binding::dotProduct },
        { "isNaN", Vector4Binding::isNaN },
        { 0, 0 }
    };

    registerClass(
        L,
        Vector4Binding::getMetatableName(),
        meta,
        methods,
        Vector4_index,
        Vector4_newindex
    );

    luaL_getmetatable(L, Vector4Binding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "x", Vector4_get_x);
    registerGetter(L, "y", Vector4_get_y);
    registerGetter(L, "z", Vector4_get_z);
    registerGetter(L, "w", Vector4_get_w);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "x", Vector4_set_x);
    registerSetter(L, "y", Vector4_set_y);
    registerSetter(L, "z", Vector4_set_z);
    registerSetter(L, "w", Vector4_set_w);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Vector4");
    registerConstructor(L, Vector4Binding::construct);
    lua_getmetatable(L, -1);
    lua_pushcfunction(L, Vector4_class_index);
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);
    lua_pop(L, 1);
}

} // namespace KenshiLua
