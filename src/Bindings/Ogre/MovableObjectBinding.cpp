// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class MovableObject
// Source: ogre/OgreMovableObject.h class Ogre::MovableObject
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMovableObject.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/AabbBinding.h"
#include "Bindings/Ogre/CameraBinding.h"
#include "Bindings/Ogre/FrustumBinding.h"
#include "Bindings/Ogre/NodeBinding.h"
#include "Bindings/Ogre/SceneNodeBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::MovableObject* MovableObjectBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::MovableObject>(L, idx, MovableObjectBinding::getMetatableName());
}

// Getters and setters

// Ogre::MovableObject::mGlobalIndex: size_t  [OgreMovableObject.h:147]
static int MovableObject_get_mGlobalIndex(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->mGlobalIndex);
    return 1;
}

static int MovableObject_set_mGlobalIndex(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    size_t value = (size_t)luaL_checkinteger(L, 2);
    self->mGlobalIndex = value;
    return 0;
}

// Ogre::MovableObject::mParentIndex: size_t  [OgreMovableObject.h:149]
static int MovableObject_get_mParentIndex(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->mParentIndex);
    return 1;
}

static int MovableObject_set_mParentIndex(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    size_t value = (size_t)luaL_checkinteger(L, 2);
    self->mParentIndex = value;
    return 0;
}

// Methods

