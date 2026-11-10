// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class SubEntity
// Source: ogre/OgreSubEntity.h class Ogre::SubEntity
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSubEntity.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/SubEntityBinding.h"
#include "Bindings/Ogre/CameraBinding.h"
#include "Bindings/Ogre/EntityBinding.h"
#include "Bindings/Ogre/MaterialPtrBinding.h"
#include "Bindings/Ogre/RenderSystemBinding.h"
#include "Bindings/Ogre/SceneManagerBinding.h"
#include "Bindings/Ogre/SubMeshBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::SubEntity* SubEntityBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::SubEntity>(L, idx, SubEntityBinding::getMetatableName());
}

// Methods

// Ogre::SubEntity::getMaterialName() const -> const Ogre::String &  [OgreSubEntity.h:118, exported]
int SubEntityBinding::getMaterialName(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SubEntity::getMaterialName: %s", error.c_str());
}

// Ogre::SubEntity::setMaterialName(const Ogre::String & name, const Ogre::String & groupName = ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME) -> void  [OgreSubEntity.h:126, exported]
int SubEntityBinding::setMaterialName(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SubEntity::setMaterialName: %s", error.c_str());
}

// Ogre::SubEntity::setMaterial(const Ogre::MaterialPtr & material) -> void  [OgreSubEntity.h:134, exported]
int SubEntityBinding::setMaterial(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Material> material = *checkObject<Ogre::SharedPtr<Ogre::Material> >(L, 2, MaterialPtrBinding::getMetatableName());
        self->setMaterial(material);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubEntity::setMaterial: %s", error.c_str());
}

