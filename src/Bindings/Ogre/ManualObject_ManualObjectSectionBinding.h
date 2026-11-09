#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class ManualObject_ManualObjectSection
// Source: ogre/OgreManualObject.h class Ogre::ManualObject::ManualObjectSection
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreManualObject.h>

struct lua_State;

namespace KenshiLua
{
class ManualObject_ManualObjectSectionBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.ManualObject_ManualObjectSection"; }
    static void registerBinding(lua_State* L);
    static Ogre::ManualObject::ManualObjectSection* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getMaterialName(lua_State* L);
    static int getMaterialGroup(lua_State* L);
    static int setMaterialName(lua_State* L);
    static int set32BitIndices(lua_State* L);
    static int get32BitIndices(lua_State* L);
    static int getMaterial(lua_State* L);
    static int getSquaredViewDepth(lua_State* L);
    static int preRender(lua_State* L);
    static int postRender(lua_State* L);
    static int getNumWorldTransforms(lua_State* L);
    static int setUseIdentityProjection(lua_State* L);
    static int getUseIdentityProjection(lua_State* L);
    static int setUseIdentityView(lua_State* L);
    static int getUseIdentityView(lua_State* L);
    static int getCastsShadows(lua_State* L);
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
