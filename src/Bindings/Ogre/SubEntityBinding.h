#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class SubEntity
// Source: ogre/OgreSubEntity.h class Ogre::SubEntity
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSubEntity.h>

struct lua_State;

namespace KenshiLua
{
class SubEntityBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.SubEntity"; }
    static void registerBinding(lua_State* L);
    static Ogre::SubEntity* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getMaterialName(lua_State* L);
    static int setMaterialName(lua_State* L);
    static int setMaterial(lua_State* L);
    static int getSubMesh(lua_State* L);
    static int getParent(lua_State* L);
    static int getMaterial(lua_State* L);
    static int setIndexDataStartIndex(lua_State* L);
    static int getIndexDataStartIndex(lua_State* L);
    static int setIndexDataEndIndex(lua_State* L);
    static int getIndexDataEndIndex(lua_State* L);
    static int resetIndexDataStartEndIndex(lua_State* L);
    static int getNumWorldTransforms(lua_State* L);
    static int getSquaredViewDepth(lua_State* L);
    static int getCastsShadows(lua_State* L);
    static int preRender(lua_State* L);
    static int postRender(lua_State* L);
    static int setUseIdentityProjection(lua_State* L);
    static int getUseIdentityProjection(lua_State* L);
    static int setUseIdentityView(lua_State* L);
    static int getUseIdentityView(lua_State* L);
    static int setCustomParameter(lua_State* L);
    static int removeCustomParameter(lua_State* L);
    static int hasCustomParameter(lua_State* L);
    static int getCustomParameter(lua_State* L);
    static int setPolygonModeOverrideable(lua_State* L);
    static int getPolygonModeOverrideable(lua_State* L);
    static int getHlmsHash(lua_State* L);
    static int getHlmsCasterHash(lua_State* L);
};
} // namespace KenshiLua
