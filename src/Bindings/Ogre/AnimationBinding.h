#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Animation
// Source: ogre/OgreAnimation.h class Ogre::Animation
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreAnimation.h>

struct lua_State;

namespace KenshiLua
{
class AnimationBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Animation"; }
    static void registerBinding(lua_State* L);
    static Ogre::Animation* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getName(lua_State* L);
    static int getLength(lua_State* L);
    static int setLength(lua_State* L);
    static int getNumNodeTracks(lua_State* L);
    static int getNumOldNodeTracks(lua_State* L);
    static int hasOldNodeTrack(lua_State* L);
    static int getNumNumericTracks(lua_State* L);
    static int hasNumericTrack(lua_State* L);
    static int getNumVertexTracks(lua_State* L);
    static int hasVertexTrack(lua_State* L);
    static int destroyOldNodeTrack(lua_State* L);
    static int destroyNumericTrack(lua_State* L);
    static int destroyVertexTrack(lua_State* L);
    static int destroyAllTracks(lua_State* L);
    static int destroyAllNodeTracks(lua_State* L);
    static int destroyAllOldNodeTracks(lua_State* L);
    static int destroyAllNumericTracks(lua_State* L);
    static int destroyAllVertexTracks(lua_State* L);
    static int apply(lua_State* L);
    static int applyToNode(lua_State* L);
    static int setInterpolationMode(lua_State* L);
    static int getInterpolationMode(lua_State* L);
    static int setRotationInterpolationMode(lua_State* L);
    static int getRotationInterpolationMode(lua_State* L);
    static int optimise(lua_State* L);
    static int getUseBaseKeyFrame(lua_State* L);
    static int getBaseKeyFrameTime(lua_State* L);
    static int setDefaultInterpolationMode(lua_State* L);
    static int getDefaultInterpolationMode(lua_State* L);
    static int setDefaultRotationInterpolationMode(lua_State* L);
    static int getDefaultRotationInterpolationMode(lua_State* L);
};
} // namespace KenshiLua
