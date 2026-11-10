// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Frustum
// Source: ogre/OgreFrustum.h class Ogre::Frustum
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreFrustum.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/FrustumBinding.h"
#include "Bindings/Ogre/AxisAlignedBoxBinding.h"
#include "Bindings/Ogre/CameraBinding.h"
#include "Bindings/Ogre/DegreeBinding.h"
#include "Bindings/Ogre/MaterialPtrBinding.h"
#include "Bindings/Ogre/Matrix3Binding.h"
#include "Bindings/Ogre/Matrix4Binding.h"
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/PlaneBinding.h"
#include "Bindings/Ogre/PlaneBoundedVolumeBinding.h"
#include "Bindings/Ogre/RadianBinding.h"
#include "Bindings/Ogre/RenderSystemBinding.h"
#include "Bindings/Ogre/SceneManagerBinding.h"
#include "Bindings/Ogre/SphereBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Frustum* FrustumBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Frustum>(L, idx, FrustumBinding::getMetatableName());
}

// Methods

// Ogre::Frustum::setFOVy(const Ogre::Radian & fovy) -> void  [OgreFrustum.h:212, exported]
int FrustumBinding::setFOVy(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Radian fovy;
        if (!RadianBinding::read(L, 2, fovy)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        self->setFOVy(fovy);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setFOVy: %s", error.c_str());
}

// Ogre::Frustum::getFOVy() const -> const Ogre::Radian &  [OgreFrustum.h:216, exported]
int FrustumBinding::getFOVy(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Radian& result = self->getFOVy();
        pushValue<Ogre::Radian>(L, result, RadianBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getFOVy: %s", error.c_str());
}

// Ogre::Frustum::setNearClipDistance(Ogre::Real nearDist) -> void  [OgreFrustum.h:229, exported]
int FrustumBinding::setNearClipDistance(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real nearDist = (Ogre::Real)luaL_checknumber(L, 2);
        self->setNearClipDistance(nearDist);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setNearClipDistance: %s", error.c_str());
}

// Ogre::Frustum::getNearClipDistance() const -> Ogre::Real  [OgreFrustum.h:233, exported]
int FrustumBinding::getNearClipDistance(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Frustum::getNearClipDistance: %s", error.c_str());
}

// Ogre::Frustum::setFarClipDistance(Ogre::Real farDist) -> void  [OgreFrustum.h:255, exported]
int FrustumBinding::setFarClipDistance(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real farDist = (Ogre::Real)luaL_checknumber(L, 2);
        self->setFarClipDistance(farDist);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setFarClipDistance: %s", error.c_str());
}

// Ogre::Frustum::getFarClipDistance() const -> Ogre::Real  [OgreFrustum.h:259, exported]
int FrustumBinding::getFarClipDistance(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Frustum::getFarClipDistance: %s", error.c_str());
}

// Ogre::Frustum::setAspectRatio(Ogre::Real ratio) -> void  [OgreFrustum.h:269, exported]
int FrustumBinding::setAspectRatio(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real ratio = (Ogre::Real)luaL_checknumber(L, 2);
        self->setAspectRatio(ratio);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setAspectRatio: %s", error.c_str());
}

// Ogre::Frustum::getAspectRatio() const -> Ogre::Real  [OgreFrustum.h:273, exported]
int FrustumBinding::getAspectRatio(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getAspectRatio();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getAspectRatio: %s", error.c_str());
}

// Ogre::Frustum::setFrustumOffset(Ogre::Real horizontal = 0.0, Ogre::Real vertical = 0.0) -> void  [OgreFrustum.h:301, exported]
static int Frustum_setFrustumOffset_0(lua_State* L, Ogre::Frustum* self, int argc)
{
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Ogre::Real horizontal = (Ogre::Real)luaL_checknumber(L, 2);
            if (argc >= 2)
            {
                Ogre::Real vertical = (Ogre::Real)luaL_checknumber(L, 3);
                self->setFrustumOffset(horizontal, vertical);
                return 0;
            }
            self->setFrustumOffset(horizontal);
            return 0;
        }
        self->setFrustumOffset();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setFrustumOffset: %s", error.c_str());
}

// Ogre::Frustum::setFrustumOffset(const Ogre::Vector2 & offset) -> void  [OgreFrustum.h:286, exported]
static int Frustum_setFrustumOffset_1(lua_State* L, Ogre::Frustum* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector2 offset;
        checkVector2(L, 2, offset);
        self->setFrustumOffset(offset);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setFrustumOffset: %s", error.c_str());
}

// Overloads: setFrustumOffset([number horizontal], [number vertical]) and setFrustumOffset(Vector2 offset).
int FrustumBinding::setFrustumOffset(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Frustum_setFrustumOffset_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Frustum_setFrustumOffset_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Frustum_setFrustumOffset_0(L, self, argc);
    if (argc == 1 && lua_istable(L, 2)) return Frustum_setFrustumOffset_1(L, self, argc);
    return luaL_error(L, "Ogre::Frustum::setFrustumOffset: no matching overload; expected setFrustumOffset([number horizontal], [number vertical]) or setFrustumOffset(Vector2 offset)");
}

// Ogre::Frustum::getFrustumOffset() const -> const Ogre::Vector2 &  [OgreFrustum.h:305, exported]
int FrustumBinding::getFrustumOffset(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Vector2& result = self->getFrustumOffset();
        pushVector2(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getFrustumOffset: %s", error.c_str());
}

// Ogre::Frustum::setFocalLength(Ogre::Real focalLength = 1.0) -> void  [OgreFrustum.h:311, exported]
int FrustumBinding::setFocalLength(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Ogre::Real focalLength = (Ogre::Real)luaL_checknumber(L, 2);
            self->setFocalLength(focalLength);
            return 0;
        }
        self->setFocalLength();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setFocalLength: %s", error.c_str());
}

// Ogre::Frustum::getFocalLength() const -> Ogre::Real  [OgreFrustum.h:315, exported]
int FrustumBinding::getFocalLength(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getFocalLength();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getFocalLength: %s", error.c_str());
}

// Ogre::Frustum::setFrustumExtents(Ogre::Real left, Ogre::Real right, Ogre::Real top, Ogre::Real bottom) -> void  [OgreFrustum.h:321, exported]
int FrustumBinding::setFrustumExtents(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real left = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real right = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real top = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real bottom = (Ogre::Real)luaL_checknumber(L, 5);
        self->setFrustumExtents(left, right, top, bottom);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setFrustumExtents: %s", error.c_str());
}

// Ogre::Frustum::resetFrustumExtents() -> void  [OgreFrustum.h:323, exported]
int FrustumBinding::resetFrustumExtents(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->resetFrustumExtents();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::resetFrustumExtents: %s", error.c_str());
}

// Ogre::Frustum::getFrustumExtents(Ogre::Real & outleft, Ogre::Real & outright, Ogre::Real & outtop, Ogre::Real & outbottom) const -> void  [OgreFrustum.h:325, exported]
int FrustumBinding::getFrustumExtents(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real outleft = 0;
        Ogre::Real outright = 0;
        Ogre::Real outtop = 0;
        Ogre::Real outbottom = 0;
        self->getFrustumExtents(outleft, outright, outtop, outbottom);
        lua_pushnumber(L, (lua_Number)outleft);
        lua_pushnumber(L, (lua_Number)outright);
        lua_pushnumber(L, (lua_Number)outtop);
        lua_pushnumber(L, (lua_Number)outbottom);
        return 4;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getFrustumExtents: %s", error.c_str());
}

// Ogre::Frustum::getProjectionMatrixRS() const -> const Ogre::Matrix4 &  [OgreFrustum.h:336, exported]
int FrustumBinding::getProjectionMatrixRS(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Matrix4& result = self->getProjectionMatrixRS();
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getProjectionMatrixRS: %s", error.c_str());
}

// Ogre::Frustum::getProjectionMatrixWithRSDepth() const -> const Ogre::Matrix4 &  [OgreFrustum.h:348, exported]
int FrustumBinding::getProjectionMatrixWithRSDepth(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Matrix4& result = self->getProjectionMatrixWithRSDepth();
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getProjectionMatrixWithRSDepth: %s", error.c_str());
}

// Ogre::Frustum::getProjectionMatrix() const -> const Ogre::Matrix4 &  [OgreFrustum.h:358, exported]
int FrustumBinding::getProjectionMatrix(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Matrix4& result = self->getProjectionMatrix();
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getProjectionMatrix: %s", error.c_str());
}

// Ogre::Frustum::getViewMatrix() const -> const Ogre::Matrix4 &  [OgreFrustum.h:362, exported]
int FrustumBinding::getViewMatrix(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Frustum::getViewMatrix: %s", error.c_str());
}

// Ogre::Frustum::calcViewMatrixRelative(const Ogre::Vector3 & relPos, Ogre::Matrix4 & matToUpdate) const -> void  [OgreFrustum.h:368, exported]
int FrustumBinding::calcViewMatrixRelative(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 relPos;
        checkVector3(L, 2, relPos);
        Ogre::Matrix4* matToUpdate = checkObject<Ogre::Matrix4>(L, 3, Matrix4Binding::getMetatableName());
        self->calcViewMatrixRelative(relPos, *matToUpdate);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::calcViewMatrixRelative: %s", error.c_str());
}

// Ogre::Frustum::setCustomViewMatrix(bool enable, const Ogre::Matrix4 & viewMatrix = Matrix4::IDENTITY) -> void  [OgreFrustum.h:387, exported]
int FrustumBinding::setCustomViewMatrix(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        bool enable = lua_toboolean(L, 2) != 0;
        if (argc >= 2)
        {
            Ogre::Matrix4 viewMatrix;
            if (!Matrix4Binding::read(L, 3, viewMatrix)) return luaL_argerror(L, 3, "Ogre.Matrix4 or Ogre.Matrix3 or Quaternion expected");
            self->setCustomViewMatrix(enable, viewMatrix);
            return 0;
        }
        self->setCustomViewMatrix(enable);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setCustomViewMatrix: %s", error.c_str());
}

// Ogre::Frustum::isCustomViewMatrixEnabled() const -> bool  [OgreFrustum.h:390, inline]
int FrustumBinding::isCustomViewMatrixEnabled(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isCustomViewMatrixEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::isCustomViewMatrixEnabled: %s", error.c_str());
}

// Ogre::Frustum::setCustomProjectionMatrix(bool enable, const Ogre::Matrix4 & projectionMatrix = Matrix4::IDENTITY) -> void  [OgreFrustum.h:414, exported]
int FrustumBinding::setCustomProjectionMatrix(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        bool enable = lua_toboolean(L, 2) != 0;
        if (argc >= 2)
        {
            Ogre::Matrix4 projectionMatrix;
            if (!Matrix4Binding::read(L, 3, projectionMatrix)) return luaL_argerror(L, 3, "Ogre.Matrix4 or Ogre.Matrix3 or Quaternion expected");
            self->setCustomProjectionMatrix(enable, projectionMatrix);
            return 0;
        }
        self->setCustomProjectionMatrix(enable);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setCustomProjectionMatrix: %s", error.c_str());
}

// Ogre::Frustum::isCustomProjectionMatrixEnabled() const -> bool  [OgreFrustum.h:417, inline]
int FrustumBinding::isCustomProjectionMatrixEnabled(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isCustomProjectionMatrixEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::isCustomProjectionMatrixEnabled: %s", error.c_str());
}

// Ogre::Frustum::getFrustumPlane(unsigned short plane) const -> const Ogre::Plane &  [OgreFrustum.h:433, exported]
int FrustumBinding::getFrustumPlane(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Frustum::getFrustumPlane: %s", error.c_str());
}

// Ogre::Frustum::isVisible(const Ogre::AxisAlignedBox & bound, Ogre::FrustumPlane * culledBy = 0) const -> bool  [OgreFrustum.h:446, exported]
static int Frustum_isVisible_0(lua_State* L, Ogre::Frustum* self, int argc)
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
    return luaL_error(L, "Ogre::Frustum::isVisible: %s", error.c_str());
}

