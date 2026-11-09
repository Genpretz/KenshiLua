#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Image
// Source: ogre/OgreImage.h class Ogre::Image
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreImage.h>

struct lua_State;

namespace KenshiLua
{
class ImageBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Image"; }
    static void registerBinding(lua_State* L);
    static Ogre::Image* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);
};
} // namespace KenshiLua
