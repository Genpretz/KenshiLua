// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class ColourValue
// Source: ogre/OgreColourValue.h class Ogre::ColourValue
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreColourValue.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/ColourValueBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (table math type; the receiver is read into a stack temporary)

static void ColourValue_store(lua_State* L, int idx, const Ogre::ColourValue& value)
{
    lua_pushnumber(L, (lua_Number)value.r); lua_setfield(L, idx, "r");
    lua_pushnumber(L, (lua_Number)value.g); lua_setfield(L, idx, "g");
    lua_pushnumber(L, (lua_Number)value.b); lua_setfield(L, idx, "b");
    lua_pushnumber(L, (lua_Number)value.a); lua_setfield(L, idx, "a");
}

static int ColourValue_index(lua_State* L)
{
    if (lua_type(L, 2) == LUA_TNUMBER)
    {
        Ogre::ColourValue self;
        checkColourValue(L, 1, self);
        int i = (int)lua_tointeger(L, 2);
        if (i < 1 || i > 4) return luaL_error(L, "Ogre.ColourValue index out of range (1-4)");
        lua_pushnumber(L, (lua_Number)self[(size_t)(i - 1)]);
        return 1;
    }
    return genericPropertyIndex(L);
}

static int ColourValue_newindex(lua_State* L)
{
    if (lua_type(L, 2) == LUA_TNUMBER)
    {
        Ogre::ColourValue self;
        checkColourValue(L, 1, self);
        int i = (int)lua_tointeger(L, 2);
        if (i < 1 || i > 4) return luaL_error(L, "Ogre.ColourValue index out of range (1-4)");
        self[(size_t)(i - 1)] = (float)luaL_checknumber(L, 3);
        ColourValue_store(L, 1, self);
        return 0;
    }
    return tablePropertyNewIndex(L);
}

// Getters and setters

// Ogre::ColourValue::r: float  [OgreColourValue.h:76]
static int ColourValue_get_r(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.r);
    return 1;
}

static int ColourValue_set_r(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    float value = (float)luaL_checknumber(L, 2);
    self.r = value;
    ColourValue_store(L, 1, self);
    return 0;
}

// Ogre::ColourValue::g: float  [OgreColourValue.h:76]
static int ColourValue_get_g(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.g);
    return 1;
}

static int ColourValue_set_g(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    float value = (float)luaL_checknumber(L, 2);
    self.g = value;
    ColourValue_store(L, 1, self);
    return 0;
}

// Ogre::ColourValue::b: float  [OgreColourValue.h:76]
static int ColourValue_get_b(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.b);
    return 1;
}

static int ColourValue_set_b(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    float value = (float)luaL_checknumber(L, 2);
    self.b = value;
    ColourValue_store(L, 1, self);
    return 0;
}

// Ogre::ColourValue::a: float  [OgreColourValue.h:76]
static int ColourValue_get_a(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.a);
    return 1;
}

static int ColourValue_set_a(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    float value = (float)luaL_checknumber(L, 2);
    self.a = value;
    ColourValue_store(L, 1, self);
    return 0;
}

// Methods

// Ogre::ColourValue::operator==(const Ogre::ColourValue & rhs) const -> bool  [OgreColourValue.h:73, exported]
int ColourValueBinding::operator_eq(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::ColourValue rhs;
        checkColourValue(L, 2, rhs);
        bool result = self == rhs;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::operator==: %s", error.c_str());
}

// Ogre::ColourValue::getAsRGBA() const -> Ogre::RGBA  [OgreColourValue.h:80, exported]
int ColourValueBinding::getAsRGBA(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::RGBA result = self.getAsRGBA();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::getAsRGBA: %s", error.c_str());
}

// Ogre::ColourValue::getAsARGB() const -> Ogre::ARGB  [OgreColourValue.h:84, exported]
int ColourValueBinding::getAsARGB(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::ARGB result = self.getAsARGB();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::getAsARGB: %s", error.c_str());
}

