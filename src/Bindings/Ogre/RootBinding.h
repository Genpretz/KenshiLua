#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Root
// Source: ogre/OgreRoot.h class Ogre::Root
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreRoot.h>

struct lua_State;

namespace KenshiLua
{
class RootBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Root"; }
    static void registerBinding(lua_State* L);
    static Ogre::Root* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getRenderSystemByName(lua_State* L);
    static int getRenderSystem(lua_State* L);
    static int isInitialised(lua_State* L);
    static int getRemoveRenderQueueStructuresOnClear(lua_State* L);
    static int setRemoveRenderQueueStructuresOnClear(lua_State* L);
    static int createSceneManager(lua_State* L);
    static int destroySceneManager(lua_State* L);
    static int getSceneManager(lua_State* L);
    static int hasSceneManager(lua_State* L);
    static int getTextureManager(lua_State* L);
    static int getMeshManager(lua_State* L);
    static int getErrorDescription(lua_State* L);
    static int queueEndRendering(lua_State* L);
    static int endRenderingQueued(lua_State* L);
    static int addResourceLocation(lua_State* L);
    static int removeResourceLocation(lua_State* L);
    static int convertColourValue(lua_State* L);
    static int getAutoCreatedWindow(lua_State* L);
    static int detachRenderTarget(lua_State* L);
    static int destroyRenderTarget(lua_State* L);
    static int getRenderTarget(lua_State* L);
    static int getTimer(lua_State* L);
    static int getNextFrameNumber(lua_State* L);
    static int destroyRenderQueueInvocationSequence(lua_State* L);
    static int destroyAllRenderQueueInvocationSequences(lua_State* L);
    static int clearEventTimes(lua_State* L);
    static int setFrameSmoothingPeriod(lua_State* L);
    static int getFrameSmoothingPeriod(lua_State* L);
    static int hasMovableObjectFactory(lua_State* L);
    static int getDisplayMonitorCount(lua_State* L);
    static int setBlendIndicesGpuRedundant(lua_State* L);
    static int isBlendIndicesGpuRedundant(lua_State* L);
    static int setBlendWeightsGpuRedundant(lua_State* L);
    static int isBlendWeightsGpuRedundant(lua_State* L);
    static int setDefaultMinPixelSize(lua_State* L);
    static int getDefaultMinPixelSize(lua_State* L);
    static int setFreqUpdatedBuffersUploadOption(lua_State* L);
    static int getFreqUpdatedBuffersUploadOption(lua_State* L);
    static int getSingleton(lua_State* L);
    static int getSingletonPtr(lua_State* L);
};
} // namespace KenshiLua
