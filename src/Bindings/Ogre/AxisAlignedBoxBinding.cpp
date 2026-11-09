// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class AxisAlignedBox
// Source: ogre/OgreAxisAlignedBox.h class Ogre::AxisAlignedBox
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreAxisAlignedBox.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/AxisAlignedBoxBinding.h"
#include "Bindings/Ogre/Matrix3Binding.h"
#include "Bindings/Ogre/Matrix4Binding.h"
#include "Bindings/Ogre/PlaneBinding.h"
#include "Bindings/Ogre/SphereBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::AxisAlignedBox* AxisAlignedBoxBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::AxisAlignedBox>(L, idx, AxisAlignedBoxBinding::getMetatableName());
}

// Methods

// Ogre::AxisAlignedBox::getMinimum() -> Ogre::Vector3 &  [OgreAxisAlignedBox.h:157, inline]
int AxisAlignedBoxBinding::getMinimum(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3& result = self->getMinimum();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::getMinimum: %s", error.c_str());
}

// Ogre::AxisAlignedBox::getMaximum() -> Ogre::Vector3 &  [OgreAxisAlignedBox.h:172, inline]
int AxisAlignedBoxBinding::getMaximum(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3& result = self->getMaximum();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::getMaximum: %s", error.c_str());
}

// Ogre::AxisAlignedBox::setMinimum(const Ogre::Vector3 & vec) -> void  [OgreAxisAlignedBox.h:180, inline]
static int AxisAlignedBox_setMinimum_0(lua_State* L, Ogre::AxisAlignedBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 vec;
        checkVector3(L, 2, vec);
        self->setMinimum(vec);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::setMinimum: %s", error.c_str());
}

// Ogre::AxisAlignedBox::setMinimum(Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreAxisAlignedBox.h:186, inline]
static int AxisAlignedBox_setMinimum_1(lua_State* L, Ogre::AxisAlignedBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 4);
        self->setMinimum(x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::setMinimum: %s", error.c_str());
}

// Overloads: setMinimum(Vector3 vec) and setMinimum(number x, number y, number z).
int AxisAlignedBoxBinding::setMinimum(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return AxisAlignedBox_setMinimum_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return AxisAlignedBox_setMinimum_1(L, self, argc);
    return luaL_error(L, "Ogre::AxisAlignedBox::setMinimum: no matching overload; expected setMinimum(Vector3 vec) or setMinimum(number x, number y, number z)");
}

// Ogre::AxisAlignedBox::setMinimumX(Ogre::Real x) -> void  [OgreAxisAlignedBox.h:197, inline]
int AxisAlignedBoxBinding::setMinimumX(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        self->setMinimumX(x);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::setMinimumX: %s", error.c_str());
}

// Ogre::AxisAlignedBox::setMinimumY(Ogre::Real y) -> void  [OgreAxisAlignedBox.h:202, inline]
int AxisAlignedBoxBinding::setMinimumY(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 2);
        self->setMinimumY(y);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::setMinimumY: %s", error.c_str());
}

// Ogre::AxisAlignedBox::setMinimumZ(Ogre::Real z) -> void  [OgreAxisAlignedBox.h:207, inline]
int AxisAlignedBoxBinding::setMinimumZ(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 2);
        self->setMinimumZ(z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::setMinimumZ: %s", error.c_str());
}

// Ogre::AxisAlignedBox::setMaximum(const Ogre::Vector3 & vec) -> void  [OgreAxisAlignedBox.h:214, inline]
static int AxisAlignedBox_setMaximum_0(lua_State* L, Ogre::AxisAlignedBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 vec;
        checkVector3(L, 2, vec);
        self->setMaximum(vec);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::setMaximum: %s", error.c_str());
}

// Ogre::AxisAlignedBox::setMaximum(Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreAxisAlignedBox.h:220, inline]
static int AxisAlignedBox_setMaximum_1(lua_State* L, Ogre::AxisAlignedBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 4);
        self->setMaximum(x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::setMaximum: %s", error.c_str());
}

// Overloads: setMaximum(Vector3 vec) and setMaximum(number x, number y, number z).
int AxisAlignedBoxBinding::setMaximum(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return AxisAlignedBox_setMaximum_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return AxisAlignedBox_setMaximum_1(L, self, argc);
    return luaL_error(L, "Ogre::AxisAlignedBox::setMaximum: no matching overload; expected setMaximum(Vector3 vec) or setMaximum(number x, number y, number z)");
}

