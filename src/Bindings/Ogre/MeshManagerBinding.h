#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class MeshManager
// Source: ogre/OgreMeshManager.h class Ogre::MeshManager
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMeshManager.h>

struct lua_State;

namespace KenshiLua
{
class MeshManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.MeshManager"; }
    static void registerBinding(lua_State* L);
    static Ogre::MeshManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getByName(lua_State* L);
    static int create(lua_State* L);
    static int prepare(lua_State* L);
    static int load(lua_State* L);
    static int createManual(lua_State* L);
    static int createPlane(lua_State* L);
    static int createCurvedIllusionPlane(lua_State* L);
    static int createCurvedPlane(lua_State* L);
    static int setPrepareAllMeshesForShadowVolumes(lua_State* L);
    static int getPrepareAllMeshesForShadowVolumes(lua_State* L);
    static int getBoundsPaddingFactor(lua_State* L);
    static int setBoundsPaddingFactor(lua_State* L);
    static int loadResource(lua_State* L);
    static int prepareResource(lua_State* L);
    static int getSingleton(lua_State* L);
    static int getSingletonPtr(lua_State* L);
};
} // namespace KenshiLua