// Ogre::MovableObject::setName(const Ogre::String & name) -> void  [OgreMovableObject.h:170, inline]
int MovableObjectBinding::setName(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->setName(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setName: %s", error.c_str());
}

// Ogre::MovableObject::getName() const -> const Ogre::String &  [OgreMovableObject.h:173, inline]
int MovableObjectBinding::getName(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getName: %s", error.c_str());
}

// Ogre::MovableObject::getMovableType() const -> const Ogre::String &  [OgreMovableObject.h:176, virtual]
int MovableObjectBinding::getMovableType(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::MovableObject::getMovableType: %s", error.c_str());
}

// Ogre::MovableObject::getParentNode() const -> Ogre::Node *  [OgreMovableObject.h:179, inline]
int MovableObjectBinding::getParentNode(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Node* result = self->getParentNode();
        OgreBindings::pushNode(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getParentNode: %s", error.c_str());
}

// Ogre::MovableObject::getParentSceneNode() const -> Ogre::SceneNode *  [OgreMovableObject.h:181, inline]
int MovableObjectBinding::getParentSceneNode(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneNode* result = self->getParentSceneNode();
        pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getParentSceneNode: %s", error.c_str());
}

// Ogre::MovableObject::isAttached() const -> bool  [OgreMovableObject.h:188, inline]
int MovableObjectBinding::isAttached(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isAttached();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::isAttached: %s", error.c_str());
}

// Ogre::MovableObject::detachFromParent() -> void  [OgreMovableObject.h:191, exported]
int MovableObjectBinding::detachFromParent(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->detachFromParent();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::detachFromParent: %s", error.c_str());
}

// Ogre::MovableObject::isStatic() const -> bool  [OgreMovableObject.h:197, exported]
int MovableObjectBinding::isStatic(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isStatic();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::isStatic: %s", error.c_str());
}

// Ogre::MovableObject::setStatic(bool bStatic) -> bool  [OgreMovableObject.h:215, exported]
int MovableObjectBinding::setStatic(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool bStatic = lua_toboolean(L, 2) != 0;
        bool result = self->setStatic(bStatic);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setStatic: %s", error.c_str());
}

// Ogre::MovableObject::instanceBatchCullFrustumThreaded(const Ogre::Frustum * frustum, const Ogre::Camera * lodCamera, Ogre::uint32 combinedVisibilityFlags) -> void  [OgreMovableObject.h:257, inline]
int MovableObjectBinding::instanceBatchCullFrustumThreaded(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Frustum* frustum = checkObject<Ogre::Frustum>(L, 2, FrustumBinding::getMetatableName());
        Ogre::Camera* lodCamera = checkObject<Ogre::Camera>(L, 3, CameraBinding::getMetatableName());
        Ogre::uint32 combinedVisibilityFlags = (Ogre::uint32)luaL_checkinteger(L, 4);
        self->instanceBatchCullFrustumThreaded(frustum, lodCamera, combinedVisibilityFlags);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::instanceBatchCullFrustumThreaded: %s", error.c_str());
}

// Ogre::MovableObject::setVisible(bool visible) -> void  [OgreMovableObject.h:308, inline]
int MovableObjectBinding::setVisible(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool visible = lua_toboolean(L, 2) != 0;
        self->setVisible(visible);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setVisible: %s", error.c_str());
}

// Ogre::MovableObject::getVisible() const -> bool  [OgreMovableObject.h:314, inline]
int MovableObjectBinding::getVisible(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getVisible();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getVisible: %s", error.c_str());
}

// Ogre::MovableObject::isVisible() const -> bool  [OgreMovableObject.h:320, exported]
int MovableObjectBinding::isVisible(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isVisible();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::isVisible: %s", error.c_str());
}

// Ogre::MovableObject::setRenderingDistance(Ogre::Real dist) -> void  [OgreMovableObject.h:328, inline]
int MovableObjectBinding::setRenderingDistance(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real dist = (Ogre::Real)luaL_checknumber(L, 2);
        self->setRenderingDistance(dist);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setRenderingDistance: %s", error.c_str());
}

// Ogre::MovableObject::getRenderingDistance() const -> Ogre::Real  [OgreMovableObject.h:331, inline]
int MovableObjectBinding::getRenderingDistance(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getRenderingDistance();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getRenderingDistance: %s", error.c_str());
}

// Ogre::MovableObject::setRenderingMinPixelSize(Ogre::Real pixelSize) -> void  [OgreMovableObject.h:338, inline]
int MovableObjectBinding::setRenderingMinPixelSize(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real pixelSize = (Ogre::Real)luaL_checknumber(L, 2);
        self->setRenderingMinPixelSize(pixelSize);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setRenderingMinPixelSize: %s", error.c_str());
}

// Ogre::MovableObject::getRenderingMinPixelSize() const -> Ogre::Real  [OgreMovableObject.h:345, inline]
int MovableObjectBinding::getRenderingMinPixelSize(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getRenderingMinPixelSize();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getRenderingMinPixelSize: %s", error.c_str());
}

// Ogre::MovableObject::setRenderQueueGroup(Ogre::uint8 queueID) -> void  [OgreMovableObject.h:371, exported]
int MovableObjectBinding::setRenderQueueGroup(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint8 queueID = (Ogre::uint8)luaL_checkinteger(L, 2);
        self->setRenderQueueGroup(queueID);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setRenderQueueGroup: %s", error.c_str());
}

// Ogre::MovableObject::setRenderQueueGroupAndPriority(Ogre::uint8 queueID, Ogre::ushort priority) -> void  [OgreMovableObject.h:388, exported]
int MovableObjectBinding::setRenderQueueGroupAndPriority(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint8 queueID = (Ogre::uint8)luaL_checkinteger(L, 2);
        Ogre::ushort priority = (Ogre::ushort)luaL_checkinteger(L, 3);
        self->setRenderQueueGroupAndPriority(queueID, priority);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setRenderQueueGroupAndPriority: %s", error.c_str());
}

// Ogre::MovableObject::getRenderQueueGroup() const -> Ogre::uint8  [OgreMovableObject.h:391, exported]
int MovableObjectBinding::getRenderQueueGroup(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint8 result = self->getRenderQueueGroup();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getRenderQueueGroup: %s", error.c_str());
}

// Ogre::MovableObject::getLocalAabb() const -> Ogre::Aabb  [OgreMovableObject.h:403, exported]
int MovableObjectBinding::getLocalAabb(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Aabb result = self->getLocalAabb();
        pushValue<Ogre::Aabb>(L, result, AabbBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getLocalAabb: %s", error.c_str());
}

// Ogre::MovableObject::setLocalAabb(const Ogre::Aabb box) -> void  [OgreMovableObject.h:409, exported]
int MovableObjectBinding::setLocalAabb(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Aabb box = *checkObject<Ogre::Aabb>(L, 2, AabbBinding::getMetatableName());
        self->setLocalAabb(box);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setLocalAabb: %s", error.c_str());
}

// Ogre::MovableObject::getWorldAabb() const -> Ogre::Aabb  [OgreMovableObject.h:417, exported]
int MovableObjectBinding::getWorldAabb(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Aabb result = self->getWorldAabb();
        pushValue<Ogre::Aabb>(L, result, AabbBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getWorldAabb: %s", error.c_str());
}

// Ogre::MovableObject::getWorldAabbUpdated() -> Ogre::Aabb  [OgreMovableObject.h:426, exported]
int MovableObjectBinding::getWorldAabbUpdated(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Aabb result = self->getWorldAabbUpdated();
        pushValue<Ogre::Aabb>(L, result, AabbBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getWorldAabbUpdated: %s", error.c_str());
}

// Ogre::MovableObject::getWorldRadius() const -> float  [OgreMovableObject.h:434, exported]
int MovableObjectBinding::getWorldRadius(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float result = self->getWorldRadius();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getWorldRadius: %s", error.c_str());
}

// Ogre::MovableObject::getWorldRadiusUpdated() -> float  [OgreMovableObject.h:443, exported]
int MovableObjectBinding::getWorldRadiusUpdated(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float result = self->getWorldRadiusUpdated();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getWorldRadiusUpdated: %s", error.c_str());
}

// Ogre::MovableObject::setQueryFlags(Ogre::uint32 flags) -> void  [OgreMovableObject.h:452, inline]
int MovableObjectBinding::setQueryFlags(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 flags = (Ogre::uint32)luaL_checkinteger(L, 2);
        self->setQueryFlags(flags);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setQueryFlags: %s", error.c_str());
}

// Ogre::MovableObject::addQueryFlags(Ogre::uint32 flags) -> void  [OgreMovableObject.h:456, inline]
int MovableObjectBinding::addQueryFlags(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 flags = (Ogre::uint32)luaL_checkinteger(L, 2);
        self->addQueryFlags(flags);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::addQueryFlags: %s", error.c_str());
}

// Ogre::MovableObject::removeQueryFlags(Ogre::uint32 flags) -> void  [OgreMovableObject.h:460, inline]
int MovableObjectBinding::removeQueryFlags(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 flags = (Ogre::uint32)luaL_checkinteger(L, 2);
        self->removeQueryFlags(flags);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::removeQueryFlags: %s", error.c_str());
}

// Ogre::MovableObject::getQueryFlags() const -> Ogre::uint32  [OgreMovableObject.h:463, inline]
int MovableObjectBinding::getQueryFlags(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getQueryFlags();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getQueryFlags: %s", error.c_str());
}

// Ogre::MovableObject::setVisibilityFlags(Ogre::uint32 flags) -> void  [OgreMovableObject.h:481, inline]
int MovableObjectBinding::setVisibilityFlags(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 flags = (Ogre::uint32)luaL_checkinteger(L, 2);
        self->setVisibilityFlags(flags);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setVisibilityFlags: %s", error.c_str());
}

// Ogre::MovableObject::addVisibilityFlags(Ogre::uint32 flags) -> void  [OgreMovableObject.h:485, inline]
int MovableObjectBinding::addVisibilityFlags(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 flags = (Ogre::uint32)luaL_checkinteger(L, 2);
        self->addVisibilityFlags(flags);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::addVisibilityFlags: %s", error.c_str());
}

// Ogre::MovableObject::removeVisibilityFlags(Ogre::uint32 flags) -> void  [OgreMovableObject.h:489, inline]
int MovableObjectBinding::removeVisibilityFlags(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 flags = (Ogre::uint32)luaL_checkinteger(L, 2);
        self->removeVisibilityFlags(flags);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::removeVisibilityFlags: %s", error.c_str());
}

// Ogre::MovableObject::getVisibilityFlags() const -> Ogre::uint32  [OgreMovableObject.h:494, inline]
int MovableObjectBinding::getVisibilityFlags(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getVisibilityFlags();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getVisibilityFlags: %s", error.c_str());
}

// Ogre::MovableObject::getLightMask() const -> Ogre::uint32  [OgreMovableObject.h:526, inline]
int MovableObjectBinding::getLightMask(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getLightMask();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getLightMask: %s", error.c_str());
}

// Ogre::MovableObject::setLightMask(Ogre::uint32 lightMask) -> void  [OgreMovableObject.h:533, inline]
int MovableObjectBinding::setLightMask(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 lightMask = (Ogre::uint32)luaL_checkinteger(L, 2);
        self->setLightMask(lightMask);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setLightMask: %s", error.c_str());
}

// Ogre::MovableObject::setCastShadows(bool enabled) -> void  [OgreMovableObject.h:557, inline]
int MovableObjectBinding::setCastShadows(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        self->setCastShadows(enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setCastShadows: %s", error.c_str());
}

// Ogre::MovableObject::getCastShadows() const -> bool  [OgreMovableObject.h:559, inline]
int MovableObjectBinding::getCastShadows(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getCastShadows();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getCastShadows: %s", error.c_str());
}

// Ogre::MovableObject::getReceivesShadows() -> bool  [OgreMovableObject.h:563, exported]
int MovableObjectBinding::getReceivesShadows(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getReceivesShadows();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getReceivesShadows: %s", error.c_str());
}

// Ogre::MovableObject::setDebugDisplayEnabled(bool enabled) -> void  [OgreMovableObject.h:587, inline]
int MovableObjectBinding::setDebugDisplayEnabled(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        self->setDebugDisplayEnabled(enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setDebugDisplayEnabled: %s", error.c_str());
}

// Ogre::MovableObject::isDebugDisplayEnabled() const -> bool  [OgreMovableObject.h:589, inline]
int MovableObjectBinding::isDebugDisplayEnabled(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isDebugDisplayEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::isDebugDisplayEnabled: %s", error.c_str());
}

// Ogre::IdObject::getId() const -> Ogre::IdType  [OgreId.h:74, inline]
int MovableObjectBinding::getId(lua_State* L)
{
    Ogre::MovableObject* self = MovableObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::IdType result = self->getId();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::IdObject::getId: %s", error.c_str());
}

// Statics and constructors

// Ogre::MovableObject::setDefaultQueryFlags(Ogre::uint32 flags) -> void  [OgreMovableObject.h:467, inline]
int MovableObjectBinding::setDefaultQueryFlags(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::uint32 flags = (Ogre::uint32)luaL_checkinteger(L, 1);
        Ogre::MovableObject::setDefaultQueryFlags(flags);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setDefaultQueryFlags: %s", error.c_str());
}

// Ogre::MovableObject::getDefaultQueryFlags() -> Ogre::uint32  [OgreMovableObject.h:471, inline]
int MovableObjectBinding::getDefaultQueryFlags(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::uint32 result = Ogre::MovableObject::getDefaultQueryFlags();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getDefaultQueryFlags: %s", error.c_str());
}

// Ogre::MovableObject::setDefaultVisibilityFlags(Ogre::uint32 flags) -> void  [OgreMovableObject.h:498, inline]
int MovableObjectBinding::setDefaultVisibilityFlags(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::uint32 flags = (Ogre::uint32)luaL_checkinteger(L, 1);
        Ogre::MovableObject::setDefaultVisibilityFlags(flags);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::setDefaultVisibilityFlags: %s", error.c_str());
}

// Ogre::MovableObject::getDefaultVisibilityFlags() -> Ogre::uint32  [OgreMovableObject.h:502, inline]
int MovableObjectBinding::getDefaultVisibilityFlags(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::uint32 result = Ogre::MovableObject::getDefaultVisibilityFlags();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MovableObject::getDefaultVisibilityFlags: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 76: bool operator_call(...) - operator
  line 81: bool operator_call(...) - operator
  line 165: void _notifyManager(...) - internal API (underscore prefix)
  line 167: Ogre::SceneManager * _getManager(...) - internal API (underscore prefix)
  line 185: void _notifyAttached(...) - internal API (underscore prefix)
  line 194: void _notifyParentNodeMemoryChanged(...) - internal API (underscore prefix)
  line 219: void _notifyStaticDirty(...) - internal API (underscore prefix)
  line 226: void _updateRenderQueue(...) - internal API (underscore prefix)
  line 232: void updateAllBounds(...) - returns unbound Ogre type Ogre::ObjectData (tier 3)
  line 252: void cullFrustum(...) - returns unbound Ogre type Ogre::ObjectData (tier 3)
  line 274: void cullLights(...) - returns unbound Ogre type Ogre::ObjectData (tier 3)
  line 284: void buildLightList(...) - returns unbound Ogre type Ogre::ObjectData (tier 3)
  line 287: void calculateCastersBox(...) - returns unbound Ogre type Ogre::ObjectData (tier 3)
  line 291: const Ogre::StringVector & getAnimableValueNames(...) - unsupported return type (Ogre::StringVector)
  line 316: Ogre::AnimableValuePtr createAnimableValue(...) - unsupported return type (Ogre::AnimableValuePtr)
  line 351: Ogre::UserObjectBindings & getUserObjectBindings(...) - returns unbound Ogre type Ogre::UserObjectBindings (tier 3)
  line 357: const Ogre::UserObjectBindings & getUserObjectBindings(...) - returns unbound Ogre type Ogre::UserObjectBindings (tier 3)
  line 394: Ogre::ObjectData & _getObjectData(...) - internal API (underscore prefix)
  line 397: const Ogre::Matrix4 & _getParentNodeFullTransform(...) - internal API (underscore prefix)
  line 509: void setListener(...) - requires a C++ listener implementation
  line 513: Ogre::MovableObject::Listener * getListener(...) - requires a C++ listener implementation
  line 520: const Ogre::LightList & queryLights(...) - returns unbound Ogre type Ogre::LightList (tier 3)
  line 541: Ogre::LightList * _getLightList(...) - internal API (underscore prefix)
  line 543: const Ogre::FastArray<unsigned char> & getCurrentMaterialLod(...) - returns unbound Ogre type Ogre::FastArray<unsigned char> (tier 3)
  line 576: void visitRenderables(...) - returns unbound Ogre type Ogre::Renderable::Visitor (tier 3)
*/

/*
Skipped properties needing manual binding:
  line 65: c_DefaultLodMesh (const Ogre::FastArray<Ogre::Real>) - returns unbound Ogre type Ogre::FastArray<Ogre::Real> (tier 3)
*/

// Registration

int MovableObjectBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.MovableObject", (void*)getInstance(L, 1));
}

void MovableObjectBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", MovableObjectBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setName", MovableObjectBinding::setName },
        { "getName", MovableObjectBinding::getName },
        { "getMovableType", MovableObjectBinding::getMovableType },
        { "getParentNode", MovableObjectBinding::getParentNode },
        { "getParentSceneNode", MovableObjectBinding::getParentSceneNode },
        { "isAttached", MovableObjectBinding::isAttached },
        { "detachFromParent", MovableObjectBinding::detachFromParent },
        { "isStatic", MovableObjectBinding::isStatic },
        { "setStatic", MovableObjectBinding::setStatic },
        { "instanceBatchCullFrustumThreaded", MovableObjectBinding::instanceBatchCullFrustumThreaded },
        { "setVisible", MovableObjectBinding::setVisible },
        { "getVisible", MovableObjectBinding::getVisible },
        { "isVisible", MovableObjectBinding::isVisible },
        { "setRenderingDistance", MovableObjectBinding::setRenderingDistance },
        { "getRenderingDistance", MovableObjectBinding::getRenderingDistance },
        { "setRenderingMinPixelSize", MovableObjectBinding::setRenderingMinPixelSize },
        { "getRenderingMinPixelSize", MovableObjectBinding::getRenderingMinPixelSize },
        { "setRenderQueueGroup", MovableObjectBinding::setRenderQueueGroup },
        { "setRenderQueueGroupAndPriority", MovableObjectBinding::setRenderQueueGroupAndPriority },
        { "getRenderQueueGroup", MovableObjectBinding::getRenderQueueGroup },
        { "getLocalAabb", MovableObjectBinding::getLocalAabb },
        { "setLocalAabb", MovableObjectBinding::setLocalAabb },
        { "getWorldAabb", MovableObjectBinding::getWorldAabb },
        { "getWorldAabbUpdated", MovableObjectBinding::getWorldAabbUpdated },
        { "getWorldRadius", MovableObjectBinding::getWorldRadius },
        { "getWorldRadiusUpdated", MovableObjectBinding::getWorldRadiusUpdated },
        { "setQueryFlags", MovableObjectBinding::setQueryFlags },
        { "addQueryFlags", MovableObjectBinding::addQueryFlags },
        { "removeQueryFlags", MovableObjectBinding::removeQueryFlags },
        { "getQueryFlags", MovableObjectBinding::getQueryFlags },
        { "setVisibilityFlags", MovableObjectBinding::setVisibilityFlags },
        { "addVisibilityFlags", MovableObjectBinding::addVisibilityFlags },
        { "removeVisibilityFlags", MovableObjectBinding::removeVisibilityFlags },
        { "getVisibilityFlags", MovableObjectBinding::getVisibilityFlags },
        { "getLightMask", MovableObjectBinding::getLightMask },
        { "setLightMask", MovableObjectBinding::setLightMask },
        { "setCastShadows", MovableObjectBinding::setCastShadows },
        { "getCastShadows", MovableObjectBinding::getCastShadows },
        { "getReceivesShadows", MovableObjectBinding::getReceivesShadows },
        { "setDebugDisplayEnabled", MovableObjectBinding::setDebugDisplayEnabled },
        { "isDebugDisplayEnabled", MovableObjectBinding::isDebugDisplayEnabled },
        { "getId", MovableObjectBinding::getId },
        { 0, 0 }
    };

    registerClass(
        L,
        MovableObjectBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, MovableObjectBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "mGlobalIndex", MovableObject_get_mGlobalIndex);
    registerGetter(L, "mParentIndex", MovableObject_get_mParentIndex);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "mGlobalIndex", MovableObject_set_mGlobalIndex);
    registerSetter(L, "mParentIndex", MovableObject_set_mParentIndex);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.MovableObject");
    registerStaticMethod(L, "setDefaultQueryFlags", MovableObjectBinding::setDefaultQueryFlags);
    registerStaticMethod(L, "getDefaultQueryFlags", MovableObjectBinding::getDefaultQueryFlags);
    registerStaticMethod(L, "setDefaultVisibilityFlags", MovableObjectBinding::setDefaultVisibilityFlags);
    registerStaticMethod(L, "getDefaultVisibilityFlags", MovableObjectBinding::getDefaultVisibilityFlags);
    lua_pop(L, 1);
}

} // namespace KenshiLua
