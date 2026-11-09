// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Plane
// Source: ogre/OgrePlane.h class Ogre::Plane
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgrePlane.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/PlaneBinding.h"
#include "Bindings/Ogre/AxisAlignedBoxBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Plane* PlaneBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Plane>(L, idx, PlaneBinding::getMetatableName());
}

// Getters and setters

// Ogre::Plane::normal: Ogre::Vector3  [OgrePlane.h:144]
static int Plane_get_normal(lua_State* L)
{
    Ogre::Plane* self = PlaneBinding::getInstance(L, 1);
    pushVector3(L, self->normal);
    return 1;
}

static int Plane_set_normal(lua_State* L)
{
    Ogre::Plane* self = PlaneBinding::getInstance(L, 1);
    Ogre::Vector3 value;
    checkVector3(L, 2, value);
    self->normal = value;
    return 0;
}

// Ogre::Plane::d: Ogre::Real  [OgrePlane.h:145]
static int Plane_get_d(lua_State* L)
{
    Ogre::Plane* self = PlaneBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->d);
    return 1;
}

static int Plane_set_d(lua_State* L)
{
    Ogre::Plane* self = PlaneBinding::getInstance(L, 1);
    Ogre::Real value = (Ogre::Real)luaL_checknumber(L, 2);
    self->d = value;
    return 0;
}

// Methods

// Ogre::Plane::getSide(const Ogre::AxisAlignedBox & rkBox) const -> Ogre::Plane::Side  [OgrePlane.h:94, exported]
static int Plane_getSide_0(lua_State* L, Ogre::Plane* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::AxisAlignedBox rkBox = *checkObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName());
        Ogre::Plane::Side result = self->getSide(rkBox);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Plane::getSide: %s", error.c_str());
}

// Ogre::Plane::getSide(const Ogre::Vector3 & rkPoint) const -> Ogre::Plane::Side  [OgrePlane.h:88, exported]
static int Plane_getSide_1(lua_State* L, Ogre::Plane* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rkPoint;
        checkVector3(L, 2, rkPoint);
        Ogre::Plane::Side result = self->getSide(rkPoint);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Plane::getSide: %s", error.c_str());
}

// Ogre::Plane::getSide(const Ogre::Vector3 & centre, const Ogre::Vector3 & halfSize) const -> Ogre::Plane::Side  [OgrePlane.h:105, exported]
static int Plane_getSide_2(lua_State* L, Ogre::Plane* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 centre;
        checkVector3(L, 2, centre);
        Ogre::Vector3 halfSize;
        checkVector3(L, 3, halfSize);
        Ogre::Plane::Side result = self->getSide(centre, halfSize);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Plane::getSide: %s", error.c_str());
}

// Overloads: getSide(AxisAlignedBox rkBox), getSide(Vector3 rkPoint) and getSide(Vector3 centre, Vector3 halfSize).
int PlaneBinding::getSide(lua_State* L)
{
    Ogre::Plane* self = PlaneBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::AxisAlignedBox>(L, 2, AxisAlignedBoxBinding::getMetatableName()) != nullptr) return Plane_getSide_0(L, self, argc);
    if (argc == 1 && lua_istable(L, 2)) return Plane_getSide_1(L, self, argc);
    if (argc == 2 && lua_istable(L, 2) && lua_istable(L, 3)) return Plane_getSide_2(L, self, argc);
    return luaL_error(L, "Ogre::Plane::getSide: no matching overload; expected getSide(AxisAlignedBox rkBox) or getSide(Vector3 rkPoint) or getSide(Vector3 centre, Vector3 halfSize)");
}

// Ogre::Plane::getDistance(const Ogre::Vector3 & rkPoint) const -> Ogre::Real  [OgrePlane.h:115, exported]
int PlaneBinding::getDistance(lua_State* L)
{
    Ogre::Plane* self = PlaneBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 rkPoint;
        checkVector3(L, 2, rkPoint);
        Ogre::Real result = self->getDistance(rkPoint);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Plane::getDistance: %s", error.c_str());
}