// Ogre::AxisAlignedBox::setMaximumX(Ogre::Real x) -> void  [OgreAxisAlignedBox.h:231, inline]
int AxisAlignedBoxBinding::setMaximumX(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        self->setMaximumX(x);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::setMaximumX: %s", error.c_str());
}

// Ogre::AxisAlignedBox::setMaximumY(Ogre::Real y) -> void  [OgreAxisAlignedBox.h:236, inline]
int AxisAlignedBoxBinding::setMaximumY(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 2);
        self->setMaximumY(y);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::setMaximumY: %s", error.c_str());
}

// Ogre::AxisAlignedBox::setMaximumZ(Ogre::Real z) -> void  [OgreAxisAlignedBox.h:241, inline]
int AxisAlignedBoxBinding::setMaximumZ(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 2);
        self->setMaximumZ(z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::setMaximumZ: %s", error.c_str());
}

// Ogre::AxisAlignedBox::setExtents(const Ogre::Vector3 & min, const Ogre::Vector3 & max) -> void  [OgreAxisAlignedBox.h:248, inline]
static int AxisAlignedBox_setExtents_0(lua_State* L, Ogre::AxisAlignedBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 min;
        checkVector3(L, 2, min);
        Ogre::Vector3 max;
        checkVector3(L, 3, max);
        self->setExtents(min, max);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::setExtents: %s", error.c_str());
}

// Ogre::AxisAlignedBox::setExtents(Ogre::Real mx, Ogre::Real my, Ogre::Real mz, Ogre::Real Mx, Ogre::Real My, Ogre::Real Mz) -> void  [OgreAxisAlignedBox.h:258, inline]
static int AxisAlignedBox_setExtents_1(lua_State* L, Ogre::AxisAlignedBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real mx = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real my = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real mz = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real Mx = (Ogre::Real)luaL_checknumber(L, 5);
        Ogre::Real My = (Ogre::Real)luaL_checknumber(L, 6);
        Ogre::Real Mz = (Ogre::Real)luaL_checknumber(L, 7);
        self->setExtents(mx, my, mz, Mx, My, Mz);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::setExtents: %s", error.c_str());
}

// Overloads: setExtents(Vector3 min, Vector3 max) and setExtents(number mx, number my, number mz, number Mx, number My, number Mz).
int AxisAlignedBoxBinding::setExtents(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 2 && lua_istable(L, 2) && lua_istable(L, 3)) return AxisAlignedBox_setExtents_0(L, self, argc);
    if (argc == 6 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TNUMBER) return AxisAlignedBox_setExtents_1(L, self, argc);
    return luaL_error(L, "Ogre::AxisAlignedBox::setExtents: no matching overload; expected setExtents(Vector3 min, Vector3 max) or setExtents(number mx, number my, number mz, number Mx, number My, number Mz)");
}

// Ogre::AxisAlignedBox::getCorner(Ogre::AxisAlignedBox::CornerEnum cornerToGet) const -> Ogre::Vector3  [OgreAxisAlignedBox.h:328, inline]
int AxisAlignedBoxBinding::getCorner(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::AxisAlignedBox::CornerEnum cornerToGet = (Ogre::AxisAlignedBox::CornerEnum)luaL_checkinteger(L, 2);
        Ogre::Vector3 result = self->getCorner(cornerToGet);
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::getCorner: %s", error.c_str());
}

// Ogre::AxisAlignedBox::merge(const Ogre::AxisAlignedBox & rhs) -> void  [OgreAxisAlignedBox.h:378, inline]
static int AxisAlignedBox_merge_0(lua_State* L, Ogre::AxisAlignedBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::AxisAlignedBox rhs = *checkObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName());
        self->merge(rhs);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::merge: %s", error.c_str());
}

// Ogre::AxisAlignedBox::merge(const Ogre::Vector3 & point) -> void  [OgreAxisAlignedBox.h:410, inline]
static int AxisAlignedBox_merge_1(lua_State* L, Ogre::AxisAlignedBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 point;
        checkVector3(L, 2, point);
        self->merge(point);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::merge: %s", error.c_str());
}

