// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class PlaneBoundedVolume
// Source: ogre/OgrePlaneBoundedVolume.h class Ogre::PlaneBoundedVolume
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgrePlaneBoundedVolume.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/PlaneBoundedVolumeBinding.h"
#include "Bindings/Ogre/AxisAlignedBoxBinding.h"
#include "Bindings/Ogre/RayBinding.h"
#include "Bindings/Ogre/SphereBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::PlaneBoundedVolume* PlaneBoundedVolumeBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::PlaneBoundedVolume>(L, idx, PlaneBoundedVolumeBinding::getMetatableName());
}

// Getters and setters

// Ogre::PlaneBoundedVolume::outside: Ogre::Plane::Side  [OgrePlaneBoundedVolume.h:55]
static int PlaneBoundedVolume_get_outside(lua_State* L)
{
    Ogre::PlaneBoundedVolume* self = PlaneBoundedVolumeBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->outside);
    return 1;
}

static int PlaneBoundedVolume_set_outside(lua_State* L)
{
    Ogre::PlaneBoundedVolume* self = PlaneBoundedVolumeBinding::getInstance(L, 1);
    Ogre::Plane::Side value = (Ogre::Plane::Side)luaL_checkinteger(L, 2);
    self->outside = value;
    return 0;
}

// Methods

// Ogre::PlaneBoundedVolume::intersects(const Ogre::AxisAlignedBox & box) const -> bool  [OgrePlaneBoundedVolume.h:65, inline]
static int PlaneBoundedVolume_intersects_0(lua_State* L, Ogre::PlaneBoundedVolume* self, int argc)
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
    return luaL_error(L, "Ogre::PlaneBoundedVolume::intersects: %s", error.c_str());
}

// Ogre::PlaneBoundedVolume::intersects(const Ogre::Sphere & sphere) const -> bool  [OgrePlaneBoundedVolume.h:96, inline]
static int PlaneBoundedVolume_intersects_1(lua_State* L, Ogre::PlaneBoundedVolume* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Sphere sphere = *checkObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName());
        bool result = self->intersects(sphere);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::PlaneBoundedVolume::intersects: %s", error.c_str());
}

// Ogre::PlaneBoundedVolume::intersects(const Ogre::Ray & ray) -> std::pair<bool, Ogre::Real>  [OgrePlaneBoundedVolume.h:121, inline]
static int PlaneBoundedVolume_intersects_2(lua_State* L, Ogre::PlaneBoundedVolume* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Ray ray = *checkObject<Ogre::Ray>(L, 2, RayBinding::getMetatableName());
        std::pair<bool, Ogre::Real> result = self->intersects(ray);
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
    return luaL_error(L, "Ogre::PlaneBoundedVolume::intersects: %s", error.c_str());
}

// Overloads: intersects(AxisAlignedBox box), intersects(Sphere sphere) and intersects(Ray ray).
int PlaneBoundedVolumeBinding::intersects(lua_State* L)
{
    Ogre::PlaneBoundedVolume* self = PlaneBoundedVolumeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName()) != nullptr) return PlaneBoundedVolume_intersects_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::Sphere>(L, 2, SphereBinding::getMetatableName()) != nullptr) return PlaneBoundedVolume_intersects_1(L, self, argc);
    if (argc == 1 && testObject<Ogre::Ray>(L, 2, RayBinding::getMetatableName()) != nullptr) return PlaneBoundedVolume_intersects_2(L, self, argc);
    return luaL_error(L, "Ogre::PlaneBoundedVolume::intersects: no matching overload; expected intersects(AxisAlignedBox box) or intersects(Sphere sphere) or intersects(Ray ray)");
}

// Statics and constructors

// Ogre::PlaneBoundedVolume::PlaneBoundedVolume() -> void  [OgrePlaneBoundedVolume.h:57, inline]
static int PlaneBoundedVolume_PlaneBoundedVolume_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::PlaneBoundedVolume constructed = Ogre::PlaneBoundedVolume();
        pushValue<Ogre::PlaneBoundedVolume>(L, constructed, PlaneBoundedVolumeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.PlaneBoundedVolume: %s", error.c_str());
}

// Ogre::PlaneBoundedVolume::PlaneBoundedVolume(const Ogre::PlaneBoundedVolume & other) -> void  [OgrePlaneBoundedVolume.h:49, inline]
static int PlaneBoundedVolume_PlaneBoundedVolume_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::PlaneBoundedVolume other = *checkObject<Ogre::PlaneBoundedVolume>(L, 2, PlaneBoundedVolumeBinding::getMetatableName());
        Ogre::PlaneBoundedVolume constructed = Ogre::PlaneBoundedVolume(other);
        pushValue<Ogre::PlaneBoundedVolume>(L, constructed, PlaneBoundedVolumeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.PlaneBoundedVolume: %s", error.c_str());
}

// Ogre::PlaneBoundedVolume::PlaneBoundedVolume(Ogre::Plane::Side theOutside) -> void  [OgrePlaneBoundedVolume.h:59, inline]
static int PlaneBoundedVolume_PlaneBoundedVolume_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Plane::Side theOutside = (Ogre::Plane::Side)luaL_checkinteger(L, 2);
        Ogre::PlaneBoundedVolume constructed = Ogre::PlaneBoundedVolume(theOutside);
        pushValue<Ogre::PlaneBoundedVolume>(L, constructed, PlaneBoundedVolumeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.PlaneBoundedVolume: %s", error.c_str());
}

// Overloads: PlaneBoundedVolume(), PlaneBoundedVolume(PlaneBoundedVolume other) and PlaneBoundedVolume(Side theOutside).
int PlaneBoundedVolumeBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return PlaneBoundedVolume_PlaneBoundedVolume_0(L, argc);
    if (argc == 1 && testObject<Ogre::PlaneBoundedVolume>(L, 2, PlaneBoundedVolumeBinding::getMetatableName()) != nullptr) return PlaneBoundedVolume_PlaneBoundedVolume_1(L, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return PlaneBoundedVolume_PlaneBoundedVolume_2(L, argc);
    return luaL_error(L, "Ogre.PlaneBoundedVolume: no matching constructor; expected PlaneBoundedVolume() or PlaneBoundedVolume(PlaneBoundedVolume other) or PlaneBoundedVolume(Side theOutside)");
}

/*
Skipped properties needing manual binding:
  line 54: planes (Ogre::PlaneBoundedVolume::PlaneList) - unsupported type
*/

// Registration

int PlaneBoundedVolumeBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.PlaneBoundedVolume", (void*)getInstance(L, 1));
}

void PlaneBoundedVolumeBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::PlaneBoundedVolume> },
        { "__tostring", PlaneBoundedVolumeBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "intersects", PlaneBoundedVolumeBinding::intersects },
        { 0, 0 }
    };

    registerClass(
        L,
        PlaneBoundedVolumeBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, PlaneBoundedVolumeBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "outside", PlaneBoundedVolume_get_outside);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "outside", PlaneBoundedVolume_set_outside);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.PlaneBoundedVolume");
    registerConstructor(L, PlaneBoundedVolumeBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
