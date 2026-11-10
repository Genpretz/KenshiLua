// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Matrix3
// Source: ogre/OgreMatrix3.h class Ogre::Matrix3
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMatrix3.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/Matrix3Binding.h"
#include "Bindings/Ogre/DegreeBinding.h"
#include "Bindings/Ogre/RadianBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Matrix3* Matrix3Binding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Matrix3>(L, idx, Matrix3Binding::getMetatableName());
}

// Methods

// Ogre::Matrix3::swap(Ogre::Matrix3 & other) -> void  [OgreMatrix3.h:101, inline]
int Matrix3Binding::swap(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix3* other = checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        self->swap(*other);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::swap: %s", error.c_str());
}

// Ogre::Matrix3::GetColumn(size_t iCol) const -> Ogre::Vector3  [OgreMatrix3.h:131, exported]
int Matrix3Binding::GetColumn(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t iCol = (size_t)luaL_checkinteger(L, 2);
        Ogre::Vector3 result = self->GetColumn(iCol);
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::GetColumn: %s", error.c_str());
}

// Ogre::Matrix3::SetColumn(size_t iCol, const Ogre::Vector3 & vec) -> void  [OgreMatrix3.h:132, exported]
int Matrix3Binding::SetColumn(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t iCol = (size_t)luaL_checkinteger(L, 2);
        Ogre::Vector3 vec;
        checkVector3(L, 3, vec);
        self->SetColumn(iCol, vec);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::SetColumn: %s", error.c_str());
}

// Ogre::Matrix3::FromAxes(const Ogre::Vector3 & xAxis, const Ogre::Vector3 & yAxis, const Ogre::Vector3 & zAxis) -> void  [OgreMatrix3.h:133, exported]
int Matrix3Binding::FromAxes(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 xAxis;
        checkVector3(L, 2, xAxis);
        Ogre::Vector3 yAxis;
        checkVector3(L, 3, yAxis);
        Ogre::Vector3 zAxis;
        checkVector3(L, 4, zAxis);
        self->FromAxes(xAxis, yAxis, zAxis);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::FromAxes: %s", error.c_str());
}

// Ogre::Matrix3::operator==(const Ogre::Matrix3 & rkMatrix) const -> bool  [OgreMatrix3.h:144, exported]
int Matrix3Binding::operator_eq(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix3 rkMatrix = *checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        bool result = (*self) == rkMatrix;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::operator==: %s", error.c_str());
}

