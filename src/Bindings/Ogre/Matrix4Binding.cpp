// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Matrix4
// Source: ogre/OgreMatrix4.h class Ogre::Matrix4
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMatrix4.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/Matrix4Binding.h"
#include "Bindings/Ogre/Matrix3Binding.h"
#include "Bindings/Ogre/PlaneBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Matrix4* Matrix4Binding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Matrix4>(L, idx, Matrix4Binding::getMetatableName());
}

bool Matrix4Binding::read(lua_State* L, int idx, Ogre::Matrix4& out)
{
    Ogre::Matrix4* own = testObject<Ogre::Matrix4>(L, idx, Matrix4Binding::getMetatableName());
    if (own) { out = *own; return true; }
    Ogre::Matrix3* matrix3 = testObject<Ogre::Matrix3>(L, idx, Matrix3Binding::getMetatableName());
    if (matrix3) { out = Ogre::Matrix4(*matrix3); return true; }
    if (lua_istable(L, idx))
    {
        Ogre::Quaternion value;
        checkQuaternion(L, idx, value);
        out = Ogre::Matrix4(value);
        return true;
    }
    return false;
}

// Methods

// Ogre::Matrix4::swap(Ogre::Matrix4 & other) -> void  [OgreMatrix4.h:149, inline]
int Matrix4Binding::swap(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix4* other = checkObject<Ogre::Matrix4>(L, 2, Matrix4Binding::getMetatableName());
        self->swap(*other);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::swap: %s", error.c_str());
}

// Ogre::Matrix4::concatenate(const Ogre::Matrix4 & m2) const -> Ogre::Matrix4  [OgreMatrix4.h:218, inline]
int Matrix4Binding::concatenate(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix4 m2;
        if (!Matrix4Binding::read(L, 2, m2)) return luaL_argerror(L, 2, "Ogre.Matrix4 or Ogre.Matrix3 or Quaternion expected");
        Ogre::Matrix4 result = self->concatenate(m2);
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::concatenate: %s", error.c_str());
}

// Ogre::Matrix4::operator*(const Ogre::Matrix4 & m2) const -> Ogre::Matrix4  [OgreMatrix4.h:247, inline]
static int Matrix4_operator_mul_0(lua_State* L, Ogre::Matrix4* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Matrix4 m2;
        if (!Matrix4Binding::read(L, 2, m2)) return luaL_argerror(L, 2, "Ogre.Matrix4 or Ogre.Matrix3 or Quaternion expected");
        Ogre::Matrix4 result = (*self) * m2;
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::operator*: %s", error.c_str());
}

// Ogre::Matrix4::operator*(const Ogre::Plane & p) const -> Ogre::Plane  [OgreMatrix4.h:282, inline]
static int Matrix4_operator_mul_1(lua_State* L, Ogre::Matrix4* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Plane p = *checkObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName());
        Ogre::Plane result = (*self) * p;
        pushValue<Ogre::Plane>(L, result, PlaneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::operator*: %s", error.c_str());
}

// Ogre::Matrix4::operator*(const Ogre::Vector3 & v) const -> Ogre::Vector3  [OgreMatrix4.h:261, inline]
static int Matrix4_operator_mul_2(lua_State* L, Ogre::Matrix4* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 v;
        checkVector3(L, 2, v);
        Ogre::Vector3 result = (*self) * v;
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::operator*: %s", error.c_str());
}

// Ogre::Matrix4::operator*(const Ogre::Vector4 & v) const -> Ogre::Vector4  [OgreMatrix4.h:273, inline]
static int Matrix4_operator_mul_3(lua_State* L, Ogre::Matrix4* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector4 v;
        checkVector4(L, 2, v);
        Ogre::Vector4 result = (*self) * v;
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::operator*: %s", error.c_str());
}

// Ogre::Matrix4::operator*(Ogre::Real scalar) const -> Ogre::Matrix4  [OgreMatrix4.h:561, inline]
static int Matrix4_operator_mul_4(lua_State* L, Ogre::Matrix4* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real scalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Matrix4 result = (*self) * scalar;
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::operator*: %s", error.c_str());
}

