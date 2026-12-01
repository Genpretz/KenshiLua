// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class ManualObject
// Source: ogre/OgreManualObject.h class Ogre::ManualObject
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreManualObject.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/ManualObjectBinding.h"
#include "Bindings/Ogre/ManualObject_ManualObjectSectionBinding.h"
#include "Bindings/Ogre/MeshPtrBinding.h"
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::ManualObject* ManualObjectBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::ManualObject>(L, idx, ManualObjectBinding::getMetatableName());
}

// Methods

// Ogre::ManualObject::clear() -> void  [OgreManualObject.h:125, exported]
int ManualObjectBinding::clear(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->clear();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::clear: %s", error.c_str());
}

// Ogre::ManualObject::estimateVertexCount(size_t vcount) -> void  [OgreManualObject.h:134, exported]
int ManualObjectBinding::estimateVertexCount(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t vcount = (size_t)luaL_checkinteger(L, 2);
        self->estimateVertexCount(vcount);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::estimateVertexCount: %s", error.c_str());
}

// Ogre::ManualObject::estimateIndexCount(size_t icount) -> void  [OgreManualObject.h:143, exported]
int ManualObjectBinding::estimateIndexCount(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t icount = (size_t)luaL_checkinteger(L, 2);
        self->estimateIndexCount(icount);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::estimateIndexCount: %s", error.c_str());
}

// Ogre::ManualObject::begin(const Ogre::String & materialName, Ogre::RenderOperation::OperationType opType = RenderOperation::OT_TRIANGLE_LIST, const Ogre::String & groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME) -> void  [OgreManualObject.h:154, exported]
int ManualObjectBinding::begin(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String materialName = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::RenderOperation::OperationType opType = (Ogre::RenderOperation::OperationType)luaL_checkinteger(L, 3);
            if (argc >= 3)
            {
                Ogre::String groupName = luaL_checkstring(L, 4);
                self->begin(materialName, opType, groupName);
                return 0;
            }
            self->begin(materialName, opType);
            return 0;
        }
        self->begin(materialName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::begin: %s", error.c_str());
}

// Ogre::ManualObject::setDynamic(bool dyn) -> void  [OgreManualObject.h:160, inline]
int ManualObjectBinding::setDynamic(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool dyn = lua_toboolean(L, 2) != 0;
        self->setDynamic(dyn);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::setDynamic: %s", error.c_str());
}

// Ogre::ManualObject::getDynamic() const -> bool  [OgreManualObject.h:162, inline]
int ManualObjectBinding::getDynamic(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getDynamic();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::getDynamic: %s", error.c_str());
}

// Ogre::ManualObject::beginUpdate(size_t sectionIndex) -> void  [OgreManualObject.h:175, exported]
int ManualObjectBinding::beginUpdate(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t sectionIndex = (size_t)luaL_checkinteger(L, 2);
        self->beginUpdate(sectionIndex);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::beginUpdate: %s", error.c_str());
}

// Ogre::ManualObject::position(const Ogre::Vector3 & pos) -> void  [OgreManualObject.h:183, exported]
static int ManualObject_position_0(lua_State* L, Ogre::ManualObject* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 pos;
        checkVector3(L, 2, pos);
        self->position(pos);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::position: %s", error.c_str());
}

// Ogre::ManualObject::position(Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreManualObject.h:185, exported]
static int ManualObject_position_1(lua_State* L, Ogre::ManualObject* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 4);
        self->position(x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::position: %s", error.c_str());
}

// Overloads: position(Vector3 pos) and position(number x, number y, number z).
int ManualObjectBinding::position(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return ManualObject_position_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return ManualObject_position_1(L, self, argc);
    return luaL_error(L, "Ogre::ManualObject::position: no matching overload; expected position(Vector3 pos) or position(number x, number y, number z)");
}

// Ogre::ManualObject::normal(const Ogre::Vector3 & norm) -> void  [OgreManualObject.h:192, exported]
static int ManualObject_normal_0(lua_State* L, Ogre::ManualObject* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 norm;
        checkVector3(L, 2, norm);
        self->normal(norm);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::normal: %s", error.c_str());
}

