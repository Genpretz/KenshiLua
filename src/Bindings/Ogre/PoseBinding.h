#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Pose
// Source: ogre/OgrePose.h class Ogre::Pose
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgrePose.h>

struct lua_State;

namespace KenshiLua
{
class PoseBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Pose"; }
    static void registerBinding(lua_State* L);
    static Ogre::Pose* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);
};
} // namespace KenshiLua
