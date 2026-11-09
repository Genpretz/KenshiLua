#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class OldSkeletonInstance
// Source: ogre/OgreOldSkeletonInstance.h class Ogre::OldSkeletonInstance
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreOldSkeletonInstance.h>

struct lua_State;

namespace KenshiLua
{
class OldSkeletonInstanceBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.OldSkeletonInstance"; }
    static void registerBinding(lua_State* L);
    static Ogre::OldSkeletonInstance* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getNumAnimations(lua_State* L);
    static int getAnimation(lua_State* L);
    static int addLinkedSkeletonAnimationSource(lua_State* L);
    static int removeAllLinkedSkeletonAnimationSources(lua_State* L);
    static int getName(lua_State* L);
    static int getHandle(lua_State* L);
    static int getGroup(lua_State* L);
};
} // namespace KenshiLua