// Ogre::ManualObject::normal(Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreManualObject.h:194, exported]
static int ManualObject_normal_1(lua_State* L, Ogre::ManualObject* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 4);
        self->normal(x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::normal: %s", error.c_str());
}

// Overloads: normal(Vector3 norm) and normal(number x, number y, number z).
int ManualObjectBinding::normal(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return ManualObject_normal_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return ManualObject_normal_1(L, self, argc);
    return luaL_error(L, "Ogre::ManualObject::normal: no matching overload; expected normal(Vector3 norm) or normal(number x, number y, number z)");
}

// Ogre::ManualObject::tangent(const Ogre::Vector3 & tan) -> void  [OgreManualObject.h:203, exported]
static int ManualObject_tangent_0(lua_State* L, Ogre::ManualObject* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 tan;
        checkVector3(L, 2, tan);
        self->tangent(tan);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::tangent: %s", error.c_str());
}

// Ogre::ManualObject::tangent(Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreManualObject.h:205, exported]
static int ManualObject_tangent_1(lua_State* L, Ogre::ManualObject* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 4);
        self->tangent(x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::tangent: %s", error.c_str());
}

// Overloads: tangent(Vector3 tan) and tangent(number x, number y, number z).
int ManualObjectBinding::tangent(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return ManualObject_tangent_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return ManualObject_tangent_1(L, self, argc);
    return luaL_error(L, "Ogre::ManualObject::tangent: no matching overload; expected tangent(Vector3 tan) or tangent(number x, number y, number z)");
}

// Ogre::ManualObject::textureCoord(const Ogre::Vector2 & uv) -> void  [OgreManualObject.h:223, exported]
static int ManualObject_textureCoord_0(lua_State* L, Ogre::ManualObject* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector2 uv;
        checkVector2(L, 2, uv);
        self->textureCoord(uv);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::textureCoord: %s", error.c_str());
}

// Ogre::ManualObject::textureCoord(const Ogre::Vector3 & uvw) -> void  [OgreManualObject.h:225, exported]
static int ManualObject_textureCoord_1(lua_State* L, Ogre::ManualObject* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 uvw;
        checkVector3(L, 2, uvw);
        self->textureCoord(uvw);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::textureCoord: %s", error.c_str());
}

// Ogre::ManualObject::textureCoord(const Ogre::Vector4 & xyzw) -> void  [OgreManualObject.h:227, exported]
static int ManualObject_textureCoord_2(lua_State* L, Ogre::ManualObject* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector4 xyzw;
        checkVector4(L, 2, xyzw);
        self->textureCoord(xyzw);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::textureCoord: %s", error.c_str());
}

// Ogre::ManualObject::textureCoord(Ogre::Real u) -> void  [OgreManualObject.h:215, exported]
static int ManualObject_textureCoord_3(lua_State* L, Ogre::ManualObject* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real u = (Ogre::Real)luaL_checknumber(L, 2);
        self->textureCoord(u);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::textureCoord: %s", error.c_str());
}

// Ogre::ManualObject::textureCoord(Ogre::Real u, Ogre::Real v) -> void  [OgreManualObject.h:217, exported]
static int ManualObject_textureCoord_4(lua_State* L, Ogre::ManualObject* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real u = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real v = (Ogre::Real)luaL_checknumber(L, 3);
        self->textureCoord(u, v);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::textureCoord: %s", error.c_str());
}

// Ogre::ManualObject::textureCoord(Ogre::Real u, Ogre::Real v, Ogre::Real w) -> void  [OgreManualObject.h:219, exported]
static int ManualObject_textureCoord_5(lua_State* L, Ogre::ManualObject* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real u = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real v = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real w = (Ogre::Real)luaL_checknumber(L, 4);
        self->textureCoord(u, v, w);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::textureCoord: %s", error.c_str());
}

// Ogre::ManualObject::textureCoord(Ogre::Real x, Ogre::Real y, Ogre::Real z, Ogre::Real w) -> void  [OgreManualObject.h:221, exported]
static int ManualObject_textureCoord_6(lua_State* L, Ogre::ManualObject* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real w = (Ogre::Real)luaL_checknumber(L, 5);
        self->textureCoord(x, y, z, w);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::textureCoord: %s", error.c_str());
}

