#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Light
// Source: ogre/OgreLight.h class Ogre::Light
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreLight.h>

struct lua_State;

namespace KenshiLua
{
class LightBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Light"; }
    static void registerBinding(lua_State* L);
    static Ogre::Light* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int setType(lua_State* L);
    static int getType(lua_State* L);
    static int setSpotAabb(lua_State* L);
    static int setDiffuseColour(lua_State* L);
    static int getDiffuseColour(lua_State* L);
    static int setSpecularColour(lua_State* L);
    static int getSpecularColour(lua_State* L);
    static int setAttenuationBasedOnRadius(lua_State* L);
    static int setAttenuation(lua_State* L);
    static int getAttenuationRange(lua_State* L);
    static int getAttenuationConstant(lua_State* L);
    static int getAttenuationLinear(lua_State* L);
    static int getAttenuationQuadric(lua_State* L);
    static int setDirection(lua_State* L);
    static int getDirection(lua_State* L);
    static int setSpotlightRange(lua_State* L);
    static int getSpotlightInnerAngle(lua_State* L);
    static int getSpotlightOuterAngle(lua_State* L);
    static int getSpotlightFalloff(lua_State* L);
    static int setSpotlightInnerAngle(lua_State* L);
    static int setSpotlightOuterAngle(lua_State* L);
    static int setSpotlightFalloff(lua_State* L);
    static int setSpotlightNearClipDistance(lua_State* L);
    static int getSpotlightNearClipDistance(lua_State* L);
    static int setPowerScale(lua_State* L);
    static int getPowerScale(lua_State* L);
    static int getMovableType(lua_State* L);
    static int getDerivedDirection(lua_State* L);
    static int getDerivedDirectionUpdated(lua_State* L);
    static int getAs4DVector(lua_State* L);
    static int setShadowFarDistance(lua_State* L);
    static int resetShadowFarDistance(lua_State* L);
    static int getShadowFarDistance(lua_State* L);
    static int getShadowFarDistanceSquared(lua_State* L);
    static int setShadowNearClipDistance(lua_State* L);
    static int getShadowNearClipDistance(lua_State* L);
    static int setShadowFarClipDistance(lua_State* L);
    static int getShadowFarClipDistance(lua_State* L);
    static int setCustomParameter(lua_State* L);
    static int getCustomParameter(lua_State* L);
};
} // namespace KenshiLua