// Overloads: merge(AxisAlignedBox rhs) and merge(Vector3 point).
int AxisAlignedBoxBinding::merge(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName()) != nullptr) return AxisAlignedBox_merge_0(L, self, argc);
    if (argc == 1 && lua_istable(L, 2)) return AxisAlignedBox_merge_1(L, self, argc);
    return luaL_error(L, "Ogre::AxisAlignedBox::merge: no matching overload; expected merge(AxisAlignedBox rhs) or merge(Vector3 point)");
}

// Ogre::AxisAlignedBox::transform(const Ogre::Matrix4 & matrix) -> void  [OgreAxisAlignedBox.h:439, inline]
int AxisAlignedBoxBinding::transform(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix4 matrix;
        if (!Matrix4Binding::read(L, 2, matrix)) return luaL_argerror(L, 2, "Ogre.Matrix4 or Ogre.Matrix3 or Quaternion expected");
        self->transform(matrix);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::transform: %s", error.c_str());
}

// Ogre::AxisAlignedBox::transformAffine(const Ogre::Matrix4 & m) -> void  [OgreAxisAlignedBox.h:506, inline]
int AxisAlignedBoxBinding::transformAffine(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix4 m;
        if (!Matrix4Binding::read(L, 2, m)) return luaL_argerror(L, 2, "Ogre.Matrix4 or Ogre.Matrix3 or Quaternion expected");
        self->transformAffine(m);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::transformAffine: %s", error.c_str());
}

// Ogre::AxisAlignedBox::setNull() -> void  [OgreAxisAlignedBox.h:528, inline]
int AxisAlignedBoxBinding::setNull(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->setNull();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::setNull: %s", error.c_str());
}

// Ogre::AxisAlignedBox::isNull() const -> bool  [OgreAxisAlignedBox.h:535, inline]
int AxisAlignedBoxBinding::isNull(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isNull();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::isNull: %s", error.c_str());
}

// Ogre::AxisAlignedBox::isFinite() const -> bool  [OgreAxisAlignedBox.h:542, inline]
int AxisAlignedBoxBinding::isFinite(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isFinite();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::isFinite: %s", error.c_str());
}

// Ogre::AxisAlignedBox::setInfinite() -> void  [OgreAxisAlignedBox.h:549, inline]
int AxisAlignedBoxBinding::setInfinite(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->setInfinite();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::setInfinite: %s", error.c_str());
}

// Ogre::AxisAlignedBox::isInfinite() const -> bool  [OgreAxisAlignedBox.h:556, inline]
int AxisAlignedBoxBinding::isInfinite(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isInfinite();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::isInfinite: %s", error.c_str());
}

// Ogre::AxisAlignedBox::intersects(const Ogre::AxisAlignedBox & b2) const -> bool  [OgreAxisAlignedBox.h:562, inline]
static int AxisAlignedBox_intersects_0(lua_State* L, Ogre::AxisAlignedBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::AxisAlignedBox b2 = *checkObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName());
        bool result = self->intersects(b2);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::intersects: %s", error.c_str());
}

// Ogre::AxisAlignedBox::intersects(const Ogre::Sphere & s) const -> bool  [OgreAxisAlignedBox.h:662, inline]
static int AxisAlignedBox_intersects_1(lua_State* L, Ogre::AxisAlignedBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Sphere s = *checkObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName());
        bool result = self->intersects(s);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::intersects: %s", error.c_str());
}

// Ogre::AxisAlignedBox::intersects(const Ogre::Plane & p) const -> bool  [OgreAxisAlignedBox.h:667, inline]
static int AxisAlignedBox_intersects_2(lua_State* L, Ogre::AxisAlignedBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Plane p = *checkObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName());
        bool result = self->intersects(p);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::intersects: %s", error.c_str());
}

// Ogre::AxisAlignedBox::intersects(const Ogre::Vector3 & v) const -> bool  [OgreAxisAlignedBox.h:672, inline]
static int AxisAlignedBox_intersects_3(lua_State* L, Ogre::AxisAlignedBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 v;
        checkVector3(L, 2, v);
        bool result = self->intersects(v);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::intersects: %s", error.c_str());
}

