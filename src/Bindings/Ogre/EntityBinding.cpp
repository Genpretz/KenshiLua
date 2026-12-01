// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Entity
// Source: ogre/OgreEntity.h class Ogre::Entity
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreEntity.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/EntityBinding.h"
#include "Bindings/Ogre/AnimationStateSetBinding.h"
#include "Bindings/Ogre/MaterialPtrBinding.h"
#include "Bindings/Ogre/MeshPtrBinding.h"
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/OldSkeletonInstanceBinding.h"
#include "Bindings/Ogre/ResourceBinding.h"
#include "Bindings/Ogre/SubEntityBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Entity* EntityBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Entity>(L, idx, EntityBinding::getMetatableName());
}

// Methods

// Ogre::Entity::getMesh() const -> const Ogre::MeshPtr &  [OgreEntity.h:287, exported]
int EntityBinding::getMesh(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::MeshPtr& result = self->getMesh();
        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::getMesh: %s", error.c_str());
}

// Ogre::Entity::getSubEntity(const Ogre::String & name) -> Ogre::SubEntity *  [OgreEntity.h:298, exported]
static int Entity_getSubEntity_0(lua_State* L, Ogre::Entity* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::SubEntity* result = self->getSubEntity(name);
        pushObject<Ogre::SubEntity>(L, result, SubEntityBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::getSubEntity: %s", error.c_str());
}

// Ogre::Entity::getSubEntity(size_t index) -> Ogre::SubEntity *  [OgreEntity.h:291, exported]
static int Entity_getSubEntity_1(lua_State* L, Ogre::Entity* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        size_t index = (size_t)luaL_checkinteger(L, 2);
        Ogre::SubEntity* result = self->getSubEntity(index);
        pushObject<Ogre::SubEntity>(L, result, SubEntityBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::getSubEntity: %s", error.c_str());
}

// Overloads: getSubEntity(string name) and getSubEntity(integer index).
int EntityBinding::getSubEntity(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Entity_getSubEntity_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Entity_getSubEntity_1(L, self, argc);
    return luaL_error(L, "Ogre::Entity::getSubEntity: no matching overload; expected getSubEntity(string name) or getSubEntity(integer index)");
}

// Ogre::Entity::getNumSubEntities() const -> size_t  [OgreEntity.h:303, exported]
int EntityBinding::getNumSubEntities(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getNumSubEntities();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::getNumSubEntities: %s", error.c_str());
}

// Ogre::Entity::clone() const -> Ogre::Entity *  [OgreEntity.h:314, exported]
int EntityBinding::clone(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Entity* result = self->clone();
        pushObject<Ogre::Entity>(L, result, EntityBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::clone: %s", error.c_str());
}

// Ogre::Entity::setMaterialName(const Ogre::String & name, const Ogre::String & groupName = ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME) -> void  [OgreEntity.h:324, exported]
int EntityBinding::setMaterialName(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::String groupName = luaL_checkstring(L, 3);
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
    return luaL_error(L, "Ogre::Entity::setMaterialName: %s", error.c_str());
}

// Ogre::Entity::setMaterial(const Ogre::MaterialPtr & material) -> void  [OgreEntity.h:335, exported]
int EntityBinding::setMaterial(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Entity::setMaterial: %s", error.c_str());
}

// Ogre::Entity::setRenderQueueGroup(Ogre::uint8 queueID) -> void  [OgreEntity.h:342, exported]
int EntityBinding::setRenderQueueGroup(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Entity::setRenderQueueGroup: %s", error.c_str());
}

// Ogre::Entity::setRenderQueueGroupAndPriority(Ogre::uint8 queueID, Ogre::ushort priority) -> void  [OgreEntity.h:345, exported]
int EntityBinding::setRenderQueueGroupAndPriority(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Entity::setRenderQueueGroupAndPriority: %s", error.c_str());
}

// Ogre::Entity::getMovableType() const -> const Ogre::String &  [OgreEntity.h:352, exported]
int EntityBinding::getMovableType(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Entity::getMovableType: %s", error.c_str());
}

// Ogre::Entity::getAllAnimationStates() const -> Ogre::AnimationStateSet *  [OgreEntity.h:372, exported]
int EntityBinding::getAllAnimationStates(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::AnimationStateSet* result = self->getAllAnimationStates();
        pushObject<Ogre::AnimationStateSet>(L, result, AnimationStateSetBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::getAllAnimationStates: %s", error.c_str());
}

// Ogre::Entity::setDisplaySkeleton(bool display) -> void  [OgreEntity.h:376, exported]
int EntityBinding::setDisplaySkeleton(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool display = lua_toboolean(L, 2) != 0;
        self->setDisplaySkeleton(display);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::setDisplaySkeleton: %s", error.c_str());
}

// Ogre::Entity::getDisplaySkeleton() const -> bool  [OgreEntity.h:380, exported]
int EntityBinding::getDisplaySkeleton(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getDisplaySkeleton();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::getDisplaySkeleton: %s", error.c_str());
}

// Ogre::Entity::getManualLodLevel(size_t index) const -> Ogre::Entity *  [OgreEntity.h:387, exported]
int EntityBinding::getManualLodLevel(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t index = (size_t)luaL_checkinteger(L, 2);
        Ogre::Entity* result = self->getManualLodLevel(index);
        pushObject<Ogre::Entity>(L, result, EntityBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::getManualLodLevel: %s", error.c_str());
}

// Ogre::Entity::getNumManualLodLevels() const -> size_t  [OgreEntity.h:394, exported]
int EntityBinding::getNumManualLodLevels(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getNumManualLodLevels();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::getNumManualLodLevels: %s", error.c_str());
}

// Ogre::Entity::setPolygonModeOverrideable(bool PolygonModeOverrideable) -> void  [OgreEntity.h:399, exported]
int EntityBinding::setPolygonModeOverrideable(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool PolygonModeOverrideable = lua_toboolean(L, 2) != 0;
        self->setPolygonModeOverrideable(PolygonModeOverrideable);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::setPolygonModeOverrideable: %s", error.c_str());
}

// Ogre::Entity::detachObjectFromBone(Ogre::MovableObject * obj) -> void  [OgreEntity.h:437, exported]
int EntityBinding::detachObjectFromBone(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::MovableObject* obj = checkObject<Ogre::MovableObject>(L, 2, MovableObjectBinding::getMetatableName());
        self->detachObjectFromBone(obj);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::detachObjectFromBone: %s", error.c_str());
}

// Ogre::Entity::detachAllObjectsFromBone() -> void  [OgreEntity.h:440, exported]
int EntityBinding::detachAllObjectsFromBone(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->detachAllObjectsFromBone();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::detachAllObjectsFromBone: %s", error.c_str());
}

// Ogre::Entity::hasEdgeList() -> bool  [OgreEntity.h:452, exported]
int EntityBinding::hasEdgeList(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasEdgeList();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::hasEdgeList: %s", error.c_str());
}

// Ogre::Entity::hasSkeleton() const -> bool  [OgreEntity.h:459, inline]
int EntityBinding::hasSkeleton(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasSkeleton();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::hasSkeleton: %s", error.c_str());
}

// Ogre::Entity::getSkeleton() const -> Ogre::OldSkeletonInstance *  [OgreEntity.h:461, inline]
int EntityBinding::getSkeleton(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::OldSkeletonInstance* result = self->getSkeleton();
        pushObject<Ogre::OldSkeletonInstance>(L, result, OldSkeletonInstanceBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::getSkeleton: %s", error.c_str());
}

// Ogre::Entity::isHardwareAnimationEnabled() -> bool  [OgreEntity.h:477, exported]
int EntityBinding::isHardwareAnimationEnabled(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isHardwareAnimationEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::isHardwareAnimationEnabled: %s", error.c_str());
}

// Ogre::Entity::getSoftwareAnimationRequests() const -> int  [OgreEntity.h:488, inline]
int EntityBinding::getSoftwareAnimationRequests(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getSoftwareAnimationRequests();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::getSoftwareAnimationRequests: %s", error.c_str());
}

// Ogre::Entity::getSoftwareAnimationNormalsRequests() const -> int  [OgreEntity.h:500, inline]
int EntityBinding::getSoftwareAnimationNormalsRequests(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getSoftwareAnimationNormalsRequests();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::getSoftwareAnimationNormalsRequests: %s", error.c_str());
}

// Ogre::Entity::addSoftwareAnimationRequest(bool normalsAlso) -> void  [OgreEntity.h:516, exported]
int EntityBinding::addSoftwareAnimationRequest(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool normalsAlso = lua_toboolean(L, 2) != 0;
        self->addSoftwareAnimationRequest(normalsAlso);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::addSoftwareAnimationRequest: %s", error.c_str());
}

// Ogre::Entity::removeSoftwareAnimationRequest(bool normalsAlso) -> void  [OgreEntity.h:525, exported]
int EntityBinding::removeSoftwareAnimationRequest(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool normalsAlso = lua_toboolean(L, 2) != 0;
        self->removeSoftwareAnimationRequest(normalsAlso);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::removeSoftwareAnimationRequest: %s", error.c_str());
}

// Ogre::Entity::shareSkeletonInstanceWith(Ogre::Entity * entity) -> void  [OgreEntity.h:531, exported]
int EntityBinding::shareSkeletonInstanceWith(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Entity* entity = checkObject<Ogre::Entity>(L, 2, EntityBinding::getMetatableName());
        self->shareSkeletonInstanceWith(entity);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::shareSkeletonInstanceWith: %s", error.c_str());
}

// Ogre::Entity::hasVertexAnimation() const -> bool  [OgreEntity.h:535, exported]
int EntityBinding::hasVertexAnimation(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasVertexAnimation();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::hasVertexAnimation: %s", error.c_str());
}

// Ogre::Entity::stopSharingSkeletonInstance() -> void  [OgreEntity.h:540, exported]
int EntityBinding::stopSharingSkeletonInstance(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->stopSharingSkeletonInstance();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::stopSharingSkeletonInstance: %s", error.c_str());
}

// Ogre::Entity::sharesSkeletonInstance() const -> bool  [OgreEntity.h:545, inline]
int EntityBinding::sharesSkeletonInstance(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->sharesSkeletonInstance();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::sharesSkeletonInstance: %s", error.c_str());
}

// Ogre::Entity::refreshAvailableAnimationState() -> void  [OgreEntity.h:562, exported]
int EntityBinding::refreshAvailableAnimationState(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->refreshAvailableAnimationState();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::refreshAvailableAnimationState: %s", error.c_str());
}

// Ogre::Entity::chooseVertexDataForBinding(bool hasVertexAnim) -> Ogre::Entity::VertexDataBindChoice  [OgreEntity.h:630, exported]
int EntityBinding::chooseVertexDataForBinding(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool hasVertexAnim = lua_toboolean(L, 2) != 0;
        Ogre::Entity::VertexDataBindChoice result = self->chooseVertexDataForBinding(hasVertexAnim);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::chooseVertexDataForBinding: %s", error.c_str());
}

// Ogre::Entity::isInitialised() const -> bool  [OgreEntity.h:646, inline]
int EntityBinding::isInitialised(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isInitialised();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::isInitialised: %s", error.c_str());
}

// Ogre::Entity::setSkipAnimationStateUpdate(bool skip) -> void  [OgreEntity.h:670, inline]
int EntityBinding::setSkipAnimationStateUpdate(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool skip = lua_toboolean(L, 2) != 0;
        self->setSkipAnimationStateUpdate(skip);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::setSkipAnimationStateUpdate: %s", error.c_str());
}

// Ogre::Entity::getSkipAnimationStateUpdate() const -> bool  [OgreEntity.h:677, inline]
int EntityBinding::getSkipAnimationStateUpdate(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getSkipAnimationStateUpdate();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::getSkipAnimationStateUpdate: %s", error.c_str());
}

// Ogre::Entity::setAlwaysUpdateMainSkeleton(bool update) -> void  [OgreEntity.h:685, inline]
int EntityBinding::setAlwaysUpdateMainSkeleton(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool update = lua_toboolean(L, 2) != 0;
        self->setAlwaysUpdateMainSkeleton(update);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::setAlwaysUpdateMainSkeleton: %s", error.c_str());
}

// Ogre::Entity::getAlwaysUpdateMainSkeleton() const -> bool  [OgreEntity.h:693, inline]
int EntityBinding::getAlwaysUpdateMainSkeleton(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getAlwaysUpdateMainSkeleton();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::getAlwaysUpdateMainSkeleton: %s", error.c_str());
}

// Ogre::Entity::setUpdateBoundingBoxFromSkeleton(bool update) -> void  [OgreEntity.h:705, exported]
int EntityBinding::setUpdateBoundingBoxFromSkeleton(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool update = lua_toboolean(L, 2) != 0;
        self->setUpdateBoundingBoxFromSkeleton(update);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::setUpdateBoundingBoxFromSkeleton: %s", error.c_str());
}

// Ogre::Entity::getUpdateBoundingBoxFromSkeleton() const -> bool  [OgreEntity.h:711, inline]
int EntityBinding::getUpdateBoundingBoxFromSkeleton(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getUpdateBoundingBoxFromSkeleton();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Entity::getUpdateBoundingBoxFromSkeleton: %s", error.c_str());
}

// Ogre::Resource::Listener::loadingComplete(Ogre::Resource * arg1) -> void  [OgreResource.h:97, inline]
int EntityBinding::loadingComplete(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Resource* arg1 = checkObject<Ogre::Resource>(L, 2, ResourceBinding::getMetatableName());
        self->loadingComplete(arg1);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::Listener::loadingComplete: %s", error.c_str());
}

// Ogre::Resource::Listener::preparingComplete(Ogre::Resource * arg1) -> void  [OgreResource.h:108, inline]
int EntityBinding::preparingComplete(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Resource* arg1 = checkObject<Ogre::Resource>(L, 2, ResourceBinding::getMetatableName());
        self->preparingComplete(arg1);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::Listener::preparingComplete: %s", error.c_str());
}

// Ogre::Resource::Listener::unloadingComplete(Ogre::Resource * arg1) -> void  [OgreResource.h:111, inline]
int EntityBinding::unloadingComplete(lua_State* L)
{
    Ogre::Entity* self = EntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Resource* arg1 = checkObject<Ogre::Resource>(L, 2, ResourceBinding::getMetatableName());
        self->unloadingComplete(arg1);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::Listener::unloadingComplete: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 339: void _notifyCurrentCamera(...) - internal API (underscore prefix)
  line 349: void _updateRenderQueue(...) - internal API (underscore prefix)
  line 360: Ogre::AnimationState * getAnimationState(...) - not exported from OgreMain_x64
  line 362: bool hasAnimationState(...) - not exported from OgreMain_x64
  line 419: TagPoint * attachObjectToBone(...) - returns unbound Ogre type TagPoint (tier 3)
  line 429: Ogre::MovableObject * detachObjectFromBone(...) - not exported from OgreMain_x64
  line 450: Ogre::EdgeData * getEdgeList(...) - returns unbound Ogre type Ogre::EdgeData (tier 3)
  line 455: const Ogre::Matrix4 * _getBoneMatrices(...) - internal API (underscore prefix)
  line 457: unsigned short _getNumBoneMatrices(...) - internal API (underscore prefix)
  line 480: void _notifyAttached(...) - internal API (underscore prefix)
  line 550: const Ogre::Entity::EntitySet * getSkeletonInstanceSharingSet(...) - unsupported return type (Ogre::Entity::EntitySet)
  line 571: void _updateAnimation(...) - internal API (underscore prefix)
  line 578: bool _isAnimated(...) - internal API (underscore prefix)
  line 582: bool _isSkeletonAnimated(...) - internal API (underscore prefix)
  line 593: Ogre::VertexData * _getSkelAnimVertexData(...) - internal API (underscore prefix)
  line 602: Ogre::VertexData * _getSoftwareVertexAnimVertexData(...) - internal API (underscore prefix)
  line 607: Ogre::VertexData * _getHardwareVertexAnimVertexData(...) - internal API (underscore prefix)
  line 611: Ogre::TempBlendedBufferInfo * _getSkelAnimTempBufferInfo(...) - internal API (underscore prefix)
  line 615: Ogre::TempBlendedBufferInfo * _getVertexAnimTempBufferInfo(...) - internal API (underscore prefix)
  line 617: Ogre::uint32 getTypeFlags(...) - not exported from OgreMain_x64
  line 619: Ogre::VertexData * getVertexDataForBinding(...) - returns unbound Ogre type Ogre::VertexData (tier 3)
  line 633: bool _getBuffersMarkedForAnimation(...) - internal API (underscore prefix)
  line 636: void _markBuffersUsedForAnimation(...) - internal API (underscore prefix)
  line 659: void _initialise(...) - internal API (underscore prefix)
  line 661: void _deinitialise(...) - internal API (underscore prefix)
  line 664: void visitRenderables(...) - returns unbound Ogre type Ogre::Renderable::Visitor (tier 3)
*/

// Registration

int EntityBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Entity", (void*)getInstance(L, 1));
}

void EntityBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", EntityBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getMesh", EntityBinding::getMesh },
        { "getSubEntity", EntityBinding::getSubEntity },
        { "getNumSubEntities", EntityBinding::getNumSubEntities },
        { "clone", EntityBinding::clone },
        { "setMaterialName", EntityBinding::setMaterialName },
        { "setMaterial", EntityBinding::setMaterial },
        { "setRenderQueueGroup", EntityBinding::setRenderQueueGroup },
        { "setRenderQueueGroupAndPriority", EntityBinding::setRenderQueueGroupAndPriority },
        { "getMovableType", EntityBinding::getMovableType },
        { "getAllAnimationStates", EntityBinding::getAllAnimationStates },
        { "setDisplaySkeleton", EntityBinding::setDisplaySkeleton },
        { "getDisplaySkeleton", EntityBinding::getDisplaySkeleton },
        { "getManualLodLevel", EntityBinding::getManualLodLevel },
        { "getNumManualLodLevels", EntityBinding::getNumManualLodLevels },
        { "setPolygonModeOverrideable", EntityBinding::setPolygonModeOverrideable },
        { "detachObjectFromBone", EntityBinding::detachObjectFromBone },
        { "detachAllObjectsFromBone", EntityBinding::detachAllObjectsFromBone },
        { "hasEdgeList", EntityBinding::hasEdgeList },
        { "hasSkeleton", EntityBinding::hasSkeleton },
        { "getSkeleton", EntityBinding::getSkeleton },
        { "isHardwareAnimationEnabled", EntityBinding::isHardwareAnimationEnabled },
        { "getSoftwareAnimationRequests", EntityBinding::getSoftwareAnimationRequests },
        { "getSoftwareAnimationNormalsRequests", EntityBinding::getSoftwareAnimationNormalsRequests },
        { "addSoftwareAnimationRequest", EntityBinding::addSoftwareAnimationRequest },
        { "removeSoftwareAnimationRequest", EntityBinding::removeSoftwareAnimationRequest },
        { "shareSkeletonInstanceWith", EntityBinding::shareSkeletonInstanceWith },
        { "hasVertexAnimation", EntityBinding::hasVertexAnimation },
        { "stopSharingSkeletonInstance", EntityBinding::stopSharingSkeletonInstance },
        { "sharesSkeletonInstance", EntityBinding::sharesSkeletonInstance },
        { "refreshAvailableAnimationState", EntityBinding::refreshAvailableAnimationState },
        { "chooseVertexDataForBinding", EntityBinding::chooseVertexDataForBinding },
        { "isInitialised", EntityBinding::isInitialised },
        { "setSkipAnimationStateUpdate", EntityBinding::setSkipAnimationStateUpdate },
        { "getSkipAnimationStateUpdate", EntityBinding::getSkipAnimationStateUpdate },
        { "setAlwaysUpdateMainSkeleton", EntityBinding::setAlwaysUpdateMainSkeleton },
        { "getAlwaysUpdateMainSkeleton", EntityBinding::getAlwaysUpdateMainSkeleton },
        { "setUpdateBoundingBoxFromSkeleton", EntityBinding::setUpdateBoundingBoxFromSkeleton },
        { "getUpdateBoundingBoxFromSkeleton", EntityBinding::getUpdateBoundingBoxFromSkeleton },
        { "loadingComplete", EntityBinding::loadingComplete },
        { "preparingComplete", EntityBinding::preparingComplete },
        { "unloadingComplete", EntityBinding::unloadingComplete },
        { 0, 0 }
    };

    registerClass(
        L,
        EntityBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, EntityBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.Entity -> Ogre.MovableObject) is wired in Register.cpp
    // setMetatableParent(L, EntityBinding::getMetatableName(), MovableObjectBinding::getMetatableName());
    lua_pop(L, 1);
}

} // namespace KenshiLua
