#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class ObjectMemoryManager
// Source: ogre/Math/Array/OgreObjectMemoryManager.h class Ogre::ObjectMemoryManager
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/Math/Array/OgreObjectMemoryManager.h>

struct lua_State;

namespace KenshiLua
{
class ObjectMemoryManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.ObjectMemoryManager"; }
    static void registerBinding(lua_State* L);
    static Ogre::ObjectMemoryManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);
};
} // namespace KenshiLua
