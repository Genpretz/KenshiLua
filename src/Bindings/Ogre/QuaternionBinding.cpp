// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Quaternion
// Source: ogre/OgreQuaternion.h class Ogre::Quaternion
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreQuaternion.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/QuaternionBinding.h"
#include "Bindings/Ogre/DegreeBinding.h"
#include "Bindings/Ogre/Matrix3Binding.h"
#include "Bindings/Ogre/RadianBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (table math type; the receiver is read into a stack temporary)

static void Quaternion_store(lua_State* L, int idx, const Ogre::Quaternion& value)
{
    lua_pushnumber(L, (lua_Number)value.w); lua_setfield(L, idx, "w");
    lua_pushnumber(L, (lua_Number)value.x); lua_setfield(L, idx, "x");
    lua_pushnumber(L, (lua_Number)value.y); lua_setfield(L, idx, "y");
    lua_pushnumber(L, (lua_Number)value.z); lua_setfield(L, idx, "z");
}

static int Quaternion_index(lua_State* L)
{
    if (lua_type(L, 2) == LUA_TNUMBER)
    {
        Ogre::Quaternion self;
        checkQuaternion(L, 1, self);
        int i = (int)lua_tointeger(L, 2);
        if (i < 1 || i > 4) return luaL_error(L, "Ogre.Quaternion index out of range (1-4)");
        lua_pushnumber(L, (lua_Number)self[(size_t)(i - 1)]);
        return 1;
    }
    return genericPropertyIndex(L);
}

static int Quaternion_newindex(lua_State* L)
{
    if (lua_type(L, 2) == LUA_TNUMBER)
    {
        Ogre::Quaternion self;
        checkQuaternion(L, 1, self);
        int i = (int)lua_tointeger(L, 2);
        if (i < 1 || i > 4) return luaL_error(L, "Ogre.Quaternion index out of range (1-4)");
        self[(size_t)(i - 1)] = (Ogre::Real)luaL_checknumber(L, 3);
        Quaternion_store(L, 1, self);
        return 0;
    }
    return tablePropertyNewIndex(L);
}

// Getters and setters

// Ogre::Quaternion::w: Ogre::Real  [OgreQuaternion.h:320]
static int Quaternion_get_w(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.w);
    return 1;
}

static int Quaternion_set_w(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self.w = value;
    Quaternion_store(L, 1, self);
    return 0;
}

// Ogre::Quaternion::x: Ogre::Real  [OgreQuaternion.h:320]
static int Quaternion_get_x(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.x);
    return 1;
}

static int Quaternion_set_x(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self.x = value;
    Quaternion_store(L, 1, self);
    return 0;
}

// Ogre::Quaternion::y: Ogre::Real  [OgreQuaternion.h:320]
static int Quaternion_get_y(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.y);
    return 1;
}

static int Quaternion_set_y(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self.y = value;
    Quaternion_store(L, 1, self);
    return 0;
}

// Ogre::Quaternion::z: Ogre::Real  [OgreQuaternion.h:320]
static int Quaternion_get_z(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.z);
    return 1;
}

static int Quaternion_set_z(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self.z = value;
    Quaternion_store(L, 1, self);
    return 0;
}

// Methods

// Ogre::Quaternion::swap(Ogre::Quaternion & other) -> void  [OgreQuaternion.h:99, inline]
int QuaternionBinding::swap(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Quaternion other;
        checkQuaternion(L, 2, other);
        self.swap(other);
        Quaternion_store(L, 1, self);
        storeQuaternion(L, 2, other);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::swap: %s", error.c_str());
}

// Ogre::Quaternion::operator[](const size_t i) const -> Ogre::Real  [OgreQuaternion.h:108, inline]
int QuaternionBinding::operator_index(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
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
    return luaL_error(L, "Ogre::Quaternion::operator[]: %s", error.c_str());
}

// Ogre::Quaternion::FromRotationMatrix(const Ogre::Matrix3 & kRot) -> void  [OgreQuaternion.h:135, exported]
int QuaternionBinding::FromRotationMatrix(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Matrix3 kRot = *checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        self.FromRotationMatrix(kRot);
        Quaternion_store(L, 1, self);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::FromRotationMatrix: %s", error.c_str());
}

