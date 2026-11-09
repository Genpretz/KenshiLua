// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Aabb
// Source: ogre/Math/Simple/C/OgreAabb.h struct Ogre::Aabb
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/Math/Simple/C/OgreAabb.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/AabbBinding.h"
#include "Bindings/Ogre/Matrix3Binding.h"
#include "Bindings/Ogre/Matrix4Binding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Aabb* AabbBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Aabb>(L, idx, AabbBinding::getMetatableName());
}

// Getters and setters

// Ogre::Aabb::mCenter: Ogre::Vector3  [Math/Simple/C/OgreAabb.h:80]
static int Aabb_get_mCenter(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
    pushVector3(L, self->mCenter);
    return 1;
}

static int Aabb_set_mCenter(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
    Ogre::Vector3 value;
    checkVector3(L, 2, value);
    self->mCenter = value;
    return 0;
}

// Ogre::Aabb::mHalfSize: Ogre::Vector3  [Math/Simple/C/OgreAabb.h:81]
static int Aabb_get_mHalfSize(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
    pushVector3(L, self->mHalfSize);
    return 1;
}

static int Aabb_set_mHalfSize(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
    Ogre::Vector3 value;
    checkVector3(L, 2, value);
    self->mHalfSize = value;
    return 0;
}

// Methods

// Ogre::Aabb::setExtents(const Ogre::Vector3 & min, const Ogre::Vector3 & max) -> void  [Math/Simple/C/OgreAabb.h:100, inline]
int AabbBinding::setExtents(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Aabb::setExtents: %s", error.c_str());
}

// Ogre::Aabb::getMinimum() const -> Ogre::Vector3  [Math/Simple/C/OgreAabb.h:106, inline]
int AabbBinding::getMinimum(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getMinimum();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Aabb::getMinimum: %s", error.c_str());
}

// Ogre::Aabb::getMaximum() const -> Ogre::Vector3  [Math/Simple/C/OgreAabb.h:109, inline]
int AabbBinding::getMaximum(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getMaximum();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Aabb::getMaximum: %s", error.c_str());
}

// Ogre::Aabb::getSize() const -> Ogre::Vector3  [Math/Simple/C/OgreAabb.h:112, inline]
int AabbBinding::getSize(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Aabb::getSize: %s", error.c_str());
}

// Ogre::Aabb::merge(const Ogre::Aabb & rhs) -> void  [Math/Simple/C/OgreAabb.h:117, inline]
static int Aabb_merge_0(lua_State* L, Ogre::Aabb* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Aabb rhs = *checkObject<Ogre::Aabb>(L, 2, AabbBinding::getMetatableName());
        self->merge(rhs);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Aabb::merge: %s", error.c_str());
}

// Ogre::Aabb::merge(const Ogre::Vector3 & points) -> void  [Math/Simple/C/OgreAabb.h:120, inline]
static int Aabb_merge_1(lua_State* L, Ogre::Aabb* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 points;
        checkVector3(L, 2, points);
        self->merge(points);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Aabb::merge: %s", error.c_str());
}

// Overloads: merge(Aabb rhs) and merge(Vector3 points).
int AabbBinding::merge(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Aabb>(L, 2, AabbBinding::getMetatableName()) != nullptr) return Aabb_merge_0(L, self, argc);
    if (argc == 1 && lua_istable(L, 2)) return Aabb_merge_1(L, self, argc);
    return luaL_error(L, "Ogre::Aabb::merge: no matching overload; expected merge(Aabb rhs) or merge(Vector3 points)");
}

// Ogre::Aabb::transformAffine(const Ogre::Matrix4 & matrix) -> void  [Math/Simple/C/OgreAabb.h:133, inline]
int AabbBinding::transformAffine(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix4 matrix;
        if (!Matrix4Binding::read(L, 2, matrix)) return luaL_argerror(L, 2, "Ogre.Matrix4 or Ogre.Matrix3 or Quaternion expected");
        self->transformAffine(matrix);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Aabb::transformAffine: %s", error.c_str());
}

// Ogre::Aabb::intersects(const Ogre::Aabb & b2) const -> bool  [Math/Simple/C/OgreAabb.h:136, inline]
int AabbBinding::intersects(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Aabb b2 = *checkObject<Ogre::Aabb>(L, 2, AabbBinding::getMetatableName());
        bool result = self->intersects(b2);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Aabb::intersects: %s", error.c_str());
}

// Ogre::Aabb::volume() const -> Ogre::Real  [Math/Simple/C/OgreAabb.h:142, inline]
int AabbBinding::volume(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Aabb::volume: %s", error.c_str());
}

// Ogre::Aabb::contains(const Ogre::Aabb & other) const -> bool  [Math/Simple/C/OgreAabb.h:145, inline]
static int Aabb_contains_0(lua_State* L, Ogre::Aabb* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Aabb other = *checkObject<Ogre::Aabb>(L, 2, AabbBinding::getMetatableName());
        bool result = self->contains(other);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Aabb::contains: %s", error.c_str());
}

// Ogre::Aabb::contains(const Ogre::Vector3 & v) const -> bool  [Math/Simple/C/OgreAabb.h:148, inline]
static int Aabb_contains_1(lua_State* L, Ogre::Aabb* self, int argc)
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
    return luaL_error(L, "Ogre::Aabb::contains: %s", error.c_str());
}

// Overloads: contains(Aabb other) and contains(Vector3 v).
int AabbBinding::contains(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::Aabb>(L, 2, AabbBinding::getMetatableName()) != nullptr) return Aabb_contains_0(L, self, argc);
    if (argc == 1 && lua_istable(L, 2)) return Aabb_contains_1(L, self, argc);
    return luaL_error(L, "Ogre::Aabb::contains: no matching overload; expected contains(Aabb other) or contains(Vector3 v)");
}