// Ogre::Matrix3::operator+(const Ogre::Matrix3 & rkMatrix) const -> Ogre::Matrix3  [OgreMatrix3.h:156, exported]
int Matrix3Binding::operator_add(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix3 rkMatrix = *checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        Ogre::Matrix3 result = (*self) + rkMatrix;
        pushValue<Ogre::Matrix3>(L, result, Matrix3Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::operator+: %s", error.c_str());
}

// Ogre::Matrix3::operator-(const Ogre::Matrix3 & rkMatrix) const -> Ogre::Matrix3  [OgreMatrix3.h:160, exported]
int Matrix3Binding::operator_sub(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix3 rkMatrix = *checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        Ogre::Matrix3 result = (*self) - rkMatrix;
        pushValue<Ogre::Matrix3>(L, result, Matrix3Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::operator-: %s", error.c_str());
}

// Ogre::Matrix3::operator*(const Ogre::Matrix3 & rkMatrix) const -> Ogre::Matrix3  [OgreMatrix3.h:164, exported]
static int Matrix3_operator_mul_0(lua_State* L, Ogre::Matrix3* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Matrix3 rkMatrix = *checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        Ogre::Matrix3 result = (*self) * rkMatrix;
        pushValue<Ogre::Matrix3>(L, result, Matrix3Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::operator*: %s", error.c_str());
}

// Ogre::Matrix3::operator*(const Ogre::Vector3 & rkVector) const -> Ogre::Vector3  [OgreMatrix3.h:168, exported]
static int Matrix3_operator_mul_1(lua_State* L, Ogre::Matrix3* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rkVector;
        checkVector3(L, 2, rkVector);
        Ogre::Vector3 result = (*self) * rkVector;
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::operator*: %s", error.c_str());
}

// Ogre::Matrix3::operator*(Ogre::Real fScalar) const -> Ogre::Matrix3  [OgreMatrix3.h:175, exported]
static int Matrix3_operator_mul_2(lua_State* L, Ogre::Matrix3* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fScalar = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Matrix3 result = (*self) * fScalar;
        pushValue<Ogre::Matrix3>(L, result, Matrix3Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::operator*: %s", error.c_str());
}

// Overloads: operator_mul(Matrix3 rkMatrix), operator_mul(Vector3 rkVector) and operator_mul(number fScalar).
int Matrix3Binding::operator_mul(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr) return Matrix3_operator_mul_0(L, self, argc);
    if (argc == 1 && lua_istable(L, 2)) return Matrix3_operator_mul_1(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Matrix3_operator_mul_2(L, self, argc);
    return luaL_error(L, "Ogre::Matrix3::operator*: no matching overload; expected operator_mul(Matrix3 rkMatrix) or operator_mul(Vector3 rkVector) or operator_mul(number fScalar)");
}

// __mul with the Ogre.Matrix3 on the right: Ogre::operator*(const Ogre::Vector3 &, const Ogre::Matrix3 &), Ogre::operator*(Ogre::Real, const Ogre::Matrix3 &)
static int Matrix3_meta_mul(lua_State* L)
{
    if (testObject<Ogre::Matrix3>(L, 1, Matrix3Binding::getMetatableName()) != nullptr) return Matrix3Binding::operator_mul(L);
    if (lua_istable(L, 1) && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr)
    {
        Ogre::Vector3 lhs;
        checkVector3(L, 1, lhs);
        Ogre::Matrix3* rhs = Matrix3Binding::getInstance(L, 2);
        Ogre::Vector3 result = lhs * (*rhs);
        pushVector3(L, result);
        return 1;
    }
    if (lua_type(L, 1) == LUA_TNUMBER && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr)
    {
        Ogre::Real lhs = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Matrix3* rhs = Matrix3Binding::getInstance(L, 2);
        Ogre::Matrix3 result = lhs * (*rhs);
        pushValue<Ogre::Matrix3>(L, result, Matrix3Binding::getMetatableName());
        return 1;
    }
    return luaL_error(L, "Ogre.Matrix3: unsupported operands for *");
}

// Ogre::Matrix3::operator-() const -> Ogre::Matrix3  [OgreMatrix3.h:165, exported]
int Matrix3Binding::operator_unm(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix3 result = -(*self);
        pushValue<Ogre::Matrix3>(L, result, Matrix3Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::operator-: %s", error.c_str());
}

// Ogre::Matrix3::Transpose() const -> Ogre::Matrix3  [OgreMatrix3.h:181, exported]
int Matrix3Binding::Transpose(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix3 result = self->Transpose();
        pushValue<Ogre::Matrix3>(L, result, Matrix3Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::Transpose: %s", error.c_str());
}

// Ogre::Matrix3::Inverse(Ogre::Real fTolerance = 1e-06) const -> Ogre::Matrix3  [OgreMatrix3.h:183, exported]
static int Matrix3_Inverse_0(lua_State* L, Ogre::Matrix3* self, int argc)
{
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Ogre::Real fTolerance = (Ogre::Real)luaL_checknumber(L, 2);
            Ogre::Matrix3 result = self->Inverse(fTolerance);
            pushValue<Ogre::Matrix3>(L, result, Matrix3Binding::getMetatableName());
            return 1;
        }
        Ogre::Matrix3 result = self->Inverse();
        pushValue<Ogre::Matrix3>(L, result, Matrix3Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::Inverse: %s", error.c_str());
}

// Ogre::Matrix3::Inverse(Ogre::Matrix3 & rkInverse, Ogre::Real fTolerance = 1e-06) const -> bool  [OgreMatrix3.h:182, exported]
static int Matrix3_Inverse_1(lua_State* L, Ogre::Matrix3* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Matrix3* rkInverse = checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        if (argc >= 2)
        {
            Ogre::Real fTolerance = (Ogre::Real)luaL_checknumber(L, 3);
            bool result = self->Inverse(*rkInverse, fTolerance);
            lua_pushboolean(L, result ? 1 : 0);
            return 1;
        }
        bool result = self->Inverse(*rkInverse);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::Inverse: %s", error.c_str());
}

// Overloads: Inverse([number fTolerance]) and Inverse(Matrix3 rkInverse, [number fTolerance]).
int Matrix3Binding::Inverse(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Matrix3_Inverse_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Matrix3_Inverse_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr) return Matrix3_Inverse_1(L, self, argc);
    if (argc == 2 && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TNUMBER) return Matrix3_Inverse_1(L, self, argc);
    return luaL_error(L, "Ogre::Matrix3::Inverse: no matching overload; expected Inverse([number fTolerance]) or Inverse(Matrix3 rkInverse, [number fTolerance])");
}

// Ogre::Matrix3::Determinant() const -> Ogre::Real  [OgreMatrix3.h:184, exported]
int Matrix3Binding::Determinant(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->Determinant();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::Determinant: %s", error.c_str());
}

// Ogre::Matrix3::SingularValueDecomposition(Ogre::Matrix3 & rkL, Ogre::Vector3 & rkS, Ogre::Matrix3 & rkR) const -> void  [OgreMatrix3.h:187, exported]
int Matrix3Binding::SingularValueDecomposition(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix3* rkL = checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        Ogre::Vector3 rkS;
        checkVector3(L, 3, rkS);
        Ogre::Matrix3* rkR = checkObject<Ogre::Matrix3>(L, 4, Matrix3Binding::getMetatableName());
        self->SingularValueDecomposition(*rkL, rkS, *rkR);
        storeVector3(L, 3, rkS);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::SingularValueDecomposition: %s", error.c_str());
}

// Ogre::Matrix3::SingularValueComposition(const Ogre::Matrix3 & rkL, const Ogre::Vector3 & rkS, const Ogre::Matrix3 & rkR) -> void  [OgreMatrix3.h:189, exported]
int Matrix3Binding::SingularValueComposition(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix3 rkL = *checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        Ogre::Vector3 rkS;
        checkVector3(L, 3, rkS);
        Ogre::Matrix3 rkR = *checkObject<Ogre::Matrix3>(L, 4, Matrix3Binding::getMetatableName());
        self->SingularValueComposition(rkL, rkS, rkR);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::SingularValueComposition: %s", error.c_str());
}

// Ogre::Matrix3::Orthonormalize() -> void  [OgreMatrix3.h:193, exported]
int Matrix3Binding::Orthonormalize(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        self->Orthonormalize();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::Orthonormalize: %s", error.c_str());
}

// Ogre::Matrix3::QDUDecomposition(Ogre::Matrix3 & rkQ, Ogre::Vector3 & rkD, Ogre::Vector3 & rkU) const -> void  [OgreMatrix3.h:196, exported]
int Matrix3Binding::QDUDecomposition(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix3* rkQ = checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        Ogre::Vector3 rkD;
        checkVector3(L, 3, rkD);
        Ogre::Vector3 rkU;
        checkVector3(L, 4, rkU);
        self->QDUDecomposition(*rkQ, rkD, rkU);
        storeVector3(L, 3, rkD);
        storeVector3(L, 4, rkU);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::QDUDecomposition: %s", error.c_str());
}

// Ogre::Matrix3::SpectralNorm() const -> Ogre::Real  [OgreMatrix3.h:199, exported]
int Matrix3Binding::SpectralNorm(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->SpectralNorm();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::SpectralNorm: %s", error.c_str());
}

// Ogre::Matrix3::ToAngleAxis(Ogre::Vector3 & rkAxis, Ogre::Radian & rfAngle) const -> void  [OgreMatrix3.h:202, exported]
static int Matrix3_ToAngleAxis_0(lua_State* L, Ogre::Matrix3* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rkAxis;
        checkVector3(L, 2, rkAxis);
        Ogre::Radian* rfAngle = checkObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName());
        self->ToAngleAxis(rkAxis, *rfAngle);
        storeVector3(L, 2, rkAxis);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::ToAngleAxis: %s", error.c_str());
}

// Ogre::Matrix3::ToAngleAxis(Ogre::Vector3 & rkAxis, Ogre::Degree & rfAngle) const -> void  [OgreMatrix3.h:203, inline]
static int Matrix3_ToAngleAxis_1(lua_State* L, Ogre::Matrix3* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rkAxis;
        checkVector3(L, 2, rkAxis);
        Ogre::Degree* rfAngle = checkObject<Ogre::Degree>(L, 3, DegreeBinding::getMetatableName());
        self->ToAngleAxis(rkAxis, *rfAngle);
        storeVector3(L, 2, rkAxis);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::ToAngleAxis: %s", error.c_str());
}

// Overloads: ToAngleAxis(Vector3 rkAxis, Radian rfAngle) and ToAngleAxis(Vector3 rkAxis, Degree rfAngle).
int Matrix3Binding::ToAngleAxis(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 2 && lua_istable(L, 2) && testObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName()) != nullptr) return Matrix3_ToAngleAxis_0(L, self, argc);
    if (argc == 2 && lua_istable(L, 2) && testObject<Ogre::Degree>(L, 3, DegreeBinding::getMetatableName()) != nullptr) return Matrix3_ToAngleAxis_1(L, self, argc);
    return luaL_error(L, "Ogre::Matrix3::ToAngleAxis: no matching overload; expected ToAngleAxis(Vector3 rkAxis, Radian rfAngle) or ToAngleAxis(Vector3 rkAxis, Degree rfAngle)");
}

// Ogre::Matrix3::FromAngleAxis(const Ogre::Vector3 & rkAxis, const Ogre::Radian & fRadians) -> void  [OgreMatrix3.h:208, exported]
int Matrix3Binding::FromAngleAxis(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 rkAxis;
        checkVector3(L, 2, rkAxis);
        Ogre::Radian fRadians;
        if (!RadianBinding::read(L, 3, fRadians)) return luaL_argerror(L, 3, "Ogre.Radian or Ogre.Degree expected");
        self->FromAngleAxis(rkAxis, fRadians);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::FromAngleAxis: %s", error.c_str());
}

// Ogre::Matrix3::ToEulerAnglesXYZ(Ogre::Radian & rfYAngle, Ogre::Radian & rfPAngle, Ogre::Radian & rfRAngle) const -> bool  [OgreMatrix3.h:213, exported]
int Matrix3Binding::ToEulerAnglesXYZ(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian* rfYAngle = checkObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName());
        Ogre::Radian* rfPAngle = checkObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName());
        Ogre::Radian* rfRAngle = checkObject<Ogre::Radian>(L, 4, RadianBinding::getMetatableName());
        bool result = self->ToEulerAnglesXYZ(*rfYAngle, *rfPAngle, *rfRAngle);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::ToEulerAnglesXYZ: %s", error.c_str());
}