// Overloads: intersects(AxisAlignedBox b2), intersects(Sphere s), intersects(Plane p) and intersects(Vector3 v).
int AxisAlignedBoxBinding::intersects(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName()) != nullptr) return AxisAlignedBox_intersects_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName()) != nullptr) return AxisAlignedBox_intersects_1(L, self, argc);
    if (argc == 1 && testObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName()) != nullptr) return AxisAlignedBox_intersects_2(L, self, argc);
    if (argc == 1 && lua_istable(L, 2)) return AxisAlignedBox_intersects_3(L, self, argc);
    return luaL_error(L, "Ogre::AxisAlignedBox::intersects: no matching overload; expected intersects(AxisAlignedBox b2) or intersects(Sphere s) or intersects(Plane p) or intersects(Vector3 v)");
}

// Ogre::AxisAlignedBox::intersection(const Ogre::AxisAlignedBox & b2) const -> Ogre::AxisAlignedBox  [OgreAxisAlignedBox.h:593, inline]
int AxisAlignedBoxBinding::intersection(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::AxisAlignedBox b2 = *checkObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName());
        Ogre::AxisAlignedBox result = self->intersection(b2);
        pushValue<Ogre::AxisAlignedBox>(L, result, AxisAlignedBoxBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::intersection: %s", error.c_str());
}

// Ogre::AxisAlignedBox::volume() const -> Ogre::Real  [OgreAxisAlignedBox.h:626, inline]
int AxisAlignedBoxBinding::volume(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->volume();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::volume: %s", error.c_str());
}

// Ogre::AxisAlignedBox::scale(const Ogre::Vector3 & s) -> void  [OgreAxisAlignedBox.h:649, inline]
int AxisAlignedBoxBinding::scale(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 s;
        checkVector3(L, 2, s);
        self->scale(s);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::scale: %s", error.c_str());
}

// Ogre::AxisAlignedBox::getCenter() const -> Ogre::Vector3  [OgreAxisAlignedBox.h:693, inline]
int AxisAlignedBoxBinding::getCenter(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getCenter();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::getCenter: %s", error.c_str());
}

// Ogre::AxisAlignedBox::getSize() const -> Ogre::Vector3  [OgreAxisAlignedBox.h:703, inline]
int AxisAlignedBoxBinding::getSize(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getSize();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::getSize: %s", error.c_str());
}

// Ogre::AxisAlignedBox::getHalfSize() const -> Ogre::Vector3  [OgreAxisAlignedBox.h:725, inline]
int AxisAlignedBoxBinding::getHalfSize(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getHalfSize();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::getHalfSize: %s", error.c_str());
}

// Ogre::AxisAlignedBox::contains(const Ogre::AxisAlignedBox & other) const -> bool  [OgreAxisAlignedBox.h:799, inline]
static int AxisAlignedBox_contains_0(lua_State* L, Ogre::AxisAlignedBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::AxisAlignedBox other = *checkObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName());
        bool result = self->contains(other);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::contains: %s", error.c_str());
}

// Ogre::AxisAlignedBox::contains(const Ogre::Vector3 & v) const -> bool  [OgreAxisAlignedBox.h:749, inline]
static int AxisAlignedBox_contains_1(lua_State* L, Ogre::AxisAlignedBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 v;
        checkVector3(L, 2, v);
        bool result = self->contains(v);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::contains: %s", error.c_str());
}

// Overloads: contains(AxisAlignedBox other) and contains(Vector3 v).
int AxisAlignedBoxBinding::contains(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName()) != nullptr) return AxisAlignedBox_contains_0(L, self, argc);
    if (argc == 1 && lua_istable(L, 2)) return AxisAlignedBox_contains_1(L, self, argc);
    return luaL_error(L, "Ogre::AxisAlignedBox::contains: no matching overload; expected contains(AxisAlignedBox other) or contains(Vector3 v)");
}

// Ogre::AxisAlignedBox::squaredDistance(const Ogre::Vector3 & v) const -> Ogre::Real  [OgreAxisAlignedBox.h:763, inline]
int AxisAlignedBoxBinding::squaredDistance(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 v;
        checkVector3(L, 2, v);
        Ogre::Real result = self->squaredDistance(v);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::squaredDistance: %s", error.c_str());
}

// Ogre::AxisAlignedBox::distance(const Ogre::Vector3 & v) const -> Ogre::Real  [OgreAxisAlignedBox.h:792, inline]
int AxisAlignedBoxBinding::distance(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 v;
        checkVector3(L, 2, v);
        Ogre::Real result = self->distance(v);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::distance: %s", error.c_str());
}

