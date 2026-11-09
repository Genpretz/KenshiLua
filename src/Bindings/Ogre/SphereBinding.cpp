// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Sphere
// Source: ogre/OgreSphere.h class Ogre::Sphere
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSphere.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/SphereBinding.h"
#include "Bindings/Ogre/AxisAlignedBoxBinding.h"
#include "Bindings/Ogre/PlaneBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Sphere* SphereBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Sphere>(L, idx, SphereBinding::getMetatableName());
}

// Methods

// Ogre::Sphere::getRadius() const -> Ogre::Real  [OgreSphere.h:67, inline]
int SphereBinding::getRadius(lua_State* L)
{
    Ogre::Sphere* self = SphereBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getRadius();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Sphere::getRadius: %s", error.c_str());
}

// Ogre::Sphere::setRadius(Ogre::Real radius) -> void  [OgreSphere.h:70, inline]
int SphereBinding::setRadius(lua_State* L)
{
    Ogre::Sphere* self = SphereBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real radius = (Ogre::Real)luaL_checknumber(L, 2);
        self->setRadius(radius);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Sphere::setRadius: %s", error.c_str());
}

// Ogre::Sphere::getCenter() const -> const Ogre::Vector3 &  [OgreSphere.h:73, inline]
int SphereBinding::getCenter(lua_State* L)
{
    Ogre::Sphere* self = SphereBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Vector3& result = self->getCenter();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Sphere::getCenter: %s", error.c_str());
}

// Ogre::Sphere::setCenter(const Ogre::Vector3 & center) -> void  [OgreSphere.h:76, inline]
int SphereBinding::setCenter(lua_State* L)
{
    Ogre::Sphere* self = SphereBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 center;
        checkVector3(L, 2, center);
        self->setCenter(center);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Sphere::setCenter: %s", error.c_str());
}

// Ogre::Sphere::intersects(const Ogre::Sphere & s) const -> bool  [OgreSphere.h:79, inline]
static int Sphere_intersects_0(lua_State* L, Ogre::Sphere* self, int argc)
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
    return luaL_error(L, "Ogre::Sphere::intersects: %s", error.c_str());
}

// Ogre::Sphere::intersects(const Ogre::AxisAlignedBox & box) const -> bool  [OgreSphere.h:85, inline]
static int Sphere_intersects_1(lua_State* L, Ogre::Sphere* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::AxisAlignedBox box = *checkObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName());
        bool result = self->intersects(box);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Sphere::intersects: %s", error.c_str());
}

// Ogre::Sphere::intersects(const Ogre::Plane & plane) const -> bool  [OgreSphere.h:90, inline]
static int Sphere_intersects_2(lua_State* L, Ogre::Sphere* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Plane plane = *checkObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName());
        bool result = self->intersects(plane);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Sphere::intersects: %s", error.c_str());
}

// Ogre::Sphere::intersects(const Ogre::Vector3 & v) const -> bool  [OgreSphere.h:95, inline]
static int Sphere_intersects_3(lua_State* L, Ogre::Sphere* self, int argc)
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
    return luaL_error(L, "Ogre::Sphere::intersects: %s", error.c_str());
}

// Overloads: intersects(Sphere s), intersects(AxisAlignedBox box), intersects(Plane plane) and intersects(Vector3 v).
int SphereBinding::intersects(lua_State* L)
{
    Ogre::Sphere* self = SphereBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName()) != nullptr) return Sphere_intersects_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName()) != nullptr) return Sphere_intersects_1(L, self, argc);
    if (argc == 1 && testObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName()) != nullptr) return Sphere_intersects_2(L, self, argc);
    if (argc == 1 && lua_istable(L, 2)) return Sphere_intersects_3(L, self, argc);
    return luaL_error(L, "Ogre::Sphere::intersects: no matching overload; expected intersects(Sphere s) or intersects(AxisAlignedBox box) or intersects(Plane plane) or intersects(Vector3 v)");
}

// Ogre::Sphere::merge(const Ogre::Sphere & oth) -> void  [OgreSphere.h:100, inline]
int SphereBinding::merge(lua_State* L)
{
    Ogre::Sphere* self = SphereBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Sphere oth = *checkObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName());
        self->merge(oth);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Sphere::merge: %s", error.c_str());
}

// Statics and constructors

// Ogre::Sphere::Sphere() -> void  [OgreSphere.h:58, inline]
static int Sphere_Sphere_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Sphere constructed = Ogre::Sphere();
        pushValue<Ogre::Sphere>(L, constructed, SphereBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Sphere: %s", error.c_str());
}

// Ogre::Sphere::Sphere(const Ogre::Sphere & other) -> void  [OgreSphere.h:51, inline]
static int Sphere_Sphere_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Sphere other = *checkObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName());
        Ogre::Sphere constructed = Ogre::Sphere(other);
        pushValue<Ogre::Sphere>(L, constructed, SphereBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Sphere: %s", error.c_str());
}

// Ogre::Sphere::Sphere(const Ogre::Vector3 & center, Ogre::Real radius) -> void  [OgreSphere.h:63, inline]
static int Sphere_Sphere_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 center;
        checkVector3(L, 2, center);
        Ogre::Real radius = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Sphere constructed = Ogre::Sphere(center, radius);
        pushValue<Ogre::Sphere>(L, constructed, SphereBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Sphere: %s", error.c_str());
}

// Overloads: Sphere(), Sphere(Sphere other) and Sphere(Vector3 center, number radius).
int SphereBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Sphere_Sphere_0(L, argc);
    if (argc == 1 && testObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName()) != nullptr) return Sphere_Sphere_1(L, argc);
    if (argc == 2 && lua_istable(L, 2) && lua_type(L, 3) == LUA_TNUMBER) return Sphere_Sphere_2(L, argc);
    return luaL_error(L, "Ogre.Sphere: no matching constructor; expected Sphere() or Sphere(Sphere other) or Sphere(Vector3 center, number radius)");
}

// Registration

int SphereBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Sphere", (void*)getInstance(L, 1));
}

void SphereBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::Sphere> },
        { "__tostring", SphereBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getRadius", SphereBinding::getRadius },
        { "setRadius", SphereBinding::setRadius },
        { "getCenter", SphereBinding::getCenter },
        { "setCenter", SphereBinding::setCenter },
        { "intersects", SphereBinding::intersects },
        { "merge", SphereBinding::merge },
        { 0, 0 }
    };

    registerClass(
        L,
        SphereBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, SphereBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Sphere");
    registerConstructor(L, SphereBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