// Ogre::Matrix3::ToEulerAnglesXZY(Ogre::Radian & rfYAngle, Ogre::Radian & rfPAngle, Ogre::Radian & rfRAngle) const -> bool  [OgreMatrix3.h:215, exported]
int Matrix3Binding::ToEulerAnglesXZY(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian* rfYAngle = checkObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName());
        Ogre::Radian* rfPAngle = checkObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName());
        Ogre::Radian* rfRAngle = checkObject<Ogre::Radian>(L, 4, RadianBinding::getMetatableName());
        bool result = self->ToEulerAnglesXZY(*rfYAngle, *rfPAngle, *rfRAngle);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::ToEulerAnglesXZY: %s", error.c_str());
}

// Ogre::Matrix3::ToEulerAnglesYXZ(Ogre::Radian & rfYAngle, Ogre::Radian & rfPAngle, Ogre::Radian & rfRAngle) const -> bool  [OgreMatrix3.h:217, exported]
int Matrix3Binding::ToEulerAnglesYXZ(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian* rfYAngle = checkObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName());
        Ogre::Radian* rfPAngle = checkObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName());
        Ogre::Radian* rfRAngle = checkObject<Ogre::Radian>(L, 4, RadianBinding::getMetatableName());
        bool result = self->ToEulerAnglesYXZ(*rfYAngle, *rfPAngle, *rfRAngle);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::ToEulerAnglesYXZ: %s", error.c_str());
}

