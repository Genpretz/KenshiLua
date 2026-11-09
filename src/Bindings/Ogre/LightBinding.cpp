// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Light
// Source: ogre/OgreLight.h class Ogre::Light
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreLight.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/LightBinding.h"
#include "Bindings/Ogre/DegreeBinding.h"
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/RadianBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Light* LightBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Light>(L, idx, LightBinding::getMetatableName());
}

// Getters and setters

// Ogre::Light::tempSquareDist: Ogre::Real  [OgreLight.h:74]
static int Light_get_tempSquareDist(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->tempSquareDist);
    return 1;
}

static int Light_set_tempSquareDist(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self->tempSquareDist = value;
    return 0;
}

// Methods

// Ogre::Light::setType(Ogre::Light::LightTypes type) -> void  [OgreLight.h:99, exported]
int LightBinding::setType(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Light::LightTypes type = (Ogre::Light::LightTypes)luaL_checkinteger(L, 2);
        self->setType(type);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setType: %s", error.c_str());
}

// Ogre::Light::getType() const -> Ogre::Light::LightTypes  [OgreLight.h:103, inline]
int LightBinding::getType(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Light::LightTypes result = self->getType();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getType: %s", error.c_str());
}

// Ogre::Light::setSpotAabb() -> void  [OgreLight.h:106, exported]
int LightBinding::setSpotAabb(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->setSpotAabb();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setSpotAabb: %s", error.c_str());
}

// Ogre::Light::setDiffuseColour(const Ogre::ColourValue & colour) -> void  [OgreLight.h:128, inline]
static int Light_setDiffuseColour_0(lua_State* L, Ogre::Light* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ColourValue colour;
        checkColourValue(L, 2, colour);
        self->setDiffuseColour(colour);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setDiffuseColour: %s", error.c_str());
}

// Ogre::Light::setDiffuseColour(Ogre::Real red, Ogre::Real green, Ogre::Real blue) -> void  [OgreLight.h:117, inline]
static int Light_setDiffuseColour_1(lua_State* L, Ogre::Light* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real red = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real green = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real blue = (Ogre::Real)luaL_checknumber(L, 4);
        self->setDiffuseColour(red, green, blue);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setDiffuseColour: %s", error.c_str());
}

// Overloads: setDiffuseColour(ColourValue colour) and setDiffuseColour(number red, number green, number blue).
int LightBinding::setDiffuseColour(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Light_setDiffuseColour_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Light_setDiffuseColour_1(L, self, argc);
    return luaL_error(L, "Ogre::Light::setDiffuseColour: no matching overload; expected setDiffuseColour(ColourValue colour) or setDiffuseColour(number red, number green, number blue)");
}