// Ogre::ColourValue::getAsBGRA() const -> Ogre::BGRA  [OgreColourValue.h:88, exported]
int ColourValueBinding::getAsBGRA(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::BGRA result = self.getAsBGRA();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::getAsBGRA: %s", error.c_str());
}

// Ogre::ColourValue::getAsABGR() const -> Ogre::ABGR  [OgreColourValue.h:91, exported]
int ColourValueBinding::getAsABGR(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::ABGR result = self.getAsABGR();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::getAsABGR: %s", error.c_str());
}

// Ogre::ColourValue::setAsRGBA(const Ogre::RGBA val) -> void  [OgreColourValue.h:95, exported]
int ColourValueBinding::setAsRGBA(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::RGBA val = (Ogre::RGBA)luaL_checkinteger(L, 2);
        self.setAsRGBA(val);
        ColourValue_store(L, 1, self);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::setAsRGBA: %s", error.c_str());
}

// Ogre::ColourValue::setAsARGB(const Ogre::ARGB val) -> void  [OgreColourValue.h:99, exported]
int ColourValueBinding::setAsARGB(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::ARGB val = (Ogre::ARGB)luaL_checkinteger(L, 2);
        self.setAsARGB(val);
        ColourValue_store(L, 1, self);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::setAsARGB: %s", error.c_str());
}

// Ogre::ColourValue::setAsBGRA(const Ogre::BGRA val) -> void  [OgreColourValue.h:103, exported]
int ColourValueBinding::setAsBGRA(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::BGRA val = (Ogre::BGRA)luaL_checkinteger(L, 2);
        self.setAsBGRA(val);
        ColourValue_store(L, 1, self);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::setAsBGRA: %s", error.c_str());
}

// Ogre::ColourValue::setAsABGR(const Ogre::ABGR val) -> void  [OgreColourValue.h:107, exported]
int ColourValueBinding::setAsABGR(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::ABGR val = (Ogre::ABGR)luaL_checkinteger(L, 2);
        self.setAsABGR(val);
        ColourValue_store(L, 1, self);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::setAsABGR: %s", error.c_str());
}

// Ogre::ColourValue::saturate() -> void  [OgreColourValue.h:111, inline]
int ColourValueBinding::saturate(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        self.saturate();
        ColourValue_store(L, 1, self);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::saturate: %s", error.c_str());
}

