// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class IdString
// Source: ogre/OgreIdString.h struct Ogre::IdString
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreIdString.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/IdStringBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

static_assert(sizeof(Ogre::IdString) == 4, "Ogre::IdString layout differs from the NDEBUG build");

Ogre::IdString* IdStringBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::IdString>(L, idx, IdStringBinding::getMetatableName());
}

bool IdStringBinding::read(lua_State* L, int idx, Ogre::IdString& out)
{
    Ogre::IdString* own = testObject<Ogre::IdString>(L, idx, IdStringBinding::getMetatableName());
    if (own) { out = *own; return true; }
    if (lua_type(L, idx) == LUA_TSTRING) { out = Ogre::IdString(lua_tostring(L, idx)); return true; }
    if (lua_type(L, idx) == LUA_TNUMBER) { out = Ogre::IdString((Ogre::uint32)lua_tonumber(L, idx)); return true; }
    return false;
}

// Getters and setters

// Ogre::IdString::mHash: Ogre::uint32  [OgreIdString.h:98]
static int IdString_get_mHash(lua_State* L)
{
    Ogre::IdString* self = IdStringBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->mHash);
    return 1;
}

static int IdString_set_mHash(lua_State* L)
{
    Ogre::IdString* self = IdStringBinding::getInstance(L, 1);
    Ogre::uint32 value = (Ogre::uint32)luaL_checkinteger(L, 2);
    self->mHash = value;
    return 0;
}

// Methods

// Ogre::IdString::operator+=(Ogre::IdString idString) -> void  [OgreIdString.h:207, inline]
int IdStringBinding::operator_add_assign(lua_State* L)
{
    Ogre::IdString* self = IdStringBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::IdString idString;
        if (!IdStringBinding::read(L, 2, idString)) return luaL_argerror(L, 2, "Ogre.IdString or string or number expected");
        (*self) += idString;
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::IdString::operator+=: %s", error.c_str());
}

// Ogre::IdString::operator+(Ogre::IdString idString) const -> Ogre::IdString  [OgreIdString.h:217, inline]
int IdStringBinding::operator_add(lua_State* L)
{
    Ogre::IdString* self = IdStringBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::IdString idString;
        if (!IdStringBinding::read(L, 2, idString)) return luaL_argerror(L, 2, "Ogre.IdString or string or number expected");
        Ogre::IdString result = (*self) + idString;
        pushValue<Ogre::IdString>(L, result, IdStringBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::IdString::operator+: %s", error.c_str());
}

// Ogre::IdString::operator<(Ogre::IdString idString) const -> bool  [OgreIdString.h:224, inline]
int IdStringBinding::operator_lt(lua_State* L)
{
    Ogre::IdString* self = IdStringBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::IdString idString;
        if (!IdStringBinding::read(L, 2, idString)) return luaL_argerror(L, 2, "Ogre.IdString or string or number expected");
        bool result = (*self) < idString;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::IdString::operator<: %s", error.c_str());
}

// Ogre::IdString::operator==(Ogre::IdString idString) const -> bool  [OgreIdString.h:235, inline]
int IdStringBinding::operator_eq(lua_State* L)
{
    Ogre::IdString* self = IdStringBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::IdString idString;
        if (!IdStringBinding::read(L, 2, idString)) return luaL_argerror(L, 2, "Ogre.IdString or string or number expected");
        bool result = (*self) == idString;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::IdString::operator==: %s", error.c_str());
}

// Ogre::IdString::getFriendlyText() const -> std::string  [OgreIdString.h:256, inline]
int IdStringBinding::getFriendlyText(lua_State* L)
{
    Ogre::IdString* self = IdStringBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string result = self->getFriendlyText();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::IdString::getFriendlyText: %s", error.c_str());
}

// Ogre::IdString::getReleaseText() const -> std::string  [OgreIdString.h:278, inline]
int IdStringBinding::getReleaseText(lua_State* L)
{
    Ogre::IdString* self = IdStringBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string result = self->getReleaseText();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::IdString::getReleaseText: %s", error.c_str());
}

// Statics and constructors

// Ogre::IdString::IdString() -> void  [OgreIdString.h:104, inline]
static int IdString_IdString_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::IdString constructed = Ogre::IdString();
        pushValue<Ogre::IdString>(L, constructed, IdStringBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.IdString: %s", error.c_str());
}

// Ogre::IdString::IdString(const Ogre::IdString & other) -> void  [OgreIdString.h:94, inline]
static int IdString_IdString_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::IdString other;
        if (!IdStringBinding::read(L, 2, other)) return luaL_argerror(L, 2, "Ogre.IdString or string or number expected");
        Ogre::IdString constructed = Ogre::IdString(other);
        pushValue<Ogre::IdString>(L, constructed, IdStringBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.IdString: %s", error.c_str());
}

// Ogre::IdString::IdString(const char * string) -> void  [OgreIdString.h:111, inline]
static int IdString_IdString_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        const char* string = luaL_checkstring(L, 2);
        Ogre::IdString constructed = Ogre::IdString(string);
        pushValue<Ogre::IdString>(L, constructed, IdStringBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.IdString: %s", error.c_str());
}

// Ogre::IdString::IdString(Ogre::uint32 value) -> void  [OgreIdString.h:123, inline]
static int IdString_IdString_3(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::uint32 value = (Ogre::uint32)luaL_checkinteger(L, 2);
        Ogre::IdString constructed = Ogre::IdString(value);
        pushValue<Ogre::IdString>(L, constructed, IdStringBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.IdString: %s", error.c_str());
}

// Overloads: IdString(), IdString(IdString other), IdString(string string) and IdString(integer value).
int IdStringBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return IdString_IdString_0(L, argc);
    if (argc == 1 && testObject<Ogre::IdString>(L, 2, IdStringBinding::getMetatableName()) != nullptr) return IdString_IdString_1(L, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return IdString_IdString_2(L, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return IdString_IdString_3(L, argc);
    return luaL_error(L, "Ogre.IdString: no matching constructor; expected IdString() or IdString(IdString other) or IdString(string string) or IdString(integer value)");
}

static int IdString_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "Seed") == 0)
    {
        lua_pushinteger(L, (lua_Integer)Ogre::IdString::Seed);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 245: bool operator_ne(...) - operator
*/

// Registration

int IdStringBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.IdString", (void*)getInstance(L, 1));
}

void IdStringBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::IdString> },
        { "__tostring", IdStringBinding::tostring },
        { "__add", IdStringBinding::operator_add },
        { "__lt", IdStringBinding::operator_lt },
        { "__eq", IdStringBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "operator_add_assign", IdStringBinding::operator_add_assign },
        { "operator_add", IdStringBinding::operator_add },
        { "operator_lt", IdStringBinding::operator_lt },
        { "operator_eq", IdStringBinding::operator_eq },
        { "getFriendlyText", IdStringBinding::getFriendlyText },
        { "getReleaseText", IdStringBinding::getReleaseText },
        { 0, 0 }
    };

    registerClass(
        L,
        IdStringBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, IdStringBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "mHash", IdString_get_mHash);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "mHash", IdString_set_mHash);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.IdString");
    registerConstructor(L, IdStringBinding::construct);
    lua_getmetatable(L, -1);
    lua_pushcfunction(L, IdString_class_index);
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);
    lua_pop(L, 1);
}

} // namespace KenshiLua