// Ogre::Frustum::isVisible(const Ogre::Sphere & bound, Ogre::FrustumPlane * culledBy = 0) const -> bool  [OgreFrustum.h:459, exported]
static int Frustum_isVisible_1(lua_State* L, Ogre::Frustum* self, int argc)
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
    return luaL_error(L, "Ogre::Frustum::isVisible: %s", error.c_str());
}

// Ogre::Frustum::isVisible(const Ogre::Vector3 & vert, Ogre::FrustumPlane * culledBy = 0) const -> bool  [OgreFrustum.h:472, exported]
static int Frustum_isVisible_2(lua_State* L, Ogre::Frustum* self, int argc)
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
    return luaL_error(L, "Ogre::Frustum::isVisible: %s", error.c_str());
}

// Overloads: isVisible(AxisAlignedBox bound), isVisible(Sphere bound) and isVisible(Vector3 vert).
int FrustumBinding::isVisible(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName()) != nullptr) return Frustum_isVisible_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName()) != nullptr) return Frustum_isVisible_1(L, self, argc);
    if (argc == 1 && lua_istable(L, 2)) return Frustum_isVisible_2(L, self, argc);
    return luaL_error(L, "Ogre::Frustum::isVisible: no matching overload; expected isVisible(AxisAlignedBox bound) or isVisible(Sphere bound) or isVisible(Vector3 vert)");
}

