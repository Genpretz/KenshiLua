// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Math
// Source: ogre/OgreMath.h class Ogre::Math
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMath.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/MathBinding.h"
#include "Bindings/Ogre/AxisAlignedBoxBinding.h"
#include "Bindings/Ogre/DegreeBinding.h"
#include "Bindings/Ogre/Matrix3Binding.h"
#include "Bindings/Ogre/Matrix4Binding.h"
#include "Bindings/Ogre/PlaneBinding.h"
#include "Bindings/Ogre/RadianBinding.h"
#include "Bindings/Ogre/RayBinding.h"
#include "Bindings/Ogre/SphereBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Math* MathBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Math>(L, idx, MathBinding::getMetatableName());
}

// Statics and constructors

// Ogre::Math::IAbs(int iValue) -> int  [OgreMath.h:251, inline]
int MathBinding::IAbs(lua_State* L)
{
    std::string error;
    try
    {
        int iValue = (int)luaL_checkinteger(L, 1);
        int result = Ogre::Math::IAbs(iValue);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::IAbs: %s", error.c_str());
}

// Ogre::Math::ICeil(float fValue) -> int  [OgreMath.h:252, inline]
int MathBinding::ICeil(lua_State* L)
{
    std::string error;
    try
    {
        float fValue = (float)luaL_checknumber(L, 1);
        int result = Ogre::Math::ICeil(fValue);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::ICeil: %s", error.c_str());
}

// Ogre::Math::IFloor(float fValue) -> int  [OgreMath.h:253, inline]
int MathBinding::IFloor(lua_State* L)
{
    std::string error;
    try
    {
        float fValue = (float)luaL_checknumber(L, 1);
        int result = Ogre::Math::IFloor(fValue);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::IFloor: %s", error.c_str());
}

// Ogre::Math::ISign(int iValue) -> int  [OgreMath.h:254, exported]
int MathBinding::ISign(lua_State* L)
{
    std::string error;
    try
    {
        int iValue = (int)luaL_checkinteger(L, 1);
        int result = Ogre::Math::ISign(iValue);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::ISign: %s", error.c_str());
}

// Ogre::Math::Abs(const Ogre::Degree & dValue) -> Ogre::Degree  [OgreMath.h:266, inline]
static int Math_Abs_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree dValue;
        if (!DegreeBinding::read(L, 1, dValue)) return luaL_argerror(L, 1, "Ogre.Degree or Ogre.Radian expected");
        Ogre::Degree result = Ogre::Math::Abs(dValue);
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Abs: %s", error.c_str());
}

// Ogre::Math::Abs(const Ogre::Radian & rValue) -> Ogre::Radian  [OgreMath.h:272, inline]
static int Math_Abs_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian rValue;
        if (!RadianBinding::read(L, 1, rValue)) return luaL_argerror(L, 1, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian result = Ogre::Math::Abs(rValue);
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Abs: %s", error.c_str());
}

// Ogre::Math::Abs(Ogre::Real fValue) -> Ogre::Real  [OgreMath.h:260, inline]
static int Math_Abs_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::Abs(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Abs: %s", error.c_str());
}

// Overloads: Abs(Degree dValue), Abs(Radian rValue) and Abs(number fValue).
int MathBinding::Abs(lua_State* L)
{
    int argc = lua_gettop(L);
    if (argc == 1 && testObject<Ogre::Degree>(L, 1, DegreeBinding::getMetatableName()) != nullptr) return Math_Abs_0(L, argc);
    if (argc == 1 && testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr) return Math_Abs_1(L, argc);
    if (argc == 1 && lua_type(L, 1) == LUA_TNUMBER) return Math_Abs_2(L, argc);
    return luaL_error(L, "Ogre::Math::Abs: no matching overload; expected Abs(Degree dValue) or Abs(Radian rValue) or Abs(number fValue)");
}

// Ogre::Math::ACos(Ogre::Real fValue) -> Ogre::Radian  [OgreMath.h:278, exported]
int MathBinding::ACos(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Radian result = Ogre::Math::ACos(fValue);
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::ACos: %s", error.c_str());
}

// Ogre::Math::ASin(Ogre::Real fValue) -> Ogre::Radian  [OgreMath.h:284, exported]
int MathBinding::ASin(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Radian result = Ogre::Math::ASin(fValue);
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::ASin: %s", error.c_str());
}

// Ogre::Math::ATan(Ogre::Real fValue) -> Ogre::Radian  [OgreMath.h:290, inline]
int MathBinding::ATan(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Radian result = Ogre::Math::ATan(fValue);
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::ATan: %s", error.c_str());
}

// Ogre::Math::ATan2(Ogre::Real fY, Ogre::Real fX) -> Ogre::Radian  [OgreMath.h:298, inline]
int MathBinding::ATan2(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real fY = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real fX = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Radian result = Ogre::Math::ATan2(fY, fX);
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::ATan2: %s", error.c_str());
}

// Ogre::Math::Ceil(Ogre::Real fValue) -> Ogre::Real  [OgreMath.h:306, inline]
int MathBinding::Ceil(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::Ceil(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Ceil: %s", error.c_str());
}

// Ogre::Math::isNaN(Ogre::Real f) -> bool  [OgreMath.h:307, inline]
int MathBinding::isNaN(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real f = (Ogre::Real)luaL_checknumber(L, 1);
        bool result = Ogre::Math::isNaN(f);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::isNaN: %s", error.c_str());
}

// Ogre::Math::Cos(const Ogre::Radian & fValue, bool useTables = false) -> Ogre::Real  [OgreMath.h:321, inline]
static int Math_Cos_0(lua_State* L, int argc)
{
    std::string error;
    try
    {
        Ogre::Radian fValue;
        if (!RadianBinding::read(L, 1, fValue)) return luaL_argerror(L, 1, "Ogre.Radian or Ogre.Degree expected");
        if (argc >= 2)
        {
            bool useTables = lua_toboolean(L, 2) != 0;
            Ogre::Real result = Ogre::Math::Cos(fValue, useTables);
            lua_pushnumber(L, (lua_Number)result);
            return 1;
        }
        Ogre::Real result = Ogre::Math::Cos(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Cos: %s", error.c_str());
}

// Ogre::Math::Cos(Ogre::Real fValue, bool useTables = false) -> Ogre::Real  [OgreMath.h:331, inline]
static int Math_Cos_1(lua_State* L, int argc)
{
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        if (argc >= 2)
        {
            bool useTables = lua_toboolean(L, 2) != 0;
            Ogre::Real result = Ogre::Math::Cos(fValue, useTables);
            lua_pushnumber(L, (lua_Number)result);
            return 1;
        }
        Ogre::Real result = Ogre::Math::Cos(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Cos: %s", error.c_str());
}

// Overloads: Cos(Radian fValue, [boolean useTables]) and Cos(number fValue, [boolean useTables]).
int MathBinding::Cos(lua_State* L)
{
    int argc = lua_gettop(L);
    if (argc == 1 && testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr) return Math_Cos_0(L, argc);
    if (argc == 2 && testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr && lua_type(L, 2) == LUA_TBOOLEAN) return Math_Cos_0(L, argc);
    if (argc == 1 && lua_type(L, 1) == LUA_TNUMBER) return Math_Cos_1(L, argc);
    if (argc == 2 && lua_type(L, 1) == LUA_TNUMBER && lua_type(L, 2) == LUA_TBOOLEAN) return Math_Cos_1(L, argc);
    if (argc == 1 && (testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr || testObject<Ogre::Degree>(L, 1, DegreeBinding::getMetatableName()) != nullptr)) return Math_Cos_0(L, argc);
    if (argc == 2 && (testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr || testObject<Ogre::Degree>(L, 1, DegreeBinding::getMetatableName()) != nullptr) && lua_type(L, 2) == LUA_TBOOLEAN) return Math_Cos_0(L, argc);
    return luaL_error(L, "Ogre::Math::Cos: no matching overload; expected Cos(Radian fValue, [boolean useTables]) or Cos(number fValue, [boolean useTables])");
}

// Ogre::Math::Exp(Ogre::Real fValue) -> Ogre::Real  [OgreMath.h:335, inline]
int MathBinding::Exp(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::Exp(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Exp: %s", error.c_str());
}

// Ogre::Math::Floor(Ogre::Real fValue) -> Ogre::Real  [OgreMath.h:343, inline]
int MathBinding::Floor(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::Floor(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Floor: %s", error.c_str());
}

// Ogre::Math::Log(Ogre::Real fValue) -> Ogre::Real  [OgreMath.h:345, inline]
int MathBinding::Log(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::Log(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Log: %s", error.c_str());
}

// Ogre::Math::Log2(Ogre::Real fValue) -> Ogre::Real  [OgreMath.h:350, inline]
int MathBinding::Log2(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::Log2(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Log2: %s", error.c_str());
}

// Ogre::Math::LogN(Ogre::Real base, Ogre::Real fValue) -> Ogre::Real  [OgreMath.h:352, inline]
int MathBinding::LogN(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real base = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real result = Ogre::Math::LogN(base, fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::LogN: %s", error.c_str());
}

// Ogre::Math::Pow(Ogre::Real fBase, Ogre::Real fExponent) -> Ogre::Real  [OgreMath.h:354, inline]
int MathBinding::Pow(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real fBase = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real fExponent = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real result = Ogre::Math::Pow(fBase, fExponent);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Pow: %s", error.c_str());
}

// Ogre::Math::Sign(const Ogre::Radian & rValue) -> Ogre::Radian  [OgreMath.h:357, inline]
static int Math_Sign_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian rValue;
        if (!RadianBinding::read(L, 1, rValue)) return luaL_argerror(L, 1, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian result = Ogre::Math::Sign(rValue);
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Sign: %s", error.c_str());
}

// Ogre::Math::Sign(const Ogre::Degree & dValue) -> Ogre::Degree  [OgreMath.h:361, inline]
static int Math_Sign_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree dValue;
        if (!DegreeBinding::read(L, 1, dValue)) return luaL_argerror(L, 1, "Ogre.Degree or Ogre.Radian expected");
        Ogre::Degree result = Ogre::Math::Sign(dValue);
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Sign: %s", error.c_str());
}

// Ogre::Math::Sign(Ogre::Real fValue) -> Ogre::Real  [OgreMath.h:356, exported]
static int Math_Sign_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::Sign(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Sign: %s", error.c_str());
}

// Overloads: Sign(Radian rValue), Sign(Degree dValue) and Sign(number fValue).
int MathBinding::Sign(lua_State* L)
{
    int argc = lua_gettop(L);
    if (argc == 1 && testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr) return Math_Sign_0(L, argc);
    if (argc == 1 && testObject<Ogre::Degree>(L, 1, DegreeBinding::getMetatableName()) != nullptr) return Math_Sign_1(L, argc);
    if (argc == 1 && lua_type(L, 1) == LUA_TNUMBER) return Math_Sign_2(L, argc);
    return luaL_error(L, "Ogre::Math::Sign: no matching overload; expected Sign(Radian rValue) or Sign(Degree dValue) or Sign(number fValue)");
}

// Ogre::Math::saturate(float t) -> float  [OgreMath.h:367, inline]
int MathBinding::saturate(lua_State* L)
{
    std::string error;
    try
    {
        float t = (float)luaL_checknumber(L, 1);
        float result = Ogre::Math::saturate(t);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::saturate: %s", error.c_str());
}

// Ogre::Math::Sin(const Ogre::Radian & fValue, bool useTables = false) -> Ogre::Real  [OgreMath.h:399, inline]
static int Math_Sin_0(lua_State* L, int argc)
{
    std::string error;
    try
    {
        Ogre::Radian fValue;
        if (!RadianBinding::read(L, 1, fValue)) return luaL_argerror(L, 1, "Ogre.Radian or Ogre.Degree expected");
        if (argc >= 2)
        {
            bool useTables = lua_toboolean(L, 2) != 0;
            Ogre::Real result = Ogre::Math::Sin(fValue, useTables);
            lua_pushnumber(L, (lua_Number)result);
            return 1;
        }
        Ogre::Real result = Ogre::Math::Sin(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Sin: %s", error.c_str());
}

// Ogre::Math::Sin(Ogre::Real fValue, bool useTables = false) -> Ogre::Real  [OgreMath.h:409, inline]
static int Math_Sin_1(lua_State* L, int argc)
{
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        if (argc >= 2)
        {
            bool useTables = lua_toboolean(L, 2) != 0;
            Ogre::Real result = Ogre::Math::Sin(fValue, useTables);
            lua_pushnumber(L, (lua_Number)result);
            return 1;
        }
        Ogre::Real result = Ogre::Math::Sin(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Sin: %s", error.c_str());
}

// Overloads: Sin(Radian fValue, [boolean useTables]) and Sin(number fValue, [boolean useTables]).
int MathBinding::Sin(lua_State* L)
{
    int argc = lua_gettop(L);
    if (argc == 1 && testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr) return Math_Sin_0(L, argc);
    if (argc == 2 && testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr && lua_type(L, 2) == LUA_TBOOLEAN) return Math_Sin_0(L, argc);
    if (argc == 1 && lua_type(L, 1) == LUA_TNUMBER) return Math_Sin_1(L, argc);
    if (argc == 2 && lua_type(L, 1) == LUA_TNUMBER && lua_type(L, 2) == LUA_TBOOLEAN) return Math_Sin_1(L, argc);
    if (argc == 1 && (testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr || testObject<Ogre::Degree>(L, 1, DegreeBinding::getMetatableName()) != nullptr)) return Math_Sin_0(L, argc);
    if (argc == 2 && (testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr || testObject<Ogre::Degree>(L, 1, DegreeBinding::getMetatableName()) != nullptr) && lua_type(L, 2) == LUA_TBOOLEAN) return Math_Sin_0(L, argc);
    return luaL_error(L, "Ogre::Math::Sin: no matching overload; expected Sin(Radian fValue, [boolean useTables]) or Sin(number fValue, [boolean useTables])");
}

// Ogre::Math::Sqr(Ogre::Real fValue) -> Ogre::Real  [OgreMath.h:417, inline]
int MathBinding::Sqr(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::Sqr(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Sqr: %s", error.c_str());
}

// Ogre::Math::Sqrt(const Ogre::Radian & fValue) -> Ogre::Radian  [OgreMath.h:431, inline]
static int Math_Sqrt_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Radian fValue;
        if (!RadianBinding::read(L, 1, fValue)) return luaL_argerror(L, 1, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian result = Ogre::Math::Sqrt(fValue);
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Sqrt: %s", error.c_str());
}

// Ogre::Math::Sqrt(const Ogre::Degree & fValue) -> Ogre::Degree  [OgreMath.h:439, inline]
static int Math_Sqrt_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Degree fValue;
        if (!DegreeBinding::read(L, 1, fValue)) return luaL_argerror(L, 1, "Ogre.Degree or Ogre.Radian expected");
        Ogre::Degree result = Ogre::Math::Sqrt(fValue);
        pushValue<Ogre::Degree>(L, result, DegreeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Sqrt: %s", error.c_str());
}

// Ogre::Math::Sqrt(Ogre::Real fValue) -> Ogre::Real  [OgreMath.h:423, inline]
static int Math_Sqrt_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::Sqrt(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Sqrt: %s", error.c_str());
}

// Overloads: Sqrt(Radian fValue), Sqrt(Degree fValue) and Sqrt(number fValue).
int MathBinding::Sqrt(lua_State* L)
{
    int argc = lua_gettop(L);
    if (argc == 1 && testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr) return Math_Sqrt_0(L, argc);
    if (argc == 1 && testObject<Ogre::Degree>(L, 1, DegreeBinding::getMetatableName()) != nullptr) return Math_Sqrt_1(L, argc);
    if (argc == 1 && lua_type(L, 1) == LUA_TNUMBER) return Math_Sqrt_2(L, argc);
    return luaL_error(L, "Ogre::Math::Sqrt: no matching overload; expected Sqrt(Radian fValue) or Sqrt(Degree fValue) or Sqrt(number fValue)");
}

// Ogre::Math::InvSqrt(Ogre::Real fValue) -> Ogre::Real  [OgreMath.h:446, exported]
int MathBinding::InvSqrt(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::InvSqrt(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::InvSqrt: %s", error.c_str());
}

// Ogre::Math::UnitRandom() -> Ogre::Real  [OgreMath.h:452, exported]
int MathBinding::UnitRandom(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real result = Ogre::Math::UnitRandom();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::UnitRandom: %s", error.c_str());
}

// Ogre::Math::RangeRandom(Ogre::Real fLow, Ogre::Real fHigh) -> Ogre::Real  [OgreMath.h:462, exported]
int MathBinding::RangeRandom(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real fLow = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real fHigh = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real result = Ogre::Math::RangeRandom(fLow, fHigh);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::RangeRandom: %s", error.c_str());
}

// Ogre::Math::SymmetricRandom() -> Ogre::Real  [OgreMath.h:468, exported]
int MathBinding::SymmetricRandom(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real result = Ogre::Math::SymmetricRandom();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::SymmetricRandom: %s", error.c_str());
}

// Ogre::Math::Tan(const Ogre::Radian & fValue, bool useTables = false) -> Ogre::Real  [OgreMath.h:479, inline]
static int Math_Tan_0(lua_State* L, int argc)
{
    std::string error;
    try
    {
        Ogre::Radian fValue;
        if (!RadianBinding::read(L, 1, fValue)) return luaL_argerror(L, 1, "Ogre.Radian or Ogre.Degree expected");
        if (argc >= 2)
        {
            bool useTables = lua_toboolean(L, 2) != 0;
            Ogre::Real result = Ogre::Math::Tan(fValue, useTables);
            lua_pushnumber(L, (lua_Number)result);
            return 1;
        }
        Ogre::Real result = Ogre::Math::Tan(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Tan: %s", error.c_str());
}

// Ogre::Math::Tan(Ogre::Real fValue, bool useTables = false) -> Ogre::Real  [OgreMath.h:489, inline]
static int Math_Tan_1(lua_State* L, int argc)
{
    std::string error;
    try
    {
        Ogre::Real fValue = (Ogre::Real)luaL_checknumber(L, 1);
        if (argc >= 2)
        {
            bool useTables = lua_toboolean(L, 2) != 0;
            Ogre::Real result = Ogre::Math::Tan(fValue, useTables);
            lua_pushnumber(L, (lua_Number)result);
            return 1;
        }
        Ogre::Real result = Ogre::Math::Tan(fValue);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::Tan: %s", error.c_str());
}

// Overloads: Tan(Radian fValue, [boolean useTables]) and Tan(number fValue, [boolean useTables]).
int MathBinding::Tan(lua_State* L)
{
    int argc = lua_gettop(L);
    if (argc == 1 && testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr) return Math_Tan_0(L, argc);
    if (argc == 2 && testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr && lua_type(L, 2) == LUA_TBOOLEAN) return Math_Tan_0(L, argc);
    if (argc == 1 && lua_type(L, 1) == LUA_TNUMBER) return Math_Tan_1(L, argc);
    if (argc == 2 && lua_type(L, 1) == LUA_TNUMBER && lua_type(L, 2) == LUA_TBOOLEAN) return Math_Tan_1(L, argc);
    if (argc == 1 && (testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr || testObject<Ogre::Degree>(L, 1, DegreeBinding::getMetatableName()) != nullptr)) return Math_Tan_0(L, argc);
    if (argc == 2 && (testObject<Ogre::Radian>(L, 1, RadianBinding::getMetatableName()) != nullptr || testObject<Ogre::Degree>(L, 1, DegreeBinding::getMetatableName()) != nullptr) && lua_type(L, 2) == LUA_TBOOLEAN) return Math_Tan_0(L, argc);
    return luaL_error(L, "Ogre::Math::Tan: no matching overload; expected Tan(Radian fValue, [boolean useTables]) or Tan(number fValue, [boolean useTables])");
}

// Ogre::Math::DegreesToRadians(Ogre::Real degrees) -> Ogre::Real  [OgreMath.h:493, inline]
int MathBinding::DegreesToRadians(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real degrees = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::DegreesToRadians(degrees);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::DegreesToRadians: %s", error.c_str());
}

// Ogre::Math::RadiansToDegrees(Ogre::Real radians) -> Ogre::Real  [OgreMath.h:494, inline]
int MathBinding::RadiansToDegrees(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real radians = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::RadiansToDegrees(radians);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::RadiansToDegrees: %s", error.c_str());
}

// Ogre::Math::setAngleUnit(Ogre::Math::AngleUnit unit) -> void  [OgreMath.h:502, exported]
int MathBinding::setAngleUnit(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Math::AngleUnit unit = (Ogre::Math::AngleUnit)luaL_checkinteger(L, 1);
        Ogre::Math::setAngleUnit(unit);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::setAngleUnit: %s", error.c_str());
}

// Ogre::Math::getAngleUnit() -> Ogre::Math::AngleUnit  [OgreMath.h:504, exported]
int MathBinding::getAngleUnit(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Math::AngleUnit result = Ogre::Math::getAngleUnit();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::getAngleUnit: %s", error.c_str());
}

// Ogre::Math::AngleUnitsToRadians(Ogre::Real units) -> Ogre::Real  [OgreMath.h:507, exported]
int MathBinding::AngleUnitsToRadians(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real units = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::AngleUnitsToRadians(units);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::AngleUnitsToRadians: %s", error.c_str());
}

// Ogre::Math::RadiansToAngleUnits(Ogre::Real radians) -> Ogre::Real  [OgreMath.h:509, exported]
int MathBinding::RadiansToAngleUnits(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real radians = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::RadiansToAngleUnits(radians);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::RadiansToAngleUnits: %s", error.c_str());
}

// Ogre::Math::AngleUnitsToDegrees(Ogre::Real units) -> Ogre::Real  [OgreMath.h:511, exported]
int MathBinding::AngleUnitsToDegrees(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real units = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::AngleUnitsToDegrees(units);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::AngleUnitsToDegrees: %s", error.c_str());
}

// Ogre::Math::DegreesToAngleUnits(Ogre::Real degrees) -> Ogre::Real  [OgreMath.h:513, exported]
int MathBinding::DegreesToAngleUnits(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Real degrees = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real result = Ogre::Math::DegreesToAngleUnits(degrees);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::DegreesToAngleUnits: %s", error.c_str());
}

// Ogre::Math::pointInTri2D(const Ogre::Vector2 & p, const Ogre::Vector2 & a, const Ogre::Vector2 & b, const Ogre::Vector2 & c) -> bool  [OgreMath.h:536, exported]
int MathBinding::pointInTri2D(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Vector2 p;
        checkVector2(L, 1, p);
        Ogre::Vector2 a;
        checkVector2(L, 2, a);
        Ogre::Vector2 b;
        checkVector2(L, 3, b);
        Ogre::Vector2 c;
        checkVector2(L, 4, c);
        bool result = Ogre::Math::pointInTri2D(p, a, b, c);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::pointInTri2D: %s", error.c_str());
}

// Ogre::Math::pointInTri3D(const Ogre::Vector3 & p, const Ogre::Vector3 & a, const Ogre::Vector3 & b, const Ogre::Vector3 & c, const Ogre::Vector3 & normal) -> bool  [OgreMath.h:563, exported]
int MathBinding::pointInTri3D(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Vector3 p;
        checkVector3(L, 1, p);
        Ogre::Vector3 a;
        checkVector3(L, 2, a);
        Ogre::Vector3 b;
        checkVector3(L, 3, b);
        Ogre::Vector3 c;
        checkVector3(L, 4, c);
        Ogre::Vector3 normal;
        checkVector3(L, 5, normal);
        bool result = Ogre::Math::pointInTri3D(p, a, b, c, normal);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::pointInTri3D: %s", error.c_str());
}

// Ogre::Math::intersects(const Ogre::Ray & ray, const Ogre::Sphere & sphere, bool discardInside = true) -> std::pair<bool, Ogre::Real>  [OgreMath.h:569, exported]
static int Math_intersects_0(lua_State* L, int argc)
{
    std::string error;
    try
    {
        Ogre::Ray ray = *checkObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName());
        Ogre::Sphere sphere = *checkObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName());
        if (argc >= 3)
        {
            bool discardInside = lua_toboolean(L, 3) != 0;
            std::pair<bool, Ogre::Real> result = Ogre::Math::intersects(ray, sphere, discardInside);
            lua_createtable(L, 0, 2);
            lua_pushboolean(L, result.first ? 1 : 0);
            lua_setfield(L, -2, "first");
            lua_pushnumber(L, (lua_Number)result.second);
            lua_setfield(L, -2, "second");
            return 1;
        }
        std::pair<bool, Ogre::Real> result = Ogre::Math::intersects(ray, sphere);
        lua_createtable(L, 0, 2);
        lua_pushboolean(L, result.first ? 1 : 0);
        lua_setfield(L, -2, "first");
        lua_pushnumber(L, (lua_Number)result.second);
        lua_setfield(L, -2, "second");
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::intersects: %s", error.c_str());
}

// Ogre::Math::intersects(const Ogre::Ray & ray, const Ogre::Plane & plane) -> std::pair<bool, Ogre::Real>  [OgreMath.h:566, exported]
static int Math_intersects_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Ray ray = *checkObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName());
        Ogre::Plane plane = *checkObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName());
        std::pair<bool, Ogre::Real> result = Ogre::Math::intersects(ray, plane);
        lua_createtable(L, 0, 2);
        lua_pushboolean(L, result.first ? 1 : 0);
        lua_setfield(L, -2, "first");
        lua_pushnumber(L, (lua_Number)result.second);
        lua_setfield(L, -2, "second");
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::intersects: %s", error.c_str());
}

// Ogre::Math::intersects(const Ogre::Ray & ray, const Ogre::AxisAlignedBox & box) -> std::pair<bool, Ogre::Real>  [OgreMath.h:573, exported]
static int Math_intersects_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Ray ray = *checkObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName());
        Ogre::AxisAlignedBox box = *checkObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName());
        std::pair<bool, Ogre::Real> result = Ogre::Math::intersects(ray, box);
        lua_createtable(L, 0, 2);
        lua_pushboolean(L, result.first ? 1 : 0);
        lua_setfield(L, -2, "first");
        lua_pushnumber(L, (lua_Number)result.second);
        lua_setfield(L, -2, "second");
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::intersects: %s", error.c_str());
}

// Ogre::Math::intersects(const Ogre::Sphere & sphere, const Ogre::AxisAlignedBox & box) -> bool  [OgreMath.h:657, exported]
static int Math_intersects_3(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Sphere sphere = *checkObject<Ogre::Sphere>(L, 1, SphereBinding::getMetatableName());
        Ogre::AxisAlignedBox box = *checkObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName());
        bool result = Ogre::Math::intersects(sphere, box);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::intersects: %s", error.c_str());
}

// Ogre::Math::intersects(const Ogre::Plane & plane, const Ogre::AxisAlignedBox & box) -> bool  [OgreMath.h:660, exported]
static int Math_intersects_4(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Plane plane = *checkObject<Ogre::Plane>(L, 1, PlaneBinding::getMetatableName());
        Ogre::AxisAlignedBox box = *checkObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName());
        bool result = Ogre::Math::intersects(plane, box);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::intersects: %s", error.c_str());
}

// Ogre::Math::intersects(const Ogre::Sphere & sphere, const Ogre::Plane & plane) -> bool  [OgreMath.h:682, exported]
static int Math_intersects_5(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Sphere sphere = *checkObject<Ogre::Sphere>(L, 1, SphereBinding::getMetatableName());
        Ogre::Plane plane = *checkObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName());
        bool result = Ogre::Math::intersects(sphere, plane);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::intersects: %s", error.c_str());
}

// Ogre::Math::intersects(const Ogre::Ray & ray, const Ogre::Vector3 & a, const Ogre::Vector3 & b, const Ogre::Vector3 & c, bool positiveSide = true, bool negativeSide = true) -> std::pair<bool, Ogre::Real>  [OgreMath.h:648, exported]
static int Math_intersects_6(lua_State* L, int argc)
{
    std::string error;
    try
    {
        Ogre::Ray ray = *checkObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName());
        Ogre::Vector3 a;
        checkVector3(L, 2, a);
        Ogre::Vector3 b;
        checkVector3(L, 3, b);
        Ogre::Vector3 c;
        checkVector3(L, 4, c);
        if (argc >= 5)
        {
            bool positiveSide = lua_toboolean(L, 5) != 0;
            if (argc >= 6)
            {
                bool negativeSide = lua_toboolean(L, 6) != 0;
                std::pair<bool, Ogre::Real> result = Ogre::Math::intersects(ray, a, b, c, positiveSide, negativeSide);
                lua_createtable(L, 0, 2);
                lua_pushboolean(L, result.first ? 1 : 0);
                lua_setfield(L, -2, "first");
                lua_pushnumber(L, (lua_Number)result.second);
                lua_setfield(L, -2, "second");
                return 1;
            }
            std::pair<bool, Ogre::Real> result = Ogre::Math::intersects(ray, a, b, c, positiveSide);
            lua_createtable(L, 0, 2);
            lua_pushboolean(L, result.first ? 1 : 0);
            lua_setfield(L, -2, "first");
            lua_pushnumber(L, (lua_Number)result.second);
            lua_setfield(L, -2, "second");
            return 1;
        }
        std::pair<bool, Ogre::Real> result = Ogre::Math::intersects(ray, a, b, c);
        lua_createtable(L, 0, 2);
        lua_pushboolean(L, result.first ? 1 : 0);
        lua_setfield(L, -2, "first");
        lua_pushnumber(L, (lua_Number)result.second);
        lua_setfield(L, -2, "second");
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::intersects: %s", error.c_str());
}

// Ogre::Math::intersects(const Ogre::Ray & ray, const Ogre::Vector3 & a, const Ogre::Vector3 & b, const Ogre::Vector3 & c, const Ogre::Vector3 & normal, bool positiveSide = true, bool negativeSide = true) -> std::pair<bool, Ogre::Real>  [OgreMath.h:624, exported]
static int Math_intersects_7(lua_State* L, int argc)
{
    std::string error;
    try
    {
        Ogre::Ray ray = *checkObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName());
        Ogre::Vector3 a;
        checkVector3(L, 2, a);
        Ogre::Vector3 b;
        checkVector3(L, 3, b);
        Ogre::Vector3 c;
        checkVector3(L, 4, c);
        Ogre::Vector3 normal;
        checkVector3(L, 5, normal);
        if (argc >= 6)
        {
            bool positiveSide = lua_toboolean(L, 6) != 0;
            if (argc >= 7)
            {
                bool negativeSide = lua_toboolean(L, 7) != 0;
                std::pair<bool, Ogre::Real> result = Ogre::Math::intersects(ray, a, b, c, normal, positiveSide, negativeSide);
                lua_createtable(L, 0, 2);
                lua_pushboolean(L, result.first ? 1 : 0);
                lua_setfield(L, -2, "first");
                lua_pushnumber(L, (lua_Number)result.second);
                lua_setfield(L, -2, "second");
                return 1;
            }
            std::pair<bool, Ogre::Real> result = Ogre::Math::intersects(ray, a, b, c, normal, positiveSide);
            lua_createtable(L, 0, 2);
            lua_pushboolean(L, result.first ? 1 : 0);
            lua_setfield(L, -2, "first");
            lua_pushnumber(L, (lua_Number)result.second);
            lua_setfield(L, -2, "second");
            return 1;
        }
        std::pair<bool, Ogre::Real> result = Ogre::Math::intersects(ray, a, b, c, normal);
        lua_createtable(L, 0, 2);
        lua_pushboolean(L, result.first ? 1 : 0);
        lua_setfield(L, -2, "first");
        lua_pushnumber(L, (lua_Number)result.second);
        lua_setfield(L, -2, "second");
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::intersects: %s", error.c_str());
}

// Overloads: intersects(Ray ray, Sphere sphere, [boolean discardInside]), intersects(Ray ray, Plane plane), intersects(Ray ray, AxisAlignedBox box), intersects(Sphere sphere, AxisAlignedBox box), intersects(Plane plane, AxisAlignedBox box), intersects(Sphere sphere, Plane plane), intersects(Ray ray, Vector3 a, Vector3 b, Vector3 c, [boolean positiveSide], [boolean negativeSide]) and intersects(Ray ray, Vector3 a, Vector3 b, Vector3 c, Vector3 normal, [boolean positiveSide], [boolean negativeSide]).
int MathBinding::intersects(lua_State* L)
{
    int argc = lua_gettop(L);
    if (argc == 2 && testObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName()) != nullptr && testObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName()) != nullptr) return Math_intersects_0(L, argc);
    if (argc == 3 && testObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName()) != nullptr && testObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TBOOLEAN) return Math_intersects_0(L, argc);
    if (argc == 2 && testObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName()) != nullptr && testObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName()) != nullptr) return Math_intersects_1(L, argc);
    if (argc == 2 && testObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName()) != nullptr && testObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName()) != nullptr) return Math_intersects_2(L, argc);
    if (argc == 2 && testObject<Ogre::Sphere>(L, 1, SphereBinding::getMetatableName()) != nullptr && testObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName()) != nullptr) return Math_intersects_3(L, argc);
    if (argc == 2 && testObject<Ogre::Plane>(L, 1, PlaneBinding::getMetatableName()) != nullptr && testObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName()) != nullptr) return Math_intersects_4(L, argc);
    if (argc == 2 && testObject<Ogre::Sphere>(L, 1, SphereBinding::getMetatableName()) != nullptr && testObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName()) != nullptr) return Math_intersects_5(L, argc);
    if (argc == 4 && testObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName()) != nullptr && lua_istable(L, 2) && lua_istable(L, 3) && lua_istable(L, 4)) return Math_intersects_6(L, argc);
    if (argc == 5 && testObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName()) != nullptr && lua_istable(L, 2) && lua_istable(L, 3) && lua_istable(L, 4) && lua_type(L, 5) == LUA_TBOOLEAN) return Math_intersects_6(L, argc);
    if (argc == 6 && testObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName()) != nullptr && lua_istable(L, 2) && lua_istable(L, 3) && lua_istable(L, 4) && lua_type(L, 5) == LUA_TBOOLEAN && lua_type(L, 6) == LUA_TBOOLEAN) return Math_intersects_6(L, argc);
    if (argc == 5 && testObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName()) != nullptr && lua_istable(L, 2) && lua_istable(L, 3) && lua_istable(L, 4) && lua_istable(L, 5)) return Math_intersects_7(L, argc);
    if (argc == 6 && testObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName()) != nullptr && lua_istable(L, 2) && lua_istable(L, 3) && lua_istable(L, 4) && lua_istable(L, 5) && lua_type(L, 6) == LUA_TBOOLEAN) return Math_intersects_7(L, argc);
    if (argc == 7 && testObject<Ogre::Ray>(L, 1, RayBinding::getMetatableName()) != nullptr && lua_istable(L, 2) && lua_istable(L, 3) && lua_istable(L, 4) && lua_istable(L, 5) && lua_type(L, 6) == LUA_TBOOLEAN && lua_type(L, 7) == LUA_TBOOLEAN) return Math_intersects_7(L, argc);
    return luaL_error(L, "Ogre::Math::intersects: no matching overload; expected intersects(Ray ray, Sphere sphere, [boolean discardInside]) or intersects(Ray ray, Plane plane) or intersects(Ray ray, AxisAlignedBox box) or intersects(Sphere sphere, AxisAlignedBox box) or intersects(Plane plane, AxisAlignedBox box) or intersects(Sphere sphere, Plane plane) or intersects(Ray ray, Vector3 a, Vector3 b, Vector3 c, [boolean positiveSide], [boolean negativeSide]) or intersects(Ray ray, Vector3 a, Vector3 b, Vector3 c, Vector3 normal, [boolean positiveSide], [boolean negativeSide])");
}