// Overloads: operator_mul(Matrix4 m2), operator_mul(Plane p), operator_mul(Vector3 v), operator_mul(Vector4 v) and operator_mul(number scalar).
int Matrix4Binding::operator_mul(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Matrix4>(L, 2, Matrix4Binding::getMetatableName()) != nullptr) return Matrix4_operator_mul_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName()) != nullptr) return Matrix4_operator_mul_1(L, self, argc);
    if (argc == 1 && lua_istable(L, 2) && !tableHasField(L, 2, "w")) return Matrix4_operator_mul_2(L, self, argc);
    if (argc == 1 && lua_istable(L, 2) && tableHasField(L, 2, "w")) return Matrix4_operator_mul_3(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Matrix4_operator_mul_4(L, self, argc);
    if (argc == 1 && (testObject<Ogre::Matrix4>(L, 2, Matrix4Binding::getMetatableName()) != nullptr || testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr || lua_istable(L, 2))) return Matrix4_operator_mul_0(L, self, argc);
    return luaL_error(L, "Ogre::Matrix4::operator*: no matching overload; expected operator_mul(Matrix4 m2) or operator_mul(Plane p) or operator_mul(Vector3 v) or operator_mul(Vector4 v) or operator_mul(number scalar)");
}

// __mul with the Ogre.Matrix4 on the right: Ogre::operator*(const Ogre::Vector4 &, const Ogre::Matrix4 &)
static int Matrix4_meta_mul(lua_State* L)
{
    if (testObject<Ogre::Matrix4>(L, 1, Matrix4Binding::getMetatableName()) != nullptr) return Matrix4Binding::operator_mul(L);
    if (lua_istable(L, 1) && testObject<Ogre::Matrix4>(L, 2, Matrix4Binding::getMetatableName()) != nullptr)
    {
        Ogre::Vector4 lhs;
        checkVector4(L, 1, lhs);
        Ogre::Matrix4* rhs = Matrix4Binding::getInstance(L, 2);
        Ogre::Vector4 result = lhs * (*rhs);
        pushVector4(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.Matrix4: unsupported operands for *");
}

// Ogre::Matrix4::operator+(const Ogre::Matrix4 & m2) const -> Ogre::Matrix4  [OgreMatrix4.h:299, inline]
int Matrix4Binding::operator_add(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix4 m2;
        if (!Matrix4Binding::read(L, 2, m2)) return luaL_argerror(L, 2, "Ogre.Matrix4 or Ogre.Matrix3 or Quaternion expected");
        Ogre::Matrix4 result = (*self) + m2;
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::operator+: %s", error.c_str());
}

// Ogre::Matrix4::operator-(const Ogre::Matrix4 & m2) const -> Ogre::Matrix4  [OgreMatrix4.h:328, inline]
int Matrix4Binding::operator_sub(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix4 m2;
        if (!Matrix4Binding::read(L, 2, m2)) return luaL_argerror(L, 2, "Ogre.Matrix4 or Ogre.Matrix3 or Quaternion expected");
        Ogre::Matrix4 result = (*self) - m2;
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::operator-: %s", error.c_str());
}

// Ogre::Matrix4::operator==(const Ogre::Matrix4 & m2) const -> bool  [OgreMatrix4.h:356, inline]
int Matrix4Binding::operator_eq(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix4 m2;
        if (!Matrix4Binding::read(L, 2, m2)) return luaL_argerror(L, 2, "Ogre.Matrix4 or Ogre.Matrix3 or Quaternion expected");
        bool result = (*self) == m2;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::operator==: %s", error.c_str());
}

// Ogre::Matrix4::transpose() const -> Ogre::Matrix4  [OgreMatrix4.h:389, inline]
int Matrix4Binding::transpose(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix4 result = self->transpose();
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::transpose: %s", error.c_str());
}

// Ogre::Matrix4::setTrans(const Ogre::Vector3 & v) -> void  [OgreMatrix4.h:404, inline]
int Matrix4Binding::setTrans(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 v;
        checkVector3(L, 2, v);
        self->setTrans(v);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::setTrans: %s", error.c_str());
}

// Ogre::Matrix4::getTrans() const -> Ogre::Vector3  [OgreMatrix4.h:413, inline]
int Matrix4Binding::getTrans(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getTrans();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::getTrans: %s", error.c_str());
}

// Ogre::Matrix4::makeTrans(const Ogre::Vector3 & v) -> void  [OgreMatrix4.h:421, inline]
static int Matrix4_makeTrans_0(lua_State* L, Ogre::Matrix4* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 v;
        checkVector3(L, 2, v);
        self->makeTrans(v);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::makeTrans: %s", error.c_str());
}

// Ogre::Matrix4::makeTrans(Ogre::Real tx, Ogre::Real ty, Ogre::Real tz) -> void  [OgreMatrix4.h:429, inline]
static int Matrix4_makeTrans_1(lua_State* L, Ogre::Matrix4* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real tx = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real ty = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real tz = (Ogre::Real)luaL_checknumber(L, 4);
        self->makeTrans(tx, ty, tz);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::makeTrans: %s", error.c_str());
}

// Overloads: makeTrans(Vector3 v) and makeTrans(number tx, number ty, number tz).
int Matrix4Binding::makeTrans(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Matrix4_makeTrans_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Matrix4_makeTrans_1(L, self, argc);
    return luaL_error(L, "Ogre::Matrix4::makeTrans: no matching overload; expected makeTrans(Vector3 v) or makeTrans(number tx, number ty, number tz)");
}

// Ogre::Matrix4::setScale(const Ogre::Vector3 & v) -> void  [OgreMatrix4.h:472, inline]
int Matrix4Binding::setScale(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 v;
        checkVector3(L, 2, v);
        self->setScale(v);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::setScale: %s", error.c_str());
}

// Ogre::Matrix4::extract3x3Matrix(Ogre::Matrix3 & m3x3) const -> void  [OgreMatrix4.h:508, inline]
int Matrix4Binding::extract3x3Matrix(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix3* m3x3 = checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        self->extract3x3Matrix(*m3x3);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::extract3x3Matrix: %s", error.c_str());
}

// Ogre::Matrix4::hasScale() const -> bool  [OgreMatrix4.h:523, inline]
int Matrix4Binding::hasScale(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasScale();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::hasScale: %s", error.c_str());
}

// Ogre::Matrix4::hasNegativeScale() const -> bool  [OgreMatrix4.h:540, inline]
int Matrix4Binding::hasNegativeScale(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasNegativeScale();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::hasNegativeScale: %s", error.c_str());
}

// Ogre::Matrix4::extractQuaternion() const -> Ogre::Quaternion  [OgreMatrix4.h:547, inline]
int Matrix4Binding::extractQuaternion(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Quaternion result = self->extractQuaternion();
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::extractQuaternion: %s", error.c_str());
}

// Ogre::Matrix4::adjoint() const -> Ogre::Matrix4  [OgreMatrix4.h:589, exported]
int Matrix4Binding::adjoint(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix4 result = self->adjoint();
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::adjoint: %s", error.c_str());
}

// Ogre::Matrix4::determinant() const -> Ogre::Real  [OgreMatrix4.h:590, exported]
int Matrix4Binding::determinant(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->determinant();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::determinant: %s", error.c_str());
}

// Ogre::Matrix4::inverse() const -> Ogre::Matrix4  [OgreMatrix4.h:591, exported]
int Matrix4Binding::inverse(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix4 result = self->inverse();
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::inverse: %s", error.c_str());
}

// Ogre::Matrix4::makeTransform(const Ogre::Vector3 & position, const Ogre::Vector3 & scale, const Ogre::Quaternion & orientation) -> void  [OgreMatrix4.h:599, exported]
int Matrix4Binding::makeTransform(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 position;
        checkVector3(L, 2, position);
        Ogre::Vector3 scale;
        checkVector3(L, 3, scale);
        Ogre::Quaternion orientation;
        checkQuaternion(L, 4, orientation);
        self->makeTransform(position, scale, orientation);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::makeTransform: %s", error.c_str());
}

// Ogre::Matrix4::makeInverseTransform(const Ogre::Vector3 & position, const Ogre::Vector3 & scale, const Ogre::Quaternion & orientation) -> void  [OgreMatrix4.h:606, exported]
int Matrix4Binding::makeInverseTransform(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 position;
        checkVector3(L, 2, position);
        Ogre::Vector3 scale;
        checkVector3(L, 3, scale);
        Ogre::Quaternion orientation;
        checkQuaternion(L, 4, orientation);
        self->makeInverseTransform(position, scale, orientation);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::makeInverseTransform: %s", error.c_str());
}

// Ogre::Matrix4::decomposition(Ogre::Vector3 & position, Ogre::Vector3 & scale, Ogre::Quaternion & orientation) const -> void  [OgreMatrix4.h:610, exported]
int Matrix4Binding::decomposition(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 position;
        checkVector3(L, 2, position);
        Ogre::Vector3 scale;
        checkVector3(L, 3, scale);
        Ogre::Quaternion orientation;
        checkQuaternion(L, 4, orientation);
        self->decomposition(position, scale, orientation);
        storeVector3(L, 2, position);
        storeVector3(L, 3, scale);
        storeQuaternion(L, 4, orientation);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::decomposition: %s", error.c_str());
}

// Ogre::Matrix4::isAffine() const -> bool  [OgreMatrix4.h:617, inline]
int Matrix4Binding::isAffine(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isAffine();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::isAffine: %s", error.c_str());
}

// Ogre::Matrix4::inverseAffine() const -> Ogre::Matrix4  [OgreMatrix4.h:626, exported]
int Matrix4Binding::inverseAffine(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix4 result = self->inverseAffine();
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::inverseAffine: %s", error.c_str());
}

// Ogre::Matrix4::concatenateAffine(const Ogre::Matrix4 & m2) const -> Ogre::Matrix4  [OgreMatrix4.h:632, inline]
int Matrix4Binding::concatenateAffine(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix4 m2;
        if (!Matrix4Binding::read(L, 2, m2)) return luaL_argerror(L, 2, "Ogre.Matrix4 or Ogre.Matrix3 or Quaternion expected");
        Ogre::Matrix4 result = self->concatenateAffine(m2);
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::concatenateAffine: %s", error.c_str());
}

// Ogre::Matrix4::transformAffine(const Ogre::Vector3 & v) const -> Ogre::Vector3  [OgreMatrix4.h:662, inline]
static int Matrix4_transformAffine_0(lua_State* L, Ogre::Matrix4* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 v;
        checkVector3(L, 2, v);
        Ogre::Vector3 result = self->transformAffine(v);
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::transformAffine: %s", error.c_str());
}

// Ogre::Matrix4::transformAffine(const Ogre::Vector4 & v) const -> Ogre::Vector4  [OgreMatrix4.h:676, inline]
static int Matrix4_transformAffine_1(lua_State* L, Ogre::Matrix4* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector4 v;
        checkVector4(L, 2, v);
        Ogre::Vector4 result = self->transformAffine(v);
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::transformAffine: %s", error.c_str());
}

// Overloads: transformAffine(Vector3 v) and transformAffine(Vector4 v).
int Matrix4Binding::transformAffine(lua_State* L)
{
    Ogre::Matrix4* self = Matrix4Binding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2) && !tableHasField(L, 2, "w")) return Matrix4_transformAffine_0(L, self, argc);
    if (argc == 1 && lua_istable(L, 2) && tableHasField(L, 2, "w")) return Matrix4_transformAffine_1(L, self, argc);
    return luaL_error(L, "Ogre::Matrix4::transformAffine: no matching overload; expected transformAffine(Vector3 v) or transformAffine(Vector4 v)");
}