// Ogre::Quaternion::ToRotationMatrix(Ogre::Matrix3 & kRot) const -> void  [OgreQuaternion.h:136, exported]
int QuaternionBinding::ToRotationMatrix(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Matrix3* kRot = checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        self.ToRotationMatrix(*kRot);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::ToRotationMatrix: %s", error.c_str());
}

// Ogre::Quaternion::FromAngleAxis(const Ogre::Radian & rfAngle, const Ogre::Vector3 & rkAxis) -> void  [OgreQuaternion.h:140, exported]
int QuaternionBinding::FromAngleAxis(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Radian rfAngle;
        if (!RadianBinding::read(L, 2, rfAngle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Vector3 rkAxis;
        checkVector3(L, 3, rkAxis);
        self.FromAngleAxis(rfAngle, rkAxis);
        Quaternion_store(L, 1, self);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::FromAngleAxis: %s", error.c_str());
}

// Ogre::Quaternion::ToAngleAxis(Ogre::Radian & rfAngle, Ogre::Vector3 & rkAxis) const -> void  [OgreQuaternion.h:141, exported]
static int Quaternion_ToAngleAxis_0(lua_State* L, Ogre::Quaternion& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian* rfAngle = checkObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName());
        Ogre::Vector3 rkAxis;
        checkVector3(L, 3, rkAxis);
        self.ToAngleAxis(*rfAngle, rkAxis);
        storeVector3(L, 3, rkAxis);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::ToAngleAxis: %s", error.c_str());
}

// Ogre::Quaternion::ToAngleAxis(Ogre::Degree & dAngle, Ogre::Vector3 & rkAxis) const -> void  [OgreQuaternion.h:142, inline]
static int Quaternion_ToAngleAxis_1(lua_State* L, Ogre::Quaternion& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree* dAngle = checkObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName());
        Ogre::Vector3 rkAxis;
        checkVector3(L, 3, rkAxis);
        self.ToAngleAxis(*dAngle, rkAxis);
        storeVector3(L, 3, rkAxis);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::ToAngleAxis: %s", error.c_str());
}

// Overloads: ToAngleAxis(Radian rfAngle, Vector3 rkAxis) and ToAngleAxis(Degree dAngle, Vector3 rkAxis).
int QuaternionBinding::ToAngleAxis(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 2 && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr && lua_istable(L, 3)) return Quaternion_ToAngleAxis_0(L, self, argc);
    if (argc == 2 && testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr && lua_istable(L, 3)) return Quaternion_ToAngleAxis_1(L, self, argc);
    return luaL_error(L, "Ogre::Quaternion::ToAngleAxis: no matching overload; expected ToAngleAxis(Radian rfAngle, Vector3 rkAxis) or ToAngleAxis(Degree dAngle, Vector3 rkAxis)");
}

// Ogre::Quaternion::FromAxes(const Ogre::Vector3 & xAxis, const Ogre::Vector3 & yAxis, const Ogre::Vector3 & zAxis) -> void  [OgreQuaternion.h:151, exported]
int QuaternionBinding::FromAxes(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 xAxis;
        checkVector3(L, 2, xAxis);
        Ogre::Vector3 yAxis;
        checkVector3(L, 3, yAxis);
        Ogre::Vector3 zAxis;
        checkVector3(L, 4, zAxis);
        self.FromAxes(xAxis, yAxis, zAxis);
        Quaternion_store(L, 1, self);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::FromAxes: %s", error.c_str());
}

