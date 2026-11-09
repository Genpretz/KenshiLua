#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class ManualObject
// Source: ogre/OgreManualObject.h class Ogre::ManualObject
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreManualObject.h>

struct lua_State;

namespace KenshiLua
{
class ManualObjectBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.ManualObject"; }
    static void registerBinding(lua_State* L);
    static Ogre::ManualObject* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int clear(lua_State* L);
    static int estimateVertexCount(lua_State* L);
    static int estimateIndexCount(lua_State* L);
    static int begin(lua_State* L);
    static int setDynamic(lua_State* L);
    static int getDynamic(lua_State* L);
    static int beginUpdate(lua_State* L);
    static int position(lua_State* L);
    static int normal(lua_State* L);
    static int tangent(lua_State* L);
    static int textureCoord(lua_State* L);
    static int colour(lua_State* L);
    static int index(lua_State* L);
    static int triangle(lua_State* L);
    static int quad(lua_State* L);
    static int getCurrentVertexCount(lua_State* L);
    static int getCurrentIndexCount(lua_State* L);
    static int end(lua_State* L);
    static int setMaterialName(lua_State* L);
    static int convertToMesh(lua_State* L);
    static int setUseIdentityProjection(lua_State* L);
    static int getUseIdentityProjection(lua_State* L);
    static int setUseIdentityView(lua_State* L);
    static int getUseIdentityView(lua_State* L);
    static int getSection(lua_State* L);
    static int getNumSections(lua_State* L);
    static int setKeepDeclarationOrder(lua_State* L);
    static int getKeepDeclarationOrder(lua_State* L);
    static int getMovableType(lua_State* L);
    static int hasEdgeList(lua_State* L);
};
} // namespace KenshiLua
