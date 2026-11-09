#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class TextureUnitState
// Source: ogre/OgreTextureUnitState.h class Ogre::TextureUnitState
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreTextureUnitState.h>

struct lua_State;

namespace KenshiLua
{
class TextureUnitStateBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.TextureUnitState"; }
    static void registerBinding(lua_State* L);
    static Ogre::TextureUnitState* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);
};
} // namespace KenshiLua