// Statics and constructors

// Ogre::Matrix4::getTrans(const Ogre::Vector3 & v) -> Ogre::Matrix4  [OgreMatrix4.h:439, inline]
static int Matrix4_static_getTrans_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 v;
        checkVector3(L, 1, v);
        Ogre::Matrix4 result = Ogre::Matrix4::getTrans(v);
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::getTrans: %s", error.c_str());
}

// Ogre::Matrix4::getTrans(Ogre::Real t_x, Ogre::Real t_y, Ogre::Real t_z) -> Ogre::Matrix4  [OgreMatrix4.h:453, inline]
static int Matrix4_static_getTrans_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real t_x = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real t_y = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real t_z = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Matrix4 result = Ogre::Matrix4::getTrans(t_x, t_y, t_z);
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::getTrans: %s", error.c_str());
}

// Overloads: getTrans(Vector3 v) and getTrans(number t_x, number t_y, number t_z).
int Matrix4Binding::static_getTrans(lua_State* L)
{
    int argc = lua_gettop(L);
    if (argc == 1 && lua_istable(L, 1)) return Matrix4_static_getTrans_0(L, argc);
    if (argc == 3 && lua_type(L, 1) == LUA_TNUMBER && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Matrix4_static_getTrans_1(L, argc);
    return luaL_error(L, "Ogre::Matrix4::getTrans: no matching overload; expected getTrans(Vector3 v) or getTrans(number t_x, number t_y, number t_z)");
}

// Ogre::Matrix4::getScale(const Ogre::Vector3 & v) -> Ogre::Matrix4  [OgreMatrix4.h:481, inline]
static int Matrix4_getScale_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 v;
        checkVector3(L, 1, v);
        Ogre::Matrix4 result = Ogre::Matrix4::getScale(v);
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::getScale: %s", error.c_str());
}

