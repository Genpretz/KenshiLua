#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class RenderTarget
// Source: ogre/OgreRenderTarget.h class Ogre::RenderTarget
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreRenderTarget.h>

struct lua_State;

namespace KenshiLua
{
class RenderTargetBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.RenderTarget"; }
    static void registerBinding(lua_State* L);
    static Ogre::RenderTarget* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getName(lua_State* L);
    static int getMetrics(lua_State* L);
    static int getWidth(lua_State* L);
    static int getHeight(lua_State* L);
    static int getColourDepth(lua_State* L);
    static int setDepthBufferPool(lua_State* L);
    static int getDepthBufferPool(lua_State* L);
    static int detachDepthBuffer(lua_State* L);
    static int setFsaaResolveDirty(lua_State* L);
    static int addViewport(lua_State* L);
    static int getNumViewports(lua_State* L);
    static int getViewport(lua_State* L);
    static int removeViewport(lua_State* L);
    static int removeAllViewports(lua_State* L);
    static int getStatistics(lua_State* L);
    static int resetStatistics(lua_State* L);
    static int setPriority(lua_State* L);
    static int getPriority(lua_State* L);
    static int isActive(lua_State* L);
    static int setActive(lua_State* L);
    static int suggestPixelFormat(lua_State* L);
    static int writeContentsToFile(lua_State* L);
    static int writeContentsToTimestampedFile(lua_State* L);
    static int requiresTextureFlipping(lua_State* L);
    static int getTriangleCount(lua_State* L);
    static int getBatchCount(lua_State* L);
    static int isPrimary(lua_State* L);
    static int isStereoEnabled(lua_State* L);
    static int isHardwareGammaEnabled(lua_State* L);
    static int getFSAA(lua_State* L);
    static int getFSAAHint(lua_State* L);
    static int isFsaaResolveDirty(lua_State* L);
    static int setFSAA(lua_State* L);
    static int isRenderWindow(lua_State* L);
};
} // namespace KenshiLua