// Ogre::Light::getDiffuseColour() const -> const Ogre::ColourValue &  [OgreLight.h:132, inline]
int LightBinding::getDiffuseColour(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::ColourValue& result = self->getDiffuseColour();
        pushColourValue(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getDiffuseColour: %s", error.c_str());
}

// Ogre::Light::setSpecularColour(const Ogre::ColourValue & colour) -> void  [OgreLight.h:154, inline]
static int Light_setSpecularColour_0(lua_State* L, Ogre::Light* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ColourValue colour;
        checkColourValue(L, 2, colour);
        self->setSpecularColour(colour);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setSpecularColour: %s", error.c_str());
}

// Ogre::Light::setSpecularColour(Ogre::Real red, Ogre::Real green, Ogre::Real blue) -> void  [OgreLight.h:143, inline]
static int Light_setSpecularColour_1(lua_State* L, Ogre::Light* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real red = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real green = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real blue = (Ogre::Real)luaL_checknumber(L, 4);
        self->setSpecularColour(red, green, blue);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setSpecularColour: %s", error.c_str());
}

// Overloads: setSpecularColour(ColourValue colour) and setSpecularColour(number red, number green, number blue).
int LightBinding::setSpecularColour(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Light_setSpecularColour_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Light_setSpecularColour_1(L, self, argc);
    return luaL_error(L, "Ogre::Light::setSpecularColour: no matching overload; expected setSpecularColour(ColourValue colour) or setSpecularColour(number red, number green, number blue)");
}

// Ogre::Light::getSpecularColour() const -> const Ogre::ColourValue &  [OgreLight.h:158, inline]
int LightBinding::getSpecularColour(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::ColourValue& result = self->getSpecularColour();
        pushColourValue(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getSpecularColour: %s", error.c_str());
}

// Ogre::Light::setAttenuationBasedOnRadius(Ogre::Real radius, Ogre::Real lumThreshold) -> void  [OgreLight.h:185, exported]
int LightBinding::setAttenuationBasedOnRadius(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real radius = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real lumThreshold = (Ogre::Real)luaL_checknumber(L, 3);
        self->setAttenuationBasedOnRadius(radius, lumThreshold);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setAttenuationBasedOnRadius: %s", error.c_str());
}

// Ogre::Light::setAttenuation(Ogre::Real range, Ogre::Real constant, Ogre::Real linear, Ogre::Real quadratic) -> void  [OgreLight.h:206, exported]
int LightBinding::setAttenuation(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real range = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real constant = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real linear = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real quadratic = (Ogre::Real)luaL_checknumber(L, 5);
        self->setAttenuation(range, constant, linear, quadratic);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setAttenuation: %s", error.c_str());
}

// Ogre::Light::getAttenuationRange() const -> Ogre::Real  [OgreLight.h:210, inline]
int LightBinding::getAttenuationRange(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getAttenuationRange();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getAttenuationRange: %s", error.c_str());
}

// Ogre::Light::getAttenuationConstant() const -> Ogre::Real  [OgreLight.h:214, inline]
int LightBinding::getAttenuationConstant(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getAttenuationConstant();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getAttenuationConstant: %s", error.c_str());
}

// Ogre::Light::getAttenuationLinear() const -> Ogre::Real  [OgreLight.h:218, inline]
int LightBinding::getAttenuationLinear(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getAttenuationLinear();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getAttenuationLinear: %s", error.c_str());
}

// Ogre::Light::getAttenuationQuadric() const -> Ogre::Real  [OgreLight.h:222, inline]
int LightBinding::getAttenuationQuadric(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getAttenuationQuadric();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getAttenuationQuadric: %s", error.c_str());
}

// Ogre::Light::setDirection(const Ogre::Vector3 & vec) -> void  [OgreLight.h:230, exported]
int LightBinding::setDirection(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 vec;
        checkVector3(L, 2, vec);
        self->setDirection(vec);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setDirection: %s", error.c_str());
}

// Ogre::Light::getDirection() const -> Ogre::Vector3  [OgreLight.h:237, exported]
int LightBinding::getDirection(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getDirection();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getDirection: %s", error.c_str());
}

// Ogre::Light::setSpotlightRange(const Ogre::Radian & innerAngle, const Ogre::Radian & outerAngle, Ogre::Real falloff = 1.0) -> void  [OgreLight.h:251, exported]
int LightBinding::setSpotlightRange(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::Radian innerAngle;
        if (!RadianBinding::read(L, 2, innerAngle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        Ogre::Radian outerAngle;
        if (!RadianBinding::read(L, 3, outerAngle)) return luaL_argerror(L, 3, "Ogre.Radian or Ogre.Degree expected");
        if (argc >= 3)
        {
            Ogre::Real falloff = (Ogre::Real)luaL_checknumber(L, 4);
            self->setSpotlightRange(innerAngle, outerAngle, falloff);
            return 0;
        }
        self->setSpotlightRange(innerAngle, outerAngle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setSpotlightRange: %s", error.c_str());
}

// Ogre::Light::getSpotlightInnerAngle() const -> const Ogre::Radian &  [OgreLight.h:255, inline]
int LightBinding::getSpotlightInnerAngle(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Radian& result = self->getSpotlightInnerAngle();
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getSpotlightInnerAngle: %s", error.c_str());
}

// Ogre::Light::getSpotlightOuterAngle() const -> const Ogre::Radian &  [OgreLight.h:259, inline]
int LightBinding::getSpotlightOuterAngle(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Radian& result = self->getSpotlightOuterAngle();
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getSpotlightOuterAngle: %s", error.c_str());
}

// Ogre::Light::getSpotlightFalloff() const -> Ogre::Real  [OgreLight.h:263, inline]
int LightBinding::getSpotlightFalloff(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getSpotlightFalloff();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getSpotlightFalloff: %s", error.c_str());
}

// Ogre::Light::setSpotlightInnerAngle(const Ogre::Radian & val) -> void  [OgreLight.h:267, exported]
int LightBinding::setSpotlightInnerAngle(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian val;
        if (!RadianBinding::read(L, 2, val)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        self->setSpotlightInnerAngle(val);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setSpotlightInnerAngle: %s", error.c_str());
}

// Ogre::Light::setSpotlightOuterAngle(const Ogre::Radian & val) -> void  [OgreLight.h:271, exported]
int LightBinding::setSpotlightOuterAngle(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian val;
        if (!RadianBinding::read(L, 2, val)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        self->setSpotlightOuterAngle(val);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setSpotlightOuterAngle: %s", error.c_str());
}

// Ogre::Light::setSpotlightFalloff(Ogre::Real val) -> void  [OgreLight.h:275, inline]
int LightBinding::setSpotlightFalloff(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real val = (Ogre::Real)luaL_checknumber(L, 2);
        self->setSpotlightFalloff(val);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setSpotlightFalloff: %s", error.c_str());
}

// Ogre::Light::setSpotlightNearClipDistance(Ogre::Real nearClip) -> void  [OgreLight.h:283, inline]
int LightBinding::setSpotlightNearClipDistance(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real nearClip = (Ogre::Real)luaL_checknumber(L, 2);
        self->setSpotlightNearClipDistance(nearClip);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setSpotlightNearClipDistance: %s", error.c_str());
}

// Ogre::Light::getSpotlightNearClipDistance() const -> Ogre::Real  [OgreLight.h:288, inline]
int LightBinding::getSpotlightNearClipDistance(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getSpotlightNearClipDistance();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getSpotlightNearClipDistance: %s", error.c_str());
}

// Ogre::Light::setPowerScale(Ogre::Real power) -> void  [OgreLight.h:298, exported]
int LightBinding::setPowerScale(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real power = (Ogre::Real)luaL_checknumber(L, 2);
        self->setPowerScale(power);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setPowerScale: %s", error.c_str());
}

// Ogre::Light::getPowerScale() const -> Ogre::Real  [OgreLight.h:303, inline]
int LightBinding::getPowerScale(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getPowerScale();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getPowerScale: %s", error.c_str());
}

// Ogre::Light::getMovableType() const -> const Ogre::String &  [OgreLight.h:309, exported]
int LightBinding::getMovableType(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getMovableType();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getMovableType: %s", error.c_str());
}

// Ogre::Light::getDerivedDirection() const -> Ogre::Vector3  [OgreLight.h:312, exported]
int LightBinding::getDerivedDirection(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getDerivedDirection();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getDerivedDirection: %s", error.c_str());
}

// Ogre::Light::getDerivedDirectionUpdated() const -> Ogre::Vector3  [OgreLight.h:313, exported]
int LightBinding::getDerivedDirectionUpdated(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getDerivedDirectionUpdated();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getDerivedDirectionUpdated: %s", error.c_str());
}

// Ogre::Light::getAs4DVector() const -> Ogre::Vector4  [OgreLight.h:330, exported]
int LightBinding::getAs4DVector(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector4 result = self->getAs4DVector();
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getAs4DVector: %s", error.c_str());
}

// Ogre::Light::setShadowFarDistance(Ogre::Real distance) -> void  [OgreLight.h:357, exported]
int LightBinding::setShadowFarDistance(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real distance = (Ogre::Real)luaL_checknumber(L, 2);
        self->setShadowFarDistance(distance);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setShadowFarDistance: %s", error.c_str());
}

// Ogre::Light::resetShadowFarDistance() -> void  [OgreLight.h:360, exported]
int LightBinding::resetShadowFarDistance(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->resetShadowFarDistance();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::resetShadowFarDistance: %s", error.c_str());
}

// Ogre::Light::getShadowFarDistance() const -> Ogre::Real  [OgreLight.h:364, exported]
int LightBinding::getShadowFarDistance(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getShadowFarDistance();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getShadowFarDistance: %s", error.c_str());
}

// Ogre::Light::getShadowFarDistanceSquared() const -> Ogre::Real  [OgreLight.h:365, exported]
int LightBinding::getShadowFarDistanceSquared(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getShadowFarDistanceSquared();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getShadowFarDistanceSquared: %s", error.c_str());
}

// Ogre::Light::setShadowNearClipDistance(Ogre::Real nearClip) -> void  [OgreLight.h:372, inline]
int LightBinding::setShadowNearClipDistance(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real nearClip = (Ogre::Real)luaL_checknumber(L, 2);
        self->setShadowNearClipDistance(nearClip);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setShadowNearClipDistance: %s", error.c_str());
}

// Ogre::Light::getShadowNearClipDistance() const -> Ogre::Real  [OgreLight.h:380, inline]
int LightBinding::getShadowNearClipDistance(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getShadowNearClipDistance();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getShadowNearClipDistance: %s", error.c_str());
}

// Ogre::Light::setShadowFarClipDistance(Ogre::Real farClip) -> void  [OgreLight.h:396, inline]
int LightBinding::setShadowFarClipDistance(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real farClip = (Ogre::Real)luaL_checknumber(L, 2);
        self->setShadowFarClipDistance(farClip);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setShadowFarClipDistance: %s", error.c_str());
}

// Ogre::Light::getShadowFarClipDistance() const -> Ogre::Real  [OgreLight.h:404, inline]
int LightBinding::getShadowFarClipDistance(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getShadowFarClipDistance();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getShadowFarClipDistance: %s", error.c_str());
}

// Ogre::Light::setCustomParameter(Ogre::uint16 index, const Ogre::Vector4 & value) -> void  [OgreLight.h:428, exported]
int LightBinding::setCustomParameter(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint16 index = (Ogre::uint16)luaL_checkinteger(L, 2);
        Ogre::Vector4 value;
        checkVector4(L, 3, value);
        self->setCustomParameter(index, value);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::setCustomParameter: %s", error.c_str());
}

// Ogre::Light::getCustomParameter(Ogre::uint16 index) const -> const Ogre::Vector4 &  [OgreLight.h:434, exported]
int LightBinding::getCustomParameter(lua_State* L)
{
    Ogre::Light* self = LightBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint16 index = (Ogre::uint16)luaL_checkinteger(L, 2);
        const Ogre::Vector4& result = self->getCustomParameter(index);
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Light::getCustomParameter: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 76: void _calcTempSquareDist(...) - internal API (underscore prefix)
  line 306: void _updateRenderQueue(...) - internal API (underscore prefix)
  line 333: Ogre::uint32 getTypeFlags(...) - not exported from OgreMain_x64
  line 336: Ogre::AnimableValuePtr createAnimableValue(...) - unsupported return type (Ogre::AnimableValuePtr)
  line 339: void visitRenderables(...) - returns unbound Ogre type Ogre::Renderable::Visitor (tier 3)
  line 385: Ogre::Real _deriveShadowNearClipDistance(...) - internal API (underscore prefix)
  line 409: Ogre::Real _deriveShadowFarClipDistance(...) - internal API (underscore prefix)
  line 461: void _updateCustomGpuParameter(...) - internal API (underscore prefix)
  line 470: bool isInLightRange(...) - not exported from OgreMain_x64
  line 477: bool isInLightRange(...) - not exported from OgreMain_x64
*/

// Registration

int LightBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Light", (void*)getInstance(L, 1));
}

void LightBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", LightBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setType", LightBinding::setType },
        { "getType", LightBinding::getType },
        { "setSpotAabb", LightBinding::setSpotAabb },
        { "setDiffuseColour", LightBinding::setDiffuseColour },
        { "getDiffuseColour", LightBinding::getDiffuseColour },
        { "setSpecularColour", LightBinding::setSpecularColour },
        { "getSpecularColour", LightBinding::getSpecularColour },
        { "setAttenuationBasedOnRadius", LightBinding::setAttenuationBasedOnRadius },
        { "setAttenuation", LightBinding::setAttenuation },
        { "getAttenuationRange", LightBinding::getAttenuationRange },
        { "getAttenuationConstant", LightBinding::getAttenuationConstant },
        { "getAttenuationLinear", LightBinding::getAttenuationLinear },
        { "getAttenuationQuadric", LightBinding::getAttenuationQuadric },
        { "setDirection", LightBinding::setDirection },
        { "getDirection", LightBinding::getDirection },
        { "setSpotlightRange", LightBinding::setSpotlightRange },
        { "getSpotlightInnerAngle", LightBinding::getSpotlightInnerAngle },
        { "getSpotlightOuterAngle", LightBinding::getSpotlightOuterAngle },
        { "getSpotlightFalloff", LightBinding::getSpotlightFalloff },
        { "setSpotlightInnerAngle", LightBinding::setSpotlightInnerAngle },
        { "setSpotlightOuterAngle", LightBinding::setSpotlightOuterAngle },
        { "setSpotlightFalloff", LightBinding::setSpotlightFalloff },
        { "setSpotlightNearClipDistance", LightBinding::setSpotlightNearClipDistance },
        { "getSpotlightNearClipDistance", LightBinding::getSpotlightNearClipDistance },
        { "setPowerScale", LightBinding::setPowerScale },
        { "getPowerScale", LightBinding::getPowerScale },
        { "getMovableType", LightBinding::getMovableType },
        { "getDerivedDirection", LightBinding::getDerivedDirection },
        { "getDerivedDirectionUpdated", LightBinding::getDerivedDirectionUpdated },
        { "getAs4DVector", LightBinding::getAs4DVector },
        { "setShadowFarDistance", LightBinding::setShadowFarDistance },
        { "resetShadowFarDistance", LightBinding::resetShadowFarDistance },
        { "getShadowFarDistance", LightBinding::getShadowFarDistance },
        { "getShadowFarDistanceSquared", LightBinding::getShadowFarDistanceSquared },
        { "setShadowNearClipDistance", LightBinding::setShadowNearClipDistance },
        { "getShadowNearClipDistance", LightBinding::getShadowNearClipDistance },
        { "setShadowFarClipDistance", LightBinding::setShadowFarClipDistance },
        { "getShadowFarClipDistance", LightBinding::getShadowFarClipDistance },
        { "setCustomParameter", LightBinding::setCustomParameter },
        { "getCustomParameter", LightBinding::getCustomParameter },
        { 0, 0 }
    };

    registerClass(
        L,
        LightBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, LightBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "tempSquareDist", Light_get_tempSquareDist);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "tempSquareDist", Light_set_tempSquareDist);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.Light -> Ogre.MovableObject) is wired in Register.cpp
    // setMetatableParent(L, LightBinding::getMetatableName(), MovableObjectBinding::getMetatableName());
    lua_pop(L, 1);
}

} // namespace KenshiLua
