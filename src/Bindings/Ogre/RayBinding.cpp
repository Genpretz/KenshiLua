// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Ray
// Source: ogre/OgreRay.h class Ogre::Ray
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreRay.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/RayBinding.h"
#include "Bindings/Ogre/AxisAlignedBoxBinding.h"
#include "Bindings/Ogre/PlaneBinding.h"
#include "Bindings/Ogre/PlaneBoundedVolumeBinding.h"
#include "Bindings/Ogre/SphereBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Ray* RayBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Ray>(L, idx, RayBinding::getMetatableName());
}

// Methods

// Ogre::Ray::setOrigin(const Ogre::Vector3 & origin) -> void  [OgreRay.h:56, inline]
int RayBinding::setOrigin(lua_State* L)
{
    Ogre::Ray* self = RayBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 origin;
        checkVector3(L, 2, origin);
        self->setOrigin(origin);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Ray::setOrigin: %s", error.c_str());
}

// Ogre::Ray::getOrigin() const -> const Ogre::Vector3 &  [OgreRay.h:58, inline]
int RayBinding::getOrigin(lua_State* L)
{
    Ogre::Ray* self = RayBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Vector3& result = self->getOrigin();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Ray::getOrigin: %s", error.c_str());
}

// Ogre::Ray::setDirection(const Ogre::Vector3 & dir) -> void  [OgreRay.h:61, inline]
int RayBinding::setDirection(lua_State* L)
{
    Ogre::Ray* self = RayBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 dir;
        checkVector3(L, 2, dir);
        self->setDirection(dir);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Ray::setDirection: %s", error.c_str());
}

// Ogre::Ray::getDirection() const -> const Ogre::Vector3 &  [OgreRay.h:63, inline]
int RayBinding::getDirection(lua_State* L)
{
    Ogre::Ray* self = RayBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Vector3& result = self->getDirection();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Ray::getDirection: %s", error.c_str());
}

// Ogre::Ray::getPoint(Ogre::Real t) const -> Ogre::Vector3  [OgreRay.h:66, inline]
int RayBinding::getPoint(lua_State* L)
{
    Ogre::Ray* self = RayBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real t = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector3 result = self->getPoint(t);
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Ray::getPoint: %s", error.c_str());
}

// Ogre::Ray::operator*(Ogre::Real t) const -> Ogre::Vector3  [OgreRay.h:71, inline]
int RayBinding::operator_mul(lua_State* L)
{
    Ogre::Ray* self = RayBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real t = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Vector3 result = (*self) * t;
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Ray::operator*: %s", error.c_str());
}

// Ogre::Ray::intersects(const Ogre::Plane & p) const -> std::pair<bool, Ogre::Real>  [OgreRay.h:81, inline]
static int Ray_intersects_0(lua_State* L, Ogre::Ray* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Plane p = *checkObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName());
        std::pair<bool, Ogre::Real> result = self->intersects(p);
        lua_createtable(L, 0, 2);
        lua_pushboolean(L, result.first ? 1 : 0);
        lua_setfield(L, -2, "first");
        lua_pushnumber(L, (lua_Number)result.second);
        lua_setfield(L, -2, "second");
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Ray::intersects: %s", error.c_str());
}

// Ogre::Ray::intersects(const Ogre::PlaneBoundedVolume & p) const -> std::pair<bool, Ogre::Real>  [OgreRay.h:91, inline]
static int Ray_intersects_1(lua_State* L, Ogre::Ray* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::PlaneBoundedVolume p = *checkObject<Ogre::PlaneBoundedVolume>(L, 2, PlaneBoundedVolumeBinding::getMetatableName());
        std::pair<bool, Ogre::Real> result = self->intersects(p);
        lua_createtable(L, 0, 2);
        lua_pushboolean(L, result.first ? 1 : 0);
        lua_setfield(L, -2, "first");
        lua_pushnumber(L, (lua_Number)result.second);
        lua_setfield(L, -2, "second");
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Ray::intersects: %s", error.c_str());
}

// Ogre::Ray::intersects(const Ogre::Sphere & s) const -> std::pair<bool, Ogre::Real>  [OgreRay.h:101, inline]
static int Ray_intersects_2(lua_State* L, Ogre::Ray* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Sphere s = *checkObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName());
        std::pair<bool, Ogre::Real> result = self->intersects(s);
        lua_createtable(L, 0, 2);
        lua_pushboolean(L, result.first ? 1 : 0);
        lua_setfield(L, -2, "first");
        lua_pushnumber(L, (lua_Number)result.second);
        lua_setfield(L, -2, "second");
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Ray::intersects: %s", error.c_str());
}

