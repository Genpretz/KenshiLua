// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Material
// Source: ogre/OgreMaterial.h class Ogre::Material
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMaterial.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/MaterialBinding.h"
#include "Bindings/Ogre/MaterialPtrBinding.h"
#include "Bindings/Ogre/ResourceBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Material* MaterialBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Material>(L, idx, MaterialBinding::getMetatableName());
}

// Methods

// Ogre::Material::isTransparent() const -> bool  [OgreMaterial.h:164, exported]
int MaterialBinding::isTransparent(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isTransparent();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::isTransparent: %s", error.c_str());
}

// Ogre::Material::setReceiveShadows(bool enabled) -> void  [OgreMaterial.h:179, inline]
int MaterialBinding::setReceiveShadows(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        self->setReceiveShadows(enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setReceiveShadows: %s", error.c_str());
}

// Ogre::Material::getReceiveShadows() const -> bool  [OgreMaterial.h:181, inline]
int MaterialBinding::getReceiveShadows(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getReceiveShadows();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::getReceiveShadows: %s", error.c_str());
}

// Ogre::Material::setTransparencyCastsShadows(bool enabled) -> void  [OgreMaterial.h:191, inline]
int MaterialBinding::setTransparencyCastsShadows(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        self->setTransparencyCastsShadows(enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setTransparencyCastsShadows: %s", error.c_str());
}

// Ogre::Material::getTransparencyCastsShadows() const -> bool  [OgreMaterial.h:193, inline]
int MaterialBinding::getTransparencyCastsShadows(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getTransparencyCastsShadows();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::getTransparencyCastsShadows: %s", error.c_str());
}

// Ogre::Material::getNumTechniques() const -> unsigned short  [OgreMaterial.h:217, exported]
int MaterialBinding::getNumTechniques(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short result = self->getNumTechniques();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::getNumTechniques: %s", error.c_str());
}

// Ogre::Material::removeTechnique(unsigned short index) -> void  [OgreMaterial.h:219, exported]
int MaterialBinding::removeTechnique(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short index = (unsigned short)luaL_checkinteger(L, 2);
        self->removeTechnique(index);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::removeTechnique: %s", error.c_str());
}

// Ogre::Material::removeAllTechniques() -> void  [OgreMaterial.h:221, exported]
int MaterialBinding::removeAllTechniques(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeAllTechniques();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::removeAllTechniques: %s", error.c_str());
}

// Ogre::Material::getNumSupportedTechniques() const -> unsigned short  [OgreMaterial.h:236, exported]
int MaterialBinding::getNumSupportedTechniques(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short result = self->getNumSupportedTechniques();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::getNumSupportedTechniques: %s", error.c_str());
}

// Ogre::Material::getUnsupportedTechniquesExplanation() const -> const Ogre::String &  [OgreMaterial.h:238, inline]
int MaterialBinding::getUnsupportedTechniquesExplanation(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getUnsupportedTechniquesExplanation();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::getUnsupportedTechniquesExplanation: %s", error.c_str());
}

// Ogre::Material::getNumLodLevels(const Ogre::String & schemeName) const -> unsigned short  [OgreMaterial.h:251, exported]
static int Material_getNumLodLevels_0(lua_State* L, Ogre::Material* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String schemeName = luaL_checkstring(L, 2);
        unsigned short result = self->getNumLodLevels(schemeName);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::getNumLodLevels: %s", error.c_str());
}

// Ogre::Material::getNumLodLevels(unsigned short schemeIndex) const -> unsigned short  [OgreMaterial.h:245, exported]
static int Material_getNumLodLevels_1(lua_State* L, Ogre::Material* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        unsigned short schemeIndex = (unsigned short)luaL_checkinteger(L, 2);
        unsigned short result = self->getNumLodLevels(schemeIndex);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::getNumLodLevels: %s", error.c_str());
}

// Overloads: getNumLodLevels(string schemeName) and getNumLodLevels(integer schemeIndex).
int MaterialBinding::getNumLodLevels(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Material_getNumLodLevels_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Material_getNumLodLevels_1(L, self, argc);
    return luaL_error(L, "Ogre::Material::getNumLodLevels: no matching overload; expected getNumLodLevels(string schemeName) or getNumLodLevels(integer schemeIndex)");
}

// Ogre::Material::clone(const Ogre::String & newName, bool changeGroup = false, const Ogre::String & newGroup = BLANKSTRING) const -> Ogre::MaterialPtr  [OgreMaterial.h:276, exported]
int MaterialBinding::clone(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String newName = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            bool changeGroup = lua_toboolean(L, 3) != 0;
            if (argc >= 3)
            {
                Ogre::String newGroup = luaL_checkstring(L, 4);
                Ogre::SharedPtr<Ogre::Material> result = self->clone(newName, changeGroup, newGroup);
                pushValue<Ogre::SharedPtr<Ogre::Material> >(L, result, MaterialPtrBinding::getMetatableName());
                return 1;
            }
            Ogre::SharedPtr<Ogre::Material> result = self->clone(newName, changeGroup);
            pushValue<Ogre::SharedPtr<Ogre::Material> >(L, result, MaterialPtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Material> result = self->clone(newName);
        pushValue<Ogre::SharedPtr<Ogre::Material> >(L, result, MaterialPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::clone: %s", error.c_str());
}

// Ogre::Material::copyDetailsTo(Ogre::MaterialPtr & mat) const -> void  [OgreMaterial.h:283, exported]
int MaterialBinding::copyDetailsTo(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Material>* mat = checkObject<Ogre::SharedPtr<Ogre::Material> >(L, 2, MaterialPtrBinding::getMetatableName());
        self->copyDetailsTo(*mat);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::copyDetailsTo: %s", error.c_str());
}

// Ogre::Material::compile(bool autoManageTextureUnits = true) -> void  [OgreMaterial.h:300, exported]
int MaterialBinding::compile(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool autoManageTextureUnits = lua_toboolean(L, 2) != 0;
            self->compile(autoManageTextureUnits);
            return 0;
        }
        self->compile();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::compile: %s", error.c_str());
}

// Ogre::Material::setPointSize(Ogre::Real ps) -> void  [OgreMaterial.h:316, exported]
int MaterialBinding::setPointSize(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real ps = (Ogre::Real)luaL_checknumber(L, 2);
        self->setPointSize(ps);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setPointSize: %s", error.c_str());
}

// Ogre::Material::setAmbient(const Ogre::ColourValue & ambient) -> void  [OgreMaterial.h:338, exported]
static int Material_setAmbient_0(lua_State* L, Ogre::Material* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ColourValue ambient;
        checkColourValue(L, 2, ambient);
        self->setAmbient(ambient);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setAmbient: %s", error.c_str());
}

// Ogre::Material::setAmbient(Ogre::Real red, Ogre::Real green, Ogre::Real blue) -> void  [OgreMaterial.h:327, exported]
static int Material_setAmbient_1(lua_State* L, Ogre::Material* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real red = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real green = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real blue = (Ogre::Real)luaL_checknumber(L, 4);
        self->setAmbient(red, green, blue);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setAmbient: %s", error.c_str());
}

// Overloads: setAmbient(ColourValue ambient) and setAmbient(number red, number green, number blue).
int MaterialBinding::setAmbient(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Material_setAmbient_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Material_setAmbient_1(L, self, argc);
    return luaL_error(L, "Ogre::Material::setAmbient: no matching overload; expected setAmbient(ColourValue ambient) or setAmbient(number red, number green, number blue)");
}

// Ogre::Material::setDiffuse(const Ogre::ColourValue & diffuse) -> void  [OgreMaterial.h:360, exported]
static int Material_setDiffuse_0(lua_State* L, Ogre::Material* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ColourValue diffuse;
        checkColourValue(L, 2, diffuse);
        self->setDiffuse(diffuse);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setDiffuse: %s", error.c_str());
}

// Ogre::Material::setDiffuse(Ogre::Real red, Ogre::Real green, Ogre::Real blue, Ogre::Real alpha) -> void  [OgreMaterial.h:349, exported]
static int Material_setDiffuse_1(lua_State* L, Ogre::Material* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real red = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real green = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real blue = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real alpha = (Ogre::Real)luaL_checknumber(L, 5);
        self->setDiffuse(red, green, blue, alpha);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setDiffuse: %s", error.c_str());
}

// Overloads: setDiffuse(ColourValue diffuse) and setDiffuse(number red, number green, number blue, number alpha).
int MaterialBinding::setDiffuse(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Material_setDiffuse_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Material_setDiffuse_1(L, self, argc);
    return luaL_error(L, "Ogre::Material::setDiffuse: no matching overload; expected setDiffuse(ColourValue diffuse) or setDiffuse(number red, number green, number blue, number alpha)");
}

// Ogre::Material::setSpecular(const Ogre::ColourValue & specular) -> void  [OgreMaterial.h:382, exported]
static int Material_setSpecular_0(lua_State* L, Ogre::Material* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ColourValue specular;
        checkColourValue(L, 2, specular);
        self->setSpecular(specular);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setSpecular: %s", error.c_str());
}

// Ogre::Material::setSpecular(Ogre::Real red, Ogre::Real green, Ogre::Real blue, Ogre::Real alpha) -> void  [OgreMaterial.h:371, exported]
static int Material_setSpecular_1(lua_State* L, Ogre::Material* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real red = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real green = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real blue = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real alpha = (Ogre::Real)luaL_checknumber(L, 5);
        self->setSpecular(red, green, blue, alpha);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setSpecular: %s", error.c_str());
}

// Overloads: setSpecular(ColourValue specular) and setSpecular(number red, number green, number blue, number alpha).
int MaterialBinding::setSpecular(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Material_setSpecular_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Material_setSpecular_1(L, self, argc);
    return luaL_error(L, "Ogre::Material::setSpecular: no matching overload; expected setSpecular(ColourValue specular) or setSpecular(number red, number green, number blue, number alpha)");
}

// Ogre::Material::setShininess(Ogre::Real val) -> void  [OgreMaterial.h:393, exported]
int MaterialBinding::setShininess(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real val = (Ogre::Real)luaL_checknumber(L, 2);
        self->setShininess(val);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setShininess: %s", error.c_str());
}

// Ogre::Material::setSelfIllumination(const Ogre::ColourValue & selfIllum) -> void  [OgreMaterial.h:415, exported]
static int Material_setSelfIllumination_0(lua_State* L, Ogre::Material* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ColourValue selfIllum;
        checkColourValue(L, 2, selfIllum);
        self->setSelfIllumination(selfIllum);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setSelfIllumination: %s", error.c_str());
}

// Ogre::Material::setSelfIllumination(Ogre::Real red, Ogre::Real green, Ogre::Real blue) -> void  [OgreMaterial.h:404, exported]
static int Material_setSelfIllumination_1(lua_State* L, Ogre::Material* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real red = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real green = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real blue = (Ogre::Real)luaL_checknumber(L, 4);
        self->setSelfIllumination(red, green, blue);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setSelfIllumination: %s", error.c_str());
}

// Overloads: setSelfIllumination(ColourValue selfIllum) and setSelfIllumination(number red, number green, number blue).
int MaterialBinding::setSelfIllumination(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Material_setSelfIllumination_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Material_setSelfIllumination_1(L, self, argc);
    return luaL_error(L, "Ogre::Material::setSelfIllumination: no matching overload; expected setSelfIllumination(ColourValue selfIllum) or setSelfIllumination(number red, number green, number blue)");
}

// Ogre::Material::setDepthCheckEnabled(bool enabled) -> void  [OgreMaterial.h:426, exported]
int MaterialBinding::setDepthCheckEnabled(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        self->setDepthCheckEnabled(enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setDepthCheckEnabled: %s", error.c_str());
}

// Ogre::Material::setDepthWriteEnabled(bool enabled) -> void  [OgreMaterial.h:437, exported]
int MaterialBinding::setDepthWriteEnabled(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        self->setDepthWriteEnabled(enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setDepthWriteEnabled: %s", error.c_str());
}

// Ogre::Material::setDepthFunction(Ogre::CompareFunction func) -> void  [OgreMaterial.h:448, exported]
int MaterialBinding::setDepthFunction(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::CompareFunction func = (Ogre::CompareFunction)luaL_checkinteger(L, 2);
        self->setDepthFunction(func);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setDepthFunction: %s", error.c_str());
}

// Ogre::Material::setCullingMode(Ogre::CullingMode mode) -> void  [OgreMaterial.h:470, exported]
int MaterialBinding::setCullingMode(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::CullingMode mode = (Ogre::CullingMode)luaL_checkinteger(L, 2);
        self->setCullingMode(mode);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setCullingMode: %s", error.c_str());
}

// Ogre::Material::setManualCullingMode(Ogre::ManualCullingMode mode) -> void  [OgreMaterial.h:481, exported]
int MaterialBinding::setManualCullingMode(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ManualCullingMode mode = (Ogre::ManualCullingMode)luaL_checkinteger(L, 2);
        self->setManualCullingMode(mode);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setManualCullingMode: %s", error.c_str());
}

// Ogre::Material::setLightingEnabled(bool enabled) -> void  [OgreMaterial.h:492, exported]
int MaterialBinding::setLightingEnabled(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        self->setLightingEnabled(enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setLightingEnabled: %s", error.c_str());
}

// Ogre::Material::setShadingMode(Ogre::ShadeOptions mode) -> void  [OgreMaterial.h:503, exported]
int MaterialBinding::setShadingMode(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ShadeOptions mode = (Ogre::ShadeOptions)luaL_checkinteger(L, 2);
        self->setShadingMode(mode);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setShadingMode: %s", error.c_str());
}

// Ogre::Material::setFog(bool overrideScene, Ogre::FogMode mode = FOG_NONE, const Ogre::ColourValue & colour = ColourValue::White, Ogre::Real expDensity = 0.001, Ogre::Real linearStart = 0.0, Ogre::Real linearEnd = 1.0) -> void  [OgreMaterial.h:514, exported]
int MaterialBinding::setFog(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        bool overrideScene = lua_toboolean(L, 2) != 0;
        if (argc >= 2)
        {
            Ogre::FogMode mode = (Ogre::FogMode)luaL_checkinteger(L, 3);
            if (argc >= 3)
            {
                Ogre::ColourValue colour;
                checkColourValue(L, 4, colour);
                if (argc >= 4)
                {
                    Ogre::Real expDensity = (Ogre::Real)luaL_checknumber(L, 5);
                    if (argc >= 5)
                    {
                        Ogre::Real linearStart = (Ogre::Real)luaL_checknumber(L, 6);
                        if (argc >= 6)
                        {
                            Ogre::Real linearEnd = (Ogre::Real)luaL_checknumber(L, 7);
                            self->setFog(overrideScene, mode, colour, expDensity, linearStart, linearEnd);
                            return 0;
                        }
                        self->setFog(overrideScene, mode, colour, expDensity, linearStart);
                        return 0;
                    }
                    self->setFog(overrideScene, mode, colour, expDensity);
                    return 0;
                }
                self->setFog(overrideScene, mode, colour);
                return 0;
            }
            self->setFog(overrideScene, mode);
            return 0;
        }
        self->setFog(overrideScene);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setFog: %s", error.c_str());
}

// Ogre::Material::setDepthBias(float constantBias, float slopeScaleBias) -> void  [OgreMaterial.h:529, exported]
int MaterialBinding::setDepthBias(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float constantBias = (float)luaL_checknumber(L, 2);
        float slopeScaleBias = (float)luaL_checknumber(L, 3);
        self->setDepthBias(constantBias, slopeScaleBias);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setDepthBias: %s", error.c_str());
}

// Ogre::Material::setTextureFiltering(Ogre::TextureFilterOptions filterType) -> void  [OgreMaterial.h:539, exported]
int MaterialBinding::setTextureFiltering(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::TextureFilterOptions filterType = (Ogre::TextureFilterOptions)luaL_checkinteger(L, 2);
        self->setTextureFiltering(filterType);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setTextureFiltering: %s", error.c_str());
}

// Ogre::Material::setTextureAnisotropy(int maxAniso) -> void  [OgreMaterial.h:548, exported]
int MaterialBinding::setTextureAnisotropy(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int maxAniso = (int)luaL_checkinteger(L, 2);
        self->setTextureAnisotropy(maxAniso);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setTextureAnisotropy: %s", error.c_str());
}

// Ogre::Material::setSceneBlending(const Ogre::SceneBlendType sbt) -> void  [OgreMaterial.h:559, exported]
static int Material_setSceneBlending_0(lua_State* L, Ogre::Material* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SceneBlendType sbt = (Ogre::SceneBlendType)luaL_checkinteger(L, 2);
        self->setSceneBlending(sbt);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setSceneBlending: %s", error.c_str());
}

// Ogre::Material::setSceneBlending(const Ogre::SceneBlendFactor sourceFactor, const Ogre::SceneBlendFactor destFactor) -> void  [OgreMaterial.h:581, exported]
static int Material_setSceneBlending_1(lua_State* L, Ogre::Material* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SceneBlendFactor sourceFactor = (Ogre::SceneBlendFactor)luaL_checkinteger(L, 2);
        Ogre::SceneBlendFactor destFactor = (Ogre::SceneBlendFactor)luaL_checkinteger(L, 3);
        self->setSceneBlending(sourceFactor, destFactor);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setSceneBlending: %s", error.c_str());
}

// Overloads: setSceneBlending(SceneBlendType sbt) and setSceneBlending(SceneBlendFactor sourceFactor, SceneBlendFactor destFactor).
int MaterialBinding::setSceneBlending(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Material_setSceneBlending_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Material_setSceneBlending_1(L, self, argc);
    return luaL_error(L, "Ogre::Material::setSceneBlending: no matching overload; expected setSceneBlending(SceneBlendType sbt) or setSceneBlending(SceneBlendFactor sourceFactor, SceneBlendFactor destFactor)");
}

// Ogre::Material::setSeparateSceneBlending(const Ogre::SceneBlendType sbt, const Ogre::SceneBlendType sbta) -> void  [OgreMaterial.h:570, exported]
static int Material_setSeparateSceneBlending_0(lua_State* L, Ogre::Material* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SceneBlendType sbt = (Ogre::SceneBlendType)luaL_checkinteger(L, 2);
        Ogre::SceneBlendType sbta = (Ogre::SceneBlendType)luaL_checkinteger(L, 3);
        self->setSeparateSceneBlending(sbt, sbta);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setSeparateSceneBlending: %s", error.c_str());
}

// Ogre::Material::setSeparateSceneBlending(const Ogre::SceneBlendFactor sourceFactor, const Ogre::SceneBlendFactor destFactor, const Ogre::SceneBlendFactor sourceFactorAlpha, const Ogre::SceneBlendFactor destFactorAlpha) -> void  [OgreMaterial.h:592, exported]
static int Material_setSeparateSceneBlending_1(lua_State* L, Ogre::Material* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SceneBlendFactor sourceFactor = (Ogre::SceneBlendFactor)luaL_checkinteger(L, 2);
        Ogre::SceneBlendFactor destFactor = (Ogre::SceneBlendFactor)luaL_checkinteger(L, 3);
        Ogre::SceneBlendFactor sourceFactorAlpha = (Ogre::SceneBlendFactor)luaL_checkinteger(L, 4);
        Ogre::SceneBlendFactor destFactorAlpha = (Ogre::SceneBlendFactor)luaL_checkinteger(L, 5);
        self->setSeparateSceneBlending(sourceFactor, destFactor, sourceFactorAlpha, destFactorAlpha);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::setSeparateSceneBlending: %s", error.c_str());
}

// Overloads: setSeparateSceneBlending(SceneBlendType sbt, SceneBlendType sbta) and setSeparateSceneBlending(SceneBlendFactor sourceFactor, SceneBlendFactor destFactor, SceneBlendFactor sourceFactorAlpha, SceneBlendFactor destFactorAlpha).
int MaterialBinding::setSeparateSceneBlending(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Material_setSeparateSceneBlending_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Material_setSeparateSceneBlending_1(L, self, argc);
    return luaL_error(L, "Ogre::Material::setSeparateSceneBlending: no matching overload; expected setSeparateSceneBlending(SceneBlendType sbt, SceneBlendType sbta) or setSeparateSceneBlending(SceneBlendFactor sourceFactor, SceneBlendFactor destFactor, SceneBlendFactor sourceFactorAlpha, SceneBlendFactor destFactorAlpha)");
}

// Ogre::Material::touch() -> void  [OgreMaterial.h:635, inline]
int MaterialBinding::touch(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->touch();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::touch: %s", error.c_str());
}

// Ogre::Material::getCompilationRequired() const -> bool  [OgreMaterial.h:659, inline]
int MaterialBinding::getCompilationRequired(lua_State* L)
{
    Ogre::Material* self = MaterialBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getCompilationRequired();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Material::getCompilationRequired: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 159: Ogre::Material & operator_assign(...) - operator
  line 209: Ogre::Technique * createTechnique(...) - returns unbound Ogre type Ogre::Technique (tier 3)
  line 211: Ogre::Technique * getTechnique(...) - returns unbound Ogre type Ogre::Technique (tier 3)
  line 215: Ogre::Technique * getTechnique(...) - returns unbound Ogre type Ogre::Technique (tier 3)
  line 224: Ogre::Material::TechniqueIterator getTechniqueIterator(...) - Ogre iterator type
  line 231: Ogre::Material::TechniqueIterator getSupportedTechniqueIterator(...) - Ogre iterator type
  line 234: Ogre::Technique * getSupportedTechnique(...) - returns unbound Ogre type Ogre::Technique (tier 3)
  line 268: Ogre::Technique * getBestTechnique(...) - returns unbound Ogre type Ogre::Technique (tier 3)
  line 459: void setColourWriteEnabled(...) - not exported from OgreMain_x64
  line 595: void _notifyNeedsRecompile(...) - internal API (underscore prefix)
  line 611: void setLodLevels(...) - returns unbound Ogre type Ogre::Material::LodValueArray (tier 3)
  line 613: const Ogre::Material::LodValueArray * _getLodValues(...) - internal API (underscore prefix)
  line 622: Ogre::Material::LodValueIterator getLodValueIterator(...) - Ogre iterator type
  line 631: Ogre::Material::LodValueIterator getUserLodValueIterator(...) - Ogre iterator type
  line 654: bool applyTextureAliases(...) - unsupported arg type (Ogre::AliasTextureNamePairList)
*/

// Registration

int MaterialBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Material", (void*)getInstance(L, 1));
}

void MaterialBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", MaterialBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "isTransparent", MaterialBinding::isTransparent },
        { "setReceiveShadows", MaterialBinding::setReceiveShadows },
        { "getReceiveShadows", MaterialBinding::getReceiveShadows },
        { "setTransparencyCastsShadows", MaterialBinding::setTransparencyCastsShadows },
        { "getTransparencyCastsShadows", MaterialBinding::getTransparencyCastsShadows },
        { "getNumTechniques", MaterialBinding::getNumTechniques },
        { "removeTechnique", MaterialBinding::removeTechnique },
        { "removeAllTechniques", MaterialBinding::removeAllTechniques },
        { "getNumSupportedTechniques", MaterialBinding::getNumSupportedTechniques },
        { "getUnsupportedTechniquesExplanation", MaterialBinding::getUnsupportedTechniquesExplanation },
        { "getNumLodLevels", MaterialBinding::getNumLodLevels },
        { "clone", MaterialBinding::clone },
        { "copyDetailsTo", MaterialBinding::copyDetailsTo },
        { "compile", MaterialBinding::compile },
        { "setPointSize", MaterialBinding::setPointSize },
        { "setAmbient", MaterialBinding::setAmbient },
        { "setDiffuse", MaterialBinding::setDiffuse },
        { "setSpecular", MaterialBinding::setSpecular },
        { "setShininess", MaterialBinding::setShininess },
        { "setSelfIllumination", MaterialBinding::setSelfIllumination },
        { "setDepthCheckEnabled", MaterialBinding::setDepthCheckEnabled },
        { "setDepthWriteEnabled", MaterialBinding::setDepthWriteEnabled },
        { "setDepthFunction", MaterialBinding::setDepthFunction },
        { "setCullingMode", MaterialBinding::setCullingMode },
        { "setManualCullingMode", MaterialBinding::setManualCullingMode },
        { "setLightingEnabled", MaterialBinding::setLightingEnabled },
        { "setShadingMode", MaterialBinding::setShadingMode },
        { "setFog", MaterialBinding::setFog },
        { "setDepthBias", MaterialBinding::setDepthBias },
        { "setTextureFiltering", MaterialBinding::setTextureFiltering },
        { "setTextureAnisotropy", MaterialBinding::setTextureAnisotropy },
        { "setSceneBlending", MaterialBinding::setSceneBlending },
        { "setSeparateSceneBlending", MaterialBinding::setSeparateSceneBlending },
        { "touch", MaterialBinding::touch },
        { "getCompilationRequired", MaterialBinding::getCompilationRequired },
        { 0, 0 }
    };

    registerClass(
        L,
        MaterialBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, MaterialBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.Material -> Ogre.Resource) is wired in Register.cpp
    // setMetatableParent(L, MaterialBinding::getMetatableName(), ResourceBinding::getMetatableName());
    lua_pop(L, 1);
}

} // namespace KenshiLua