// Ogre::Matrix3::ToEulerAnglesYZX(Ogre::Radian & rfYAngle, Ogre::Radian & rfPAngle, Ogre::Radian & rfRAngle) const -> bool  [OgreMatrix3.h:219, exported]
int Matrix3Binding::ToEulerAnglesYZX(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian* rfYAngle = checkObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName());
        Ogre::Radian* rfPAngle = checkObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName());
        Ogre::Radian* rfRAngle = checkObject<Ogre::Radian>(L, 4, RadianBinding::getMetatableName());
        bool result = self->ToEulerAnglesYZX(*rfYAngle, *rfPAngle, *rfRAngle);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::ToEulerAnglesYZX: %s", error.c_str());
}

// Ogre::Matrix3::ToEulerAnglesZXY(Ogre::Radian & rfYAngle, Ogre::Radian & rfPAngle, Ogre::Radian & rfRAngle) const -> bool  [OgreMatrix3.h:221, exported]
int Matrix3Binding::ToEulerAnglesZXY(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian* rfYAngle = checkObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName());
        Ogre::Radian* rfPAngle = checkObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName());
        Ogre::Radian* rfRAngle = checkObject<Ogre::Radian>(L, 4, RadianBinding::getMetatableName());
        bool result = self->ToEulerAnglesZXY(*rfYAngle, *rfPAngle, *rfRAngle);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::ToEulerAnglesZXY: %s", error.c_str());
}