// Ogre::AxisAlignedBox::operator==(const Ogre::AxisAlignedBox & rhs) const -> bool  [OgreAxisAlignedBox.h:817, inline]
int AxisAlignedBoxBinding::operator_eq(lua_State* L)
{
    Ogre::AxisAlignedBox* self = AxisAlignedBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::AxisAlignedBox rhs = *checkObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName());
        bool result = (*self) == rhs;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AxisAlignedBox::operator==: %s", error.c_str());
}

// Statics and constructors

// Ogre::AxisAlignedBox::AxisAlignedBox() -> void  [OgreAxisAlignedBox.h:90, inline]
static int AxisAlignedBox_AxisAlignedBox_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::AxisAlignedBox constructed = Ogre::AxisAlignedBox();
        pushValue<Ogre::AxisAlignedBox>(L, constructed, AxisAlignedBoxBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.AxisAlignedBox: %s", error.c_str());
}

// Ogre::AxisAlignedBox::AxisAlignedBox(const Ogre::AxisAlignedBox & rkBox) -> void  [OgreAxisAlignedBox.h:104, inline]
static int AxisAlignedBox_AxisAlignedBox_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::AxisAlignedBox rkBox = *checkObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName());
        Ogre::AxisAlignedBox constructed = Ogre::AxisAlignedBox(rkBox);
        pushValue<Ogre::AxisAlignedBox>(L, constructed, AxisAlignedBoxBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.AxisAlignedBox: %s", error.c_str());
}

// Ogre::AxisAlignedBox::AxisAlignedBox(Ogre::AxisAlignedBox::Extent e) -> void  [OgreAxisAlignedBox.h:97, inline]
static int AxisAlignedBox_AxisAlignedBox_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::AxisAlignedBox::Extent e = (Ogre::AxisAlignedBox::Extent)luaL_checkinteger(L, 2);
        Ogre::AxisAlignedBox constructed = Ogre::AxisAlignedBox(e);
        pushValue<Ogre::AxisAlignedBox>(L, constructed, AxisAlignedBoxBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.AxisAlignedBox: %s", error.c_str());
}

// Ogre::AxisAlignedBox::AxisAlignedBox(const Ogre::Vector3 & min, const Ogre::Vector3 & max) -> void  [OgreAxisAlignedBox.h:115, inline]
static int AxisAlignedBox_AxisAlignedBox_3(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 min;
        checkVector3(L, 2, min);
        Ogre::Vector3 max;
        checkVector3(L, 3, max);
        Ogre::AxisAlignedBox constructed = Ogre::AxisAlignedBox(min, max);
        pushValue<Ogre::AxisAlignedBox>(L, constructed, AxisAlignedBoxBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.AxisAlignedBox: %s", error.c_str());
}

// Ogre::AxisAlignedBox::AxisAlignedBox(Ogre::Real mx, Ogre::Real my, Ogre::Real mz, Ogre::Real Mx, Ogre::Real My, Ogre::Real Mz) -> void  [OgreAxisAlignedBox.h:120, inline]
static int AxisAlignedBox_AxisAlignedBox_4(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real mx = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real my = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real mz = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real Mx = (Ogre::Real)luaL_checknumber(L, 5);
        Ogre::Real My = (Ogre::Real)luaL_checknumber(L, 6);
        Ogre::Real Mz = (Ogre::Real)luaL_checknumber(L, 7);
        Ogre::AxisAlignedBox constructed = Ogre::AxisAlignedBox(mx, my, mz, Mx, My, Mz);
        pushValue<Ogre::AxisAlignedBox>(L, constructed, AxisAlignedBoxBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.AxisAlignedBox: %s", error.c_str());
}

// Overloads: AxisAlignedBox(), AxisAlignedBox(AxisAlignedBox rkBox), AxisAlignedBox(Extent e), AxisAlignedBox(Vector3 min, Vector3 max) and AxisAlignedBox(number mx, number my, number mz, number Mx, number My, number Mz).
int AxisAlignedBoxBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return AxisAlignedBox_AxisAlignedBox_0(L, argc);
    if (argc == 1 && testObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName()) != nullptr) return AxisAlignedBox_AxisAlignedBox_1(L, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return AxisAlignedBox_AxisAlignedBox_2(L, argc);
    if (argc == 2 && lua_istable(L, 2) && lua_istable(L, 3)) return AxisAlignedBox_AxisAlignedBox_3(L, argc);
    if (argc == 6 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TNUMBER) return AxisAlignedBox_AxisAlignedBox_4(L, argc);
    return luaL_error(L, "Ogre.AxisAlignedBox: no matching constructor; expected AxisAlignedBox() or AxisAlignedBox(AxisAlignedBox rkBox) or AxisAlignedBox(Extent e) or AxisAlignedBox(Vector3 min, Vector3 max) or AxisAlignedBox(number mx, number my, number mz, number Mx, number My, number Mz)");
}

static int AxisAlignedBox_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "BOX_NULL") == 0)
    {
        pushValue<Ogre::AxisAlignedBox>(L, Ogre::AxisAlignedBox::BOX_NULL, AxisAlignedBoxBinding::getMetatableName());
        return 1;
    }
    if (strcmp(key, "BOX_INFINITE") == 0)
    {
        pushValue<Ogre::AxisAlignedBox>(L, Ogre::AxisAlignedBox::BOX_INFINITE, AxisAlignedBoxBinding::getMetatableName());
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 127: Ogre::AxisAlignedBox & operator_assign(...) - operator
  line 300: const Ogre::Vector3 * getAllCorners(...) - raw pointer argument or return
  line 831: bool operator_ne(...) - operator
*/

// Registration

int AxisAlignedBoxBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.AxisAlignedBox", (void*)getInstance(L, 1));
}

void AxisAlignedBoxBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::AxisAlignedBox> },
        { "__tostring", AxisAlignedBoxBinding::tostring },
        { "__eq", AxisAlignedBoxBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getMinimum", AxisAlignedBoxBinding::getMinimum },
        { "getMaximum", AxisAlignedBoxBinding::getMaximum },
        { "setMinimum", AxisAlignedBoxBinding::setMinimum },
        { "setMinimumX", AxisAlignedBoxBinding::setMinimumX },
        { "setMinimumY", AxisAlignedBoxBinding::setMinimumY },
        { "setMinimumZ", AxisAlignedBoxBinding::setMinimumZ },
        { "setMaximum", AxisAlignedBoxBinding::setMaximum },
        { "setMaximumX", AxisAlignedBoxBinding::setMaximumX },
        { "setMaximumY", AxisAlignedBoxBinding::setMaximumY },
        { "setMaximumZ", AxisAlignedBoxBinding::setMaximumZ },
        { "setExtents", AxisAlignedBoxBinding::setExtents },
        { "getCorner", AxisAlignedBoxBinding::getCorner },
        { "merge", AxisAlignedBoxBinding::merge },
        { "transform", AxisAlignedBoxBinding::transform },
        { "transformAffine", AxisAlignedBoxBinding::transformAffine },
        { "setNull", AxisAlignedBoxBinding::setNull },
        { "isNull", AxisAlignedBoxBinding::isNull },
        { "isFinite", AxisAlignedBoxBinding::isFinite },
        { "setInfinite", AxisAlignedBoxBinding::setInfinite },
        { "isInfinite", AxisAlignedBoxBinding::isInfinite },
        { "intersects", AxisAlignedBoxBinding::intersects },
        { "intersection", AxisAlignedBoxBinding::intersection },
        { "volume", AxisAlignedBoxBinding::volume },
        { "scale", AxisAlignedBoxBinding::scale },
        { "getCenter", AxisAlignedBoxBinding::getCenter },
        { "getSize", AxisAlignedBoxBinding::getSize },
        { "getHalfSize", AxisAlignedBoxBinding::getHalfSize },
        { "contains", AxisAlignedBoxBinding::contains },
        { "squaredDistance", AxisAlignedBoxBinding::squaredDistance },
        { "distance", AxisAlignedBoxBinding::distance },
        { "operator_eq", AxisAlignedBoxBinding::operator_eq },
        { 0, 0 }
    };

    registerClass(
        L,
        AxisAlignedBoxBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, AxisAlignedBoxBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.AxisAlignedBox");
    registerConstructor(L, AxisAlignedBoxBinding::construct);
    lua_getmetatable(L, -1);
    lua_pushcfunction(L, AxisAlignedBox_class_index);
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);
    lua_pop(L, 1);
}

} // namespace KenshiLua
