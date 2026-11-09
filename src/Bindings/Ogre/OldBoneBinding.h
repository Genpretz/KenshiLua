#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class OldBone
// Source: ogre/OgreOldBone.h class Ogre::OldBone
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreOldBone.h>

struct lua_State;

namespace KenshiLua
{
class OldBoneBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.OldBone"; }
    static void registerBinding(lua_State* L);
    static Ogre::OldBone* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int createChild(lua_State* L);
    static int getHandle(lua_State* L);
    static int setBindingPose(lua_State* L);
    static int reset(lua_State* L);
    static int setManuallyControlled(lua_State* L);
    static int isManuallyControlled(lua_State* L);
    static int needUpdate(lua_State* L);
};
} // namespace KenshiLua