// Ogre::Matrix4::getScale(Ogre::Real s_x, Ogre::Real s_y, Ogre::Real s_z) -> Ogre::Matrix4  [OgreMatrix4.h:494, inline]
static int Matrix4_getScale_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real s_x = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real s_y = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real s_z = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Matrix4 result = Ogre::Matrix4::getScale(s_x, s_y, s_z);
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix4::getScale: %s", error.c_str());
}

// Overloads: getScale(Vector3 v) and getScale(number s_x, number s_y, number s_z).
int Matrix4Binding::getScale(lua_State* L)
{
    int argc = lua_gettop(L);
    if (argc == 1 && lua_istable(L, 1)) return Matrix4_getScale_0(L, argc);
    if (argc == 3 && lua_type(L, 1) == LUA_TNUMBER && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Matrix4_getScale_1(L, argc);
    return luaL_error(L, "Ogre::Matrix4::getScale: no matching overload; expected getScale(Vector3 v) or getScale(number s_x, number s_y, number s_z)");
}

// Ogre::Matrix4::Matrix4() -> void  [OgreMatrix4.h:98, inline]
static int Matrix4_Matrix4_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Matrix4 constructed = Ogre::Matrix4();
        pushValue<Ogre::Matrix4>(L, constructed, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Matrix4: %s", error.c_str());
}

// Ogre::Matrix4::Matrix4(const Ogre::Matrix3 & m3x3) -> void  [OgreMatrix4.h:129, inline]
static int Matrix4_Matrix4_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Matrix3 m3x3 = *checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        Ogre::Matrix4 constructed = Ogre::Matrix4(m3x3);
        pushValue<Ogre::Matrix4>(L, constructed, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Matrix4: %s", error.c_str());
}

// Ogre::Matrix4::Matrix4(const Ogre::Matrix4 & other) -> void  [OgreMatrix4.h:79, inline]
static int Matrix4_Matrix4_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Matrix4 other;
        if (!Matrix4Binding::read(L, 2, other)) return luaL_argerror(L, 2, "Ogre.Matrix4 or Ogre.Matrix3 or Quaternion expected");
        Ogre::Matrix4 constructed = Ogre::Matrix4(other);
        pushValue<Ogre::Matrix4>(L, constructed, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Matrix4: %s", error.c_str());
}

// Ogre::Matrix4::Matrix4(const Ogre::Quaternion & rot) -> void  [OgreMatrix4.h:138, inline]
static int Matrix4_Matrix4_3(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Quaternion rot;
        checkQuaternion(L, 2, rot);
        Ogre::Matrix4 constructed = Ogre::Matrix4(rot);
        pushValue<Ogre::Matrix4>(L, constructed, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Matrix4: %s", error.c_str());
}

// Ogre::Matrix4::Matrix4(Ogre::Real m00, Ogre::Real m01, Ogre::Real m02, Ogre::Real m03, Ogre::Real m10, Ogre::Real m11, Ogre::Real m12, Ogre::Real m13, Ogre::Real m20, Ogre::Real m21, Ogre::Real m22, Ogre::Real m23, Ogre::Real m30, Ogre::Real m31, Ogre::Real m32, Ogre::Real m33) -> void  [OgreMatrix4.h:102, inline]
static int Matrix4_Matrix4_4(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real m00 = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real m01 = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real m02 = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real m03 = (Ogre::Real)luaL_checknumber(L, 5);
        Ogre::Real m10 = (Ogre::Real)luaL_checknumber(L, 6);
        Ogre::Real m11 = (Ogre::Real)luaL_checknumber(L, 7);
        Ogre::Real m12 = (Ogre::Real)luaL_checknumber(L, 8);
        Ogre::Real m13 = (Ogre::Real)luaL_checknumber(L, 9);
        Ogre::Real m20 = (Ogre::Real)luaL_checknumber(L, 10);
        Ogre::Real m21 = (Ogre::Real)luaL_checknumber(L, 11);
        Ogre::Real m22 = (Ogre::Real)luaL_checknumber(L, 12);
        Ogre::Real m23 = (Ogre::Real)luaL_checknumber(L, 13);
        Ogre::Real m30 = (Ogre::Real)luaL_checknumber(L, 14);
        Ogre::Real m31 = (Ogre::Real)luaL_checknumber(L, 15);
        Ogre::Real m32 = (Ogre::Real)luaL_checknumber(L, 16);
        Ogre::Real m33 = (Ogre::Real)luaL_checknumber(L, 17);
        Ogre::Matrix4 constructed = Ogre::Matrix4(m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33);
        pushValue<Ogre::Matrix4>(L, constructed, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Matrix4: %s", error.c_str());
}

// Overloads: Matrix4(), Matrix4(Matrix3 m3x3), Matrix4(Matrix4 other), Matrix4(Quaternion rot) and Matrix4(number m00, number m01, number m02, number m03, number m10, number m11, number m12, number m13, number m20, number m21, number m22, number m23, number m30, number m31, number m32, number m33).
int Matrix4Binding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Matrix4_Matrix4_0(L, argc);
    if (argc == 1 && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr) return Matrix4_Matrix4_1(L, argc);
    if (argc == 1 && testObject<Ogre::Matrix4>(L, 2, Matrix4Binding::getMetatableName()) != nullptr) return Matrix4_Matrix4_2(L, argc);
    if (argc == 1 && lua_istable(L, 2)) return Matrix4_Matrix4_3(L, argc);
    if (argc == 16 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TNUMBER && lua_type(L, 8) == LUA_TNUMBER && lua_type(L, 9) == LUA_TNUMBER && lua_type(L, 10) == LUA_TNUMBER && lua_type(L, 11) == LUA_TNUMBER && lua_type(L, 12) == LUA_TNUMBER && lua_type(L, 13) == LUA_TNUMBER && lua_type(L, 14) == LUA_TNUMBER && lua_type(L, 15) == LUA_TNUMBER && lua_type(L, 16) == LUA_TNUMBER && lua_type(L, 17) == LUA_TNUMBER) return Matrix4_Matrix4_4(L, argc);
    return luaL_error(L, "Ogre.Matrix4: no matching constructor; expected Matrix4() or Matrix4(Matrix3 m3x3) or Matrix4(Matrix4 other) or Matrix4(Quaternion rot) or Matrix4(number m00, number m01, number m02, number m03, number m10, number m11, number m12, number m13, number m20, number m21, number m22, number m23, number m30, number m31, number m32, number m33)");
}

static int Matrix4_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "ZERO") == 0)
    {
        pushValue<Ogre::Matrix4>(L, Ogre::Matrix4::ZERO, Matrix4Binding::getMetatableName());
        return 1;
    }
    if (strcmp(key, "ZEROAFFINE") == 0)
    {
        pushValue<Ogre::Matrix4>(L, Ogre::Matrix4::ZEROAFFINE, Matrix4Binding::getMetatableName());
        return 1;
    }
    if (strcmp(key, "IDENTITY") == 0)
    {
        pushValue<Ogre::Matrix4>(L, Ogre::Matrix4::IDENTITY, Matrix4Binding::getMetatableName());
        return 1;
    }
    if (strcmp(key, "CLIPSPACE2DTOIMAGESPACE") == 0)
    {
        pushValue<Ogre::Matrix4>(L, Ogre::Matrix4::CLIPSPACE2DTOIMAGESPACE, Matrix4Binding::getMetatableName());
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 169: Ogre::Real * operator_index(...) - operator
  line 175: const Ogre::Real * operator_index(...) - operator
  line 369: bool operator_ne(...) - operator
  line 382: void operator_assign(...) - operator
*/

// Registration

int Matrix4Binding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Matrix4", (void*)getInstance(L, 1));
}

