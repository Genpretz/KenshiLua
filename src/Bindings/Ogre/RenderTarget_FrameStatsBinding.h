#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class RenderTarget_FrameStats
// Source: ogre/OgreRenderTarget.h struct Ogre::RenderTarget::FrameStats
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreRenderTarget.h>

struct lua_State;

namespace KenshiLua
{
class RenderTarget_FrameStatsBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.RenderTarget_FrameStats"; }
    static void registerBinding(lua_State* L);
    static Ogre::RenderTarget::FrameStats* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
