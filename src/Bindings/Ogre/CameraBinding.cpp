// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Camera
// Source: ogre/OgreCamera.h class Ogre::Camera
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreCamera.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/CameraBinding.h"
#include "Bindings/Ogre/AxisAlignedBoxBinding.h"
#include "Bindings/Ogre/DegreeBinding.h"
#include "Bindings/Ogre/FrustumBinding.h"
#include "Bindings/Ogre/Matrix3Binding.h"
#include "Bindings/Ogre/Matrix4Binding.h"
#include "Bindings/Ogre/PlaneBinding.h"
#include "Bindings/Ogre/PlaneBoundedVolumeBinding.h"
#include "Bindings/Ogre/RadianBinding.h"
#include "Bindings/Ogre/RayBinding.h"
#include "Bindings/Ogre/SceneManagerBinding.h"
#include "Bindings/Ogre/SceneNodeBinding.h"
#include "Bindings/Ogre/SphereBinding.h"
#include "Bindings/Ogre/ViewportBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Camera* CameraBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Camera>(L, idx, CameraBinding::getMetatableName());
}

// Methods

// Ogre::Camera::getSceneManager() const -> Ogre::SceneManager *  [OgreCamera.h:220, exported]
int CameraBinding::getSceneManager(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneManager* result = self->getSceneManager();
        pushObject<Ogre::SceneManager>(L, result, SceneManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getSceneManager: %s", error.c_str());
}

// Ogre::Camera::setPolygonMode(Ogre::PolygonMode sd) -> void  [OgreCamera.h:229, exported]
int CameraBinding::setPolygonMode(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::PolygonMode sd = (Ogre::PolygonMode)luaL_checkinteger(L, 2);
        self->setPolygonMode(sd);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setPolygonMode: %s", error.c_str());
}

// Ogre::Camera::getPolygonMode() const -> Ogre::PolygonMode  [OgreCamera.h:233, exported]
int CameraBinding::getPolygonMode(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::PolygonMode result = self->getPolygonMode();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getPolygonMode: %s", error.c_str());
}

// Ogre::Camera::setPosition(const Ogre::Vector3 & vec) -> void  [OgreCamera.h:241, exported]
static int Camera_setPosition_0(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 vec;
        checkVector3(L, 2, vec);
        self->setPosition(vec);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setPosition: %s", error.c_str());
}

// Ogre::Camera::setPosition(Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreCamera.h:237, exported]
static int Camera_setPosition_1(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 4);
        self->setPosition(x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setPosition: %s", error.c_str());
}

// Overloads: setPosition(Vector3 vec) and setPosition(number x, number y, number z).
int CameraBinding::setPosition(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Camera_setPosition_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Camera_setPosition_1(L, self, argc);
    return luaL_error(L, "Ogre::Camera::setPosition: no matching overload; expected setPosition(Vector3 vec) or setPosition(number x, number y, number z)");
}

// Ogre::Camera::getPosition() const -> const Ogre::Vector3 &  [OgreCamera.h:245, exported]
int CameraBinding::getPosition(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Vector3& result = self->getPosition();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getPosition: %s", error.c_str());
}

// Ogre::Camera::move(const Ogre::Vector3 & vec) -> void  [OgreCamera.h:249, exported]
int CameraBinding::move(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 vec;
        checkVector3(L, 2, vec);
        self->move(vec);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::move: %s", error.c_str());
}

// Ogre::Camera::moveRelative(const Ogre::Vector3 & vec) -> void  [OgreCamera.h:253, exported]
int CameraBinding::moveRelative(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 vec;
        checkVector3(L, 2, vec);
        self->moveRelative(vec);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::moveRelative: %s", error.c_str());
}

// Ogre::Camera::setDirection(const Ogre::Vector3 & vec) -> void  [OgreCamera.h:264, exported]
static int Camera_setDirection_0(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 vec;
        checkVector3(L, 2, vec);
        self->setDirection(vec);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setDirection: %s", error.c_str());
}

// Ogre::Camera::setDirection(Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreCamera.h:260, exported]
static int Camera_setDirection_1(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 4);
        self->setDirection(x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setDirection: %s", error.c_str());
}

// Overloads: setDirection(Vector3 vec) and setDirection(number x, number y, number z).
int CameraBinding::setDirection(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Camera_setDirection_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Camera_setDirection_1(L, self, argc);
    return luaL_error(L, "Ogre::Camera::setDirection: no matching overload; expected setDirection(Vector3 vec) or setDirection(number x, number y, number z)");
}

// Ogre::Camera::getDirection() const -> Ogre::Vector3  [OgreCamera.h:268, exported]
int CameraBinding::getDirection(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getDirection();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getDirection: %s", error.c_str());
}

// Ogre::Camera::getUp() const -> Ogre::Vector3  [OgreCamera.h:272, exported]
int CameraBinding::getUp(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getUp();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getUp: %s", error.c_str());
}

// Ogre::Camera::getRight() const -> Ogre::Vector3  [OgreCamera.h:276, exported]
int CameraBinding::getRight(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getRight();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getRight: %s", error.c_str());
}

// Ogre::Camera::lookAt(const Ogre::Vector3 & targetPoint) -> void  [OgreCamera.h:286, exported]
static int Camera_lookAt_0(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 targetPoint;
        checkVector3(L, 2, targetPoint);
        self->lookAt(targetPoint);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::lookAt: %s", error.c_str());
}

// Ogre::Camera::lookAt(Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreCamera.h:299, exported]
static int Camera_lookAt_1(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 4);
        self->lookAt(x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::lookAt: %s", error.c_str());
}

// Overloads: lookAt(Vector3 targetPoint) and lookAt(number x, number y, number z).
int CameraBinding::lookAt(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Camera_lookAt_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Camera_lookAt_1(L, self, argc);
    return luaL_error(L, "Ogre::Camera::lookAt: no matching overload; expected lookAt(Vector3 targetPoint) or lookAt(number x, number y, number z)");
}

// Ogre::Camera::roll(const Ogre::Radian & angle) -> void  [OgreCamera.h:303, exported]
int CameraBinding::roll(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian angle;
        if (!RadianBinding::read(L, 2, angle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        self->roll(angle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::roll: %s", error.c_str());
}

// Ogre::Camera::yaw(const Ogre::Radian & angle) -> void  [OgreCamera.h:307, exported]
int CameraBinding::yaw(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian angle;
        if (!RadianBinding::read(L, 2, angle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        self->yaw(angle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::yaw: %s", error.c_str());
}

// Ogre::Camera::pitch(const Ogre::Radian & angle) -> void  [OgreCamera.h:311, exported]
int CameraBinding::pitch(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian angle;
        if (!RadianBinding::read(L, 2, angle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        self->pitch(angle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::pitch: %s", error.c_str());
}

// Ogre::Camera::rotate(const Ogre::Quaternion & q) -> void  [OgreCamera.h:319, exported]
static int Camera_rotate_0(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Quaternion q;
        checkQuaternion(L, 2, q);
        self->rotate(q);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::rotate: %s", error.c_str());
}

// Ogre::Camera::rotate(const Ogre::Vector3 & axis, const Ogre::Radian & angle) -> void  [OgreCamera.h:315, exported]
static int Camera_rotate_1(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 axis;
        checkVector3(L, 2, axis);
        Ogre::Radian angle;
        if (!RadianBinding::read(L, 3, angle)) return luaL_argerror(L, 3, "Ogre.Radian or Ogre.Degree expected");
        self->rotate(axis, angle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::rotate: %s", error.c_str());
}

// Overloads: rotate(Quaternion q) and rotate(Vector3 axis, Radian angle).
int CameraBinding::rotate(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2) && tableHasField(L, 2, "w")) return Camera_rotate_0(L, self, argc);
    if (argc == 2 && lua_istable(L, 2) && !tableHasField(L, 2, "w") && testObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName()) != nullptr) return Camera_rotate_1(L, self, argc);
    if (argc == 2 && lua_istable(L, 2) && !tableHasField(L, 2, "w") && (testObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName()) != nullptr || testObject<Ogre::Degree>(L, 3, DegreeBinding::getMetatableName()) != nullptr)) return Camera_rotate_1(L, self, argc);
    return luaL_error(L, "Ogre::Camera::rotate: no matching overload; expected rotate(Quaternion q) or rotate(Vector3 axis, Radian angle)");
}

// Ogre::Camera::setFixedYawAxis(bool useFixed, const Ogre::Vector3 & fixedAxis = Vector3::UNIT_Y) -> void  [OgreCamera.h:340, exported]
int CameraBinding::setFixedYawAxis(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        bool useFixed = lua_toboolean(L, 2) != 0;
        if (argc >= 2)
        {
            Ogre::Vector3 fixedAxis;
            checkVector3(L, 3, fixedAxis);
            self->setFixedYawAxis(useFixed, fixedAxis);
            return 0;
        }
        self->setFixedYawAxis(useFixed);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setFixedYawAxis: %s", error.c_str());
}

// Ogre::Camera::getOrientation() const -> const Ogre::Quaternion &  [OgreCamera.h:345, exported]
int CameraBinding::getOrientation(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Quaternion& result = self->getOrientation();
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getOrientation: %s", error.c_str());
}

// Ogre::Camera::setOrientation(const Ogre::Quaternion & q) -> void  [OgreCamera.h:349, exported]
int CameraBinding::setOrientation(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Quaternion q;
        checkQuaternion(L, 2, q);
        self->setOrientation(q);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setOrientation: %s", error.c_str());
}

// Ogre::Camera::getDerivedOrientation() const -> const Ogre::Quaternion &  [OgreCamera.h:386, exported]
int CameraBinding::getDerivedOrientation(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Quaternion& result = self->getDerivedOrientation();
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getDerivedOrientation: %s", error.c_str());
}

// Ogre::Camera::getDerivedPosition() const -> const Ogre::Vector3 &  [OgreCamera.h:389, exported]
int CameraBinding::getDerivedPosition(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Vector3& result = self->getDerivedPosition();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getDerivedPosition: %s", error.c_str());
}

// Ogre::Camera::getDerivedDirection() const -> Ogre::Vector3  [OgreCamera.h:392, exported]
int CameraBinding::getDerivedDirection(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getDerivedDirection();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getDerivedDirection: %s", error.c_str());
}

// Ogre::Camera::getDerivedUp() const -> Ogre::Vector3  [OgreCamera.h:395, exported]
int CameraBinding::getDerivedUp(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getDerivedUp();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getDerivedUp: %s", error.c_str());
}

// Ogre::Camera::getDerivedRight() const -> Ogre::Vector3  [OgreCamera.h:398, exported]
int CameraBinding::getDerivedRight(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getDerivedRight();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getDerivedRight: %s", error.c_str());
}

// Ogre::Camera::getRealOrientation() const -> const Ogre::Quaternion &  [OgreCamera.h:405, exported]
int CameraBinding::getRealOrientation(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Quaternion& result = self->getRealOrientation();
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getRealOrientation: %s", error.c_str());
}

// Ogre::Camera::getRealPosition() const -> const Ogre::Vector3 &  [OgreCamera.h:408, exported]
int CameraBinding::getRealPosition(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Vector3& result = self->getRealPosition();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getRealPosition: %s", error.c_str());
}

// Ogre::Camera::getRealDirection() const -> Ogre::Vector3  [OgreCamera.h:411, exported]
int CameraBinding::getRealDirection(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getRealDirection();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getRealDirection: %s", error.c_str());
}

// Ogre::Camera::getRealUp() const -> Ogre::Vector3  [OgreCamera.h:414, exported]
int CameraBinding::getRealUp(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getRealUp();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getRealUp: %s", error.c_str());
}

// Ogre::Camera::getRealRight() const -> Ogre::Vector3  [OgreCamera.h:417, exported]
int CameraBinding::getRealRight(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getRealRight();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getRealRight: %s", error.c_str());
}

// Ogre::Camera::getMovableType() const -> const Ogre::String &  [OgreCamera.h:423, exported]
int CameraBinding::getMovableType(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getMovableType();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getMovableType: %s", error.c_str());
}

// Ogre::Camera::setAutoTracking(bool enabled, Ogre::SceneNode *const target = 0, const Ogre::Vector3 & offset = Vector3::ZERO) -> void  [OgreCamera.h:444, exported]
int CameraBinding::setAutoTracking(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        if (argc >= 2)
        {
            Ogre::SceneNode* target = lua_isnoneornil(L, 3) ? nullptr : checkObject<Ogre::SceneNode>(L, 3, SceneNodeBinding::getMetatableName());
            if (argc >= 3)
            {
                Ogre::Vector3 offset;
                checkVector3(L, 4, offset);
                self->setAutoTracking(enabled, target, offset);
                return 0;
            }
            self->setAutoTracking(enabled, target);
            return 0;
        }
        self->setAutoTracking(enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setAutoTracking: %s", error.c_str());
}

// Ogre::Camera::setLodBias(Ogre::Real factor = 1.0) -> void  [OgreCamera.h:463, exported]
int CameraBinding::setLodBias(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Ogre::Real factor = (Ogre::Real)luaL_checknumber(L, 2);
            self->setLodBias(factor);
            return 0;
        }
        self->setLodBias();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setLodBias: %s", error.c_str());
}

// Ogre::Camera::getLodBias() const -> Ogre::Real  [OgreCamera.h:469, exported]
int CameraBinding::getLodBias(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getLodBias();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getLodBias: %s", error.c_str());
}

// Ogre::Camera::setLodCamera(const Ogre::Camera * lodCam) -> void  [OgreCamera.h:483, exported]
int CameraBinding::setLodCamera(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Camera* lodCam = checkObject<Ogre::Camera>(L, 2, CameraBinding::getMetatableName());
        self->setLodCamera(lodCam);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setLodCamera: %s", error.c_str());
}

// Ogre::Camera::getLodCamera() const -> const Ogre::Camera *  [OgreCamera.h:491, exported]
int CameraBinding::getLodCamera(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Camera* result = self->getLodCamera();
        pushObject<Ogre::Camera>(L, const_cast<Ogre::Camera*>(result), CameraBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getLodCamera: %s", error.c_str());
}

// Ogre::Camera::getCameraToViewportRay(Ogre::Real screenx, Ogre::Real screeny) const -> Ogre::Ray  [OgreCamera.h:498, exported]
static int Camera_getCameraToViewportRay_0(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real screenx = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real screeny = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Ray result = self->getCameraToViewportRay(screenx, screeny);
        pushValue<Ogre::Ray>(L, result, RayBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getCameraToViewportRay: %s", error.c_str());
}

// Ogre::Camera::getCameraToViewportRay(Ogre::Real screenx, Ogre::Real screeny, Ogre::Ray * outRay) const -> void  [OgreCamera.h:504, exported]
static int Camera_getCameraToViewportRay_1(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real screenx = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real screeny = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Ray* outRay = checkObject<Ogre::Ray>(L, 4, RayBinding::getMetatableName());
        self->getCameraToViewportRay(screenx, screeny, outRay);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getCameraToViewportRay: %s", error.c_str());
}

// Overloads: getCameraToViewportRay(number screenx, number screeny) and getCameraToViewportRay(number screenx, number screeny, Ray outRay).
int CameraBinding::getCameraToViewportRay(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Camera_getCameraToViewportRay_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && testObject<Ogre::Ray>(L, 4, RayBinding::getMetatableName()) != nullptr) return Camera_getCameraToViewportRay_1(L, self, argc);
    return luaL_error(L, "Ogre::Camera::getCameraToViewportRay: no matching overload; expected getCameraToViewportRay(number screenx, number screeny) or getCameraToViewportRay(number screenx, number screeny, Ray outRay)");
}

// Ogre::Camera::getCameraToViewportBoxVolume(Ogre::Real screenLeft, Ogre::Real screenTop, Ogre::Real screenRight, Ogre::Real screenBottom, bool includeFarPlane = false) -> Ogre::PlaneBoundedVolume  [OgreCamera.h:516, exported]
static int Camera_getCameraToViewportBoxVolume_0(lua_State* L, Ogre::Camera* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Real screenLeft = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real screenTop = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real screenRight = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real screenBottom = (Ogre::Real)luaL_checknumber(L, 5);
        if (argc >= 5)
        {
            bool includeFarPlane = lua_toboolean(L, 6) != 0;
            Ogre::PlaneBoundedVolume result = self->getCameraToViewportBoxVolume(screenLeft, screenTop, screenRight, screenBottom, includeFarPlane);
            pushValue<Ogre::PlaneBoundedVolume>(L, result, PlaneBoundedVolumeBinding::getMetatableName());
            return 1;
        }
        Ogre::PlaneBoundedVolume result = self->getCameraToViewportBoxVolume(screenLeft, screenTop, screenRight, screenBottom);
        pushValue<Ogre::PlaneBoundedVolume>(L, result, PlaneBoundedVolumeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getCameraToViewportBoxVolume: %s", error.c_str());
}

// Ogre::Camera::getCameraToViewportBoxVolume(Ogre::Real screenLeft, Ogre::Real screenTop, Ogre::Real screenRight, Ogre::Real screenBottom, Ogre::PlaneBoundedVolume * outVolume, bool includeFarPlane = false) -> void  [OgreCamera.h:530, exported]
static int Camera_getCameraToViewportBoxVolume_1(lua_State* L, Ogre::Camera* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Real screenLeft = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real screenTop = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real screenRight = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real screenBottom = (Ogre::Real)luaL_checknumber(L, 5);
        Ogre::PlaneBoundedVolume* outVolume = checkObject<Ogre::PlaneBoundedVolume>(L, 6, PlaneBoundedVolumeBinding::getMetatableName());
        if (argc >= 6)
        {
            bool includeFarPlane = lua_toboolean(L, 7) != 0;
            self->getCameraToViewportBoxVolume(screenLeft, screenTop, screenRight, screenBottom, outVolume, includeFarPlane);
            return 0;
        }
        self->getCameraToViewportBoxVolume(screenLeft, screenTop, screenRight, screenBottom, outVolume);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getCameraToViewportBoxVolume: %s", error.c_str());
}

// Overloads: getCameraToViewportBoxVolume(number screenLeft, number screenTop, number screenRight, number screenBottom, [boolean includeFarPlane]) and getCameraToViewportBoxVolume(number screenLeft, number screenTop, number screenRight, number screenBottom, PlaneBoundedVolume outVolume, [boolean includeFarPlane]).
int CameraBinding::getCameraToViewportBoxVolume(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Camera_getCameraToViewportBoxVolume_0(L, self, argc);
    if (argc == 5 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TBOOLEAN) return Camera_getCameraToViewportBoxVolume_0(L, self, argc);
    if (argc == 5 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && testObject<Ogre::PlaneBoundedVolume>(L, 6, PlaneBoundedVolumeBinding::getMetatableName()) != nullptr) return Camera_getCameraToViewportBoxVolume_1(L, self, argc);
    if (argc == 6 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && testObject<Ogre::PlaneBoundedVolume>(L, 6, PlaneBoundedVolumeBinding::getMetatableName()) != nullptr && lua_type(L, 7) == LUA_TBOOLEAN) return Camera_getCameraToViewportBoxVolume_1(L, self, argc);
    return luaL_error(L, "Ogre::Camera::getCameraToViewportBoxVolume: no matching overload; expected getCameraToViewportBoxVolume(number screenLeft, number screenTop, number screenRight, number screenBottom, [boolean includeFarPlane]) or getCameraToViewportBoxVolume(number screenLeft, number screenTop, number screenRight, number screenBottom, PlaneBoundedVolume outVolume, [boolean includeFarPlane])");
}

// Ogre::Camera::setWindow(Ogre::Real left, Ogre::Real top, Ogre::Real right, Ogre::Real bottom) -> void  [OgreCamera.h:551, exported]
int CameraBinding::setWindow(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real left = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real top = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real right = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real bottom = (Ogre::Real)luaL_checknumber(L, 5);
        self->setWindow(left, top, right, bottom);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setWindow: %s", error.c_str());
}

// Ogre::Camera::resetWindow() -> void  [OgreCamera.h:553, exported]
int CameraBinding::resetWindow(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->resetWindow();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::resetWindow: %s", error.c_str());
}

// Ogre::Camera::isWindowSet() const -> bool  [OgreCamera.h:555, inline]
int CameraBinding::isWindowSet(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isWindowSet();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::isWindowSet: %s", error.c_str());
}

// Ogre::Camera::getAutoTrackTarget() const -> Ogre::SceneNode *  [OgreCamera.h:560, inline]
int CameraBinding::getAutoTrackTarget(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneNode* result = self->getAutoTrackTarget();
        pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getAutoTrackTarget: %s", error.c_str());
}

// Ogre::Camera::getAutoTrackOffset() const -> const Ogre::Vector3 &  [OgreCamera.h:562, inline]
int CameraBinding::getAutoTrackOffset(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Vector3& result = self->getAutoTrackOffset();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getAutoTrackOffset: %s", error.c_str());
}

// Ogre::Camera::getLastViewport() const -> Ogre::Viewport *  [OgreCamera.h:569, inline]
int CameraBinding::getLastViewport(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Viewport* result = self->getLastViewport();
        pushObject<Ogre::Viewport>(L, result, ViewportBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getLastViewport: %s", error.c_str());
}

// Ogre::Camera::setAutoAspectRatio(bool autoratio) -> void  [OgreCamera.h:580, exported]
int CameraBinding::setAutoAspectRatio(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool autoratio = lua_toboolean(L, 2) != 0;
        self->setAutoAspectRatio(autoratio);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setAutoAspectRatio: %s", error.c_str());
}

// Ogre::Camera::getAutoAspectRatio() const -> bool  [OgreCamera.h:584, exported]
int CameraBinding::getAutoAspectRatio(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getAutoAspectRatio();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getAutoAspectRatio: %s", error.c_str());
}

// Ogre::Camera::setCullingFrustum(Ogre::Frustum * frustum) -> void  [OgreCamera.h:597, inline]
int CameraBinding::setCullingFrustum(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Frustum* frustum = checkObject<Ogre::Frustum>(L, 2, FrustumBinding::getMetatableName());
        self->setCullingFrustum(frustum);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setCullingFrustum: %s", error.c_str());
}

// Ogre::Camera::getCullingFrustum() const -> Ogre::Frustum *  [OgreCamera.h:599, inline]
int CameraBinding::getCullingFrustum(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Frustum* result = self->getCullingFrustum();
        pushObject<Ogre::Frustum>(L, result, FrustumBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getCullingFrustum: %s", error.c_str());
}

// Ogre::Camera::isVisible(const Ogre::AxisAlignedBox & bound, Ogre::FrustumPlane * culledBy = 0) const -> bool  [OgreCamera.h:608, exported]
static int Camera_isVisible_0(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::AxisAlignedBox bound = *checkObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName());
        Ogre::FrustumPlane culledBy = (Ogre::FrustumPlane)0;
        bool result = self->isVisible(bound, &culledBy);
        lua_pushboolean(L, result ? 1 : 0);
        lua_pushinteger(L, (lua_Integer)culledBy);
        return 2;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::isVisible: %s", error.c_str());
}

// Ogre::Camera::isVisible(const Ogre::Sphere & bound, Ogre::FrustumPlane * culledBy = 0) const -> bool  [OgreCamera.h:610, exported]
static int Camera_isVisible_1(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Sphere bound = *checkObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName());
        Ogre::FrustumPlane culledBy = (Ogre::FrustumPlane)0;
        bool result = self->isVisible(bound, &culledBy);
        lua_pushboolean(L, result ? 1 : 0);
        lua_pushinteger(L, (lua_Integer)culledBy);
        return 2;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::isVisible: %s", error.c_str());
}

// Ogre::Camera::isVisible(const Ogre::Vector3 & vert, Ogre::FrustumPlane * culledBy = 0) const -> bool  [OgreCamera.h:612, exported]
static int Camera_isVisible_2(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 vert;
        checkVector3(L, 2, vert);
        Ogre::FrustumPlane culledBy = (Ogre::FrustumPlane)0;
        bool result = self->isVisible(vert, &culledBy);
        lua_pushboolean(L, result ? 1 : 0);
        lua_pushinteger(L, (lua_Integer)culledBy);
        return 2;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::isVisible: %s", error.c_str());
}

// Overloads: isVisible(AxisAlignedBox bound), isVisible(Sphere bound) and isVisible(Vector3 vert).
int CameraBinding::isVisible(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName()) != nullptr) return Camera_isVisible_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName()) != nullptr) return Camera_isVisible_1(L, self, argc);
    if (argc == 1 && lua_istable(L, 2)) return Camera_isVisible_2(L, self, argc);
    return luaL_error(L, "Ogre::Camera::isVisible: no matching overload; expected isVisible(AxisAlignedBox bound) or isVisible(Sphere bound) or isVisible(Vector3 vert)");
}

// Ogre::Camera::getFrustumPlane(unsigned short plane) const -> const Ogre::Plane &  [OgreCamera.h:616, exported]
int CameraBinding::getFrustumPlane(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short plane = (unsigned short)luaL_checkinteger(L, 2);
        const Ogre::Plane& result = self->getFrustumPlane(plane);
        pushValue<Ogre::Plane>(L, result, PlaneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getFrustumPlane: %s", error.c_str());
}

// Ogre::Camera::projectSphere(const Ogre::Sphere & sphere, Ogre::Real * left, Ogre::Real * top, Ogre::Real * right, Ogre::Real * bottom) const -> bool  [OgreCamera.h:618, exported]
int CameraBinding::projectSphere(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Sphere sphere = *checkObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName());
        Ogre::Real left = 0;
        Ogre::Real top = 0;
        Ogre::Real right = 0;
        Ogre::Real bottom = 0;
        bool result = self->projectSphere(sphere, &left, &top, &right, &bottom);
        lua_pushboolean(L, result ? 1 : 0);
        lua_pushnumber(L, (lua_Number)left);
        lua_pushnumber(L, (lua_Number)top);
        lua_pushnumber(L, (lua_Number)right);
        lua_pushnumber(L, (lua_Number)bottom);
        return 5;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::projectSphere: %s", error.c_str());
}

// Ogre::Camera::getNearClipDistance() const -> Ogre::Real  [OgreCamera.h:621, exported]
int CameraBinding::getNearClipDistance(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getNearClipDistance();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getNearClipDistance: %s", error.c_str());
}

// Ogre::Camera::getFarClipDistance() const -> Ogre::Real  [OgreCamera.h:623, exported]
int CameraBinding::getFarClipDistance(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getFarClipDistance();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getFarClipDistance: %s", error.c_str());
}

// Ogre::Camera::getViewMatrix() const -> const Ogre::Matrix4 &  [OgreCamera.h:625, exported]
static int Camera_getViewMatrix_0(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        const Ogre::Matrix4& result = self->getViewMatrix();
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getViewMatrix: %s", error.c_str());
}

// Ogre::Camera::getViewMatrix(bool ownFrustumOnly) const -> const Ogre::Matrix4 &  [OgreCamera.h:634, exported]
static int Camera_getViewMatrix_1(lua_State* L, Ogre::Camera* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        bool ownFrustumOnly = lua_toboolean(L, 2) != 0;
        const Ogre::Matrix4& result = self->getViewMatrix(ownFrustumOnly);
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getViewMatrix: %s", error.c_str());
}

// Overloads: getViewMatrix() and getViewMatrix(boolean ownFrustumOnly).
int CameraBinding::getViewMatrix(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Camera_getViewMatrix_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TBOOLEAN) return Camera_getViewMatrix_1(L, self, argc);
    return luaL_error(L, "Ogre::Camera::getViewMatrix: no matching overload; expected getViewMatrix() or getViewMatrix(boolean ownFrustumOnly)");
}

// Ogre::Camera::setUseRenderingDistance(bool use) -> void  [OgreCamera.h:640, inline]
int CameraBinding::setUseRenderingDistance(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool use = lua_toboolean(L, 2) != 0;
        self->setUseRenderingDistance(use);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setUseRenderingDistance: %s", error.c_str());
}

// Ogre::Camera::getUseRenderingDistance() const -> bool  [OgreCamera.h:644, inline]
int CameraBinding::getUseRenderingDistance(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getUseRenderingDistance();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getUseRenderingDistance: %s", error.c_str());
}

// Ogre::Camera::synchroniseBaseSettingsWith(const Ogre::Camera * cam) -> void  [OgreCamera.h:652, exported]
int CameraBinding::synchroniseBaseSettingsWith(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Camera* cam = checkObject<Ogre::Camera>(L, 2, CameraBinding::getMetatableName());
        self->synchroniseBaseSettingsWith(cam);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::synchroniseBaseSettingsWith: %s", error.c_str());
}

// Ogre::Camera::getPositionForViewUpdate() const -> const Ogre::Vector3 &  [OgreCamera.h:655, exported]
int CameraBinding::getPositionForViewUpdate(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Vector3& result = self->getPositionForViewUpdate();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getPositionForViewUpdate: %s", error.c_str());
}

// Ogre::Camera::getOrientationForViewUpdate() const -> const Ogre::Quaternion &  [OgreCamera.h:657, exported]
int CameraBinding::getOrientationForViewUpdate(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Quaternion& result = self->getOrientationForViewUpdate();
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getOrientationForViewUpdate: %s", error.c_str());
}

// Ogre::Camera::setUseMinPixelSize(bool enable) -> void  [OgreCamera.h:663, inline]
int CameraBinding::setUseMinPixelSize(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enable = lua_toboolean(L, 2) != 0;
        self->setUseMinPixelSize(enable);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::setUseMinPixelSize: %s", error.c_str());
}

// Ogre::Camera::getUseMinPixelSize() const -> bool  [OgreCamera.h:667, inline]
int CameraBinding::getUseMinPixelSize(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getUseMinPixelSize();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getUseMinPixelSize: %s", error.c_str());
}

// Ogre::Camera::getPixelDisplayRatio() const -> Ogre::Real  [OgreCamera.h:679, inline]
int CameraBinding::getPixelDisplayRatio(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getPixelDisplayRatio();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::getPixelDisplayRatio: %s", error.c_str());
}

// Ogre::Camera::isRenderedRq(size_t rqId) const -> bool  [OgreCamera.h:700, inline]
int CameraBinding::isRenderedRq(lua_State* L)
{
    Ogre::Camera* self = CameraBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t rqId = (size_t)luaL_checkinteger(L, 2);
        bool result = self->isRenderedRq(rqId);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Camera::isRenderedRq: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 214: void addListener(...) - requires a C++ listener implementation
  line 216: void removeListener(...) - requires a C++ listener implementation
  line 359: void _cullScenePhase01(...) - internal API (underscore prefix)
  line 361: void _renderScenePhase02(...) - internal API (underscore prefix)
  line 370: void _notifyRenderedFaces(...) - internal API (underscore prefix)
  line 374: void _notifyRenderedBatches(...) - internal API (underscore prefix)
  line 378: unsigned int _getNumRenderedFaces(...) - internal API (underscore prefix)
  line 382: unsigned int _getNumRenderedBatches(...) - internal API (underscore prefix)
  line 401: const Ogre::Vector3 & _getCachedDerivedPosition(...) - internal API (underscore prefix)
  line 420: void getWorldTransforms(...) - pointer not confirmed as one value (Ogre::Matrix4 * mat)
  line 535: Ogre::Real _getLodBiasInverse(...) - internal API (underscore prefix)
  line 539: void _autoTrack(...) - internal API (underscore prefix)
  line 557: const Ogre::vector<Ogre::Plane>::type & getWindowPlanes(...) - unsupported return type (Ogre::vector<Ogre::Plane>::type)
  line 571: void _notifyViewport(...) - internal API (underscore prefix)
  line 605: void forwardIntersect(...) - unsupported arg type (Ogre::vector<Ogre::Vector4>::type)
  line 614: const Ogre::Vector3 * getWorldSpaceCorners(...) - raw pointer argument or return
  line 685: void _resetRenderedRqs(...) - internal API (underscore prefix)
  line 697: void _setRenderedRqs(...) - internal API (underscore prefix)
*/

// Registration

int CameraBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Camera", (void*)getInstance(L, 1));
}

void CameraBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", CameraBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getSceneManager", CameraBinding::getSceneManager },
        { "setPolygonMode", CameraBinding::setPolygonMode },
        { "getPolygonMode", CameraBinding::getPolygonMode },
        { "setPosition", CameraBinding::setPosition },
        { "getPosition", CameraBinding::getPosition },
        { "move", CameraBinding::move },
        { "moveRelative", CameraBinding::moveRelative },
        { "setDirection", CameraBinding::setDirection },
        { "getDirection", CameraBinding::getDirection },
        { "getUp", CameraBinding::getUp },
        { "getRight", CameraBinding::getRight },
        { "lookAt", CameraBinding::lookAt },
        { "roll", CameraBinding::roll },
        { "yaw", CameraBinding::yaw },
        { "pitch", CameraBinding::pitch },
        { "rotate", CameraBinding::rotate },
        { "setFixedYawAxis", CameraBinding::setFixedYawAxis },
        { "getOrientation", CameraBinding::getOrientation },
        { "setOrientation", CameraBinding::setOrientation },
        { "getDerivedOrientation", CameraBinding::getDerivedOrientation },
        { "getDerivedPosition", CameraBinding::getDerivedPosition },
        { "getDerivedDirection", CameraBinding::getDerivedDirection },
        { "getDerivedUp", CameraBinding::getDerivedUp },
        { "getDerivedRight", CameraBinding::getDerivedRight },
        { "getRealOrientation", CameraBinding::getRealOrientation },
        { "getRealPosition", CameraBinding::getRealPosition },
        { "getRealDirection", CameraBinding::getRealDirection },
        { "getRealUp", CameraBinding::getRealUp },
        { "getRealRight", CameraBinding::getRealRight },
        { "getMovableType", CameraBinding::getMovableType },
        { "setAutoTracking", CameraBinding::setAutoTracking },
        { "setLodBias", CameraBinding::setLodBias },
        { "getLodBias", CameraBinding::getLodBias },
        { "setLodCamera", CameraBinding::setLodCamera },
        { "getLodCamera", CameraBinding::getLodCamera },
        { "getCameraToViewportRay", CameraBinding::getCameraToViewportRay },
        { "getCameraToViewportBoxVolume", CameraBinding::getCameraToViewportBoxVolume },
        { "setWindow", CameraBinding::setWindow },
        { "resetWindow", CameraBinding::resetWindow },
        { "isWindowSet", CameraBinding::isWindowSet },
        { "getAutoTrackTarget", CameraBinding::getAutoTrackTarget },
        { "getAutoTrackOffset", CameraBinding::getAutoTrackOffset },
        { "getLastViewport", CameraBinding::getLastViewport },
        { "setAutoAspectRatio", CameraBinding::setAutoAspectRatio },
        { "getAutoAspectRatio", CameraBinding::getAutoAspectRatio },
        { "setCullingFrustum", CameraBinding::setCullingFrustum },
        { "getCullingFrustum", CameraBinding::getCullingFrustum },
        { "isVisible", CameraBinding::isVisible },
        { "getFrustumPlane", CameraBinding::getFrustumPlane },
        { "projectSphere", CameraBinding::projectSphere },
        { "getNearClipDistance", CameraBinding::getNearClipDistance },
        { "getFarClipDistance", CameraBinding::getFarClipDistance },
        { "getViewMatrix", CameraBinding::getViewMatrix },
        { "setUseRenderingDistance", CameraBinding::setUseRenderingDistance },
        { "getUseRenderingDistance", CameraBinding::getUseRenderingDistance },
        { "synchroniseBaseSettingsWith", CameraBinding::synchroniseBaseSettingsWith },
        { "getPositionForViewUpdate", CameraBinding::getPositionForViewUpdate },
        { "getOrientationForViewUpdate", CameraBinding::getOrientationForViewUpdate },
        { "setUseMinPixelSize", CameraBinding::setUseMinPixelSize },
        { "getUseMinPixelSize", CameraBinding::getUseMinPixelSize },
        { "getPixelDisplayRatio", CameraBinding::getPixelDisplayRatio },
        { "isRenderedRq", CameraBinding::isRenderedRq },
        { 0, 0 }
    };

    registerClass(
        L,
        CameraBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, CameraBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.Camera -> Ogre.Frustum) is wired in Register.cpp
    // setMetatableParent(L, CameraBinding::getMetatableName(), FrustumBinding::getMetatableName());
    lua_pop(L, 1);
}

} // namespace KenshiLua
