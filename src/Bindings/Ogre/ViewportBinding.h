#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Viewport
// Source: ogre/OgreViewport.h class Ogre::Viewport
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreViewport.h>

struct lua_State;

namespace KenshiLua
{
class ViewportBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Viewport"; }
    static void registerBinding(lua_State* L);
    static Ogre::Viewport* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int clear(lua_State* L);
    static int getTarget(lua_State* L);
    static int getLeft(lua_State* L);
    static int getTop(lua_State* L);
    static int getWidth(lua_State* L);
    static int getHeight(lua_State* L);
    static int getActualLeft(lua_State* L);
    static int getActualTop(lua_State* L);
    static int getActualWidth(lua_State* L);
    static int getActualHeight(lua_State* L);
    static int setDimensions(lua_State* L);
    static int setOrientationMode(lua_State* L);
    static int getOrientationMode(lua_State* L);
    static int setMaterialScheme(lua_State* L);
    static int getMaterialScheme(lua_State* L);
    static int getActualDimensions(lua_State* L);
    static int setOverlaysEnabled(lua_State* L);
    static int getOverlaysEnabled(lua_State* L);
    static int setSkiesEnabled(lua_State* L);
    static int getSkiesEnabled(lua_State* L);
    static int getVisibilityMask(lua_State* L);
    static int setRenderQueueInvocationSequenceName(lua_State* L);
    static int getRenderQueueInvocationSequenceName(lua_State* L);
    static int pointOrientedToScreen(lua_State* L);
    static int setDrawBuffer(lua_State* L);
    static int getDrawBuffer(lua_State* L);
    static int setDefaultOrientationMode(lua_State* L);
    static int getDefaultOrientationMode(lua_State* L);
};
} // namespace KenshiLua
