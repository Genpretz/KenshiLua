#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class AnimationState
// Source: ogre/OgreAnimationState.h class Ogre::AnimationState
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreAnimationState.h>

struct lua_State;

namespace KenshiLua
{
class AnimationStateBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.AnimationState"; }
    static void registerBinding(lua_State* L);
    static Ogre::AnimationState* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getAnimationName(lua_State* L);
    static int getTimePosition(lua_State* L);
    static int setTimePosition(lua_State* L);
    static int getLength(lua_State* L);
    static int setLength(lua_State* L);
    static int getWeight(lua_State* L);
    static int setWeight(lua_State* L);
    static int addTime(lua_State* L);
    static int hasEnded(lua_State* L);
    static int getEnabled(lua_State* L);
    static int setEnabled(lua_State* L);
    static int setLoop(lua_State* L);
    static int getLoop(lua_State* L);
    static int copyStateFrom(lua_State* L);
    static int getParent(lua_State* L);
    static int createBlendMask(lua_State* L);
    static int destroyBlendMask(lua_State* L);
    static int hasBlendMask(lua_State* L);
    static int setBlendMaskEntry(lua_State* L);
    static int getBlendMaskEntry(lua_State* L);
};
} // namespace KenshiLua
