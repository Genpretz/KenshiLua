#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class RenderSystem
// Source: ogre/OgreRenderSystem.h class Ogre::RenderSystem
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreRenderSystem.h>

struct lua_State;

namespace KenshiLua
{
class RenderSystemBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.RenderSystem"; }
    static void registerBinding(lua_State* L);
    static Ogre::RenderSystem* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);
};
} // namespace KenshiLua