// Ogre::ColourValue::saturateCopy() const -> Ogre::ColourValue  [OgreColourValue.h:136, inline]
int ColourValueBinding::saturateCopy(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::ColourValue result = self.saturateCopy();
        pushColourValue(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::saturateCopy: %s", error.c_str());
}

// Ogre::ColourValue::operator[](const size_t i) const -> float  [OgreColourValue.h:144, inline]
int ColourValueBinding::operator_index(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        size_t i = (size_t)luaL_checkinteger(L, 2);
        float result = self[i];
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::operator[]: %s", error.c_str());
}

// Ogre::ColourValue::operator+(const Ogre::ColourValue & rkVector) const -> Ogre::ColourValue  [OgreColourValue.h:172, inline]
int ColourValueBinding::operator_add(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::ColourValue rkVector;
        checkColourValue(L, 2, rkVector);
        Ogre::ColourValue result = self + rkVector;
        pushColourValue(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::operator+: %s", error.c_str());
}

// Ogre::ColourValue::operator-(const Ogre::ColourValue & rkVector) const -> Ogre::ColourValue  [OgreColourValue.h:184, inline]
int ColourValueBinding::operator_sub(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::ColourValue rkVector;
        checkColourValue(L, 2, rkVector);
        Ogre::ColourValue result = self - rkVector;
        pushColourValue(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::operator-: %s", error.c_str());
}

// Ogre::ColourValue::operator*(const Ogre::ColourValue & rhs) const -> Ogre::ColourValue  [OgreColourValue.h:208, inline]
static int ColourValue_operator_mul_0(lua_State* L, Ogre::ColourValue& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ColourValue rhs;
        checkColourValue(L, 2, rhs);
        Ogre::ColourValue result = self * rhs;
        pushColourValue(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::operator*: %s", error.c_str());
}

// Ogre::ColourValue::operator*(const float fScalar) const -> Ogre::ColourValue  [OgreColourValue.h:196, inline]
static int ColourValue_operator_mul_1(lua_State* L, Ogre::ColourValue& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        float fScalar = (float)luaL_checknumber(L, 2);
        Ogre::ColourValue result = self * fScalar;
        pushColourValue(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::operator*: %s", error.c_str());
}

// Overloads: operator_mul(ColourValue rhs) and operator_mul(number fScalar).
int ColourValueBinding::operator_mul(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return ColourValue_operator_mul_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return ColourValue_operator_mul_1(L, self, argc);
    return luaL_error(L, "Ogre::ColourValue::operator*: no matching overload; expected operator_mul(ColourValue rhs) or operator_mul(number fScalar)");
}

// __mul with the Ogre.ColourValue on the right: Ogre::operator*(const float, const Ogre::ColourValue &)
static int ColourValue_meta_mul(lua_State* L)
{
    if (lua_istable(L, 1)) return ColourValueBinding::operator_mul(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        float lhs = (float)luaL_checknumber(L, 1);
        Ogre::ColourValue rhs;
        checkColourValue(L, 2, rhs);
        Ogre::ColourValue result = lhs * rhs;
        pushColourValue(L, result);
        return 1;
    }
    return luaL_error(L, "Ogre.ColourValue: unsupported operands for *");
}

// Ogre::ColourValue::operator/(const Ogre::ColourValue & rhs) const -> Ogre::ColourValue  [OgreColourValue.h:220, inline]
static int ColourValue_operator_div_0(lua_State* L, Ogre::ColourValue& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ColourValue rhs;
        checkColourValue(L, 2, rhs);
        Ogre::ColourValue result = self / rhs;
        pushColourValue(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::operator/: %s", error.c_str());
}

// Ogre::ColourValue::operator/(const float fScalar) const -> Ogre::ColourValue  [OgreColourValue.h:232, inline]
static int ColourValue_operator_div_1(lua_State* L, Ogre::ColourValue& self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        float fScalar = (float)luaL_checknumber(L, 2);
        Ogre::ColourValue result = self / fScalar;
        pushColourValue(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::operator/: %s", error.c_str());
}

// Overloads: operator_div(ColourValue rhs) and operator_div(number fScalar).
int ColourValueBinding::operator_div(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return ColourValue_operator_div_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return ColourValue_operator_div_1(L, self, argc);
    return luaL_error(L, "Ogre::ColourValue::operator/: no matching overload; expected operator_div(ColourValue rhs) or operator_div(number fScalar)");
}

// Ogre::ColourValue::operator+=(const Ogre::ColourValue & rkVector) -> Ogre::ColourValue &  [OgreColourValue.h:260, inline]
int ColourValueBinding::operator_add_assign(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::ColourValue rkVector;
        checkColourValue(L, 2, rkVector);
        Ogre::ColourValue& result = self += rkVector;
        pushColourValue(L, result);
        ColourValue_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::operator+=: %s", error.c_str());
}

// Ogre::ColourValue::operator-=(const Ogre::ColourValue & rkVector) -> Ogre::ColourValue &  [OgreColourValue.h:270, inline]
int ColourValueBinding::operator_sub_assign(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::ColourValue rkVector;
        checkColourValue(L, 2, rkVector);
        Ogre::ColourValue& result = self -= rkVector;
        pushColourValue(L, result);
        ColourValue_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::operator-=: %s", error.c_str());
}

// Ogre::ColourValue::operator*=(const float fScalar) -> Ogre::ColourValue &  [OgreColourValue.h:280, inline]
int ColourValueBinding::operator_mul_assign(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        float fScalar = (float)luaL_checknumber(L, 2);
        Ogre::ColourValue& result = self *= fScalar;
        pushColourValue(L, result);
        ColourValue_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::operator*=: %s", error.c_str());
}

// Ogre::ColourValue::operator/=(const float fScalar) -> Ogre::ColourValue &  [OgreColourValue.h:289, inline]
int ColourValueBinding::operator_div_assign(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        float fScalar = (float)luaL_checknumber(L, 2);
        Ogre::ColourValue& result = self /= fScalar;
        pushColourValue(L, result);
        ColourValue_store(L, 1, self);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::operator/=: %s", error.c_str());
}

// Ogre::ColourValue::setHSB(Ogre::Real hue, Ogre::Real saturation, Ogre::Real brightness) -> void  [OgreColourValue.h:308, exported]
int ColourValueBinding::setHSB(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::Real hue = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real saturation = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real brightness = (Ogre::Real)luaL_checknumber(L, 4);
        self.setHSB(hue, saturation, brightness);
        ColourValue_store(L, 1, self);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::setHSB: %s", error.c_str());
}

// Ogre::ColourValue::getHSB(Ogre::Real * hue, Ogre::Real * saturation, Ogre::Real * brightness) const -> void  [OgreColourValue.h:315, exported]
int ColourValueBinding::getHSB(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    std::string error;
    try
    {
        Ogre::Real hue = 0;
        Ogre::Real saturation = 0;
        Ogre::Real brightness = 0;
        self.getHSB(&hue, &saturation, &brightness);
        lua_pushnumber(L, (lua_Number)hue);
        lua_pushnumber(L, (lua_Number)saturation);
        lua_pushnumber(L, (lua_Number)brightness);
        return 3;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ColourValue::getHSB: %s", error.c_str());
}

// Statics and constructors

// Ogre::ColourValue::ColourValue(float red = 1.0f, float green = 1.0f, float blue = 1.0f, float alpha = 1.0f) -> void  [OgreColourValue.h:67, inline]
static int ColourValue_ColourValue_0(lua_State* L, int argc)
{
    std::string error;
    try
    {
        if (argc >= 1)
        {
            float red = (float)luaL_checknumber(L, 2);
            if (argc >= 2)
            {
                float green = (float)luaL_checknumber(L, 3);
                if (argc >= 3)
                {
                    float blue = (float)luaL_checknumber(L, 4);
                    if (argc >= 4)
                    {
                        float alpha = (float)luaL_checknumber(L, 5);
                        Ogre::ColourValue constructed = Ogre::ColourValue(red, green, blue, alpha);
                        pushColourValue(L, constructed);
                        return 1;
                    }
                    Ogre::ColourValue constructed = Ogre::ColourValue(red, green, blue);
                    pushColourValue(L, constructed);
                    return 1;
                }
                Ogre::ColourValue constructed = Ogre::ColourValue(red, green);
                pushColourValue(L, constructed);
                return 1;
            }
            Ogre::ColourValue constructed = Ogre::ColourValue(red);
            pushColourValue(L, constructed);
            return 1;
        }
        Ogre::ColourValue constructed = Ogre::ColourValue();
        pushColourValue(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.ColourValue: %s", error.c_str());
}

// Ogre::ColourValue::ColourValue(const Ogre::ColourValue & other) -> void  [OgreColourValue.h:57, inline]
static int ColourValue_ColourValue_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ColourValue other;
        checkColourValue(L, 2, other);
        Ogre::ColourValue constructed = Ogre::ColourValue(other);
        pushColourValue(L, constructed);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.ColourValue: %s", error.c_str());
}

// Overloads: ColourValue([number red], [number green], [number blue], [number alpha]) and ColourValue(ColourValue other).
int ColourValueBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return ColourValue_ColourValue_0(L, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return ColourValue_ColourValue_0(L, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return ColourValue_ColourValue_0(L, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return ColourValue_ColourValue_0(L, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return ColourValue_ColourValue_0(L, argc);
    if (argc == 1 && lua_istable(L, 2)) return ColourValue_ColourValue_1(L, argc);
    return luaL_error(L, "Ogre.ColourValue: no matching constructor; expected ColourValue([number red], [number green], [number blue], [number alpha]) or ColourValue(ColourValue other)");
}

static int ColourValue_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "ZERO") == 0)
    {
        pushColourValue(L, Ogre::ColourValue::ZERO);
        return 1;
    }
    if (strcmp(key, "Black") == 0)
    {
        pushColourValue(L, Ogre::ColourValue::Black);
        return 1;
    }
    if (strcmp(key, "White") == 0)
    {
        pushColourValue(L, Ogre::ColourValue::White);
        return 1;
    }
    if (strcmp(key, "Red") == 0)
    {
        pushColourValue(L, Ogre::ColourValue::Red);
        return 1;
    }
    if (strcmp(key, "Green") == 0)
    {
        pushColourValue(L, Ogre::ColourValue::Green);
        return 1;
    }
    if (strcmp(key, "Blue") == 0)
    {
        pushColourValue(L, Ogre::ColourValue::Blue);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 74: bool operator_ne(...) - operator
  line 152: float & operator_index(...) - operator
  line 160: float * ptr(...) - raw pointer argument or return
  line 165: const float * ptr(...) - raw pointer argument or return
*/

// Registration

int ColourValueBinding::tostring(lua_State* L)
{
    Ogre::ColourValue self;
    checkColourValue(L, 1, self);
    char buf[160];
    _snprintf(buf, sizeof(buf), "Ogre.ColourValue(%g, %g, %g, %g)", (double)self.r, (double)self.g, (double)self.b, (double)self.a);
    lua_pushstring(L, buf);
    return 1;
}

void ColourValueBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__tostring", ColourValueBinding::tostring },
        { "__eq", ColourValueBinding::operator_eq },
        { "__add", ColourValueBinding::operator_add },
        { "__sub", ColourValueBinding::operator_sub },
        { "__mul", ColourValue_meta_mul },
        { "__div", ColourValueBinding::operator_div },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "operator_eq", ColourValueBinding::operator_eq },
        { "getAsRGBA", ColourValueBinding::getAsRGBA },
        { "getAsARGB", ColourValueBinding::getAsARGB },
        { "getAsBGRA", ColourValueBinding::getAsBGRA },
        { "getAsABGR", ColourValueBinding::getAsABGR },
        { "setAsRGBA", ColourValueBinding::setAsRGBA },
        { "setAsARGB", ColourValueBinding::setAsARGB },
        { "setAsBGRA", ColourValueBinding::setAsBGRA },
        { "setAsABGR", ColourValueBinding::setAsABGR },
        { "saturate", ColourValueBinding::saturate },
        { "saturateCopy", ColourValueBinding::saturateCopy },
        { "operator_index", ColourValueBinding::operator_index },
        { "operator_add", ColourValueBinding::operator_add },
        { "operator_sub", ColourValueBinding::operator_sub },
        { "operator_mul", ColourValueBinding::operator_mul },
        { "operator_div", ColourValueBinding::operator_div },
        { "operator_add_assign", ColourValueBinding::operator_add_assign },
        { "operator_sub_assign", ColourValueBinding::operator_sub_assign },
        { "operator_mul_assign", ColourValueBinding::operator_mul_assign },
        { "operator_div_assign", ColourValueBinding::operator_div_assign },
        { "setHSB", ColourValueBinding::setHSB },
        { "getHSB", ColourValueBinding::getHSB },
        { 0, 0 }
    };

    registerClass(
        L,
        ColourValueBinding::getMetatableName(),
        meta,
        methods,
        ColourValue_index,
        ColourValue_newindex
    );

    luaL_getmetatable(L, ColourValueBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "r", ColourValue_get_r);
    registerGetter(L, "g", ColourValue_get_g);
    registerGetter(L, "b", ColourValue_get_b);
    registerGetter(L, "a", ColourValue_get_a);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "r", ColourValue_set_r);
    registerSetter(L, "g", ColourValue_set_g);
    registerSetter(L, "b", ColourValue_set_b);
    registerSetter(L, "a", ColourValue_set_a);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.ColourValue");
    registerConstructor(L, ColourValueBinding::construct);
    lua_getmetatable(L, -1);
    lua_pushcfunction(L, ColourValue_class_index);
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);
    lua_pop(L, 1);
}

} // namespace KenshiLua