// Ogre::Aabb::distance(const Ogre::Vector3 & v) const -> Ogre::Real  [Math/Simple/C/OgreAabb.h:151, inline]
int AabbBinding::distance(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Aabb::distance: %s", error.c_str());
}

// Ogre::Aabb::getRadius() const -> Ogre::Real  [Math/Simple/C/OgreAabb.h:154, inline]
int AabbBinding::getRadius(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Aabb::getRadius: %s", error.c_str());
}

// Ogre::Aabb::getRadiusOrigin() const -> Ogre::Real  [Math/Simple/C/OgreAabb.h:157, inline]
int AabbBinding::getRadiusOrigin(lua_State* L)
{
    Ogre::Aabb* self = AabbBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getRadiusOrigin();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Aabb::getRadiusOrigin: %s", error.c_str());
}

// Statics and constructors

// Ogre::Aabb::newFromExtents(const Ogre::Vector3 & min, const Ogre::Vector3 & max) -> Ogre::Aabb  [Math/Simple/C/OgreAabb.h:103, inline]
int AabbBinding::newFromExtents(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Vector3 min;
        checkVector3(L, 1, min);
        Ogre::Vector3 max;
        checkVector3(L, 2, max);
        Ogre::Aabb result = Ogre::Aabb::newFromExtents(min, max);
        pushValue<Ogre::Aabb>(L, result, AabbBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Aabb::newFromExtents: %s", error.c_str());
}

// Ogre::Aabb::Aabb() -> void  [Math/Simple/C/OgreAabb.h:83, inline]
static int Aabb_Aabb_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Aabb constructed = Ogre::Aabb();
        pushValue<Ogre::Aabb>(L, constructed, AabbBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Aabb: %s", error.c_str());
}

// Ogre::Aabb::Aabb(const Ogre::Aabb & other) -> void  [Math/Simple/C/OgreAabb.h:78, inline]
static int Aabb_Aabb_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Aabb other = *checkObject<Ogre::Aabb>(L, 2, AabbBinding::getMetatableName());
        Ogre::Aabb constructed = Ogre::Aabb(other);
        pushValue<Ogre::Aabb>(L, constructed, AabbBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Aabb: %s", error.c_str());
}

// Ogre::Aabb::Aabb(const Ogre::Vector3 & center, const Ogre::Vector3 & halfSize) -> void  [Math/Simple/C/OgreAabb.h:93, inline]
static int Aabb_Aabb_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 center;
        checkVector3(L, 2, center);
        Ogre::Vector3 halfSize;
        checkVector3(L, 3, halfSize);
        Ogre::Aabb constructed = Ogre::Aabb(center, halfSize);
        pushValue<Ogre::Aabb>(L, constructed, AabbBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Aabb: %s", error.c_str());
}

// Overloads: Aabb(), Aabb(Aabb other) and Aabb(Vector3 center, Vector3 halfSize).
int AabbBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Aabb_Aabb_0(L, argc);
    if (argc == 1 && testObject<Ogre::Aabb>(L, 2, AabbBinding::getMetatableName()) != nullptr) return Aabb_Aabb_1(L, argc);
    if (argc == 2 && lua_istable(L, 2) && lua_istable(L, 3)) return Aabb_Aabb_2(L, argc);
    return luaL_error(L, "Ogre.Aabb: no matching constructor; expected Aabb() or Aabb(Aabb other) or Aabb(Vector3 center, Vector3 halfSize)");
}

static int Aabb_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "BOX_INFINITE") == 0)
    {
        pushValue<Ogre::Aabb>(L, Ogre::Aabb::BOX_INFINITE, AabbBinding::getMetatableName());
        return 1;
    }
    if (strcmp(key, "BOX_NULL") == 0)
    {
        pushValue<Ogre::Aabb>(L, Ogre::Aabb::BOX_NULL, AabbBinding::getMetatableName());
        return 1;
    }
    if (strcmp(key, "BOX_ZERO") == 0)
    {
        pushValue<Ogre::Aabb>(L, Ogre::Aabb::BOX_ZERO, AabbBinding::getMetatableName());
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 139: Ogre::Aabb intersection(...) - not exported from OgreMain_x64
*/

// Registration

int AabbBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Aabb", (void*)getInstance(L, 1));
}

void AabbBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::Aabb> },
        { "__tostring", AabbBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setExtents", AabbBinding::setExtents },
        { "getMinimum", AabbBinding::getMinimum },
        { "getMaximum", AabbBinding::getMaximum },
        { "getSize", AabbBinding::getSize },
        { "merge", AabbBinding::merge },
        { "transformAffine", AabbBinding::transformAffine },
        { "intersects", AabbBinding::intersects },
        { "volume", AabbBinding::volume },
        { "contains", AabbBinding::contains },
        { "distance", AabbBinding::distance },
        { "getRadius", AabbBinding::getRadius },
        { "getRadiusOrigin", AabbBinding::getRadiusOrigin },
        { 0, 0 }
    };

    registerClass(
        L,
        AabbBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, AabbBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "mCenter", Aabb_get_mCenter);
    registerGetter(L, "mHalfSize", Aabb_get_mHalfSize);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "mCenter", Aabb_set_mCenter);
    registerSetter(L, "mHalfSize", Aabb_set_mHalfSize);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Aabb");
    registerStaticMethod(L, "newFromExtents", AabbBinding::newFromExtents);
    registerConstructor(L, AabbBinding::construct);
    lua_getmetatable(L, -1);
    lua_pushcfunction(L, Aabb_class_index);
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);
    lua_pop(L, 1);
}

} // namespace KenshiLua
