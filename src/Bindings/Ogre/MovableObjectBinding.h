#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class MovableObject
// Source: ogre/OgreMovableObject.h class Ogre::MovableObject
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMovableObject.h>

struct lua_State;

namespace KenshiLua
{
class MovableObjectBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.MovableObject"; }
    static void registerBinding(lua_State* L);
    static Ogre::MovableObject* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int setName(lua_State* L);
    static int getName(lua_State* L);
    static int getMovableType(lua_State* L);
    static int getParentNode(lua_State* L);
    static int getParentSceneNode(lua_State* L);
    static int isAttached(lua_State* L);
    static int detachFromParent(lua_State* L);
    static int isStatic(lua_State* L);
    static int setStatic(lua_State* L);
    static int instanceBatchCullFrustumThreaded(lua_State* L);
    static int setVisible(lua_State* L);
    static int getVisible(lua_State* L);
    static int isVisible(lua_State* L);
    static int setRenderingDistance(lua_State* L);
    static int getRenderingDistance(lua_State* L);
    static int setRenderingMinPixelSize(lua_State* L);
    static int getRenderingMinPixelSize(lua_State* L);
    static int setRenderQueueGroup(lua_State* L);
    static int setRenderQueueGroupAndPriority(lua_State* L);
    static int getRenderQueueGroup(lua_State* L);
    static int getLocalAabb(lua_State* L);
    static int setLocalAabb(lua_State* L);
    static int getWorldAabb(lua_State* L);
    static int getWorldAabbUpdated(lua_State* L);
    static int getWorldRadius(lua_State* L);
    static int getWorldRadiusUpdated(lua_State* L);
    static int setQueryFlags(lua_State* L);
    static int addQueryFlags(lua_State* L);
    static int removeQueryFlags(lua_State* L);
    static int getQueryFlags(lua_State* L);
    static int setVisibilityFlags(lua_State* L);
    static int addVisibilityFlags(lua_State* L);
    static int removeVisibilityFlags(lua_State* L);
    static int getVisibilityFlags(lua_State* L);
    static int getLightMask(lua_State* L);
    static int setLightMask(lua_State* L);
    static int setCastShadows(lua_State* L);
    static int getCastShadows(lua_State* L);
    static int getReceivesShadows(lua_State* L);
    static int setDebugDisplayEnabled(lua_State* L);
    static int isDebugDisplayEnabled(lua_State* L);
    static int getId(lua_State* L);
    static int setDefaultQueryFlags(lua_State* L);
    static int getDefaultQueryFlags(lua_State* L);
    static int setDefaultVisibilityFlags(lua_State* L);
    static int getDefaultVisibilityFlags(lua_State* L);
};
} // namespace KenshiLua