// Ogre::Plane::redefine(const Ogre::Vector3 & rkNormal, const Ogre::Vector3 & rkPoint) -> void  [OgrePlane.h:122, exported]
static int Plane_redefine_0(lua_State* L, Ogre::Plane* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rkNormal;
        checkVector3(L, 2, rkNormal);
        Ogre::Vector3 rkPoint;
        checkVector3(L, 3, rkPoint);
        self->redefine(rkNormal, rkPoint);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Plane::redefine: %s", error.c_str());
}

// Ogre::Plane::redefine(const Ogre::Vector3 & rkPoint0, const Ogre::Vector3 & rkPoint1, const Ogre::Vector3 & rkPoint2) -> void  [OgrePlane.h:118, exported]
static int Plane_redefine_1(lua_State* L, Ogre::Plane* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rkPoint0;
        checkVector3(L, 2, rkPoint0);
        Ogre::Vector3 rkPoint1;
        checkVector3(L, 3, rkPoint1);
        Ogre::Vector3 rkPoint2;
        checkVector3(L, 4, rkPoint2);
        self->redefine(rkPoint0, rkPoint1, rkPoint2);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Plane::redefine: %s", error.c_str());
}

// Overloads: redefine(Vector3 rkNormal, Vector3 rkPoint) and redefine(Vector3 rkPoint0, Vector3 rkPoint1, Vector3 rkPoint2).
int PlaneBinding::redefine(lua_State* L)
{
    Ogre::Plane* self = PlaneBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 2 && lua_istable(L, 2) && lua_istable(L, 3)) return Plane_redefine_0(L, self, argc);
    if (argc == 3 && lua_istable(L, 2) && lua_istable(L, 3) && lua_istable(L, 4)) return Plane_redefine_1(L, self, argc);
    return luaL_error(L, "Ogre::Plane::redefine: no matching overload; expected redefine(Vector3 rkNormal, Vector3 rkPoint) or redefine(Vector3 rkPoint0, Vector3 rkPoint1, Vector3 rkPoint2)");
}

// Ogre::Plane::projectVector(const Ogre::Vector3 & v) const -> Ogre::Vector3  [OgrePlane.h:131, exported]
int PlaneBinding::projectVector(lua_State* L)
{
    Ogre::Plane* self = PlaneBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 v;
        checkVector3(L, 2, v);
        Ogre::Vector3 result = self->projectVector(v);
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Plane::projectVector: %s", error.c_str());
}

// Ogre::Plane::normalise() -> Ogre::Real  [OgrePlane.h:142, exported]
int PlaneBinding::normalise(lua_State* L)
{
    Ogre::Plane* self = PlaneBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->normalise();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Plane::normalise: %s", error.c_str());
}

// Ogre::Plane::operator==(const Ogre::Plane & rhs) const -> bool  [OgrePlane.h:148, inline]
int PlaneBinding::operator_eq(lua_State* L)
{
    Ogre::Plane* self = PlaneBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Plane rhs = *checkObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName());
        bool result = (*self) == rhs;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Plane::operator==: %s", error.c_str());
}

// Statics and constructors

// Ogre::Plane::Plane() -> void  [OgrePlane.h:66, exported]
static int Plane_Plane_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Plane constructed = Ogre::Plane();
        pushValue<Ogre::Plane>(L, constructed, PlaneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Plane: %s", error.c_str());
}

// Ogre::Plane::Plane(const Ogre::Plane & rhs) -> void  [OgrePlane.h:67, exported]
static int Plane_Plane_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Plane rhs = *checkObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName());
        Ogre::Plane constructed = Ogre::Plane(rhs);
        pushValue<Ogre::Plane>(L, constructed, PlaneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Plane: %s", error.c_str());
}

// Ogre::Plane::Plane(const Ogre::Vector3 & rkNormal, const Ogre::Vector3 & rkPoint) -> void  [OgrePlane.h:72, exported]
static int Plane_Plane_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rkNormal;
        checkVector3(L, 2, rkNormal);
        Ogre::Vector3 rkPoint;
        checkVector3(L, 3, rkPoint);
        Ogre::Plane constructed = Ogre::Plane(rkNormal, rkPoint);
        pushValue<Ogre::Plane>(L, constructed, PlaneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Plane: %s", error.c_str());
}

