#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Camera
// Source: ogre/OgreCamera.h class Ogre::Camera
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreCamera.h>

struct lua_State;

namespace KenshiLua
{
class CameraBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Camera"; }
    static void registerBinding(lua_State* L);
    static Ogre::Camera* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getSceneManager(lua_State* L);
    static int setPolygonMode(lua_State* L);
    static int getPolygonMode(lua_State* L);
    static int setPosition(lua_State* L);
    static int getPosition(lua_State* L);
    static int move(lua_State* L);
    static int moveRelative(lua_State* L);
    static int setDirection(lua_State* L);
    static int getDirection(lua_State* L);
    static int getUp(lua_State* L);
    static int getRight(lua_State* L);
    static int lookAt(lua_State* L);
    static int roll(lua_State* L);
    static int yaw(lua_State* L);
    static int pitch(lua_State* L);
    static int rotate(lua_State* L);
    static int setFixedYawAxis(lua_State* L);
    static int getOrientation(lua_State* L);
    static int setOrientation(lua_State* L);
    static int getDerivedOrientation(lua_State* L);
    static int getDerivedPosition(lua_State* L);
    static int getDerivedDirection(lua_State* L);
    static int getDerivedUp(lua_State* L);
    static int getDerivedRight(lua_State* L);
    static int getRealOrientation(lua_State* L);
    static int getRealPosition(lua_State* L);
    static int getRealDirection(lua_State* L);
    static int getRealUp(lua_State* L);
    static int getRealRight(lua_State* L);
    static int getMovableType(lua_State* L);
    static int setAutoTracking(lua_State* L);
    static int setLodBias(lua_State* L);
    static int getLodBias(lua_State* L);
    static int setLodCamera(lua_State* L);
    static int getLodCamera(lua_State* L);
    static int getCameraToViewportRay(lua_State* L);
    static int getCameraToViewportBoxVolume(lua_State* L);
    static int setWindow(lua_State* L);
    static int resetWindow(lua_State* L);
    static int isWindowSet(lua_State* L);
    static int getAutoTrackTarget(lua_State* L);
    static int getAutoTrackOffset(lua_State* L);
    static int getLastViewport(lua_State* L);
    static int setAutoAspectRatio(lua_State* L);
    static int getAutoAspectRatio(lua_State* L);
    static int setCullingFrustum(lua_State* L);
    static int getCullingFrustum(lua_State* L);
    static int isVisible(lua_State* L);
    static int getFrustumPlane(lua_State* L);
    static int projectSphere(lua_State* L);
    static int getNearClipDistance(lua_State* L);
    static int getFarClipDistance(lua_State* L);
    static int getViewMatrix(lua_State* L);
    static int setUseRenderingDistance(lua_State* L);
    static int getUseRenderingDistance(lua_State* L);
    static int synchroniseBaseSettingsWith(lua_State* L);
    static int getPositionForViewUpdate(lua_State* L);
    static int getOrientationForViewUpdate(lua_State* L);
    static int setUseMinPixelSize(lua_State* L);
    static int getUseMinPixelSize(lua_State* L);
    static int getPixelDisplayRatio(lua_State* L);
    static int isRenderedRq(lua_State* L);
};
} // namespace KenshiLua
