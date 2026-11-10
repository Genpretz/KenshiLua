#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class PlaneBoundedVolume
// Source: ogre/OgrePlaneBoundedVolume.h class Ogre::PlaneBoundedVolume
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgrePlaneBoundedVolume.h>

struct lua_State;

namespace KenshiLua
{
class PlaneBoundedVolumeBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.PlaneBoundedVolume"; }
    static void registerBinding(lua_State* L);
    static Ogre::PlaneBoundedVolume* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int intersects(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
