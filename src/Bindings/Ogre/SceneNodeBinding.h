#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class SceneNode
// Source: ogre/OgreSceneNode.h class Ogre::SceneNode
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSceneNode.h>

struct lua_State;

namespace KenshiLua
{
class SceneNodeBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.SceneNode"; }
    static void registerBinding(lua_State* L);
    static Ogre::SceneNode* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int setStatic(lua_State* L);
    static int attachObject(lua_State* L);
    static int numAttachedObjects(lua_State* L);
    static int getAttachedObject(lua_State* L);
    static int detachObject(lua_State* L);
    static int detachAllObjects(lua_State* L);
    static int getCreator(lua_State* L);
    static int removeAndDestroyChild(lua_State* L);
    static int removeAndDestroyAllChildren(lua_State* L);
    static int createChildSceneNode(lua_State* L);
    static int setFixedYawAxis(lua_State* L);
    static int isYawFixed(lua_State* L);
    static int yaw(lua_State* L);
    static int setDirection(lua_State* L);
    static int lookAt(lua_State* L);
    static int setAutoTracking(lua_State* L);
    static int getParentSceneNode(lua_State* L);
    static int setVisible(lua_State* L);
    static int flipVisibility(lua_State* L);
    static int setDebugDisplayEnabled(lua_State* L);
};
} // namespace KenshiLua
