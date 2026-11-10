#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class RenderWindow
// Source: ogre/OgreRenderWindow.h class Ogre::RenderWindow
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreRenderWindow.h>

struct lua_State;

namespace KenshiLua
{
class RenderWindowBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.RenderWindow"; }
    static void registerBinding(lua_State* L);
    static Ogre::RenderWindow* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getViewPointToPixelScale(lua_State* L);
    static int windowMovedOrResized(lua_State* L);
    static int isVisible(lua_State* L);
    static int setVisible(lua_State* L);
    static int isHidden(lua_State* L);
    static int setHidden(lua_State* L);
    static int setVSyncEnabled(lua_State* L);
    static int isVSyncEnabled(lua_State* L);
    static int setVSyncInterval(lua_State* L);
    static int getVSyncInterval(lua_State* L);
    static int isActive(lua_State* L);
    static int isClosed(lua_State* L);
    static int isPrimary(lua_State* L);
    static int isFullScreen(lua_State* L);
    static int getMetrics(lua_State* L);
    static int suggestPixelFormat(lua_State* L);
    static int isDeactivatedOnFocusChange(lua_State* L);
    static int setDeactivateOnFocusChange(lua_State* L);
    static int isRenderWindow(lua_State* L);
};
} // namespace KenshiLua