// Ogre::Frustum::getBoundingBox() const -> const Ogre::AxisAlignedBox &  [OgreFrustum.h:475, exported]
int FrustumBinding::getBoundingBox(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::AxisAlignedBox& result = self->getBoundingBox();
        pushValue<Ogre::AxisAlignedBox>(L, result, AxisAlignedBoxBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getBoundingBox: %s", error.c_str());
}

// Ogre::Frustum::getMovableType() const -> const Ogre::String &  [OgreFrustum.h:481, exported]
int FrustumBinding::getMovableType(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Frustum::getMovableType: %s", error.c_str());
}

// Ogre::Frustum::getMaterial() const -> const Ogre::MaterialPtr &  [OgreFrustum.h:487, exported]
int FrustumBinding::getMaterial(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::MaterialPtr& result = self->getMaterial();
        pushValue<Ogre::SharedPtr<Ogre::Material> >(L, result, MaterialPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getMaterial: %s", error.c_str());
}

// Ogre::Frustum::getSquaredViewDepth(const Ogre::Camera * cam) const -> Ogre::Real  [OgreFrustum.h:496, exported]
int FrustumBinding::getSquaredViewDepth(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Camera* cam = checkObject<Ogre::Camera>(L, 2, CameraBinding::getMetatableName());
        Ogre::Real result = self->getSquaredViewDepth(cam);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getSquaredViewDepth: %s", error.c_str());
}

// Ogre::Frustum::setProjectionType(Ogre::ProjectionType pt) -> void  [OgreFrustum.h:515, exported]
int FrustumBinding::setProjectionType(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ProjectionType pt = (Ogre::ProjectionType)luaL_checkinteger(L, 2);
        self->setProjectionType(pt);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setProjectionType: %s", error.c_str());
}

// Ogre::Frustum::getProjectionType() const -> Ogre::ProjectionType  [OgreFrustum.h:519, exported]
int FrustumBinding::getProjectionType(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ProjectionType result = self->getProjectionType();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getProjectionType: %s", error.c_str());
}

// Ogre::Frustum::setOrthoWindow(Ogre::Real w, Ogre::Real h) -> void  [OgreFrustum.h:531, exported]
int FrustumBinding::setOrthoWindow(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real w = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real h = (Ogre::Real)luaL_checknumber(L, 3);
        self->setOrthoWindow(w, h);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setOrthoWindow: %s", error.c_str());
}

// Ogre::Frustum::setOrthoWindowHeight(Ogre::Real h) -> void  [OgreFrustum.h:537, exported]
int FrustumBinding::setOrthoWindowHeight(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real h = (Ogre::Real)luaL_checknumber(L, 2);
        self->setOrthoWindowHeight(h);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setOrthoWindowHeight: %s", error.c_str());
}

// Ogre::Frustum::setOrthoWindowWidth(Ogre::Real w) -> void  [OgreFrustum.h:543, exported]
int FrustumBinding::setOrthoWindowWidth(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real w = (Ogre::Real)luaL_checknumber(L, 2);
        self->setOrthoWindowWidth(w);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setOrthoWindowWidth: %s", error.c_str());
}

// Ogre::Frustum::getOrthoWindowHeight() const -> Ogre::Real  [OgreFrustum.h:546, exported]
int FrustumBinding::getOrthoWindowHeight(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getOrthoWindowHeight();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getOrthoWindowHeight: %s", error.c_str());
}

// Ogre::Frustum::getOrthoWindowWidth() const -> Ogre::Real  [OgreFrustum.h:550, exported]
int FrustumBinding::getOrthoWindowWidth(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getOrthoWindowWidth();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getOrthoWindowWidth: %s", error.c_str());
}

// Ogre::Frustum::enableReflection(const Ogre::Plane & p) -> void  [OgreFrustum.h:557, exported]
int FrustumBinding::enableReflection(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Plane p = *checkObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName());
        self->enableReflection(p);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::enableReflection: %s", error.c_str());
}

// Ogre::Frustum::disableReflection() -> void  [OgreFrustum.h:569, exported]
int FrustumBinding::disableReflection(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->disableReflection();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::disableReflection: %s", error.c_str());
}

// Ogre::Frustum::isReflected() const -> bool  [OgreFrustum.h:572, inline]
int FrustumBinding::isReflected(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isReflected();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::isReflected: %s", error.c_str());
}

// Ogre::Frustum::getReflectionMatrix() const -> const Ogre::Matrix4 &  [OgreFrustum.h:574, inline]
int FrustumBinding::getReflectionMatrix(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Matrix4& result = self->getReflectionMatrix();
        pushValue<Ogre::Matrix4>(L, result, Matrix4Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getReflectionMatrix: %s", error.c_str());
}

// Ogre::Frustum::getReflectionPlane() const -> const Ogre::Plane &  [OgreFrustum.h:576, inline]
int FrustumBinding::getReflectionPlane(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Plane& result = self->getReflectionPlane();
        pushValue<Ogre::Plane>(L, result, PlaneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getReflectionPlane: %s", error.c_str());
}

// Ogre::Frustum::projectSphere(const Ogre::Sphere & sphere, Ogre::Real * left, Ogre::Real * top, Ogre::Real * right, Ogre::Real * bottom) const -> bool  [OgreFrustum.h:595, exported]
int FrustumBinding::projectSphere(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Frustum::projectSphere: %s", error.c_str());
}

// Ogre::Frustum::enableCustomNearClipPlane(const Ogre::Plane & plane) -> void  [OgreFrustum.h:647, exported]
int FrustumBinding::enableCustomNearClipPlane(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Plane plane = *checkObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName());
        self->enableCustomNearClipPlane(plane);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::enableCustomNearClipPlane: %s", error.c_str());
}

// Ogre::Frustum::disableCustomNearClipPlane() -> void  [OgreFrustum.h:649, exported]
int FrustumBinding::disableCustomNearClipPlane(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->disableCustomNearClipPlane();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::disableCustomNearClipPlane: %s", error.c_str());
}

// Ogre::Frustum::isCustomNearClipPlaneEnabled() const -> bool  [OgreFrustum.h:651, inline]
int FrustumBinding::isCustomNearClipPlaneEnabled(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isCustomNearClipPlaneEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::isCustomNearClipPlaneEnabled: %s", error.c_str());
}

// Ogre::Frustum::getPositionForViewUpdate() const -> const Ogre::Vector3 &  [OgreFrustum.h:662, exported]
int FrustumBinding::getPositionForViewUpdate(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Frustum::getPositionForViewUpdate: %s", error.c_str());
}

// Ogre::Frustum::getOrientationForViewUpdate() const -> const Ogre::Quaternion &  [OgreFrustum.h:664, exported]
int FrustumBinding::getOrientationForViewUpdate(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Frustum::getOrientationForViewUpdate: %s", error.c_str());
}

// Ogre::Frustum::getPlaneBoundedVolume() -> Ogre::PlaneBoundedVolume  [OgreFrustum.h:668, exported]
int FrustumBinding::getPlaneBoundedVolume(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::PlaneBoundedVolume result = self->getPlaneBoundedVolume();
        pushValue<Ogre::PlaneBoundedVolume>(L, result, PlaneBoundedVolumeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getPlaneBoundedVolume: %s", error.c_str());
}

// Ogre::Frustum::setOrientationMode(Ogre::OrientationMode orientationMode) -> void  [OgreFrustum.h:674, exported]
int FrustumBinding::setOrientationMode(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::OrientationMode orientationMode = (Ogre::OrientationMode)luaL_checkinteger(L, 2);
        self->setOrientationMode(orientationMode);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::setOrientationMode: %s", error.c_str());
}

// Ogre::Frustum::getOrientationMode() const -> Ogre::OrientationMode  [OgreFrustum.h:681, exported]
int FrustumBinding::getOrientationMode(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::OrientationMode result = self->getOrientationMode();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Frustum::getOrientationMode: %s", error.c_str());
}

// Ogre::Renderable::preRender(Ogre::SceneManager * sm, Ogre::RenderSystem * rsys) -> bool  [OgreRenderable.h:124, inline]
int FrustumBinding::preRender(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneManager* sm = checkObject<Ogre::SceneManager>(L, 2, SceneManagerBinding::getMetatableName());
        Ogre::RenderSystem* rsys = checkObject<Ogre::RenderSystem>(L, 3, RenderSystemBinding::getMetatableName());
        bool result = self->preRender(sm, rsys);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::preRender: %s", error.c_str());
}

// Ogre::Renderable::postRender(Ogre::SceneManager * sm, Ogre::RenderSystem * rsys) -> void  [OgreRenderable.h:129, inline]
int FrustumBinding::postRender(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneManager* sm = checkObject<Ogre::SceneManager>(L, 2, SceneManagerBinding::getMetatableName());
        Ogre::RenderSystem* rsys = checkObject<Ogre::RenderSystem>(L, 3, RenderSystemBinding::getMetatableName());
        self->postRender(sm, rsys);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::postRender: %s", error.c_str());
}

// Ogre::Renderable::getNumWorldTransforms() const -> unsigned short  [OgreRenderable.h:154, inline]
int FrustumBinding::getNumWorldTransforms(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short result = self->getNumWorldTransforms();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getNumWorldTransforms: %s", error.c_str());
}

// Ogre::Renderable::setUseIdentityProjection(bool useIdentityProjection) -> void  [OgreRenderable.h:165, inline]
int FrustumBinding::setUseIdentityProjection(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool useIdentityProjection = lua_toboolean(L, 2) != 0;
        self->setUseIdentityProjection(useIdentityProjection);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::setUseIdentityProjection: %s", error.c_str());
}

// Ogre::Renderable::getUseIdentityProjection() const -> bool  [OgreRenderable.h:179, inline]
int FrustumBinding::getUseIdentityProjection(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getUseIdentityProjection();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getUseIdentityProjection: %s", error.c_str());
}

// Ogre::Renderable::setUseIdentityView(bool useIdentityView) -> void  [OgreRenderable.h:190, inline]
int FrustumBinding::setUseIdentityView(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool useIdentityView = lua_toboolean(L, 2) != 0;
        self->setUseIdentityView(useIdentityView);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::setUseIdentityView: %s", error.c_str());
}

// Ogre::Renderable::getUseIdentityView() const -> bool  [OgreRenderable.h:204, inline]
int FrustumBinding::getUseIdentityView(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getUseIdentityView();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getUseIdentityView: %s", error.c_str());
}

// Ogre::Renderable::getCastsShadows() const -> bool  [OgreRenderable.h:225, inline]
int FrustumBinding::getCastsShadows(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getCastsShadows();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getCastsShadows: %s", error.c_str());
}

// Ogre::Renderable::setCustomParameter(size_t index, const Ogre::Vector4 & value) -> void  [OgreRenderable.h:242, inline]
int FrustumBinding::setCustomParameter(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t index = (size_t)luaL_checkinteger(L, 2);
        Ogre::Vector4 value;
        checkVector4(L, 3, value);
        self->setCustomParameter(index, value);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::setCustomParameter: %s", error.c_str());
}

// Ogre::Renderable::removeCustomParameter(size_t index) -> void  [OgreRenderable.h:251, inline]
int FrustumBinding::removeCustomParameter(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t index = (size_t)luaL_checkinteger(L, 2);
        self->removeCustomParameter(index);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::removeCustomParameter: %s", error.c_str());
}

// Ogre::Renderable::hasCustomParameter(size_t index) const -> bool  [OgreRenderable.h:260, inline]
int FrustumBinding::hasCustomParameter(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t index = (size_t)luaL_checkinteger(L, 2);
        bool result = self->hasCustomParameter(index);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::hasCustomParameter: %s", error.c_str());
}

// Ogre::Renderable::getCustomParameter(size_t index) const -> const Ogre::Vector4 &  [OgreRenderable.h:269, inline]
int FrustumBinding::getCustomParameter(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t index = (size_t)luaL_checkinteger(L, 2);
        const Ogre::Vector4& result = self->getCustomParameter(index);
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getCustomParameter: %s", error.c_str());
}

// Ogre::Renderable::setPolygonModeOverrideable(bool override) -> void  [OgreRenderable.h:325, inline]
int FrustumBinding::setPolygonModeOverrideable(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool override = lua_toboolean(L, 2) != 0;
        self->setPolygonModeOverrideable(override);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::setPolygonModeOverrideable: %s", error.c_str());
}

// Ogre::Renderable::getPolygonModeOverrideable() const -> bool  [OgreRenderable.h:333, inline]
int FrustumBinding::getPolygonModeOverrideable(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getPolygonModeOverrideable();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getPolygonModeOverrideable: %s", error.c_str());
}

// Ogre::Renderable::getHlmsHash() const -> Ogre::uint32  [OgreRenderable.h:413, inline]
int FrustumBinding::getHlmsHash(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getHlmsHash();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getHlmsHash: %s", error.c_str());
}

// Ogre::Renderable::getHlmsCasterHash() const -> Ogre::uint32  [OgreRenderable.h:414, inline]
int FrustumBinding::getHlmsCasterHash(lua_State* L)
{
    Ogre::Frustum* self = FrustumBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getHlmsCasterHash();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Renderable::getHlmsCasterHash: %s", error.c_str());
}

// Statics and constructors

static int Frustum_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "INFINITE_FAR_PLANE_ADJUST") == 0)
    {
        lua_pushnumber(L, (lua_Number)Ogre::Frustum::INFINITE_FAR_PLANE_ADJUST);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 89: const Ogre::MaterialPtr & getMaterial(...) - not exported from OgreMain_x64
  line 95: Ogre::Technique * getTechnique(...) - returns unbound Ogre type Ogre::Technique (tier 3)
  line 98: void getRenderOperation(...) - not exported from OgreMain_x64
  line 144: void getWorldTransforms(...) - not exported from OgreMain_x64
  line 211: Ogre::Real getSquaredViewDepth(...) - not exported from OgreMain_x64
  line 217: const Ogre::LightList & getLights(...) - not exported from OgreMain_x64
  line 308: void _updateCustomGpuParameter(...) - internal API (underscore prefix)
  line 345: void setUserAny(...) - deprecated
  line 350: const Ogre::Any & getUserAny(...) - deprecated
  line 356: Ogre::UserObjectBindings & getUserObjectBindings(...) - returns unbound Ogre type Ogre::UserObjectBindings (tier 3)
  line 362: const Ogre::UserObjectBindings & getUserObjectBindings(...) - returns unbound Ogre type Ogre::UserObjectBindings (tier 3)
  line 400: Ogre::Renderable::RenderSystemData * getRenderSystemData(...) - returns unbound Ogre type Ogre::Renderable::RenderSystemData (tier 3)
  line 408: void setRenderSystemData(...) - returns unbound Ogre type Ogre::Renderable::RenderSystemData (tier 3)
  line 416: void setHlms(...) - returns unbound Ogre type Ogre::Hlms (tier 3)
  line 424: const Ogre::Plane * getFrustumPlanes(...) - raw pointer argument or return
  line 427: const Ogre::Plane * _getCachedFrustumPlanes(...) - internal API (underscore prefix)
  line 478: void _updateRenderQueue(...) - internal API (underscore prefix)
  line 484: void _notifyCurrentCamera(...) - internal API (underscore prefix)
  line 490: void getRenderOperation(...) - returns unbound Ogre type Ogre::RenderOperation (tier 3)
  line 493: void getWorldTransforms(...) - pointer not confirmed as one value (Ogre::Matrix4 * xform)
  line 499: const Ogre::LightList & getLights(...) - returns unbound Ogre type Ogre::LightList (tier 3)
  line 501: void getCustomWorldSpaceCorners(...) - raw pointer argument or return
  line 511: const Ogre::Vector3 * getWorldSpaceCorners(...) - raw pointer argument or return
  line 566: void enableReflection(...) - returns unbound Ogre type Ogre::MovablePlane (tier 3)
  line 625: void enableCustomNearClipPlane(...) - returns unbound Ogre type Ogre::MovablePlane (tier 3)
  line 655: void visitRenderables(...) - returns unbound Ogre type Ogre::Renderable::Visitor (tier 3)
*/

// Registration

int FrustumBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Frustum", (void*)getInstance(L, 1));
}

void FrustumBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", FrustumBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setFOVy", FrustumBinding::setFOVy },
        { "getFOVy", FrustumBinding::getFOVy },
        { "setNearClipDistance", FrustumBinding::setNearClipDistance },
        { "getNearClipDistance", FrustumBinding::getNearClipDistance },
        { "setFarClipDistance", FrustumBinding::setFarClipDistance },
        { "getFarClipDistance", FrustumBinding::getFarClipDistance },
        { "setAspectRatio", FrustumBinding::setAspectRatio },
        { "getAspectRatio", FrustumBinding::getAspectRatio },
        { "setFrustumOffset", FrustumBinding::setFrustumOffset },
        { "getFrustumOffset", FrustumBinding::getFrustumOffset },
        { "setFocalLength", FrustumBinding::setFocalLength },
        { "getFocalLength", FrustumBinding::getFocalLength },
        { "setFrustumExtents", FrustumBinding::setFrustumExtents },
        { "resetFrustumExtents", FrustumBinding::resetFrustumExtents },
        { "getFrustumExtents", FrustumBinding::getFrustumExtents },
        { "getProjectionMatrixRS", FrustumBinding::getProjectionMatrixRS },
        { "getProjectionMatrixWithRSDepth", FrustumBinding::getProjectionMatrixWithRSDepth },
        { "getProjectionMatrix", FrustumBinding::getProjectionMatrix },
        { "getViewMatrix", FrustumBinding::getViewMatrix },
        { "calcViewMatrixRelative", FrustumBinding::calcViewMatrixRelative },
        { "setCustomViewMatrix", FrustumBinding::setCustomViewMatrix },
        { "isCustomViewMatrixEnabled", FrustumBinding::isCustomViewMatrixEnabled },
        { "setCustomProjectionMatrix", FrustumBinding::setCustomProjectionMatrix },
        { "isCustomProjectionMatrixEnabled", FrustumBinding::isCustomProjectionMatrixEnabled },
        { "getFrustumPlane", FrustumBinding::getFrustumPlane },
        { "isVisible", FrustumBinding::isVisible },
        { "getBoundingBox", FrustumBinding::getBoundingBox },
        { "getMovableType", FrustumBinding::getMovableType },
        { "getMaterial", FrustumBinding::getMaterial },
        { "getSquaredViewDepth", FrustumBinding::getSquaredViewDepth },
        { "setProjectionType", FrustumBinding::setProjectionType },
        { "getProjectionType", FrustumBinding::getProjectionType },
        { "setOrthoWindow", FrustumBinding::setOrthoWindow },
        { "setOrthoWindowHeight", FrustumBinding::setOrthoWindowHeight },
        { "setOrthoWindowWidth", FrustumBinding::setOrthoWindowWidth },
        { "getOrthoWindowHeight", FrustumBinding::getOrthoWindowHeight },
        { "getOrthoWindowWidth", FrustumBinding::getOrthoWindowWidth },
        { "enableReflection", FrustumBinding::enableReflection },
        { "disableReflection", FrustumBinding::disableReflection },
        { "isReflected", FrustumBinding::isReflected },
        { "getReflectionMatrix", FrustumBinding::getReflectionMatrix },
        { "getReflectionPlane", FrustumBinding::getReflectionPlane },
        { "projectSphere", FrustumBinding::projectSphere },
        { "enableCustomNearClipPlane", FrustumBinding::enableCustomNearClipPlane },
        { "disableCustomNearClipPlane", FrustumBinding::disableCustomNearClipPlane },
        { "isCustomNearClipPlaneEnabled", FrustumBinding::isCustomNearClipPlaneEnabled },
        { "getPositionForViewUpdate", FrustumBinding::getPositionForViewUpdate },
        { "getOrientationForViewUpdate", FrustumBinding::getOrientationForViewUpdate },
        { "getPlaneBoundedVolume", FrustumBinding::getPlaneBoundedVolume },
        { "setOrientationMode", FrustumBinding::setOrientationMode },
        { "getOrientationMode", FrustumBinding::getOrientationMode },
        { "preRender", FrustumBinding::preRender },
        { "postRender", FrustumBinding::postRender },
        { "getNumWorldTransforms", FrustumBinding::getNumWorldTransforms },
        { "setUseIdentityProjection", FrustumBinding::setUseIdentityProjection },
        { "getUseIdentityProjection", FrustumBinding::getUseIdentityProjection },
        { "setUseIdentityView", FrustumBinding::setUseIdentityView },
        { "getUseIdentityView", FrustumBinding::getUseIdentityView },
        { "getCastsShadows", FrustumBinding::getCastsShadows },
        { "setCustomParameter", FrustumBinding::setCustomParameter },
        { "removeCustomParameter", FrustumBinding::removeCustomParameter },
        { "hasCustomParameter", FrustumBinding::hasCustomParameter },
        { "getCustomParameter", FrustumBinding::getCustomParameter },
        { "setPolygonModeOverrideable", FrustumBinding::setPolygonModeOverrideable },
        { "getPolygonModeOverrideable", FrustumBinding::getPolygonModeOverrideable },
        { "getHlmsHash", FrustumBinding::getHlmsHash },
        { "getHlmsCasterHash", FrustumBinding::getHlmsCasterHash },
        { 0, 0 }
    };

    registerClass(
        L,
        FrustumBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, FrustumBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.Frustum -> Ogre.MovableObject) is wired in Register.cpp
    // setMetatableParent(L, FrustumBinding::getMetatableName(), MovableObjectBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Frustum");
    lua_newtable(L);
    lua_pushcfunction(L, Frustum_class_index);
    lua_setfield(L, -2, "__index");
    lua_setmetatable(L, -2);
    lua_pop(L, 1);
}

} // namespace KenshiLua
