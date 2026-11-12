#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class SceneManager
// Source: ogre/OgreSceneManager.h class Ogre::SceneManager
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSceneManager.h>

struct lua_State;

namespace KenshiLua
{
class SceneManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.SceneManager"; }
    static void registerBinding(lua_State* L);
    static Ogre::SceneManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getName(lua_State* L);
    static int getTypeName(lua_State* L);
    static int getNumWorkerThreads(lua_State* L);
    static int createCamera(lua_State* L);
    static int findCamera(lua_State* L);
    static int findCameraNoThrow(lua_State* L);
    static int destroyCamera(lua_State* L);
    static int createLight(lua_State* L);
    static int clearFrameData(lua_State* L);
    static int destroyLight(lua_State* L);
    static int createSceneNode(lua_State* L);
    static int destroySceneNode(lua_State* L);
    static int getRootSceneNode(lua_State* L);
    static int getSceneNode(lua_State* L);
    static int registerSceneNodeListener(lua_State* L);
    static int unregisterSceneNodeListener(lua_State* L);
    static int createEntity(lua_State* L);
    static int destroyEntity(lua_State* L);
    static int getNumCompositorTextures(lua_State* L);
    static int createManualObject(lua_State* L);
    static int destroyManualObject(lua_State* L);
    static int setAmbientLight(lua_State* L);
    static int getAmbientLight(lua_State* L);
    static int prepareWorldGeometry(lua_State* L);
    static int setWorldGeometry(lua_State* L);
    static int estimateWorldGeometry(lua_State* L);
    static int hasOption(lua_State* L);
    static int getInstancingThreadedCullingMethod(lua_State* L);
    static int notifyStaticAabbDirty(lua_State* L);
    static int notifyStaticDirty(lua_State* L);
    static int updateAllAnimations(lua_State* L);
    static int updateAllTransforms(lua_State* L);
    static int updateAllLods(lua_State* L);
    static int setSkyPlane(lua_State* L);
    static int setSkyPlaneEnabled(lua_State* L);
    static int isSkyPlaneEnabled(lua_State* L);
    static int getSkyPlaneNode(lua_State* L);
    static int setSkyBox(lua_State* L);
    static int setSkyBoxEnabled(lua_State* L);
    static int isSkyBoxEnabled(lua_State* L);
    static int getSkyBoxNode(lua_State* L);
    static int setSkyDome(lua_State* L);
    static int setSkyDomeEnabled(lua_State* L);
    static int isSkyDomeEnabled(lua_State* L);
    static int getSkyDomeNode(lua_State* L);
    static int setFog(lua_State* L);
    static int getFogMode(lua_State* L);
    static int getFogColour(lua_State* L);
    static int getFogStart(lua_State* L);
    static int getFogEnd(lua_State* L);
    static int getFogDensity(lua_State* L);
    static int setDisplaySceneNodes(lua_State* L);
    static int getDisplaySceneNodes(lua_State* L);
    static int createAnimation(lua_State* L);
    static int getAnimation(lua_State* L);
    static int hasAnimation(lua_State* L);
    static int destroyAnimation(lua_State* L);
    static int createAnimationState(lua_State* L);
    static int getAnimationState(lua_State* L);
    static int hasAnimationState(lua_State* L);
    static int destroyAnimationState(lua_State* L);
    static int getRenderQueue(lua_State* L);
    static int addSpecialCaseRenderQueue(lua_State* L);
    static int removeSpecialCaseRenderQueue(lua_State* L);
    static int clearSpecialCaseRenderQueues(lua_State* L);
    static int setSpecialCaseRenderQueueMode(lua_State* L);
    static int getSpecialCaseRenderQueueMode(lua_State* L);
    static int isRenderQueueToBeProcessed(lua_State* L);
    static int setWorldGeometryRenderQueue(lua_State* L);
    static int getWorldGeometryRenderQueue(lua_State* L);
    static int showBoundingBoxes(lua_State* L);
    static int getShowBoundingBoxes(lua_State* L);
    static int setShadowColour(lua_State* L);
    static int getShadowColour(lua_State* L);
    static int setShadowDirectionalLightExtrusionDistance(lua_State* L);
    static int getShadowDirectionalLightExtrusionDistance(lua_State* L);
    static int setShadowFarDistance(lua_State* L);
    static int getShadowFarDistance(lua_State* L);
    static int getShadowFarDistanceSquared(lua_State* L);
    static int setShadowDirLightTextureOffset(lua_State* L);
    static int getShadowDirLightTextureOffset(lua_State* L);
    static int setShadowTextureFadeStart(lua_State* L);
    static int setShadowTextureFadeEnd(lua_State* L);
    static int setShadowTextureCasterMaterial(lua_State* L);
    static int setShadowCasterRenderBackFaces(lua_State* L);
    static int getShadowCasterRenderBackFaces(lua_State* L);
    static int setLateMaterialResolving(lua_State* L);
    static int isLateMaterialResolving(lua_State* L);
    static int hasStaticGeometry(lua_State* L);
    static int destroyStaticGeometry(lua_State* L);
    static int createInstanceManager(lua_State* L);
    static int getInstanceManager(lua_State* L);
    static int hasInstanceManager(lua_State* L);
    static int destroyInstanceManager(lua_State* L);
    static int getNumInstancesPerBatch(lua_State* L);
    static int createInstancedEntity(lua_State* L);
    static int destroyInstancedEntity(lua_State* L);
    static int createMovableObject(lua_State* L);
    static int hasMovableObject(lua_State* L);
    static int destroyMovableObject(lua_State* L);
    static int injectMovableObject(lua_State* L);
    static int extractMovableObject(lua_State* L);
    static int extractAllMovableObjectsByType(lua_State* L);
    static int setVisibilityMask(lua_State* L);
    static int getVisibilityMask(lua_State* L);
    static int setFindVisibleObjects(lua_State* L);
    static int getFindVisibleObjects(lua_State* L);
    static int setNormaliseNormalsOnScale(lua_State* L);
    static int getNormaliseNormalsOnScale(lua_State* L);
    static int setFlipCullingOnNegativeScale(lua_State* L);
    static int getFlipCullingOnNegativeScale(lua_State* L);
    static int getDestinationRenderSystem(lua_State* L);
    static int getCurrentViewport(lua_State* L);
    static int getCameraInProgress(lua_State* L);
    static int getCurrentCastersBox(lua_State* L);
    static int getMinMaxDepthRange(lua_State* L);
    static int setRelativeOrigin(lua_State* L);
    static int getRelativeOrigin(lua_State* L);
    static int waitForPendingUserScalableTask(lua_State* L);
};
} // namespace KenshiLua