// Ogre::Math::RealEqual(Ogre::Real a, Ogre::Real b, Ogre::Real tolerance = std::numeric_limits < Real >::epsilon()) -> bool  [OgreMath.h:686, exported]
int MathBinding::RealEqual(lua_State* L)
{
    int argc = lua_gettop(L);
    std::string error;
    try
    {
        Ogre::Real a = (Ogre::Real)luaL_checknumber(L, 1);
        Ogre::Real b = (Ogre::Real)luaL_checknumber(L, 2);
        if (argc >= 3)
        {
            Ogre::Real tolerance = (Ogre::Real)luaL_checknumber(L, 3);
            bool result = Ogre::Math::RealEqual(a, b, tolerance);
            lua_pushboolean(L, result ? 1 : 0);
            return 1;
        }
        bool result = Ogre::Math::RealEqual(a, b);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::RealEqual: %s", error.c_str());
}

// Ogre::Math::calculateTangentSpaceVector(const Ogre::Vector3 & position1, const Ogre::Vector3 & position2, const Ogre::Vector3 & position3, Ogre::Real u1, Ogre::Real v1, Ogre::Real u2, Ogre::Real v2, Ogre::Real u3, Ogre::Real v3) -> Ogre::Vector3  [OgreMath.h:690, exported]
int MathBinding::calculateTangentSpaceVector(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Vector3 position1;
        checkVector3(L, 1, position1);
        Ogre::Vector3 position2;
        checkVector3(L, 2, position2);
        Ogre::Vector3 position3;
        checkVector3(L, 3, position3);
        Ogre::Real u1 = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real v1 = (Ogre::Real)luaL_checknumber(L, 5);
        Ogre::Real u2 = (Ogre::Real)luaL_checknumber(L, 6);
        Ogre::Real v2 = (Ogre::Real)luaL_checknumber(L, 7);
        Ogre::Real u3 = (Ogre::Real)luaL_checknumber(L, 8);
        Ogre::Real v3 = (Ogre::Real)luaL_checknumber(L, 9);
        Ogre::Vector3 result = Ogre::Math::calculateTangentSpaceVector(position1, position2, position3, u1, v1, u2, v2, u3, v3);
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::calculateTangentSpaceVector: %s", error.c_str());
}

// Ogre::Math::buildReflectionMatrix(const Ogre::Plane & p) -> Ogre::Matrix4  [OgreMath.h:695, exported]
int MathBinding::buildReflectionMatrix(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Plane p = *checkObject<Ogre::Plane>(L, 1, PlaneBinding::getMetatableName());
        Ogre::Matrix4 result = Ogre::Math::buildReflectionMatrix(p);
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::buildReflectionMatrix: %s", error.c_str());
}

// Ogre::Math::calculateFaceNormal(const Ogre::Vector3 & v1, const Ogre::Vector3 & v2, const Ogre::Vector3 & v3) -> Ogre::Vector4  [OgreMath.h:697, exported]
int MathBinding::calculateFaceNormal(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Vector3 v1;
        checkVector3(L, 1, v1);
        Ogre::Vector3 v2;
        checkVector3(L, 2, v2);
        Ogre::Vector3 v3;
        checkVector3(L, 3, v3);
        Ogre::Vector4 result = Ogre::Math::calculateFaceNormal(v1, v2, v3);
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::calculateFaceNormal: %s", error.c_str());
}

// Ogre::Math::calculateBasicFaceNormal(const Ogre::Vector3 & v1, const Ogre::Vector3 & v2, const Ogre::Vector3 & v3) -> Ogre::Vector3  [OgreMath.h:699, exported]
int MathBinding::calculateBasicFaceNormal(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Vector3 v1;
        checkVector3(L, 1, v1);
        Ogre::Vector3 v2;
        checkVector3(L, 2, v2);
        Ogre::Vector3 v3;
        checkVector3(L, 3, v3);
        Ogre::Vector3 result = Ogre::Math::calculateBasicFaceNormal(v1, v2, v3);
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::calculateBasicFaceNormal: %s", error.c_str());
}

// Ogre::Math::calculateFaceNormalWithoutNormalize(const Ogre::Vector3 & v1, const Ogre::Vector3 & v2, const Ogre::Vector3 & v3) -> Ogre::Vector4  [OgreMath.h:701, exported]
int MathBinding::calculateFaceNormalWithoutNormalize(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Vector3 v1;
        checkVector3(L, 1, v1);
        Ogre::Vector3 v2;
        checkVector3(L, 2, v2);
        Ogre::Vector3 v3;
        checkVector3(L, 3, v3);
        Ogre::Vector4 result = Ogre::Math::calculateFaceNormalWithoutNormalize(v1, v2, v3);
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::calculateFaceNormalWithoutNormalize: %s", error.c_str());
}

// Ogre::Math::calculateBasicFaceNormalWithoutNormalize(const Ogre::Vector3 & v1, const Ogre::Vector3 & v2, const Ogre::Vector3 & v3) -> Ogre::Vector3  [OgreMath.h:703, exported]
int MathBinding::calculateBasicFaceNormalWithoutNormalize(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Vector3 v1;
        checkVector3(L, 1, v1);
        Ogre::Vector3 v2;
        checkVector3(L, 2, v2);
        Ogre::Vector3 v3;
        checkVector3(L, 3, v3);
        Ogre::Vector3 result = Ogre::Math::calculateBasicFaceNormalWithoutNormalize(v1, v2, v3);
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::calculateBasicFaceNormalWithoutNormalize: %s", error.c_str());
}

// Ogre::Math::gaussianDistribution(Ogre::Real x, Ogre::Real offset = 0.0f, Ogre::Real scale = 1.0f) -> Ogre::Real  [OgreMath.h:708, exported]
int MathBinding::gaussianDistribution(lua_State* L)
{
    int argc = lua_gettop(L);
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 1);
        if (argc >= 2)
        {
            Ogre::Real offset = (Ogre::Real)luaL_checknumber(L, 2);
            if (argc >= 3)
            {
                Ogre::Real scale = (Ogre::Real)luaL_checknumber(L, 3);
                Ogre::Real result = Ogre::Math::gaussianDistribution(x, offset, scale);
                lua_pushnumber(L, (lua_Number)result);
                return 1;
            }
            Ogre::Real result = Ogre::Math::gaussianDistribution(x, offset);
            lua_pushnumber(L, (lua_Number)result);
            return 1;
        }
        Ogre::Real result = Ogre::Math::gaussianDistribution(x);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::gaussianDistribution: %s", error.c_str());
}

