#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Entity
// Source: ogre/OgreEntity.h class Ogre::Entity
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreEntity.h>

struct lua_State;

namespace KenshiLua
{
class EntityBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Entity"; }
    static void registerBinding(lua_State* L);
    static Ogre::Entity* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getMesh(lua_State* L);
    static int getSubEntity(lua_State* L);
    static int getNumSubEntities(lua_State* L);
    static int clone(lua_State* L);
    static int setMaterialName(lua_State* L);
    static int setMaterial(lua_State* L);
    static int setRenderQueueGroup(lua_State* L);
    static int setRenderQueueGroupAndPriority(lua_State* L);
    static int getMovableType(lua_State* L);
    static int getAllAnimationStates(lua_State* L);
    static int setDisplaySkeleton(lua_State* L);
    static int getDisplaySkeleton(lua_State* L);
    static int getManualLodLevel(lua_State* L);
    static int getNumManualLodLevels(lua_State* L);
    static int setPolygonModeOverrideable(lua_State* L);
    static int detachObjectFromBone(lua_State* L);
    static int detachAllObjectsFromBone(lua_State* L);
    static int hasEdgeList(lua_State* L);
    static int hasSkeleton(lua_State* L);
    static int getSkeleton(lua_State* L);
    static int isHardwareAnimationEnabled(lua_State* L);
    static int getSoftwareAnimationRequests(lua_State* L);
    static int getSoftwareAnimationNormalsRequests(lua_State* L);
    static int addSoftwareAnimationRequest(lua_State* L);
    static int removeSoftwareAnimationRequest(lua_State* L);
    static int shareSkeletonInstanceWith(lua_State* L);
    static int hasVertexAnimation(lua_State* L);
    static int stopSharingSkeletonInstance(lua_State* L);
    static int sharesSkeletonInstance(lua_State* L);
    static int refreshAvailableAnimationState(lua_State* L);
    static int chooseVertexDataForBinding(lua_State* L);
    static int isInitialised(lua_State* L);
    static int setSkipAnimationStateUpdate(lua_State* L);
    static int getSkipAnimationStateUpdate(lua_State* L);
    static int setAlwaysUpdateMainSkeleton(lua_State* L);
    static int getAlwaysUpdateMainSkeleton(lua_State* L);
    static int setUpdateBoundingBoxFromSkeleton(lua_State* L);
    static int getUpdateBoundingBoxFromSkeleton(lua_State* L);
    static int loadingComplete(lua_State* L);
    static int preparingComplete(lua_State* L);
    static int unloadingComplete(lua_State* L);
};
} // namespace KenshiLua
