#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class CompositorWorkspace
// Source: ogre/Compositor/OgreCompositorWorkspace.h class Ogre::CompositorWorkspace
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/Compositor/OgreCompositorWorkspace.h>

struct lua_State;

namespace KenshiLua
{
class CompositorWorkspaceBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.CompositorWorkspace"; }
    static void registerBinding(lua_State* L);
    static Ogre::CompositorWorkspace* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int isValid(lua_State* L);
    static int setEnabled(lua_State* L);
    static int getEnabled(lua_State* L);
    static int findCamera(lua_State* L);
    static int getDefaultCamera(lua_State* L);
    static int getSceneManager(lua_State* L);
    static int getFinalTarget(lua_State* L);
};
} // namespace KenshiLua