// Overloads: textureCoord(Vector2 uv), textureCoord(Vector3 uvw), textureCoord(Vector4 xyzw), textureCoord(number u), textureCoord(number u, number v), textureCoord(number u, number v, number w) and textureCoord(number x, number y, number z, number w).
int ManualObjectBinding::textureCoord(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2) && !tableHasField(L, 2, "z") && !tableHasField(L, 2, "w")) return ManualObject_textureCoord_0(L, self, argc);
    if (argc == 1 && lua_istable(L, 2) && tableHasField(L, 2, "z") && !tableHasField(L, 2, "w")) return ManualObject_textureCoord_1(L, self, argc);
    if (argc == 1 && lua_istable(L, 2) && tableHasField(L, 2, "w") && tableHasField(L, 2, "w")) return ManualObject_textureCoord_2(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return ManualObject_textureCoord_3(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return ManualObject_textureCoord_4(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return ManualObject_textureCoord_5(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return ManualObject_textureCoord_6(L, self, argc);
    return luaL_error(L, "Ogre::ManualObject::textureCoord: no matching overload; expected textureCoord(Vector2 uv) or textureCoord(Vector3 uvw) or textureCoord(Vector4 xyzw) or textureCoord(number u) or textureCoord(number u, number v) or textureCoord(number u, number v, number w) or textureCoord(number x, number y, number z, number w)");
}

// Ogre::ManualObject::colour(const Ogre::ColourValue & col) -> void  [OgreManualObject.h:231, exported]
static int ManualObject_colour_0(lua_State* L, Ogre::ManualObject* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ColourValue col;
        checkColourValue(L, 2, col);
        self->colour(col);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::colour: %s", error.c_str());
}

// Ogre::ManualObject::colour(Ogre::Real r, Ogre::Real g, Ogre::Real b, Ogre::Real a = 1.0f) -> void  [OgreManualObject.h:235, exported]
static int ManualObject_colour_1(lua_State* L, Ogre::ManualObject* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Real r = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real g = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real b = (Ogre::Real)luaL_checknumber(L, 4);
        if (argc >= 4)
        {
            Ogre::Real a = (Ogre::Real)luaL_checknumber(L, 5);
            self->colour(r, g, b, a);
            return 0;
        }
        self->colour(r, g, b);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::colour: %s", error.c_str());
}

// Overloads: colour(ColourValue col) and colour(number r, number g, number b, [number a]).
int ManualObjectBinding::colour(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return ManualObject_colour_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return ManualObject_colour_1(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return ManualObject_colour_1(L, self, argc);
    return luaL_error(L, "Ogre::ManualObject::colour: no matching overload; expected colour(ColourValue col) or colour(number r, number g, number b, [number a])");
}

// Ogre::ManualObject::index(Ogre::uint32 idx) -> void  [OgreManualObject.h:248, exported]
int ManualObjectBinding::index(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 idx_ = (Ogre::uint32)luaL_checkinteger(L, 2);
        self->index(idx_);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::index: %s", error.c_str());
}

// Ogre::ManualObject::triangle(Ogre::uint32 i1, Ogre::uint32 i2, Ogre::uint32 i3) -> void  [OgreManualObject.h:257, exported]
int ManualObjectBinding::triangle(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 i1 = (Ogre::uint32)luaL_checkinteger(L, 2);
        Ogre::uint32 i2 = (Ogre::uint32)luaL_checkinteger(L, 3);
        Ogre::uint32 i3 = (Ogre::uint32)luaL_checkinteger(L, 4);
        self->triangle(i1, i2, i3);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::triangle: %s", error.c_str());
}

// Ogre::ManualObject::quad(Ogre::uint32 i1, Ogre::uint32 i2, Ogre::uint32 i3, Ogre::uint32 i4) -> void  [OgreManualObject.h:266, exported]
int ManualObjectBinding::quad(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 i1 = (Ogre::uint32)luaL_checkinteger(L, 2);
        Ogre::uint32 i2 = (Ogre::uint32)luaL_checkinteger(L, 3);
        Ogre::uint32 i3 = (Ogre::uint32)luaL_checkinteger(L, 4);
        Ogre::uint32 i4 = (Ogre::uint32)luaL_checkinteger(L, 5);
        self->quad(i1, i2, i3, i4);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::quad: %s", error.c_str());
}

// Ogre::ManualObject::getCurrentVertexCount() const -> size_t  [OgreManualObject.h:269, exported]
int ManualObjectBinding::getCurrentVertexCount(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getCurrentVertexCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::getCurrentVertexCount: %s", error.c_str());
}

// Ogre::ManualObject::getCurrentIndexCount() const -> size_t  [OgreManualObject.h:272, exported]
int ManualObjectBinding::getCurrentIndexCount(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getCurrentIndexCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::getCurrentIndexCount: %s", error.c_str());
}

// Ogre::ManualObject::end() -> Ogre::ManualObject::ManualObjectSection *  [OgreManualObject.h:278, exported]
int ManualObjectBinding::end(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ManualObject::ManualObjectSection* result = self->end();
        pushObject<Ogre::ManualObject::ManualObjectSection>(L, result, ManualObject_ManualObjectSectionBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::end: %s", error.c_str());
}

// Ogre::ManualObject::setMaterialName(size_t subIndex, const Ogre::String & name, const Ogre::String & group = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME) -> void  [OgreManualObject.h:289, exported]
int ManualObjectBinding::setMaterialName(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        size_t subIndex = (size_t)luaL_checkinteger(L, 2);
        Ogre::String name = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            Ogre::String group = luaL_checkstring(L, 4);
            self->setMaterialName(subIndex, name, group);
            return 0;
        }
        self->setMaterialName(subIndex, name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::setMaterialName: %s", error.c_str());
}

// Ogre::ManualObject::convertToMesh(const Ogre::String & meshName, const Ogre::String & groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME) -> Ogre::MeshPtr  [OgreManualObject.h:302, exported]
int ManualObjectBinding::convertToMesh(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String meshName = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::String groupName = luaL_checkstring(L, 3);
            Ogre::SharedPtr<Ogre::Mesh> result = self->convertToMesh(meshName, groupName);
            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Mesh> result = self->convertToMesh(meshName);
        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::convertToMesh: %s", error.c_str());
}

// Ogre::ManualObject::setUseIdentityProjection(bool useIdentityProjection) -> void  [OgreManualObject.h:314, exported]
int ManualObjectBinding::setUseIdentityProjection(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::ManualObject::setUseIdentityProjection: %s", error.c_str());
}

// Ogre::ManualObject::getUseIdentityProjection() const -> bool  [OgreManualObject.h:325, inline]
int ManualObjectBinding::getUseIdentityProjection(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::ManualObject::getUseIdentityProjection: %s", error.c_str());
}

// Ogre::ManualObject::setUseIdentityView(bool useIdentityView) -> void  [OgreManualObject.h:336, exported]
int ManualObjectBinding::setUseIdentityView(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::ManualObject::setUseIdentityView: %s", error.c_str());
}

// Ogre::ManualObject::getUseIdentityView() const -> bool  [OgreManualObject.h:347, inline]
int ManualObjectBinding::getUseIdentityView(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::ManualObject::getUseIdentityView: %s", error.c_str());
}

// Ogre::ManualObject::getSection(unsigned int index) const -> Ogre::ManualObject::ManualObjectSection *  [OgreManualObject.h:351, exported]
int ManualObjectBinding::getSection(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned int index = (unsigned int)luaL_checkinteger(L, 2);
        Ogre::ManualObject::ManualObjectSection* result = self->getSection(index);
        pushObject<Ogre::ManualObject::ManualObjectSection>(L, result, ManualObject_ManualObjectSectionBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::getSection: %s", error.c_str());
}

// Ogre::ManualObject::getNumSections() const -> unsigned int  [OgreManualObject.h:355, exported]
int ManualObjectBinding::getNumSections(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned int result = self->getNumSections();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::getNumSections: %s", error.c_str());
}

// Ogre::ManualObject::setKeepDeclarationOrder(bool keepOrder) -> void  [OgreManualObject.h:365, inline]
int ManualObjectBinding::setKeepDeclarationOrder(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool keepOrder = lua_toboolean(L, 2) != 0;
        self->setKeepDeclarationOrder(keepOrder);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::setKeepDeclarationOrder: %s", error.c_str());
}

// Ogre::ManualObject::getKeepDeclarationOrder() const -> bool  [OgreManualObject.h:371, inline]
int ManualObjectBinding::getKeepDeclarationOrder(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getKeepDeclarationOrder();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::getKeepDeclarationOrder: %s", error.c_str());
}

// Ogre::ManualObject::getMovableType() const -> const Ogre::String &  [OgreManualObject.h:375, exported]
int ManualObjectBinding::getMovableType(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::ManualObject::getMovableType: %s", error.c_str());
}

// Ogre::ManualObject::hasEdgeList() -> bool  [OgreManualObject.h:381, exported]
int ManualObjectBinding::hasEdgeList(lua_State* L)
{
    Ogre::ManualObject* self = ManualObjectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasEdgeList();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualObject::hasEdgeList: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 377: void _updateRenderQueue(...) - internal API (underscore prefix)
  line 379: Ogre::EdgeData * getEdgeList(...) - returns unbound Ogre type Ogre::EdgeData (tier 3)
  line 432: void visitRenderables(...) - returns unbound Ogre type Ogre::Renderable::Visitor (tier 3)
*/

// Registration

int ManualObjectBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.ManualObject", (void*)getInstance(L, 1));
}

void ManualObjectBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ManualObjectBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "clear", ManualObjectBinding::clear },
        { "estimateVertexCount", ManualObjectBinding::estimateVertexCount },
        { "estimateIndexCount", ManualObjectBinding::estimateIndexCount },
        { "begin", ManualObjectBinding::begin },
        { "setDynamic", ManualObjectBinding::setDynamic },
        { "getDynamic", ManualObjectBinding::getDynamic },
        { "beginUpdate", ManualObjectBinding::beginUpdate },
        { "position", ManualObjectBinding::position },
        { "normal", ManualObjectBinding::normal },
        { "tangent", ManualObjectBinding::tangent },
        { "textureCoord", ManualObjectBinding::textureCoord },
        { "colour", ManualObjectBinding::colour },
        { "index", ManualObjectBinding::index },
        { "triangle", ManualObjectBinding::triangle },
        { "quad", ManualObjectBinding::quad },
        { "getCurrentVertexCount", ManualObjectBinding::getCurrentVertexCount },
        { "getCurrentIndexCount", ManualObjectBinding::getCurrentIndexCount },
        { "end", ManualObjectBinding::end },
        { "setMaterialName", ManualObjectBinding::setMaterialName },
        { "convertToMesh", ManualObjectBinding::convertToMesh },
        { "setUseIdentityProjection", ManualObjectBinding::setUseIdentityProjection },
        { "getUseIdentityProjection", ManualObjectBinding::getUseIdentityProjection },
        { "setUseIdentityView", ManualObjectBinding::setUseIdentityView },
        { "getUseIdentityView", ManualObjectBinding::getUseIdentityView },
        { "getSection", ManualObjectBinding::getSection },
        { "getNumSections", ManualObjectBinding::getNumSections },
        { "setKeepDeclarationOrder", ManualObjectBinding::setKeepDeclarationOrder },
        { "getKeepDeclarationOrder", ManualObjectBinding::getKeepDeclarationOrder },
        { "getMovableType", ManualObjectBinding::getMovableType },
        { "hasEdgeList", ManualObjectBinding::hasEdgeList },
        { 0, 0 }
    };

    registerClass(
        L,
        ManualObjectBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ManualObjectBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.ManualObject -> Ogre.MovableObject) is wired in Register.cpp
    // setMetatableParent(L, ManualObjectBinding::getMetatableName(), MovableObjectBinding::getMetatableName());
    lua_pop(L, 1);
}

} // namespace KenshiLua
