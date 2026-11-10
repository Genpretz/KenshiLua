#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Skeleton
// Source: ogre/OgreSkeleton.h class Ogre::Skeleton
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSkeleton.h>

struct lua_State;

namespace KenshiLua
{
class SkeletonBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Skeleton"; }
    static void registerBinding(lua_State* L);
    static Ogre::Skeleton* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int createBone(lua_State* L);
    static int getNumBones(lua_State* L);
    static int getRootBone(lua_State* L);
    static int getBone(lua_State* L);
    static int hasBone(lua_State* L);
    static int setBindingPose(lua_State* L);
    static int reset(lua_State* L);
    static int getNumAnimations(lua_State* L);
    static int getAnimation(lua_State* L);
    static int getBlendMode(lua_State* L);
    static int setBlendMode(lua_State* L);
    static int optimiseAllAnimations(lua_State* L);
    static int addLinkedSkeletonAnimationSource(lua_State* L);
    static int removeAllLinkedSkeletonAnimationSources(lua_State* L);
    static int getManualBonesDirty(lua_State* L);
    static int hasManualBones(lua_State* L);
    static int createAnimation(lua_State* L);
    static int hasAnimation(lua_State* L);
    static int removeAnimation(lua_State* L);
};
} // namespace KenshiLua
