#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class AnimationStateSet
// Source: ogre/OgreAnimationState.h class Ogre::AnimationStateSet
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreAnimationState.h>

struct lua_State;

namespace KenshiLua
{
class AnimationStateSetBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.AnimationStateSet"; }
    static void registerBinding(lua_State* L);
    static Ogre::AnimationStateSet* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int removeAllAnimationStates(lua_State* L);
    static int copyMatchingState(lua_State* L);
    static int getDirtyFrameNumber(lua_State* L);
    static int hasEnabledAnimationState(lua_State* L);
};
} // namespace KenshiLua