// Ogre::Quaternion::ToAxes(Ogre::Vector3 & xAxis, Ogre::Vector3 & yAxis, Ogre::Vector3 & zAxis) const -> void  [OgreQuaternion.h:154, exported]
int QuaternionBinding::ToAxes(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 xAxis;
        checkVector3(L, 2, xAxis);
        Ogre::Vector3 yAxis;
        checkVector3(L, 3, yAxis);
        Ogre::Vector3 zAxis;
        checkVector3(L, 4, zAxis);
        self.ToAxes(xAxis, yAxis, zAxis);
        storeVector3(L, 2, xAxis);
        storeVector3(L, 3, yAxis);
        storeVector3(L, 4, zAxis);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::ToAxes: %s", error.c_str());
}

// Ogre::Quaternion::xAxis() const -> Ogre::Vector3  [OgreQuaternion.h:159, exported]
int QuaternionBinding::xAxis(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 result = self.xAxis();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::xAxis: %s", error.c_str());
}

// Ogre::Quaternion::yAxis() const -> Ogre::Vector3  [OgreQuaternion.h:164, exported]
int QuaternionBinding::yAxis(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 result = self.yAxis();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::yAxis: %s", error.c_str());
}

// Ogre::Quaternion::zAxis() const -> Ogre::Vector3  [OgreQuaternion.h:169, exported]
int QuaternionBinding::zAxis(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Vector3 result = self.zAxis();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::zAxis: %s", error.c_str());
}

// Ogre::Quaternion::operator+(const Ogre::Quaternion & rkQ) const -> Ogre::Quaternion  [OgreQuaternion.h:179, exported]
int QuaternionBinding::operator_add(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Quaternion rkQ;
        checkQuaternion(L, 2, rkQ);
        Ogre::Quaternion result = self + rkQ;
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::operator+: %s", error.c_str());
}

// Ogre::Quaternion::operator-(const Ogre::Quaternion & rkQ) const -> Ogre::Quaternion  [OgreQuaternion.h:180, exported]
int QuaternionBinding::operator_sub(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Quaternion rkQ;
        checkQuaternion(L, 2, rkQ);
        Ogre::Quaternion result = self - rkQ;
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::operator-: %s", error.c_str());
}

// Ogre::Quaternion::operator*(const Ogre::Quaternion & rkQ) const -> Ogre::Quaternion  [OgreQuaternion.h:181, exported]
static int Quaternion_operator_mul_0(lua_State* L, Ogre::Quaternion& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Quaternion rkQ;
        checkQuaternion(L, 2, rkQ);
        Ogre::Quaternion result = self * rkQ;
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::operator*: %s", error.c_str());
}

// Ogre::Quaternion::operator*(const Ogre::Vector3 & rkVector) const -> Ogre::Vector3  [OgreQuaternion.h:210, exported]
static int Quaternion_operator_mul_1(lua_State* L, Ogre::Quaternion& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rkVector;
        checkVector3(L, 2, rkVector);
        Ogre::Vector3 result = self * rkVector;
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::operator*: %s", error.c_str());
}

// Ogre::Quaternion::operator*(Ogre::Real fScalar) const -> Ogre::Quaternion  [OgreQuaternion.h:182, exported]
static int Quaternion_operator_mul_2(lua_State* L, Ogre::Quaternion& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Quaternion result = self * fScalar;
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::operator*: %s", error.c_str());
}

// Overloads: operator_mul(Quaternion rkQ), operator_mul(Vector3 rkVector) and operator_mul(number fScalar).
int QuaternionBinding::operator_mul(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2) && tableHasField(L, 2, "w")) return Quaternion_operator_mul_0(L, self, argc);
    if (argc == 1 && lua_istable(L, 2) && !tableHasField(L, 2, "w")) return Quaternion_operator_mul_1(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Quaternion_operator_mul_2(L, self, argc);
    return luaL_error(L, "Ogre::Quaternion::operator*: no matching overload; expected operator_mul(Quaternion rkQ) or operator_mul(Vector3 rkVector) or operator_mul(number fScalar)");
}

