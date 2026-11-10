// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class ManualObject_ManualObjectSection
// Source: ogre/OgreManualObject.h class Ogre::ManualObject::ManualObjectSection
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreManualObject.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/ManualObject_ManualObjectSectionBinding.h"
#include "Bindings/Ogre/CameraBinding.h"
#include "Bindings/Ogre/MaterialPtrBinding.h"
#include "Bindings/Ogre/RenderSystemBinding.h"
#include "Bindings/Ogre/SceneManagerBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::ManualObject::ManualObjectSection* ManualObject_ManualObjectSectionBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::ManualObject::ManualObjectSection>(L, idx, ManualObject_ManualObjectSectionBinding::getMetatableName());
}

// Methods

// Ogre::ManualObject::ManualObjectSection::getMaterialName() const -> const Ogre::String &  [OgreManualObject.h:403, inline]
int ManualObject_ManualObjectSectionBinding::getMaterialName(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getMaterialName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::ManualObjectSection::getMaterialName: %s", error.c_str());
}

// Ogre::ManualObject::ManualObjectSection::getMaterialGroup() const -> const Ogre::String &  [OgreManualObject.h:405, inline]
int ManualObject_ManualObjectSectionBinding::getMaterialGroup(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getMaterialGroup();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::ManualObjectSection::getMaterialGroup: %s", error.c_str());
}

// Ogre::ManualObject::ManualObjectSection::setMaterialName(const Ogre::String & name, const Ogre::String & groupName = ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME) -> void  [OgreManualObject.h:407, exported]
int ManualObject_ManualObjectSectionBinding::setMaterialName(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        const char* name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            const char* groupName = luaL_checkstring(L, 3);
            self->setMaterialName(name, groupName);
            return 0;
        }
        self->setMaterialName(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::ManualObjectSection::setMaterialName: %s", error.c_str());
}

// Ogre::ManualObject::ManualObjectSection::set32BitIndices(bool n32) -> void  [OgreManualObject.h:409, inline]
int ManualObject_ManualObjectSectionBinding::set32BitIndices(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool n32 = lua_toboolean(L, 2) != 0;
        self->set32BitIndices(n32);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::ManualObjectSection::set32BitIndices: %s", error.c_str());
}

// Ogre::ManualObject::ManualObjectSection::get32BitIndices() const -> bool  [OgreManualObject.h:411, inline]
int ManualObject_ManualObjectSectionBinding::get32BitIndices(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->get32BitIndices();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::ManualObjectSection::get32BitIndices: %s", error.c_str());
}

