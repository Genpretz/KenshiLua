#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class MaterialPtr
// Source: ogre/OgreSharedPtr.h template Ogre::SharedPtr<Ogre::Material>
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSharedPtr.h>

struct lua_State;

namespace KenshiLua
{
class MaterialPtrBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.MaterialPtr"; }
    static void registerBinding(lua_State* L);
    static Ogre::SharedPtr<Ogre::Material>* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int get(lua_State* L);
    static int unique(lua_State* L);
    static int useCount(lua_State* L);
    static int getPointer(lua_State* L);
    static int isNull(lua_State* L);
    static int setNull(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
