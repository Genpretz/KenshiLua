#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class RenderQueue
// Source: ogre/OgreRenderQueue.h class Ogre::RenderQueue
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreRenderQueue.h>

struct lua_State;

namespace KenshiLua
{
class RenderQueueBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.RenderQueue"; }
    static void registerBinding(lua_State* L);
    static Ogre::RenderQueue* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);
};
} // namespace KenshiLua
