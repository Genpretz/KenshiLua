// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --class Vector3f
// Source: fx/Fx.h class Fx::Vector3f
// Model: tools/bindings/models/OgreLike.json
#include "pch.h"
#include <fx/Fx.h>
#include "Bindings/OgreLike/Vector3fBinding.h"
#include "Bindings/OgreLike/FxBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (table math type; the receiver is read into a stack temporary)

static void Vector3f_store(lua_State* L, int idx, const Fx::Vector3f& value)
{
    lua_pushnumber(L, (lua_Number)value.x); lua_setfield(L, idx, "x");
    lua_pushnumber(L, (lua_Number)value.y); lua_setfield(L, idx, "y");
    lua_pushnumber(L, (lua_Number)value.z); lua_setfield(L, idx, "z");
}

static int Vector3f_index(lua_State* L)
{
    if (lua_type(L, 2) == LUA_TNUMBER)
    {
        Fx::Vector3f self;
        checkVector3(L, 1, self);
        int i = (int)lua_tointeger(L, 2);
        if (i < 1 || i > 3) return luaL_error(L, "Fx.Vector3f index out of range (1-3)");
        lua_pushnumber(L, (lua_Number)self[(size_t)(i - 1)]);
        return 1;
    }
    return genericPropertyIndex(L);
}

static int Vector3f_newindex(lua_State* L)
{
    if (lua_type(L, 2) == LUA_TNUMBER)
    {
        Fx::Vector3f self;
        checkVector3(L, 1, self);
        int i = (int)lua_tointeger(L, 2);
        if (i < 1 || i > 3) return luaL_error(L, "Fx.Vector3f index out of range (1-3)");
        self[(size_t)(i - 1)] = (Fx::Real)luaL_checknumber(L, 3);
        Vector3f_store(L, 1, self);
        return 0;
    }
    return tablePropertyNewIndex(L);
}

// Getters and setters

// Fx::Vector3f::x: Fx::Real  [Fx.h:21]
static int Vector3f_get_x(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.x);
    return 1;
}

static int Vector3f_set_x(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    Fx::Real value = (Fx::Real)luaL_checknumber(L, 2);
    self.x = value;
    Vector3f_store(L, 1, self);
    return 0;
}

// Fx::Vector3f::y: Fx::Real  [Fx.h:21]
static int Vector3f_get_y(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.y);
    return 1;
}

static int Vector3f_set_y(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    Fx::Real value = (Fx::Real)luaL_checknumber(L, 2);
    self.y = value;
    Vector3f_store(L, 1, self);
    return 0;
}

// Fx::Vector3f::z: Fx::Real  [Fx.h:21]
static int Vector3f_get_z(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    lua_pushnumber(L, (lua_Number)self.z);
    return 1;
}

static int Vector3f_set_z(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    Fx::Real value = (Fx::Real)luaL_checknumber(L, 2);
    self.z = value;
    Vector3f_store(L, 1, self);
    return 0;
}

// Methods

// Fx::Vector3f::length() const -> Fx::Real  [Fx.h:25, inline]
int Vector3fBinding::length(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Fx::Real result = self.length();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Vector3f::length: %s", error.c_str());
}

// Fx::Vector3f::operator[](const unsigned int i) const -> Fx::Real  [Fx.h:26, inline]
int Vector3fBinding::operator_index(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        unsigned int i = (unsigned int)luaL_checkinteger(L, 2);
        Fx::Real result = self[i];
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Vector3f::operator[]: %s", error.c_str());
}

// Fx::Vector3f::operator+(const Fx::Vector3f & rhs) const -> Fx::Vector3f  [Fx.h:27, inline]
int Vector3fBinding::operator_add(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Fx::Vector3f rhs;
        checkVector3(L, 2, rhs);
        Fx::Vector3f result = self + rhs;
        pushVector3(L, result);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Vector3f::operator+: %s", error.c_str());
}

// Fx::Vector3f::operator+=(const Fx::Vector3f & rhs) -> Fx::Vector3f &  [Fx.h:28, inline]
int Vector3fBinding::operator_add_assign(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Fx::Vector3f rhs;
        checkVector3(L, 2, rhs);
        self += rhs;
        lua_pushvalue(L, 1);
        Vector3f_store(L, 1, self);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Vector3f::operator+=: %s", error.c_str());
}

// Fx::Vector3f::operator*(const Fx::Real s) const -> Fx::Vector3f  [Fx.h:29, inline]
int Vector3fBinding::operator_mul(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Fx::Real s = (Fx::Real)luaL_checknumber(L, 2);
        Fx::Vector3f result = self * s;
        pushVector3(L, result);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Vector3f::operator*: %s", error.c_str());
}

// __mul with the Fx.Vector3f on the right: Fx::operator*(const Fx::Real, const Fx::Vector3f &)
static int Vector3f_meta_mul(lua_State* L)
{
    if (lua_istable(L, 1)) return Vector3fBinding::operator_mul(L);
    if (lua_type(L, 1) == LUA_TNUMBER && lua_istable(L, 2))
    {
        Fx::Real lhs = (Fx::Real)luaL_checknumber(L, 1);
        Fx::Vector3f rhs;
        checkVector3(L, 2, rhs);
        Fx::Vector3f result = lhs * rhs;
        pushVector3(L, result);
        return 1;
    }
    return luaL_error(L, "Fx.Vector3f: unsupported operands for *");
}

