#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Mesh
// Source: ogre/OgreMesh.h class Ogre::Mesh
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMesh.h>

struct lua_State;

namespace KenshiLua
{
class MeshBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Mesh"; }
    static void registerBinding(lua_State* L);
    static Ogre::Mesh* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int createSubMesh(lua_State* L);
    static int nameSubMesh(lua_State* L);
    static int unnameSubMesh(lua_State* L);
    static int getNumSubMeshes(lua_State* L);
    static int getSubMesh(lua_State* L);
    static int destroySubMesh(lua_State* L);
    static int clone(lua_State* L);
    static int getBounds(lua_State* L);
    static int getBoundingSphereRadius(lua_State* L);
    static int getBoneBoundingRadius(lua_State* L);
    static int setSkeletonName(lua_State* L);
    static int hasSkeleton(lua_State* L);
    static int hasVertexAnimation(lua_State* L);
    static int getOldSkeleton(lua_State* L);
    static int getSkeletonName(lua_State* L);
    static int clearBoneAssignments(lua_State* L);
    static int setLodStrategyName(lua_State* L);
    static int getLodStrategyName(lua_State* L);
    static int getNumLodLevels(lua_State* L);
    static int hasManualLodLevel(lua_State* L);
    static int updateManualLodLevel(lua_State* L);
    static int removeLodLevels(lua_State* L);
    static int setVertexBufferPolicy(lua_State* L);
    static int setIndexBufferPolicy(lua_State* L);
    static int getVertexBufferUsage(lua_State* L);
    static int getIndexBufferUsage(lua_State* L);
    static int isVertexBufferShadowed(lua_State* L);
    static int isIndexBufferShadowed(lua_State* L);
    static int mergeAdjacentTexcoords(lua_State* L);
    static int buildTangentVectors(lua_State* L);
    static int suggestTangentVectorBuildParams(lua_State* L);
    static int buildEdgeList(lua_State* L);
    static int freeEdgeList(lua_State* L);
    static int prepareForShadowVolume(lua_State* L);
    static int isPreparedForShadowVolumes(lua_State* L);
    static int isEdgeListBuilt(lua_State* L);
    static int setAutoBuildEdgeLists(lua_State* L);
    static int getAutoBuildEdgeLists(lua_State* L);
    static int getSharedVertexDataAnimationType(lua_State* L);
    static int getSharedVertexDataAnimationIncludesNormals(lua_State* L);
    static int getNumAnimations(lua_State* L);
    static int getAnimation(lua_State* L);
    static int removeAllAnimations(lua_State* L);
    static int updateMaterialForAllSubMeshes(lua_State* L);
    static int createPose(lua_State* L);
    static int getPoseCount(lua_State* L);
    static int getPose(lua_State* L);
    static int removePose(lua_State* L);
    static int removeAllPoses(lua_State* L);
    static int createAnimation(lua_State* L);
    static int hasAnimation(lua_State* L);
    static int removeAnimation(lua_State* L);
};
} // namespace KenshiLua