void Matrix4Binding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::Matrix4> },
        { "__tostring", Matrix4Binding::tostring },
        { "__mul", Matrix4_meta_mul },
        { "__add", Matrix4Binding::operator_add },
        { "__sub", Matrix4Binding::operator_sub },
        { "__eq", Matrix4Binding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "swap", Matrix4Binding::swap },
        { "concatenate", Matrix4Binding::concatenate },
        { "operator_mul", Matrix4Binding::operator_mul },
        { "operator_add", Matrix4Binding::operator_add },
        { "operator_sub", Matrix4Binding::operator_sub },
        { "operator_eq", Matrix4Binding::operator_eq },
        { "transpose", Matrix4Binding::transpose },
        { "setTrans", Matrix4Binding::setTrans },
        { "getTrans", Matrix4Binding::getTrans },
        { "makeTrans", Matrix4Binding::makeTrans },
        { "setScale", Matrix4Binding::setScale },
        { "extract3x3Matrix", Matrix4Binding::extract3x3Matrix },
        { "hasScale", Matrix4Binding::hasScale },
        { "hasNegativeScale", Matrix4Binding::hasNegativeScale },
        { "extractQuaternion", Matrix4Binding::extractQuaternion },
        { "adjoint", Matrix4Binding::adjoint },
        { "determinant", Matrix4Binding::determinant },
        { "inverse", Matrix4Binding::inverse },
        { "makeTransform", Matrix4Binding::makeTransform },
        { "makeInverseTransform", Matrix4Binding::makeInverseTransform },
        { "decomposition", Matrix4Binding::decomposition },
        { "isAffine", Matrix4Binding::isAffine },
        { "inverseAffine", Matrix4Binding::inverseAffine },
        { "concatenateAffine", Matrix4Binding::concatenateAffine },
        { "transformAffine", Matrix4Binding::transformAffine },
        { 0, 0 }
    };

    registerClass(
        L,
        Matrix4Binding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, Matrix4Binding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Matrix4");
    registerStaticMethod(L, "getTrans", Matrix4Binding::static_getTrans);
    registerStaticMethod(L, "getScale", Matrix4Binding::getScale);
    registerConstructor(L, Matrix4Binding::construct);
    lua_getmetatable(L, -1);
    lua_pushcfunction(L, Matrix4_class_index);
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);
    lua_pop(L, 1);
}

} // namespace KenshiLua