// Ogre::Math::makeViewMatrix(const Ogre::Vector3 & position, const Ogre::Quaternion & orientation, const Ogre::Matrix4 * reflectMatrix = 0) -> Ogre::Matrix4  [OgreMath.h:718, exported]
int MathBinding::makeViewMatrix(lua_State* L)
{
    int argc = lua_gettop(L);
    std::string error;
    try
    {
        Ogre::Vector3 position;
        checkVector3(L, 1, position);
        Ogre::Quaternion orientation;
        checkQuaternion(L, 2, orientation);
        if (argc >= 3)
        {
            const Ogre::Matrix4* reflectMatrix = lua_isnoneornil(L, 3) ? nullptr : checkObject<Ogre::Matrix4>(L, 3, Matrix4Binding::getMetatableName());
            Ogre::Matrix4 result = Ogre::Math::makeViewMatrix(position, orientation, reflectMatrix);
            pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
            return 1;
        }
        Ogre::Matrix4 result = Ogre::Math::makeViewMatrix(position, orientation);
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::makeViewMatrix: %s", error.c_str());
}

// Ogre::Math::boundingRadiusFromAABB(const Ogre::AxisAlignedBox & aabb) -> Ogre::Real  [OgreMath.h:722, exported]
int MathBinding::boundingRadiusFromAABB(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::AxisAlignedBox aabb = *checkObject<Ogre::AxisAlignedBox>(L, 1, AxisAlignedBoxBinding::getMetatableName());
        Ogre::Real result = Ogre::Math::boundingRadiusFromAABB(aabb);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Math::boundingRadiusFromAABB: %s", error.c_str());
}

static int Math_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "LOG2") == 0)
    {
        lua_pushnumber(L, (lua_Number)Ogre::Math::LOG2);
        return 1;
    }
    if (strcmp(key, "POS_INFINITY") == 0)
    {
        lua_pushnumber(L, (lua_Number)Ogre::Math::POS_INFINITY);
        return 1;
    }
    if (strcmp(key, "NEG_INFINITY") == 0)
    {
        lua_pushnumber(L, (lua_Number)Ogre::Math::NEG_INFINITY);
        return 1;
    }
    if (strcmp(key, "PI") == 0)
    {
        lua_pushnumber(L, (lua_Number)Ogre::Math::PI);
        return 1;
    }
    if (strcmp(key, "TWO_PI") == 0)
    {
        lua_pushnumber(L, (lua_Number)Ogre::Math::TWO_PI);
        return 1;
    }
    if (strcmp(key, "HALF_PI") == 0)
    {
        lua_pushnumber(L, (lua_Number)Ogre::Math::HALF_PI);
        return 1;
    }
    if (strcmp(key, "fDeg2Rad") == 0)
    {
        lua_pushnumber(L, (lua_Number)Ogre::Math::fDeg2Rad);
        return 1;
    }
    if (strcmp(key, "fRad2Deg") == 0)
    {
        lua_pushnumber(L, (lua_Number)Ogre::Math::fRad2Deg);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 387: T lerp(...) - template method
  line 470: void SetRandomValueProvider(...) - returns unbound Ogre type Ogre::Math::RandomValueProvider (tier 3)
  line 597: bool intersects(...) - ambiguous overload: same Lua arguments as intersects(Ray ray, AxisAlignedBox box), which has no out arguments
  line 667: std::pair<bool, Ogre::Real> intersects(...) - unsupported arg type (Ogre::vector<Ogre::Plane>::type)
  line 675: std::pair<bool, Ogre::Real> intersects(...) - unsupported arg type (Ogre::list<Ogre::Plane>::type)
  line 712: T Clamp(...) - template method
*/

// Registration

int MathBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Math", (void*)getInstance(L, 1));
}

void MathBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", MathBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { 0, 0 }
    };

    registerClass(
        L,
        MathBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, MathBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Math");
    registerStaticMethod(L, "IAbs", MathBinding::IAbs);
    registerStaticMethod(L, "ICeil", MathBinding::ICeil);
    registerStaticMethod(L, "IFloor", MathBinding::IFloor);
    registerStaticMethod(L, "ISign", MathBinding::ISign);
    registerStaticMethod(L, "Abs", MathBinding::Abs);
    registerStaticMethod(L, "ACos", MathBinding::ACos);
    registerStaticMethod(L, "ASin", MathBinding::ASin);
    registerStaticMethod(L, "ATan", MathBinding::ATan);
    registerStaticMethod(L, "ATan2", MathBinding::ATan2);
    registerStaticMethod(L, "Ceil", MathBinding::Ceil);
    registerStaticMethod(L, "isNaN", MathBinding::isNaN);
    registerStaticMethod(L, "Cos", MathBinding::Cos);
    registerStaticMethod(L, "Exp", MathBinding::Exp);
    registerStaticMethod(L, "Floor", MathBinding::Floor);
    registerStaticMethod(L, "Log", MathBinding::Log);
    registerStaticMethod(L, "Log2", MathBinding::Log2);
    registerStaticMethod(L, "LogN", MathBinding::LogN);
    registerStaticMethod(L, "Pow", MathBinding::Pow);
    registerStaticMethod(L, "Sign", MathBinding::Sign);
    registerStaticMethod(L, "saturate", MathBinding::saturate);
    registerStaticMethod(L, "Sin", MathBinding::Sin);
    registerStaticMethod(L, "Sqr", MathBinding::Sqr);
    registerStaticMethod(L, "Sqrt", MathBinding::Sqrt);
    registerStaticMethod(L, "InvSqrt", MathBinding::InvSqrt);
    registerStaticMethod(L, "UnitRandom", MathBinding::UnitRandom);
    registerStaticMethod(L, "RangeRandom", MathBinding::RangeRandom);
    registerStaticMethod(L, "SymmetricRandom", MathBinding::SymmetricRandom);
    registerStaticMethod(L, "Tan", MathBinding::Tan);
    registerStaticMethod(L, "DegreesToRadians", MathBinding::DegreesToRadians);
    registerStaticMethod(L, "RadiansToDegrees", MathBinding::RadiansToDegrees);
    registerStaticMethod(L, "setAngleUnit", MathBinding::setAngleUnit);
    registerStaticMethod(L, "getAngleUnit", MathBinding::getAngleUnit);
    registerStaticMethod(L, "AngleUnitsToRadians", MathBinding::AngleUnitsToRadians);
    registerStaticMethod(L, "RadiansToAngleUnits", MathBinding::RadiansToAngleUnits);
    registerStaticMethod(L, "AngleUnitsToDegrees", MathBinding::AngleUnitsToDegrees);
    registerStaticMethod(L, "DegreesToAngleUnits", MathBinding::DegreesToAngleUnits);
    registerStaticMethod(L, "pointInTri2D", MathBinding::pointInTri2D);
    registerStaticMethod(L, "pointInTri3D", MathBinding::pointInTri3D);
    registerStaticMethod(L, "intersects", MathBinding::intersects);
    registerStaticMethod(L, "RealEqual", MathBinding::RealEqual);
    registerStaticMethod(L, "calculateTangentSpaceVector", MathBinding::calculateTangentSpaceVector);
    registerStaticMethod(L, "buildReflectionMatrix", MathBinding::buildReflectionMatrix);
    registerStaticMethod(L, "calculateFaceNormal", MathBinding::calculateFaceNormal);
    registerStaticMethod(L, "calculateBasicFaceNormal", MathBinding::calculateBasicFaceNormal);
    registerStaticMethod(L, "calculateFaceNormalWithoutNormalize", MathBinding::calculateFaceNormalWithoutNormalize);
    registerStaticMethod(L, "calculateBasicFaceNormalWithoutNormalize", MathBinding::calculateBasicFaceNormalWithoutNormalize);
    registerStaticMethod(L, "gaussianDistribution", MathBinding::gaussianDistribution);
    registerStaticMethod(L, "makeViewMatrix", MathBinding::makeViewMatrix);
    registerStaticMethod(L, "boundingRadiusFromAABB", MathBinding::boundingRadiusFromAABB);
    lua_newtable(L);
    lua_pushcfunction(L, Math_class_index);
    lua_setfield(L, -2, "__index");
    lua_setmetatable(L, -2);
    lua_pop(L, 1);
}

} // namespace KenshiLua
