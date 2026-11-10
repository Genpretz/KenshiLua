#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class SubMesh
// Source: ogre/OgreSubMesh.h class Ogre::SubMesh
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSubMesh.h>

struct lua_State;

namespace KenshiLua
{
class SubMeshBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.SubMesh"; }
    static void registerBinding(lua_State* L);
    static Ogre::SubMesh* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int setMaterialName(lua_State* L);
    static int getMaterialName(lua_State* L);
    static int isMatInitialised(lua_State* L);
    static int clearBoneAssignments(lua_State* L);
    static int addTextureAlias(lua_State* L);
    static int removeTextureAlias(lua_State* L);
    static int removeAllTextureAliases(lua_State* L);
    static int hasTextureAliases(lua_State* L);
    static int getTextureAliasCount(lua_State* L);
    static int updateMaterialUsingTextureAliases(lua_State* L);
    static int getVertexAnimationType(lua_State* L);
    static int getVertexAnimationIncludesNormals(lua_State* L);
    static int generateExtremes(lua_State* L);
    static int isBuildEdgesEnabled(lua_State* L);
    static int setBuildEdgesEnabled(lua_State* L);
    static int clone(lua_State* L);
};
} // namespace KenshiLua