// __mul with the Ogre.Quaternion on the right: Ogre::operator*(Ogre::Real, const Ogre::Quaternion &)
static int Quaternion_meta_mul(lua_State* L)
{
    if (lua_istable(L, 1)) return QuaternionBinding::operator_mul(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Quaternion rhs;
        checkQuaternion(L, 2, rhs);
        Ogre::Quaternion result = lhs * rhs;
        pushQuaternion(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.Quaternion: unsupported operands for *");
}

// Ogre::Quaternion::operator-() const -> Ogre::Quaternion  [OgreQuaternion.h:185, exported]
int QuaternionBinding::operator_unm(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Quaternion result = -self;
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::operator-: %s", error.c_str());
}

// Ogre::Quaternion::operator==(const Ogre::Quaternion & rhs) const -> bool  [OgreQuaternion.h:186, inline]
int QuaternionBinding::operator_eq(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Quaternion rhs;
        checkQuaternion(L, 2, rhs);
        bool result = self == rhs;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::operator==: %s", error.c_str());
}

// Ogre::Quaternion::Dot(const Ogre::Quaternion & rkQ) const -> Ogre::Real  [OgreQuaternion.h:197, exported]
int QuaternionBinding::Dot(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Quaternion rkQ;
        checkQuaternion(L, 2, rkQ);
        Ogre::Real result = self.Dot(rkQ);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::Dot: %s", error.c_str());
}

// Ogre::Quaternion::Norm() const -> Ogre::Real  [OgreQuaternion.h:201, exported]
int QuaternionBinding::Norm(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Real result = self.Norm();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::Norm: %s", error.c_str());
}

// Ogre::Quaternion::normalise() -> Ogre::Real  [OgreQuaternion.h:203, exported]
int QuaternionBinding::normalise(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Real result = self.normalise();
        lua_pushnumber(L, (lua_Number)result);
        Quaternion_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::normalise: %s", error.c_str());
}

// Ogre::Quaternion::Inverse() const -> Ogre::Quaternion  [OgreQuaternion.h:204, exported]
int QuaternionBinding::Inverse(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Quaternion result = self.Inverse();
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::Inverse: %s", error.c_str());
}

// Ogre::Quaternion::UnitInverse() const -> Ogre::Quaternion  [OgreQuaternion.h:205, exported]
int QuaternionBinding::UnitInverse(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Quaternion result = self.UnitInverse();
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::UnitInverse: %s", error.c_str());
}

// Ogre::Quaternion::Exp() const -> Ogre::Quaternion  [OgreQuaternion.h:206, exported]
int QuaternionBinding::Exp(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Quaternion result = self.Exp();
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::Exp: %s", error.c_str());
}

// Ogre::Quaternion::Log() const -> Ogre::Quaternion  [OgreQuaternion.h:207, exported]
int QuaternionBinding::Log(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Quaternion result = self.Log();
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::Log: %s", error.c_str());
}

// Ogre::Quaternion::getRoll(bool reprojectAxis = true) const -> Ogre::Radian  [OgreQuaternion.h:221, exported]
int QuaternionBinding::getRoll(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool reprojectAxis = lua_toboolean(L, 2) != 0;
            Ogre::Radian result = self.getRoll(reprojectAxis);
            pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
            return 1;
        }
        Ogre::Radian result = self.getRoll();
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::getRoll: %s", error.c_str());
}

// Ogre::Quaternion::getPitch(bool reprojectAxis = true) const -> Ogre::Radian  [OgreQuaternion.h:231, exported]
int QuaternionBinding::getPitch(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool reprojectAxis = lua_toboolean(L, 2) != 0;
            Ogre::Radian result = self.getPitch(reprojectAxis);
            pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
            return 1;
        }
        Ogre::Radian result = self.getPitch();
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::getPitch: %s", error.c_str());
}

// Ogre::Quaternion::getYaw(bool reprojectAxis = true) const -> Ogre::Radian  [OgreQuaternion.h:241, exported]
int QuaternionBinding::getYaw(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool reprojectAxis = lua_toboolean(L, 2) != 0;
            Ogre::Radian result = self.getYaw(reprojectAxis);
            pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
            return 1;
        }
        Ogre::Radian result = self.getYaw();
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::getYaw: %s", error.c_str());
}