// Fx::Vector3f::operator-() const -> Fx::Vector3f  [Fx.h:30, inline]
int Vector3fBinding::operator_unm(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Fx::Vector3f result = -self;
        pushVector3(L, result);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Vector3f::operator-: %s", error.c_str());
}

// Fx::Vector3f::operator==(const Fx::Vector3f & rhs) const -> bool  [Fx.h:31, inline]
int Vector3fBinding::operator_eq(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Fx::Vector3f rhs;
        checkVector3(L, 2, rhs);
        bool result = self == rhs;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Vector3f::operator==: %s", error.c_str());
}

// Fx::Vector3f::normalise() -> Fx::Real  [Fx.h:33, inline]
int Vector3fBinding::normalise(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    std::string error;
    try
    {
        Fx::Real result = self.normalise();
        lua_pushnumber(L, (lua_Number)result);
        Vector3f_store(L, 1, self);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Vector3f::normalise: %s", error.c_str());
}

// Statics and constructors

// Fx::Vector3f::Vector3f() -> void  [Fx.h:22, inline]
static int Vector3f_Vector3f_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Fx::Vector3f constructed = Fx::Vector3f();
        pushVector3(L, constructed);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx.Vector3f: %s", error.c_str());
}

// Fx::Vector3f::Vector3f(const Fx::Vector3f & other) -> void  [Fx.h:18, inline]
static int Vector3f_Vector3f_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Fx::Vector3f other;
        checkVector3(L, 2, other);
        Fx::Vector3f constructed = Fx::Vector3f(other);
        pushVector3(L, constructed);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx.Vector3f: %s", error.c_str());
}

// Fx::Vector3f::Vector3f(const Fx::Real fX, const Fx::Real fY, const Fx::Real fZ) -> void  [Fx.h:23, inline]
static int Vector3f_Vector3f_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Fx::Real fX = (Fx::Real)luaL_checknumber(L, 2);
        Fx::Real fY = (Fx::Real)luaL_checknumber(L, 3);
        Fx::Real fZ = (Fx::Real)luaL_checknumber(L, 4);
        Fx::Vector3f constructed = Fx::Vector3f(fX, fY, fZ);
        pushVector3(L, constructed);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx.Vector3f: %s", error.c_str());
}

// Overloads: Vector3f(), Vector3f(Vector3f other) and Vector3f(number fX, number fY, number fZ).
int Vector3fBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Vector3f_Vector3f_0(L, argc);
    if (argc == 1 && lua_istable(L, 2)) return Vector3f_Vector3f_1(L, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Vector3f_Vector3f_2(L, argc);
    return luaL_error(L, "Fx.Vector3f: no matching constructor; expected Vector3f() or Vector3f(Vector3f other) or Vector3f(number fX, number fY, number fZ)");
}

static int Vector3f_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "UNIT_Y") == 0)
    {
        pushVector3(L, Fx::Vector3f::UNIT_Y);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 24: void Vector3f(...) - not exported from Fx_x64
  line 32: bool operator_ne(...) - operator
  line 34: void swap(...) - out parameter (Fx::Vector3f & other)
*/

/*
Skipped properties needing manual binding:
  line 35: ZERO (const Fx::Vector3f) - not exported from Fx_x64
*/

// Registration

int Vector3fBinding::tostring(lua_State* L)
{
    Fx::Vector3f self;
    checkVector3(L, 1, self);
    char buf[160];
    _snprintf(buf, sizeof(buf), "Fx.Vector3f(%g, %g, %g)", (double)self.x, (double)self.y, (double)self.z);
    lua_pushstring(L, buf);
    return 1;
}

void Vector3fBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__tostring", Vector3fBinding::tostring },
        { "__add", Vector3fBinding::operator_add },
        { "__mul", Vector3f_meta_mul },
        { "__unm", Vector3fBinding::operator_unm },
        { "__eq", Vector3fBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "length", Vector3fBinding::length },
        { "operator_index", Vector3fBinding::operator_index },
        { "operator_add", Vector3fBinding::operator_add },
        { "operator_add_assign", Vector3fBinding::operator_add_assign },
        { "operator_mul", Vector3fBinding::operator_mul },
        { "operator_unm", Vector3fBinding::operator_unm },
        { "operator_eq", Vector3fBinding::operator_eq },
        { "normalise", Vector3fBinding::normalise },
        { 0, 0 }
    };

    registerClass(
        L,
        Vector3fBinding::getMetatableName(),
        meta,
        methods,
        Vector3f_index,
        Vector3f_newindex
    );

    luaL_getmetatable(L, Vector3fBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "x", Vector3f_get_x);
    registerGetter(L, "y", Vector3f_get_y);
    registerGetter(L, "z", Vector3f_get_z);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "x", Vector3f_set_x);
    registerSetter(L, "y", Vector3f_set_y);
    registerSetter(L, "z", Vector3f_set_z);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Fx.Vector3f");
    registerConstructor(L, Vector3fBinding::construct);
    lua_getmetatable(L, -1);
    lua_pushcfunction(L, Vector3f_class_index);
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);
    lua_pop(L, 1);
}

} // namespace KenshiLua