// Ogre::Plane::Plane(const Ogre::Vector3 & rkNormal, Ogre::Real fConstant) -> void  [OgrePlane.h:69, exported]
static int Plane_Plane_3(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rkNormal;
        checkVector3(L, 2, rkNormal);
        Ogre::Real fConstant = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Plane constructed = Ogre::Plane(rkNormal, fConstant);
        pushValue<Ogre::Plane>(L, constructed, PlaneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Plane: %s", error.c_str());
}

// Ogre::Plane::Plane(const Ogre::Vector3 & rkPoint0, const Ogre::Vector3 & rkPoint1, const Ogre::Vector3 & rkPoint2) -> void  [OgrePlane.h:73, exported]
static int Plane_Plane_4(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 rkPoint0;
        checkVector3(L, 2, rkPoint0);
        Ogre::Vector3 rkPoint1;
        checkVector3(L, 3, rkPoint1);
        Ogre::Vector3 rkPoint2;
        checkVector3(L, 4, rkPoint2);
        Ogre::Plane constructed = Ogre::Plane(rkPoint0, rkPoint1, rkPoint2);
        pushValue<Ogre::Plane>(L, constructed, PlaneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Plane: %s", error.c_str());
}

// Ogre::Plane::Plane(Ogre::Real a, Ogre::Real b, Ogre::Real c, Ogre::Real d) -> void  [OgrePlane.h:71, exported]
static int Plane_Plane_5(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real a = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real b = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real c = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real d = (Ogre::Real)luaL_checknumber(L, 5);
        Ogre::Plane constructed = Ogre::Plane(a, b, c, d);
        pushValue<Ogre::Plane>(L, constructed, PlaneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.Plane: %s", error.c_str());
}

// Overloads: Plane(), Plane(Plane rhs), Plane(Vector3 rkNormal, Vector3 rkPoint), Plane(Vector3 rkNormal, number fConstant), Plane(Vector3 rkPoint0, Vector3 rkPoint1, Vector3 rkPoint2) and Plane(number a, number b, number c, number d).
int PlaneBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Plane_Plane_0(L, argc);
    if (argc == 1 && testObject<Ogre::Plane>(L, 2, PlaneBinding::getMetatableName()) != nullptr) return Plane_Plane_1(L, argc);
    if (argc == 2 && lua_istable(L, 2) && lua_istable(L, 3)) return Plane_Plane_2(L, argc);
    if (argc == 2 && lua_istable(L, 2) && lua_type(L, 3) == LUA_TNUMBER) return Plane_Plane_3(L, argc);
    if (argc == 3 && lua_istable(L, 2) && lua_istable(L, 3) && lua_istable(L, 4)) return Plane_Plane_4(L, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Plane_Plane_5(L, argc);
    return luaL_error(L, "Ogre.Plane: no matching constructor; expected Plane() or Plane(Plane rhs) or Plane(Vector3 rkNormal, Vector3 rkPoint) or Plane(Vector3 rkNormal, number fConstant) or Plane(Vector3 rkPoint0, Vector3 rkPoint1, Vector3 rkPoint2) or Plane(number a, number b, number c, number d)");
}

/*
Skipped methods needing manual binding:
  line 152: bool operator_ne(...) - operator
*/

// Registration

int PlaneBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Plane", (void*)getInstance(L, 1));
}

void PlaneBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::Plane> },
        { "__tostring", PlaneBinding::tostring },
        { "__eq", PlaneBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getSide", PlaneBinding::getSide },
        { "getDistance", PlaneBinding::getDistance },
        { "redefine", PlaneBinding::redefine },
        { "projectVector", PlaneBinding::projectVector },
        { "normalise", PlaneBinding::normalise },
        { "operator_eq", PlaneBinding::operator_eq },
        { 0, 0 }
    };

    registerClass(
        L,
        PlaneBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, PlaneBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "normal", Plane_get_normal);
    registerGetter(L, "d", Plane_get_d);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "normal", Plane_set_normal);
    registerSetter(L, "d", Plane_set_d);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Plane");
    registerConstructor(L, PlaneBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