// Ogre::SubEntity::getSubMesh() const -> Ogre::SubMesh *  [OgreSubEntity.h:138, exported]
int SubEntityBinding::getSubMesh(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SubMesh* result = self->getSubMesh();
        pushObject<Ogre::SubMesh>(L, result, SubMeshBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubEntity::getSubMesh: %s", error.c_str());
}

// Ogre::SubEntity::getParent() const -> Ogre::Entity *  [OgreSubEntity.h:141, inline]
int SubEntityBinding::getParent(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Entity* result = self->getParent();
        pushObject<Ogre::Entity>(L, result, EntityBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubEntity::getParent: %s", error.c_str());
}

// Ogre::SubEntity::getMaterial() const -> const Ogre::MaterialPtr &  [OgreSubEntity.h:145, exported]
int SubEntityBinding::getMaterial(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SubEntity::getMaterial: %s", error.c_str());
}

// Ogre::SubEntity::setIndexDataStartIndex(size_t start_index) -> void  [OgreSubEntity.h:159, exported]
int SubEntityBinding::setIndexDataStartIndex(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t start_index = (size_t)luaL_checkinteger(L, 2);
        self->setIndexDataStartIndex(start_index);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubEntity::setIndexDataStartIndex: %s", error.c_str());
}

// Ogre::SubEntity::getIndexDataStartIndex() const -> size_t  [OgreSubEntity.h:164, exported]
int SubEntityBinding::getIndexDataStartIndex(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getIndexDataStartIndex();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubEntity::getIndexDataStartIndex: %s", error.c_str());
}

// Ogre::SubEntity::setIndexDataEndIndex(size_t end_index) -> void  [OgreSubEntity.h:170, exported]
int SubEntityBinding::setIndexDataEndIndex(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t end_index = (size_t)luaL_checkinteger(L, 2);
        self->setIndexDataEndIndex(end_index);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubEntity::setIndexDataEndIndex: %s", error.c_str());
}

// Ogre::SubEntity::getIndexDataEndIndex() const -> size_t  [OgreSubEntity.h:174, exported]
int SubEntityBinding::getIndexDataEndIndex(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getIndexDataEndIndex();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubEntity::getIndexDataEndIndex: %s", error.c_str());
}

// Ogre::SubEntity::resetIndexDataStartEndIndex() -> void  [OgreSubEntity.h:178, exported]
int SubEntityBinding::resetIndexDataStartEndIndex(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->resetIndexDataStartEndIndex();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubEntity::resetIndexDataStartEndIndex: %s", error.c_str());
}

// Ogre::SubEntity::getNumWorldTransforms() const -> unsigned short  [OgreSubEntity.h:185, exported]
int SubEntityBinding::getNumWorldTransforms(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SubEntity::getNumWorldTransforms: %s", error.c_str());
}

// Ogre::SubEntity::getSquaredViewDepth(const Ogre::Camera * cam) const -> Ogre::Real  [OgreSubEntity.h:187, exported]
int SubEntityBinding::getSquaredViewDepth(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Camera* cam = checkObject<Ogre::Camera>(L, 2, CameraBinding::getMetatableName());
        Ogre::Real result = self->getSquaredViewDepth(cam);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubEntity::getSquaredViewDepth: %s", error.c_str());
}

// Ogre::SubEntity::getCastsShadows() const -> bool  [OgreSubEntity.h:191, exported]
int SubEntityBinding::getCastsShadows(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SubEntity::getCastsShadows: %s", error.c_str());
}

// Ogre::Renderable::preRender(Ogre::SceneManager * sm, Ogre::RenderSystem * rsys) -> bool  [OgreRenderable.h:124, inline]
int SubEntityBinding::preRender(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
int SubEntityBinding::postRender(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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

// Ogre::Renderable::setUseIdentityProjection(bool useIdentityProjection) -> void  [OgreRenderable.h:165, inline]
int SubEntityBinding::setUseIdentityProjection(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
int SubEntityBinding::getUseIdentityProjection(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
int SubEntityBinding::setUseIdentityView(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
int SubEntityBinding::getUseIdentityView(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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

// Ogre::Renderable::setCustomParameter(size_t index, const Ogre::Vector4 & value) -> void  [OgreRenderable.h:242, inline]
int SubEntityBinding::setCustomParameter(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
int SubEntityBinding::removeCustomParameter(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
int SubEntityBinding::hasCustomParameter(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
int SubEntityBinding::getCustomParameter(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
int SubEntityBinding::setPolygonModeOverrideable(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
int SubEntityBinding::getPolygonModeOverrideable(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
int SubEntityBinding::getHlmsHash(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
int SubEntityBinding::getHlmsCasterHash(lua_State* L)
{
    Ogre::SubEntity* self = SubEntityBinding::getInstance(L, 1);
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
  line 149: Ogre::Technique * getTechnique(...) - returns unbound Ogre type Ogre::Technique (tier 3)
  line 153: void getRenderOperation(...) - returns unbound Ogre type Ogre::RenderOperation (tier 3)
  line 182: void getWorldTransforms(...) - pointer not confirmed as one value (Ogre::Matrix4 * xform)
  line 189: const Ogre::LightList & getLights(...) - returns unbound Ogre type Ogre::LightList (tier 3)
  line 201: Ogre::VertexData * _getSkelAnimVertexData(...) - internal API (underscore prefix)
  line 210: Ogre::VertexData * _getSoftwareVertexAnimVertexData(...) - internal API (underscore prefix)
  line 211: Ogre::Real getSquaredViewDepth(...) - not exported from OgreMain_x64
  line 215: Ogre::VertexData * _getHardwareVertexAnimVertexData(...) - internal API (underscore prefix)
  line 217: const Ogre::LightList & getLights(...) - not exported from OgreMain_x64
  line 219: Ogre::TempBlendedBufferInfo * _getSkelAnimTempBufferInfo(...) - internal API (underscore prefix)
  line 223: Ogre::TempBlendedBufferInfo * _getVertexAnimTempBufferInfo(...) - internal API (underscore prefix)
  line 224: const Ogre::TempBlendedBufferInfo * _getVertexAnimTempBufferInfo(...) - internal API (underscore prefix)
  line 226: Ogre::VertexData * getVertexDataForBinding(...) - returns unbound Ogre type Ogre::VertexData (tier 3)
  line 230: void _markBuffersUnusedForAnimation(...) - internal API (underscore prefix)
  line 233: void _markBuffersUsedForAnimation(...) - internal API (underscore prefix)
  line 235: bool _getBuffersMarkedForAnimation(...) - internal API (underscore prefix)
  line 239: void _restoreBuffersForUnusedAnimation(...) - internal API (underscore prefix)
  line 242: void _updateCustomGpuParameter(...) - internal API (underscore prefix)
  line 308: void _updateCustomGpuParameter(...) - internal API (underscore prefix)
  line 345: void setUserAny(...) - deprecated
  line 350: const Ogre::Any & getUserAny(...) - deprecated
  line 356: Ogre::UserObjectBindings & getUserObjectBindings(...) - returns unbound Ogre type Ogre::UserObjectBindings (tier 3)
  line 362: const Ogre::UserObjectBindings & getUserObjectBindings(...) - returns unbound Ogre type Ogre::UserObjectBindings (tier 3)
  line 400: Ogre::Renderable::RenderSystemData * getRenderSystemData(...) - returns unbound Ogre type Ogre::Renderable::RenderSystemData (tier 3)
  line 408: void setRenderSystemData(...) - returns unbound Ogre type Ogre::Renderable::RenderSystemData (tier 3)
  line 416: void setHlms(...) - returns unbound Ogre type Ogre::Hlms (tier 3)
*/

// Registration

int SubEntityBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.SubEntity", (void*)getInstance(L, 1));
}

void SubEntityBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", SubEntityBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getMaterialName", SubEntityBinding::getMaterialName },
        { "setMaterialName", SubEntityBinding::setMaterialName },
        { "setMaterial", SubEntityBinding::setMaterial },
        { "getSubMesh", SubEntityBinding::getSubMesh },
        { "getParent", SubEntityBinding::getParent },
        { "getMaterial", SubEntityBinding::getMaterial },
        { "setIndexDataStartIndex", SubEntityBinding::setIndexDataStartIndex },
        { "getIndexDataStartIndex", SubEntityBinding::getIndexDataStartIndex },
        { "setIndexDataEndIndex", SubEntityBinding::setIndexDataEndIndex },
        { "getIndexDataEndIndex", SubEntityBinding::getIndexDataEndIndex },
        { "resetIndexDataStartEndIndex", SubEntityBinding::resetIndexDataStartEndIndex },
        { "getNumWorldTransforms", SubEntityBinding::getNumWorldTransforms },
        { "getSquaredViewDepth", SubEntityBinding::getSquaredViewDepth },
        { "getCastsShadows", SubEntityBinding::getCastsShadows },
        { "preRender", SubEntityBinding::preRender },
        { "postRender", SubEntityBinding::postRender },
        { "setUseIdentityProjection", SubEntityBinding::setUseIdentityProjection },
        { "getUseIdentityProjection", SubEntityBinding::getUseIdentityProjection },
        { "setUseIdentityView", SubEntityBinding::setUseIdentityView },
        { "getUseIdentityView", SubEntityBinding::getUseIdentityView },
        { "setCustomParameter", SubEntityBinding::setCustomParameter },
        { "removeCustomParameter", SubEntityBinding::removeCustomParameter },
        { "hasCustomParameter", SubEntityBinding::hasCustomParameter },
        { "getCustomParameter", SubEntityBinding::getCustomParameter },
        { "setPolygonModeOverrideable", SubEntityBinding::setPolygonModeOverrideable },
        { "getPolygonModeOverrideable", SubEntityBinding::getPolygonModeOverrideable },
        { "getHlmsHash", SubEntityBinding::getHlmsHash },
        { "getHlmsCasterHash", SubEntityBinding::getHlmsCasterHash },
        { 0, 0 }
    };

    registerClass(
        L,
        SubEntityBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, SubEntityBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
