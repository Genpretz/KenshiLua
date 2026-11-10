#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Frustum
// Source: ogre/OgreFrustum.h class Ogre::Frustum
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreFrustum.h>

struct lua_State;

namespace KenshiLua
{
class FrustumBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Frustum"; }
    static void registerBinding(lua_State* L);
    static Ogre::Frustum* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int setFOVy(lua_State* L);
    static int getFOVy(lua_State* L);
    static int setNearClipDistance(lua_State* L);
    static int getNearClipDistance(lua_State* L);
    static int setFarClipDistance(lua_State* L);
    static int getFarClipDistance(lua_State* L);
    static int setAspectRatio(lua_State* L);
    static int getAspectRatio(lua_State* L);
    static int setFrustumOffset(lua_State* L);
    static int getFrustumOffset(lua_State* L);
    static int setFocalLength(lua_State* L);
    static int getFocalLength(lua_State* L);
    static int setFrustumExtents(lua_State* L);
    static int resetFrustumExtents(lua_State* L);
    static int getFrustumExtents(lua_State* L);
    static int getProjectionMatrixRS(lua_State* L);
    static int getProjectionMatrixWithRSDepth(lua_State* L);
    static int getProjectionMatrix(lua_State* L);
    static int getViewMatrix(lua_State* L);
    static int calcViewMatrixRelative(lua_State* L);
    static int setCustomViewMatrix(lua_State* L);
    static int isCustomViewMatrixEnabled(lua_State* L);
    static int setCustomProjectionMatrix(lua_State* L);
    static int isCustomProjectionMatrixEnabled(lua_State* L);
    static int getFrustumPlane(lua_State* L);
    static int isVisible(lua_State* L);
    static int getBoundingBox(lua_State* L);
    static int getMovableType(lua_State* L);
    static int getMaterial(lua_State* L);
    static int getSquaredViewDepth(lua_State* L);
    static int setProjectionType(lua_State* L);
    static int getProjectionType(lua_State* L);
    static int setOrthoWindow(lua_State* L);
    static int setOrthoWindowHeight(lua_State* L);
    static int setOrthoWindowWidth(lua_State* L);
    static int getOrthoWindowHeight(lua_State* L);
    static int getOrthoWindowWidth(lua_State* L);
    static int enableReflection(lua_State* L);
    static int disableReflection(lua_State* L);
    static int isReflected(lua_State* L);
    static int getReflectionMatrix(lua_State* L);
    static int getReflectionPlane(lua_State* L);
    static int projectSphere(lua_State* L);
    static int enableCustomNearClipPlane(lua_State* L);
    static int disableCustomNearClipPlane(lua_State* L);
    static int isCustomNearClipPlaneEnabled(lua_State* L);
    static int getPositionForViewUpdate(lua_State* L);
    static int getOrientationForViewUpdate(lua_State* L);
    static int getPlaneBoundedVolume(lua_State* L);
    static int setOrientationMode(lua_State* L);
    static int getOrientationMode(lua_State* L);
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