// Ogre::Matrix3::ToEulerAnglesZYX(Ogre::Radian & rfYAngle, Ogre::Radian & rfPAngle, Ogre::Radian & rfRAngle) const -> bool  [OgreMatrix3.h:223, exported]
int Matrix3Binding::ToEulerAnglesZYX(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian* rfYAngle = checkObject<Ogre::Radian>(L, 2, RadianBinding::getMetatableName());
        Ogre::Radian* rfPAngle = checkObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName());
        Ogre::Radian* rfRAngle = checkObject<Ogre::Radian>(L, 4, RadianBinding::getMetatableName());
        bool result = self->ToEulerAnglesZYX(*rfYAngle, *rfPAngle, *rfRAngle);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::ToEulerAnglesZYX: %s", error.c_str());
}

// Ogre::Matrix3::FromEulerAnglesXYZ(const Ogre::Radian & fYAngle, const Ogre::Radian & fPAngle, const Ogre::Radian & fRAngle) -> void  [OgreMatrix3.h:225, exported]
int Matrix3Binding::FromEulerAnglesXYZ(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian fYAngle;
        if (!RadianBinding::read(L, 2, fYAngle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian fPAngle;
        if (!RadianBinding::read(L, 3, fPAngle)) return luaL_argerror(L, 3, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian fRAngle;
        if (!RadianBinding::read(L, 4, fRAngle)) return luaL_argerror(L, 4, "Ogre.Radian or Ogre.Degree expected");
        self->FromEulerAnglesXYZ(fYAngle, fPAngle, fRAngle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::FromEulerAnglesXYZ: %s", error.c_str());
}

// Ogre::Matrix3::FromEulerAnglesXZY(const Ogre::Radian & fYAngle, const Ogre::Radian & fPAngle, const Ogre::Radian & fRAngle) -> void  [OgreMatrix3.h:226, exported]
int Matrix3Binding::FromEulerAnglesXZY(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian fYAngle;
        if (!RadianBinding::read(L, 2, fYAngle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian fPAngle;
        if (!RadianBinding::read(L, 3, fPAngle)) return luaL_argerror(L, 3, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian fRAngle;
        if (!RadianBinding::read(L, 4, fRAngle)) return luaL_argerror(L, 4, "Ogre.Radian or Ogre.Degree expected");
        self->FromEulerAnglesXZY(fYAngle, fPAngle, fRAngle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::FromEulerAnglesXZY: %s", error.c_str());
}

// Ogre::Matrix3::FromEulerAnglesYXZ(const Ogre::Radian & fYAngle, const Ogre::Radian & fPAngle, const Ogre::Radian & fRAngle) -> void  [OgreMatrix3.h:227, exported]
int Matrix3Binding::FromEulerAnglesYXZ(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian fYAngle;
        if (!RadianBinding::read(L, 2, fYAngle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian fPAngle;
        if (!RadianBinding::read(L, 3, fPAngle)) return luaL_argerror(L, 3, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian fRAngle;
        if (!RadianBinding::read(L, 4, fRAngle)) return luaL_argerror(L, 4, "Ogre.Radian or Ogre.Degree expected");
        self->FromEulerAnglesYXZ(fYAngle, fPAngle, fRAngle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::FromEulerAnglesYXZ: %s", error.c_str());
}

// Ogre::Matrix3::FromEulerAnglesYZX(const Ogre::Radian & fYAngle, const Ogre::Radian & fPAngle, const Ogre::Radian & fRAngle) -> void  [OgreMatrix3.h:228, exported]
int Matrix3Binding::FromEulerAnglesYZX(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian fYAngle;
        if (!RadianBinding::read(L, 2, fYAngle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian fPAngle;
        if (!RadianBinding::read(L, 3, fPAngle)) return luaL_argerror(L, 3, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian fRAngle;
        if (!RadianBinding::read(L, 4, fRAngle)) return luaL_argerror(L, 4, "Ogre.Radian or Ogre.Degree expected");
        self->FromEulerAnglesYZX(fYAngle, fPAngle, fRAngle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::FromEulerAnglesYZX: %s", error.c_str());
}

// Ogre::Matrix3::FromEulerAnglesZXY(const Ogre::Radian & fYAngle, const Ogre::Radian & fPAngle, const Ogre::Radian & fRAngle) -> void  [OgreMatrix3.h:229, exported]
int Matrix3Binding::FromEulerAnglesZXY(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian fYAngle;
        if (!RadianBinding::read(L, 2, fYAngle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian fPAngle;
        if (!RadianBinding::read(L, 3, fPAngle)) return luaL_argerror(L, 3, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian fRAngle;
        if (!RadianBinding::read(L, 4, fRAngle)) return luaL_argerror(L, 4, "Ogre.Radian or Ogre.Degree expected");
        self->FromEulerAnglesZXY(fYAngle, fPAngle, fRAngle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::FromEulerAnglesZXY: %s", error.c_str());
}

// Ogre::Matrix3::FromEulerAnglesZYX(const Ogre::Radian & fYAngle, const Ogre::Radian & fPAngle, const Ogre::Radian & fRAngle) -> void  [OgreMatrix3.h:230, exported]
int Matrix3Binding::FromEulerAnglesZYX(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian fYAngle;
        if (!RadianBinding::read(L, 2, fYAngle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian fPAngle;
        if (!RadianBinding::read(L, 3, fPAngle)) return luaL_argerror(L, 3, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian fRAngle;
        if (!RadianBinding::read(L, 4, fRAngle)) return luaL_argerror(L, 4, "Ogre.Radian or Ogre.Degree expected");
        self->FromEulerAnglesZYX(fYAngle, fPAngle, fRAngle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::FromEulerAnglesZYX: %s", error.c_str());
}

// Ogre::Matrix3::hasScale() const -> bool  [OgreMatrix3.h:239, inline]
int Matrix3Binding::hasScale(lua_State* L)
{
    Ogre::Matrix3* self = Matrix3Binding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Matrix3::hasScale: %s", error.c_str());
}

// Statics and constructors

// Ogre::Matrix3::TensorProduct(const Ogre::Vector3 & rkU, const Ogre::Vector3 & rkV, Ogre::Matrix3 & rkProduct) -> void  [OgreMatrix3.h:235, exported]
int Matrix3Binding::TensorProduct(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Vector3 rkU;
        checkVector3(L, 1, rkU);
        Ogre::Vector3 rkV;
        checkVector3(L, 2, rkV);
        Ogre::Matrix3* rkProduct = checkObject<Ogre::Matrix3>(L, 3, Matrix3Binding::getMetatableName());
        Ogre::Matrix3::TensorProduct(rkU, rkV, *rkProduct);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Matrix3::TensorProduct: %s", error.c_str());
}

// Ogre::Matrix3::Matrix3() -> void  [OgreMatrix3.h:75, inline]
static int Matrix3_Matrix3_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Matrix3 constructed = Ogre::Matrix3();
        pushValue<Ogre::Matrix3>(L, constructed, Matrix3Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Matrix3: %s", error.c_str());
}

// Ogre::Matrix3::Matrix3(const Ogre::Matrix3 & rkMatrix) -> void  [OgreMatrix3.h:80, inline]
static int Matrix3_Matrix3_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Matrix3 rkMatrix = *checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        Ogre::Matrix3 constructed = Ogre::Matrix3(rkMatrix);
        pushValue<Ogre::Matrix3>(L, constructed, Matrix3Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Matrix3: %s", error.c_str());
}

// Ogre::Matrix3::Matrix3(Ogre::Real fEntry00, Ogre::Real fEntry01, Ogre::Real fEntry02, Ogre::Real fEntry10, Ogre::Real fEntry11, Ogre::Real fEntry12, Ogre::Real fEntry20, Ogre::Real fEntry21, Ogre::Real fEntry22) -> void  [OgreMatrix3.h:84, inline]
static int Matrix3_Matrix3_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fEntry00 = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real fEntry01 = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real fEntry02 = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real fEntry10 = (Ogre::Real)luaL_checknumber(L, 5);
        Ogre::Real fEntry11 = (Ogre::Real)luaL_checknumber(L, 6);
        Ogre::Real fEntry12 = (Ogre::Real)luaL_checknumber(L, 7);
        Ogre::Real fEntry20 = (Ogre::Real)luaL_checknumber(L, 8);
        Ogre::Real fEntry21 = (Ogre::Real)luaL_checknumber(L, 9);
        Ogre::Real fEntry22 = (Ogre::Real)luaL_checknumber(L, 10);
        Ogre::Matrix3 constructed = Ogre::Matrix3(fEntry00, fEntry01, fEntry02, fEntry10, fEntry11, fEntry12, fEntry20, fEntry21, fEntry22);
        pushValue<Ogre::Matrix3>(L, constructed, Matrix3Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Matrix3: %s", error.c_str());
}

// Overloads: Matrix3(), Matrix3(Matrix3 rkMatrix) and Matrix3(number fEntry00, number fEntry01, number fEntry02, number fEntry10, number fEntry11, number fEntry12, number fEntry20, number fEntry21, number fEntry22).
int Matrix3Binding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Matrix3_Matrix3_0(L, argc);
    if (argc == 1 && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr) return Matrix3_Matrix3_1(L, argc);
    if (argc == 9 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TNUMBER && lua_type(L, 8) == LUA_TNUMBER && lua_type(L, 9) == LUA_TNUMBER && lua_type(L, 10) == LUA_TNUMBER) return Matrix3_Matrix3_2(L, argc);
    return luaL_error(L, "Ogre.Matrix3: no matching constructor; expected Matrix3() or Matrix3(Matrix3 rkMatrix) or Matrix3(number fEntry00, number fEntry01, number fEntry02, number fEntry10, number fEntry11, number fEntry12, number fEntry20, number fEntry21, number fEntry22)");
}

static int Matrix3_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "EPSILON") == 0)
    {
        lua_pushnumber(L, (lua_Number)Ogre::Matrix3::EPSILON);
        return 1;
    }
    if (strcmp(key, "ZERO") == 0)
    {
        pushValue<Ogre::Matrix3>(L, Ogre::Matrix3::ZERO, Matrix3Binding::getMetatableName());
        return 1;
    }
    if (strcmp(key, "IDENTITY") == 0)
    {
        pushValue<Ogre::Matrix3>(L, Ogre::Matrix3::IDENTITY, Matrix3Binding::getMetatableName());
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 76: void Matrix3(...) - raw pointer argument or return
  line 115: const Ogre::Real * operator_index(...) - operator
  line 120: Ogre::Real * operator_index(...) - operator
  line 136: Ogre::Matrix3 & operator_assign(...) - operator
  line 148: bool operator_ne(...) - operator
  line 232: void EigenSolveSymmetric(...) - raw pointer argument or return
*/

// Registration

int Matrix3Binding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Matrix3", (void*)getInstance(L, 1));
}

void Matrix3Binding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::Matrix3> },
        { "__tostring", Matrix3Binding::tostring },
        { "__eq", Matrix3Binding::operator_eq },
        { "__add", Matrix3Binding::operator_add },
        { "__sub", Matrix3Binding::operator_sub },
        { "__mul", Matrix3_meta_mul },
        { "__unm", Matrix3Binding::operator_unm },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "swap", Matrix3Binding::swap },
        { "GetColumn", Matrix3Binding::GetColumn },
        { "SetColumn", Matrix3Binding::SetColumn },
        { "FromAxes", Matrix3Binding::FromAxes },
        { "operator_eq", Matrix3Binding::operator_eq },
        { "operator_add", Matrix3Binding::operator_add },
        { "operator_sub", Matrix3Binding::operator_sub },
        { "operator_mul", Matrix3Binding::operator_mul },
        { "operator_unm", Matrix3Binding::operator_unm },
        { "Transpose", Matrix3Binding::Transpose },
        { "Inverse", Matrix3Binding::Inverse },
        { "Determinant", Matrix3Binding::Determinant },
        { "SingularValueDecomposition", Matrix3Binding::SingularValueDecomposition },
        { "SingularValueComposition", Matrix3Binding::SingularValueComposition },
        { "Orthonormalize", Matrix3Binding::Orthonormalize },
        { "QDUDecomposition", Matrix3Binding::QDUDecomposition },
        { "SpectralNorm", Matrix3Binding::SpectralNorm },
        { "ToAngleAxis", Matrix3Binding::ToAngleAxis },
        { "FromAngleAxis", Matrix3Binding::FromAngleAxis },
        { "ToEulerAnglesXYZ", Matrix3Binding::ToEulerAnglesXYZ },
        { "ToEulerAnglesXZY", Matrix3Binding::ToEulerAnglesXZY },
        { "ToEulerAnglesYXZ", Matrix3Binding::ToEulerAnglesYXZ },
        { "ToEulerAnglesYZX", Matrix3Binding::ToEulerAnglesYZX },
        { "ToEulerAnglesZXY", Matrix3Binding::ToEulerAnglesZXY },
        { "ToEulerAnglesZYX", Matrix3Binding::ToEulerAnglesZYX },
        { "FromEulerAnglesXYZ", Matrix3Binding::FromEulerAnglesXYZ },
        { "FromEulerAnglesXZY", Matrix3Binding::FromEulerAnglesXZY },
        { "FromEulerAnglesYXZ", Matrix3Binding::FromEulerAnglesYXZ },
        { "FromEulerAnglesYZX", Matrix3Binding::FromEulerAnglesYZX },
        { "FromEulerAnglesZXY", Matrix3Binding::FromEulerAnglesZXY },
        { "FromEulerAnglesZYX", Matrix3Binding::FromEulerAnglesZYX },
        { "hasScale", Matrix3Binding::hasScale },
        { 0, 0 }
    };

    registerClass(
        L,
        Matrix3Binding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, Matrix3Binding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Matrix3");
    registerStaticMethod(L, "TensorProduct", Matrix3Binding::TensorProduct);
    registerConstructor(L, Matrix3Binding::construct);
    lua_getmetatable(L, -1);
    lua_pushcfunction(L, Matrix3_class_index);
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);
    lua_pop(L, 1);
}

} // namespace KenshiLua