// Ogre::Quaternion::equals(const Ogre::Quaternion & rhs, const Ogre::Radian & tolerance) const -> bool  [OgreQuaternion.h:247, exported]
int QuaternionBinding::equals(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    std::string error;
    try
    {
        Ogre::Quaternion rhs;
        checkQuaternion(L, 2, rhs);
        Ogre::Radian tolerance;
        if (!RadianBinding::read(L, 3, tolerance)) return luaL_argerror(L, 3, "Ogre.Radian or Ogre.Degree expected");
        bool result = self.equals(rhs, tolerance);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::equals: %s", error.c_str());
}

// Ogre::Quaternion::orientationEquals(const Ogre::Quaternion & other, Ogre::Real tolerance = 1e-3) const -> bool  [OgreQuaternion.h:257, inline]
int QuaternionBinding::orientationEquals(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::Quaternion other;
        checkQuaternion(L, 2, other);
        if (argc >= 2)
        {
            Ogre::Real tolerance = (Ogre::Real)luaL_checknumber(L, 3);
            bool result = self.orientationEquals(other, tolerance);
            lua_pushboolean(L, result ? 1 : 0);
            return 1;
        }
        bool result = self.orientationEquals(other);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::orientationEquals: %s", error.c_str());
}

// Ogre::Quaternion::isNaN() const -> bool  [OgreQuaternion.h:323, inline]
int QuaternionBinding::isNaN(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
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
    return luaL_error(L, "Ogre::Quaternion::isNaN: %s", error.c_str());
}

// Statics and constructors

// Ogre::Quaternion::Slerp(Ogre::Real fT, const Ogre::Quaternion & rkP, const Ogre::Quaternion & rkQ, bool shortestPath = false) -> Ogre::Quaternion  [OgreQuaternion.h:275, exported]
int QuaternionBinding::Slerp(lua_State* L)
{
    int argc = lua_gettop(L);
    std::string error;
    try
    {
        Ogre::Real fT = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Quaternion rkP;
        checkQuaternion(L, 2, rkP);
        Ogre::Quaternion rkQ;
        checkQuaternion(L, 3, rkQ);
        if (argc >= 4)
        {
            bool shortestPath = lua_toboolean(L, 4) != 0;
            Ogre::Quaternion result = Ogre::Quaternion::Slerp(fT, rkP, rkQ, shortestPath);
            pushQuaternion(L, result);
            return 1;
        }
        Ogre::Quaternion result = Ogre::Quaternion::Slerp(fT, rkP, rkQ);
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::Slerp: %s", error.c_str());
}

// Ogre::Quaternion::SlerpExtraSpins(Ogre::Real fT, const Ogre::Quaternion & rkP, const Ogre::Quaternion & rkQ, int iExtraSpins) -> Ogre::Quaternion  [OgreQuaternion.h:282, exported]
int QuaternionBinding::SlerpExtraSpins(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real fT = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Quaternion rkP;
        checkQuaternion(L, 2, rkP);
        Ogre::Quaternion rkQ;
        checkQuaternion(L, 3, rkQ);
        int iExtraSpins = (int)luaL_checkinteger(L, 4);
        Ogre::Quaternion result = Ogre::Quaternion::SlerpExtraSpins(fT, rkP, rkQ, iExtraSpins);
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::SlerpExtraSpins: %s", error.c_str());
}

// Ogre::Quaternion::Intermediate(const Ogre::Quaternion & rkQ0, const Ogre::Quaternion & rkQ1, const Ogre::Quaternion & rkQ2, Ogre::Quaternion & rka, Ogre::Quaternion & rkB) -> void  [OgreQuaternion.h:287, exported]
int QuaternionBinding::Intermediate(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Quaternion rkQ0;
        checkQuaternion(L, 1, rkQ0);
        Ogre::Quaternion rkQ1;
        checkQuaternion(L, 2, rkQ1);
        Ogre::Quaternion rkQ2;
        checkQuaternion(L, 3, rkQ2);
        Ogre::Quaternion rka;
        checkQuaternion(L, 4, rka);
        Ogre::Quaternion rkB;
        checkQuaternion(L, 5, rkB);
        Ogre::Quaternion::Intermediate(rkQ0, rkQ1, rkQ2, rka, rkB);
        storeQuaternion(L, 4, rka);
        storeQuaternion(L, 5, rkB);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::Intermediate: %s", error.c_str());
}

// Ogre::Quaternion::Squad(Ogre::Real fT, const Ogre::Quaternion & rkP, const Ogre::Quaternion & rkA, const Ogre::Quaternion & rkB, const Ogre::Quaternion & rkQ, bool shortestPath = false) -> Ogre::Quaternion  [OgreQuaternion.h:292, exported]
int QuaternionBinding::Squad(lua_State* L)
{
    int argc = lua_gettop(L);
    std::string error;
    try
    {
        Ogre::Real fT = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Quaternion rkP;
        checkQuaternion(L, 2, rkP);
        Ogre::Quaternion rkA;
        checkQuaternion(L, 3, rkA);
        Ogre::Quaternion rkB;
        checkQuaternion(L, 4, rkB);
        Ogre::Quaternion rkQ;
        checkQuaternion(L, 5, rkQ);
        if (argc >= 6)
        {
            bool shortestPath = lua_toboolean(L, 6) != 0;
            Ogre::Quaternion result = Ogre::Quaternion::Squad(fT, rkP, rkA, rkB, rkQ, shortestPath);
            pushQuaternion(L, result);
            return 1;
        }
        Ogre::Quaternion result = Ogre::Quaternion::Squad(fT, rkP, rkA, rkB, rkQ);
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::Squad: %s", error.c_str());
}

// Ogre::Quaternion::nlerp(Ogre::Real fT, const Ogre::Quaternion & rkP, const Ogre::Quaternion & rkQ, bool shortestPath = false) -> Ogre::Quaternion  [OgreQuaternion.h:310, exported]
int QuaternionBinding::nlerp(lua_State* L)
{
    int argc = lua_gettop(L);
    std::string error;
    try
    {
        Ogre::Real fT = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Quaternion rkP;
        checkQuaternion(L, 2, rkP);
        Ogre::Quaternion rkQ;
        checkQuaternion(L, 3, rkQ);
        if (argc >= 4)
        {
            bool shortestPath = lua_toboolean(L, 4) != 0;
            Ogre::Quaternion result = Ogre::Quaternion::nlerp(fT, rkP, rkQ, shortestPath);
            pushQuaternion(L, result);
            return 1;
        }
        Ogre::Quaternion result = Ogre::Quaternion::nlerp(fT, rkP, rkQ);
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Quaternion::nlerp: %s", error.c_str());
}

// Ogre::Quaternion::Quaternion() -> void  [OgreQuaternion.h:60, inline]
static int Quaternion_Quaternion_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Quaternion constructed = Ogre::Quaternion();
        pushQuaternion(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Quaternion: %s", error.c_str());
}

// Ogre::Quaternion::Quaternion(const Ogre::Matrix3 & rot) -> void  [OgreQuaternion.h:72, inline]
static int Quaternion_Quaternion_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Matrix3 rot = *checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        Ogre::Quaternion constructed = Ogre::Quaternion(rot);
        pushQuaternion(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Quaternion: %s", error.c_str());
}

// Ogre::Quaternion::Quaternion(const Ogre::Quaternion & other) -> void  [OgreQuaternion.h:56, inline]
static int Quaternion_Quaternion_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Quaternion other;
        checkQuaternion(L, 2, other);
        Ogre::Quaternion constructed = Ogre::Quaternion(other);
        pushQuaternion(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Quaternion: %s", error.c_str());
}

// Ogre::Quaternion::Quaternion(const Ogre::Radian & rfAngle, const Ogre::Vector3 & rkAxis) -> void  [OgreQuaternion.h:77, inline]
static int Quaternion_Quaternion_3(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian rfAngle;
        if (!RadianBinding::read(L, 2, rfAngle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Vector3 rkAxis;
        checkVector3(L, 3, rkAxis);
        Ogre::Quaternion constructed = Ogre::Quaternion(rfAngle, rkAxis);
        pushQuaternion(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Quaternion: %s", error.c_str());
}

// Ogre::Quaternion::Quaternion(const Ogre::Vector3 & xaxis, const Ogre::Vector3 & yaxis, const Ogre::Vector3 & zaxis) -> void  [OgreQuaternion.h:82, inline]
static int Quaternion_Quaternion_4(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 xaxis;
        checkVector3(L, 2, xaxis);
        Ogre::Vector3 yaxis;
        checkVector3(L, 3, yaxis);
        Ogre::Vector3 zaxis;
        checkVector3(L, 4, zaxis);
        Ogre::Quaternion constructed = Ogre::Quaternion(xaxis, yaxis, zaxis);
        pushQuaternion(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Quaternion: %s", error.c_str());
}

// Ogre::Quaternion::Quaternion(Ogre::Real fW, Ogre::Real fX, Ogre::Real fY, Ogre::Real fZ) -> void  [OgreQuaternion.h:65, inline]
static int Quaternion_Quaternion_5(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fW = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real fX = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real fY = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real fZ = (Ogre::Real)luaL_checknumber(L, 5);
        Ogre::Quaternion constructed = Ogre::Quaternion(fW, fX, fY, fZ);
        pushQuaternion(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Quaternion: %s", error.c_str());
}

// Overloads: Quaternion(), Quaternion(Matrix3 rot), Quaternion(Quaternion other), Quaternion(Radian rfAngle, Vector3 rkAxis), Quaternion(Vector3 xaxis, Vector3 yaxis, Vector3 zaxis) and Quaternion(number fW, number fX, number fY, number fZ).
int QuaternionBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Quaternion_Quaternion_0(L, argc);
    if (argc == 1 && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr) return Quaternion_Quaternion_1(L, argc);
    if (argc == 1 && lua_istable(L, 2) && tableHasField(L, 2, "w")) return Quaternion_Quaternion_2(L, argc);
    if (argc == 2 && testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr && lua_istable(L, 3)) return Quaternion_Quaternion_3(L, argc);
    if (argc == 3 && lua_istable(L, 2) && !tableHasField(L, 2, "w") && lua_istable(L, 3) && lua_istable(L, 4)) return Quaternion_Quaternion_4(L, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Quaternion_Quaternion_5(L, argc);
    if (argc == 2 && (testObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName()) != nullptr || testObject<Ogre::Degree>(L, 2, DegreeBinding::getMetatableName()) != nullptr) && lua_istable(L, 3)) return Quaternion_Quaternion_3(L, argc);
    return luaL_error(L, "Ogre.Quaternion: no matching constructor; expected Quaternion() or Quaternion(Matrix3 rot) or Quaternion(Quaternion other) or Quaternion(Radian rfAngle, Vector3 rkAxis) or Quaternion(Vector3 xaxis, Vector3 yaxis, Vector3 zaxis) or Quaternion(number fW, number fX, number fY, number fZ)");
}

static int Quaternion_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "msEpsilon") == 0)
    {
        lua_pushnumber(L, (lua_Number)Ogre::Quaternion::msEpsilon);
        return 1;
    }
    if (strcmp(key, "ZERO") == 0)
    {
        pushQuaternion(L, Ogre::Quaternion::ZERO);
        return 1;
    }
    if (strcmp(key, "IDENTITY") == 0)
    {
        pushQuaternion(L, Ogre::Quaternion::IDENTITY);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 87: void Quaternion(...) - pointer not confirmed as one value (const Ogre::Vector3 * akAxis)
  line 92: void Quaternion(...) - pointer not confirmed as one value (Ogre::Real * valptr)
  line 116: Ogre::Real & operator_index(...) - operator
  line 124: Ogre::Real * ptr(...) - raw pointer argument or return
  line 130: const Ogre::Real * ptr(...) - raw pointer argument or return
  line 150: void FromAxes(...) - pointer not confirmed as one value (const Ogre::Vector3 * akAxis)
  line 153: void ToAxes(...) - pointer not confirmed as one value (Ogre::Vector3 * akAxis)
  line 171: Ogre::Quaternion & operator_assign(...) - operator
  line 191: bool operator_ne(...) - operator
*/

// Registration

int QuaternionBinding::tostring(lua_State* L)
{
    Ogre::Quaternion self;
    checkQuaternion(L, 1, self);
    char buf[160];
    _snprintf(buf, sizeof(buf), "Ogre.Quaternion(%g, %g, %g, %g)", (double)self.w, (double)self.x, (double)self.y, (double)self.z);
    lua_pushstring(L, buf);
    return 1;
}

void QuaternionBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__tostring", QuaternionBinding::tostring },
        { "__add", QuaternionBinding::operator_add },
        { "__sub", QuaternionBinding::operator_sub },
        { "__mul", Quaternion_meta_mul },
        { "__unm", QuaternionBinding::operator_unm },
        { "__eq", QuaternionBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "swap", QuaternionBinding::swap },
        { "operator_index", QuaternionBinding::operator_index },
        { "FromRotationMatrix", QuaternionBinding::FromRotationMatrix },
        { "ToRotationMatrix", QuaternionBinding::ToRotationMatrix },
        { "FromAngleAxis", QuaternionBinding::FromAngleAxis },
        { "ToAngleAxis", QuaternionBinding::ToAngleAxis },
        { "FromAxes", QuaternionBinding::FromAxes },
        { "ToAxes", QuaternionBinding::ToAxes },
        { "xAxis", QuaternionBinding::xAxis },
        { "yAxis", QuaternionBinding::yAxis },
        { "zAxis", QuaternionBinding::zAxis },
        { "operator_add", QuaternionBinding::operator_add },
        { "operator_sub", QuaternionBinding::operator_sub },
        { "operator_mul", QuaternionBinding::operator_mul },
        { "operator_unm", QuaternionBinding::operator_unm },
        { "operator_eq", QuaternionBinding::operator_eq },
        { "Dot", QuaternionBinding::Dot },
        { "Norm", QuaternionBinding::Norm },
        { "normalise", QuaternionBinding::normalise },
        { "Inverse", QuaternionBinding::Inverse },
        { "UnitInverse", QuaternionBinding::UnitInverse },
        { "Exp", QuaternionBinding::Exp },
        { "Log", QuaternionBinding::Log },
        { "getRoll", QuaternionBinding::getRoll },
        { "getPitch", QuaternionBinding::getPitch },
        { "getYaw", QuaternionBinding::getYaw },
        { "equals", QuaternionBinding::equals },
        { "orientationEquals", QuaternionBinding::orientationEquals },
        { "isNaN", QuaternionBinding::isNaN },
        { 0, 0 }
    };

    registerClass(
        L,
        QuaternionBinding::getMetatableName(),
        meta,
        methods,
        Quaternion_index,
        Quaternion_newindex
    );

    luaL_getmetatable(L, QuaternionBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "w", Quaternion_get_w);
    registerGetter(L, "x", Quaternion_get_x);
    registerGetter(L, "y", Quaternion_get_y);
    registerGetter(L, "z", Quaternion_get_z);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "w", Quaternion_set_w);
    registerSetter(L, "x", Quaternion_set_x);
    registerSetter(L, "y", Quaternion_set_y);
    registerSetter(L, "z", Quaternion_set_z);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Quaternion");
    registerStaticMethod(L, "Slerp", QuaternionBinding::Slerp);
    registerStaticMethod(L, "SlerpExtraSpins", QuaternionBinding::SlerpExtraSpins);
    registerStaticMethod(L, "Intermediate", QuaternionBinding::Intermediate);
    registerStaticMethod(L, "Squad", QuaternionBinding::Squad);
    registerStaticMethod(L, "nlerp", QuaternionBinding::nlerp);
    registerConstructor(L, QuaternionBinding::construct);
    lua_getmetatable(L, -1);
    lua_pushcfunction(L, Quaternion_class_index);
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);
    lua_pop(L, 1);
}

} // namespace KenshiLua