// Ogre::Ray::intersects(const Ogre::AxisAlignedBox & box) const -> std::pair<bool, Ogre::Real>  [OgreRay.h:111, inline]
static int Ray_intersects_3(lua_State* L, Ogre::Ray* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::AxisAlignedBox box = *checkObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName());
        std::pair<bool, Ogre::Real> result = self->intersects(box);
        lua_createtable(L, 0, 2);
        lua_pushboolean(L, result.first ? 1 : 0);
        lua_setfield(L, -2, "first");
        lua_pushnumber(L, (lua_Number)result.second);
        lua_setfield(L, -2, "second");
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Ray::intersects: %s", error.c_str());
}

// Overloads: intersects(Plane p), intersects(PlaneBoundedVolume p), intersects(Sphere s) and intersects(AxisAlignedBox box).
int RayBinding::intersects(lua_State* L)
{
    Ogre::Ray* self = RayBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName()) != nullptr) return Ray_intersects_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::PlaneBoundedVolume>(L, 2, PlaneBoundedVolumeBinding::getMetatableName()) != nullptr) return Ray_intersects_1(L, self, argc);
    if (argc == 1 && testObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName()) != nullptr) return Ray_intersects_2(L, self, argc);
    if (argc == 1 && testObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName()) != nullptr) return Ray_intersects_3(L, self, argc);
    return luaL_error(L, "Ogre::Ray::intersects: no matching overload; expected intersects(Plane p) or intersects(PlaneBoundedVolume p) or intersects(Sphere s) or intersects(AxisAlignedBox box)");
}

// Statics and constructors

// Ogre::Ray::Ray() -> void  [OgreRay.h:51, inline]
static int Ray_Ray_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Ray constructed = Ogre::Ray();
        pushValue<Ogre::Ray>(L, constructed, RayBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Ray: %s", error.c_str());
}

// Ogre::Ray::Ray(const Ogre::Ray & other) -> void  [OgreRay.h:45, inline]
static int Ray_Ray_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Ray other = *checkObject<Ogre::Ray>(L, 2, RayBinding::getMetatableName());
        Ogre::Ray constructed = Ogre::Ray(other);
        pushValue<Ogre::Ray>(L, constructed, RayBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Ray: %s", error.c_str());
}

// Ogre::Ray::Ray(const Ogre::Vector3 & origin, const Ogre::Vector3 & direction) -> void  [OgreRay.h:52, inline]
static int Ray_Ray_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 origin;
        checkVector3(L, 2, origin);
        Ogre::Vector3 direction;
        checkVector3(L, 3, direction);
        Ogre::Ray constructed = Ogre::Ray(origin, direction);
        pushValue<Ogre::Ray>(L, constructed, RayBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Ray: %s", error.c_str());
}

// Overloads: Ray(), Ray(Ray other) and Ray(Vector3 origin, Vector3 direction).
int RayBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Ray_Ray_0(L, argc);
    if (argc == 1 && testObject<Ogre::Ray>(L, 2, RayBinding::getMetatableName()) != nullptr) return Ray_Ray_1(L, argc);
    if (argc == 2 && lua_istable(L, 2) && lua_istable(L, 3)) return Ray_Ray_2(L, argc);
    return luaL_error(L, "Ogre.Ray: no matching constructor; expected Ray() or Ray(Ray other) or Ray(Vector3 origin, Vector3 direction)");
}

// Registration

int RayBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Ray", (void*)getInstance(L, 1));
}

void RayBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::Ray> },
        { "__tostring", RayBinding::tostring },
        { "__mul", RayBinding::operator_mul },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setOrigin", RayBinding::setOrigin },
        { "getOrigin", RayBinding::getOrigin },
        { "setDirection", RayBinding::setDirection },
        { "getDirection", RayBinding::getDirection },
        { "getPoint", RayBinding::getPoint },
        { "operator_mul", RayBinding::operator_mul },
        { "intersects", RayBinding::intersects },
        { 0, 0 }
    };

    registerClass(
        L,
        RayBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, RayBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Ray");
    registerConstructor(L, RayBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