// Ogre::ManualObject::ManualObjectSection::getMaterial() const -> const Ogre::MaterialPtr &  [OgreManualObject.h:415, exported]
int ManualObject_ManualObjectSectionBinding::getMaterial(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::MaterialPtr& result = self->getMaterial();
        pushValue<Ogre::SharedPtr<Ogre::Material> >(L, result, MaterialPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::ManualObjectSection::getMaterial: %s", error.c_str());
}

// Ogre::ManualObject::ManualObjectSection::getSquaredViewDepth(const Ogre::Camera * arg1) const -> Ogre::Real  [OgreManualObject.h:421, exported]
int ManualObject_ManualObjectSectionBinding::getSquaredViewDepth(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Camera* arg1 = checkObject<Ogre::Camera>(L, 2, CameraBinding::getMetatableName());
        Ogre::Real result = self->getSquaredViewDepth(arg1);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::ManualObjectSection::getSquaredViewDepth: %s", error.c_str());
}

// Ogre::Renderable::preRender(Ogre::SceneManager * sm, Ogre::RenderSystem * rsys) -> bool  [OgreRenderable.h:124, inline]
int ManualObject_ManualObjectSectionBinding::preRender(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneManager* sm = checkObject<Ogre::SceneManager>(L, 2, SceneManagerBinding::getMetatableName());
        Ogre::RenderSystem* rsys = checkObject<Ogre::RenderSystem>(L, 3, RenderSystemBinding::getMetatableName());
        bool result = self->preRender(sm, rsys);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::preRender: %s", error.c_str());
}

// Ogre::Renderable::postRender(Ogre::SceneManager * sm, Ogre::RenderSystem * rsys) -> void  [OgreRenderable.h:129, inline]
int ManualObject_ManualObjectSectionBinding::postRender(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneManager* sm = checkObject<Ogre::SceneManager>(L, 2, SceneManagerBinding::getMetatableName());
        Ogre::RenderSystem* rsys = checkObject<Ogre::RenderSystem>(L, 3, RenderSystemBinding::getMetatableName());
        self->postRender(sm, rsys);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::postRender: %s", error.c_str());
}

// Ogre::Renderable::getNumWorldTransforms() const -> unsigned short  [OgreRenderable.h:154, inline]
int ManualObject_ManualObjectSectionBinding::getNumWorldTransforms(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short result = self->getNumWorldTransforms();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getNumWorldTransforms: %s", error.c_str());
}

// Ogre::Renderable::setUseIdentityProjection(bool useIdentityProjection) -> void  [OgreRenderable.h:165, inline]
int ManualObject_ManualObjectSectionBinding::setUseIdentityProjection(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool useIdentityProjection = lua_toboolean(L, 2) != 0;
        self->setUseIdentityProjection(useIdentityProjection);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::setUseIdentityProjection: %s", error.c_str());
}

// Ogre::Renderable::getUseIdentityProjection() const -> bool  [OgreRenderable.h:179, inline]
int ManualObject_ManualObjectSectionBinding::getUseIdentityProjection(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getUseIdentityProjection();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getUseIdentityProjection: %s", error.c_str());
}

// Ogre::Renderable::setUseIdentityView(bool useIdentityView) -> void  [OgreRenderable.h:190, inline]
int ManualObject_ManualObjectSectionBinding::setUseIdentityView(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool useIdentityView = lua_toboolean(L, 2) != 0;
        self->setUseIdentityView(useIdentityView);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::setUseIdentityView: %s", error.c_str());
}

// Ogre::Renderable::getUseIdentityView() const -> bool  [OgreRenderable.h:204, inline]
int ManualObject_ManualObjectSectionBinding::getUseIdentityView(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getUseIdentityView();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getUseIdentityView: %s", error.c_str());
}

// Ogre::Renderable::getCastsShadows() const -> bool  [OgreRenderable.h:225, inline]
int ManualObject_ManualObjectSectionBinding::getCastsShadows(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getCastsShadows();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getCastsShadows: %s", error.c_str());
}

// Ogre::Renderable::setCustomParameter(size_t index, const Ogre::Vector4 & value) -> void  [OgreRenderable.h:242, inline]
int ManualObject_ManualObjectSectionBinding::setCustomParameter(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t index = (size_t)luaL_checkinteger(L, 2);
        Ogre::Vector4 value;
        checkVector4(L, 3, value);
        self->setCustomParameter(index, value);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::setCustomParameter: %s", error.c_str());
}

// Ogre::Renderable::removeCustomParameter(size_t index) -> void  [OgreRenderable.h:251, inline]
int ManualObject_ManualObjectSectionBinding::removeCustomParameter(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t index = (size_t)luaL_checkinteger(L, 2);
        self->removeCustomParameter(index);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::removeCustomParameter: %s", error.c_str());
}

// Ogre::Renderable::hasCustomParameter(size_t index) const -> bool  [OgreRenderable.h:260, inline]
int ManualObject_ManualObjectSectionBinding::hasCustomParameter(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t index = (size_t)luaL_checkinteger(L, 2);
        bool result = self->hasCustomParameter(index);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::hasCustomParameter: %s", error.c_str());
}

// Ogre::Renderable::getCustomParameter(size_t index) const -> const Ogre::Vector4 &  [OgreRenderable.h:269, inline]
int ManualObject_ManualObjectSectionBinding::getCustomParameter(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t index = (size_t)luaL_checkinteger(L, 2);
        const Ogre::Vector4& result = self->getCustomParameter(index);
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getCustomParameter: %s", error.c_str());
}

// Ogre::Renderable::setPolygonModeOverrideable(bool override) -> void  [OgreRenderable.h:325, inline]
int ManualObject_ManualObjectSectionBinding::setPolygonModeOverrideable(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool override = lua_toboolean(L, 2) != 0;
        self->setPolygonModeOverrideable(override);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::setPolygonModeOverrideable: %s", error.c_str());
}

// Ogre::Renderable::getPolygonModeOverrideable() const -> bool  [OgreRenderable.h:333, inline]
int ManualObject_ManualObjectSectionBinding::getPolygonModeOverrideable(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getPolygonModeOverrideable();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getPolygonModeOverrideable: %s", error.c_str());
}

// Ogre::Renderable::getHlmsHash() const -> Ogre::uint32  [OgreRenderable.h:413, inline]
int ManualObject_ManualObjectSectionBinding::getHlmsHash(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getHlmsHash();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getHlmsHash: %s", error.c_str());
}

// Ogre::Renderable::getHlmsCasterHash() const -> Ogre::uint32  [OgreRenderable.h:414, inline]
int ManualObject_ManualObjectSectionBinding::getHlmsCasterHash(lua_State* L)
{
    Ogre::ManualObject::ManualObjectSection* self = ManualObject_ManualObjectSectionBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getHlmsCasterHash();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getHlmsCasterHash: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 89: const Ogre::MaterialPtr & getMaterial(...) - not exported from OgreMain_x64
  line 95: Ogre::Technique * getTechnique(...) - returns unbound Ogre type Ogre::Technique (tier 3)
  line 98: void getRenderOperation(...) - not exported from OgreMain_x64
  line 144: void getWorldTransforms(...) - not exported from OgreMain_x64
  line 211: Ogre::Real getSquaredViewDepth(...) - not exported from OgreMain_x64
  line 217: const Ogre::LightList & getLights(...) - not exported from OgreMain_x64
  line 308: void _updateCustomGpuParameter(...) - internal API (underscore prefix)
  line 345: void setUserAny(...) - deprecated
  line 350: const Ogre::Any & getUserAny(...) - deprecated
  line 356: Ogre::UserObjectBindings & getUserObjectBindings(...) - returns unbound Ogre type Ogre::UserObjectBindings (tier 3)
  line 362: const Ogre::UserObjectBindings & getUserObjectBindings(...) - returns unbound Ogre type Ogre::UserObjectBindings (tier 3)
  line 400: Ogre::Renderable::RenderSystemData * getRenderSystemData(...) - returns unbound Ogre type Ogre::Renderable::RenderSystemData (tier 3)
  line 401: Ogre::RenderOperation * getRenderOperation(...) - returns unbound Ogre type Ogre::RenderOperation (tier 3)
  line 408: void setRenderSystemData(...) - returns unbound Ogre type Ogre::Renderable::RenderSystemData (tier 3)
  line 416: void setHlms(...) - returns unbound Ogre type Ogre::Hlms (tier 3)
  line 417: void getRenderOperation(...) - returns unbound Ogre type Ogre::RenderOperation (tier 3)
  line 419: void getWorldTransforms(...) - pointer not confirmed as one value (Ogre::Matrix4 * xform)
  line 423: const Ogre::LightList & getLights(...) - returns unbound Ogre type Ogre::LightList (tier 3)
*/

// Registration

int ManualObject_ManualObjectSectionBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.ManualObject_ManualObjectSection", (void*)getInstance(L, 1));
}

void ManualObject_ManualObjectSectionBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ManualObject_ManualObjectSectionBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getMaterialName", ManualObject_ManualObjectSectionBinding::getMaterialName },
        { "getMaterialGroup", ManualObject_ManualObjectSectionBinding::getMaterialGroup },
        { "setMaterialName", ManualObject_ManualObjectSectionBinding::setMaterialName },
        { "set32BitIndices", ManualObject_ManualObjectSectionBinding::set32BitIndices },
        { "get32BitIndices", ManualObject_ManualObjectSectionBinding::get32BitIndices },
        { "getMaterial", ManualObject_ManualObjectSectionBinding::getMaterial },
        { "getSquaredViewDepth", ManualObject_ManualObjectSectionBinding::getSquaredViewDepth },
        { "preRender", ManualObject_ManualObjectSectionBinding::preRender },
        { "postRender", ManualObject_ManualObjectSectionBinding::postRender },
        { "getNumWorldTransforms", ManualObject_ManualObjectSectionBinding::getNumWorldTransforms },
        { "setUseIdentityProjection", ManualObject_ManualObjectSectionBinding::setUseIdentityProjection },
        { "getUseIdentityProjection", ManualObject_ManualObjectSectionBinding::getUseIdentityProjection },
        { "setUseIdentityView", ManualObject_ManualObjectSectionBinding::setUseIdentityView },
        { "getUseIdentityView", ManualObject_ManualObjectSectionBinding::getUseIdentityView },
        { "getCastsShadows", ManualObject_ManualObjectSectionBinding::getCastsShadows },
        { "setCustomParameter", ManualObject_ManualObjectSectionBinding::setCustomParameter },
        { "removeCustomParameter", ManualObject_ManualObjectSectionBinding::removeCustomParameter },
        { "hasCustomParameter", ManualObject_ManualObjectSectionBinding::hasCustomParameter },
        { "getCustomParameter", ManualObject_ManualObjectSectionBinding::getCustomParameter },
        { "setPolygonModeOverrideable", ManualObject_ManualObjectSectionBinding::setPolygonModeOverrideable },
        { "getPolygonModeOverrideable", ManualObject_ManualObjectSectionBinding::getPolygonModeOverrideable },
        { "getHlmsHash", ManualObject_ManualObjectSectionBinding::getHlmsHash },
        { "getHlmsCasterHash", ManualObject_ManualObjectSectionBinding::getHlmsCasterHash },
        { 0, 0 }
    };

    registerClass(
        L,
        ManualObject_ManualObjectSectionBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ManualObject_ManualObjectSectionBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
