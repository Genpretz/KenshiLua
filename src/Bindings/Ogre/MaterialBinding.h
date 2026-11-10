#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Material
// Source: ogre/OgreMaterial.h class Ogre::Material
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMaterial.h>

struct lua_State;

namespace KenshiLua
{
class MaterialBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Material"; }
    static void registerBinding(lua_State* L);
    static Ogre::Material* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int isTransparent(lua_State* L);
    static int setReceiveShadows(lua_State* L);
    static int getReceiveShadows(lua_State* L);
    static int setTransparencyCastsShadows(lua_State* L);
    static int getTransparencyCastsShadows(lua_State* L);
    static int getNumTechniques(lua_State* L);
    static int removeTechnique(lua_State* L);
    static int removeAllTechniques(lua_State* L);
    static int getNumSupportedTechniques(lua_State* L);
    static int getUnsupportedTechniquesExplanation(lua_State* L);
    static int getNumLodLevels(lua_State* L);
    static int clone(lua_State* L);
    static int copyDetailsTo(lua_State* L);
    static int compile(lua_State* L);
    static int setPointSize(lua_State* L);
    static int setAmbient(lua_State* L);
    static int setDiffuse(lua_State* L);
    static int setSpecular(lua_State* L);
    static int setShininess(lua_State* L);
    static int setSelfIllumination(lua_State* L);
    static int setDepthCheckEnabled(lua_State* L);
    static int setDepthWriteEnabled(lua_State* L);
    static int setDepthFunction(lua_State* L);
    static int setCullingMode(lua_State* L);
    static int setManualCullingMode(lua_State* L);
    static int setLightingEnabled(lua_State* L);
    static int setShadingMode(lua_State* L);
    static int setFog(lua_State* L);
    static int setDepthBias(lua_State* L);
    static int setTextureFiltering(lua_State* L);
    static int setTextureAnisotropy(lua_State* L);
    static int setSceneBlending(lua_State* L);
    static int setSeparateSceneBlending(lua_State* L);
    static int touch(lua_State* L);
    static int getCompilationRequired(lua_State* L);
};
} // namespace KenshiLua
