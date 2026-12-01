// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Node
// Source: ogre/OgreNode.h class Ogre::Node
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreNode.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/NodeBinding.h"
#include "Bindings/Ogre/CameraBinding.h"
#include "Bindings/Ogre/DegreeBinding.h"
#include "Bindings/Ogre/Matrix3Binding.h"
#include "Bindings/Ogre/RadianBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Node* NodeBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Node>(L, idx, NodeBinding::getMetatableName());
}

// Getters and setters

// Ogre::Node::mGlobalIndex: size_t  [OgreNode.h:180]
static int Node_get_mGlobalIndex(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->mGlobalIndex);
    return 1;
}

static int Node_set_mGlobalIndex(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    size_t value = (size_t)luaL_checkinteger(L, 2);
    self->mGlobalIndex = value;
    return 0;
}

// Ogre::Node::mParentIndex: size_t  [OgreNode.h:182]
static int Node_get_mParentIndex(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->mParentIndex);
    return 1;
}

static int Node_set_mParentIndex(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    size_t value = (size_t)luaL_checkinteger(L, 2);
    self->mParentIndex = value;
    return 0;
}

// Methods

// Ogre::Node::setName(const Ogre::String & name) -> void  [OgreNode.h:198, inline]
int NodeBinding::setName(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->setName(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::setName: %s", error.c_str());
}

// Ogre::Node::getName() const -> const Ogre::String &  [OgreNode.h:201, inline]
int NodeBinding::getName(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::getName: %s", error.c_str());
}

// Ogre::Node::getParent() const -> Ogre::Node *  [OgreNode.h:204, exported]
int NodeBinding::getParent(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Node* result = self->getParent();
        OgreBindings::pushNode(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::getParent: %s", error.c_str());
}

// Ogre::Node::isStatic() const -> bool  [OgreNode.h:207, exported]
int NodeBinding::isStatic(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isStatic();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::isStatic: %s", error.c_str());
}

// Ogre::Node::setStatic(bool bStatic) -> bool  [OgreNode.h:224, exported]
int NodeBinding::setStatic(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool bStatic = lua_toboolean(L, 2) != 0;
        bool result = self->setStatic(bStatic);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::setStatic: %s", error.c_str());
}

// Ogre::Node::getDepthLevel() const -> Ogre::uint16  [OgreNode.h:227, inline]
int NodeBinding::getDepthLevel(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint16 result = self->getDepthLevel();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::getDepthLevel: %s", error.c_str());
}

// Ogre::Node::getOrientation() const -> Ogre::Quaternion  [OgreNode.h:240, exported]
int NodeBinding::getOrientation(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Quaternion result = self->getOrientation();
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::getOrientation: %s", error.c_str());
}

// Ogre::Node::setOrientation(Ogre::Quaternion q) -> void  [OgreNode.h:256, exported]
static int Node_setOrientation_0(lua_State* L, Ogre::Node* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Quaternion q;
        checkQuaternion(L, 2, q);
        self->setOrientation(q);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::setOrientation: %s", error.c_str());
}

// Ogre::Node::setOrientation(Ogre::Real w, Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreNode.h:272, exported]
static int Node_setOrientation_1(lua_State* L, Ogre::Node* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real w = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 5);
        self->setOrientation(w, x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::setOrientation: %s", error.c_str());
}

// Overloads: setOrientation(Quaternion q) and setOrientation(number w, number x, number y, number z).
int NodeBinding::setOrientation(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Node_setOrientation_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Node_setOrientation_1(L, self, argc);
    return luaL_error(L, "Ogre::Node::setOrientation: no matching overload; expected setOrientation(Quaternion q) or setOrientation(number w, number x, number y, number z)");
}

// Ogre::Node::resetOrientation() -> void  [OgreNode.h:287, exported]
int NodeBinding::resetOrientation(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->resetOrientation();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::resetOrientation: %s", error.c_str());
}

// Ogre::Node::setPosition(const Ogre::Vector3 & pos) -> void  [OgreNode.h:293, exported]
static int Node_setPosition_0(lua_State* L, Ogre::Node* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 pos;
        checkVector3(L, 2, pos);
        self->setPosition(pos);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::setPosition: %s", error.c_str());
}

// Ogre::Node::setPosition(Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreNode.h:299, exported]
static int Node_setPosition_1(lua_State* L, Ogre::Node* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 4);
        self->setPosition(x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::setPosition: %s", error.c_str());
}

// Overloads: setPosition(Vector3 pos) and setPosition(number x, number y, number z).
int NodeBinding::setPosition(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Node_setPosition_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Node_setPosition_1(L, self, argc);
    return luaL_error(L, "Ogre::Node::setPosition: no matching overload; expected setPosition(Vector3 pos) or setPosition(number x, number y, number z)");
}

// Ogre::Node::getPosition() const -> Ogre::Vector3  [OgreNode.h:305, exported]
int NodeBinding::getPosition(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getPosition();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::getPosition: %s", error.c_str());
}

// Ogre::Node::setScale(const Ogre::Vector3 & scale) -> void  [OgreNode.h:320, exported]
static int Node_setScale_0(lua_State* L, Ogre::Node* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 scale;
        checkVector3(L, 2, scale);
        self->setScale(scale);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::setScale: %s", error.c_str());
}

// Ogre::Node::setScale(Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreNode.h:335, exported]
static int Node_setScale_1(lua_State* L, Ogre::Node* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 4);
        self->setScale(x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::setScale: %s", error.c_str());
}

// Overloads: setScale(Vector3 scale) and setScale(number x, number y, number z).
int NodeBinding::setScale(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Node_setScale_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Node_setScale_1(L, self, argc);
    return luaL_error(L, "Ogre::Node::setScale: no matching overload; expected setScale(Vector3 scale) or setScale(number x, number y, number z)");
}

// Ogre::Node::getScale() const -> Ogre::Vector3  [OgreNode.h:341, exported]
int NodeBinding::getScale(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getScale();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::getScale: %s", error.c_str());
}

// Ogre::Node::setInheritOrientation(bool inherit) -> void  [OgreNode.h:356, exported]
int NodeBinding::setInheritOrientation(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool inherit = lua_toboolean(L, 2) != 0;
        self->setInheritOrientation(inherit);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::setInheritOrientation: %s", error.c_str());
}

// Ogre::Node::getInheritOrientation() const -> bool  [OgreNode.h:371, exported]
int NodeBinding::getInheritOrientation(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getInheritOrientation();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::getInheritOrientation: %s", error.c_str());
}

// Ogre::Node::setInheritScale(bool inherit) -> void  [OgreNode.h:385, exported]
int NodeBinding::setInheritScale(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool inherit = lua_toboolean(L, 2) != 0;
        self->setInheritScale(inherit);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::setInheritScale: %s", error.c_str());
}

// Ogre::Node::getInheritScale() const -> bool  [OgreNode.h:391, exported]
int NodeBinding::getInheritScale(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getInheritScale();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::getInheritScale: %s", error.c_str());
}

// Ogre::Node::scale(const Ogre::Vector3 & scale) -> void  [OgreNode.h:402, exported]
static int Node_scale_0(lua_State* L, Ogre::Node* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector3 scale;
        checkVector3(L, 2, scale);
        self->scale(scale);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::scale: %s", error.c_str());
}

// Ogre::Node::scale(Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreNode.h:413, exported]
static int Node_scale_1(lua_State* L, Ogre::Node* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 4);
        self->scale(x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::scale: %s", error.c_str());
}

// Overloads: scale(Vector3 scale) and scale(number x, number y, number z).
int NodeBinding::scale(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Node_scale_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Node_scale_1(L, self, argc);
    return luaL_error(L, "Ogre::Node::scale: no matching overload; expected scale(Vector3 scale) or scale(number x, number y, number z)");
}

// Ogre::Node::translate(const Ogre::Vector3 & d, Ogre::Node::TransformSpace relativeTo = TS_PARENT) -> void  [OgreNode.h:424, exported]
static int Node_translate_0(lua_State* L, Ogre::Node* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Vector3 d;
        checkVector3(L, 2, d);
        if (argc >= 2)
        {
            Ogre::Node::TransformSpace relativeTo = (Ogre::Node::TransformSpace)luaL_checkinteger(L, 3);
            self->translate(d, relativeTo);
            return 0;
        }
        self->translate(d);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::translate: %s", error.c_str());
}

// Ogre::Node::translate(const Ogre::Matrix3 & axes, const Ogre::Vector3 & move, Ogre::Node::TransformSpace relativeTo = TS_PARENT) -> void  [OgreNode.h:458, exported]
static int Node_translate_1(lua_State* L, Ogre::Node* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Matrix3 axes = *checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        Ogre::Vector3 move;
        checkVector3(L, 3, move);
        if (argc >= 3)
        {
            Ogre::Node::TransformSpace relativeTo = (Ogre::Node::TransformSpace)luaL_checkinteger(L, 4);
            self->translate(axes, move, relativeTo);
            return 0;
        }
        self->translate(axes, move);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::translate: %s", error.c_str());
}

// Ogre::Node::translate(Ogre::Real x, Ogre::Real y, Ogre::Real z, Ogre::Node::TransformSpace relativeTo = TS_PARENT) -> void  [OgreNode.h:438, exported]
static int Node_translate_2(lua_State* L, Ogre::Node* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 4);
        if (argc >= 4)
        {
            Ogre::Node::TransformSpace relativeTo = (Ogre::Node::TransformSpace)luaL_checkinteger(L, 5);
            self->translate(x, y, z, relativeTo);
            return 0;
        }
        self->translate(x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::translate: %s", error.c_str());
}

// Ogre::Node::translate(const Ogre::Matrix3 & axes, Ogre::Real x, Ogre::Real y, Ogre::Real z, Ogre::Node::TransformSpace relativeTo = TS_PARENT) -> void  [OgreNode.h:482, exported]
static int Node_translate_3(lua_State* L, Ogre::Node* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Matrix3 axes = *checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 5);
        if (argc >= 5)
        {
            Ogre::Node::TransformSpace relativeTo = (Ogre::Node::TransformSpace)luaL_checkinteger(L, 6);
            self->translate(axes, x, y, z, relativeTo);
            return 0;
        }
        self->translate(axes, x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::translate: %s", error.c_str());
}

// Overloads: translate(Vector3 d, [TransformSpace relativeTo]), translate(Matrix3 axes, Vector3 move, [TransformSpace relativeTo]), translate(number x, number y, number z, [TransformSpace relativeTo]) and translate(Matrix3 axes, number x, number y, number z, [TransformSpace relativeTo]).
int NodeBinding::translate(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Node_translate_0(L, self, argc);
    if (argc == 2 && lua_istable(L, 2) && lua_type(L, 3) == LUA_TNUMBER) return Node_translate_0(L, self, argc);
    if (argc == 2 && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr && lua_istable(L, 3)) return Node_translate_1(L, self, argc);
    if (argc == 3 && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr && lua_istable(L, 3) && lua_type(L, 4) == LUA_TNUMBER) return Node_translate_1(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Node_translate_2(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Node_translate_2(L, self, argc);
    if (argc == 4 && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Node_translate_3(L, self, argc);
    if (argc == 5 && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER) return Node_translate_3(L, self, argc);
    return luaL_error(L, "Ogre::Node::translate: no matching overload; expected translate(Vector3 d, [TransformSpace relativeTo]) or translate(Matrix3 axes, Vector3 move, [TransformSpace relativeTo]) or translate(number x, number y, number z, [TransformSpace relativeTo]) or translate(Matrix3 axes, number x, number y, number z, [TransformSpace relativeTo])");
}

// Ogre::Node::roll(const Ogre::Radian & angle, Ogre::Node::TransformSpace relativeTo = TS_LOCAL) -> void  [OgreNode.h:486, exported]
int NodeBinding::roll(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::Radian angle;
        if (!RadianBinding::read(L, 2, angle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        if (argc >= 2)
        {
            Ogre::Node::TransformSpace relativeTo = (Ogre::Node::TransformSpace)luaL_checkinteger(L, 3);
            self->roll(angle, relativeTo);
            return 0;
        }
        self->roll(angle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::roll: %s", error.c_str());
}

// Ogre::Node::pitch(const Ogre::Radian & angle, Ogre::Node::TransformSpace relativeTo = TS_LOCAL) -> void  [OgreNode.h:490, exported]
int NodeBinding::pitch(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::Radian angle;
        if (!RadianBinding::read(L, 2, angle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        if (argc >= 2)
        {
            Ogre::Node::TransformSpace relativeTo = (Ogre::Node::TransformSpace)luaL_checkinteger(L, 3);
            self->pitch(angle, relativeTo);
            return 0;
        }
        self->pitch(angle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::pitch: %s", error.c_str());
}

// Ogre::Node::yaw(const Ogre::Radian & angle, Ogre::Node::TransformSpace relativeTo = TS_LOCAL) -> void  [OgreNode.h:494, exported]
int NodeBinding::yaw(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::Radian angle;
        if (!RadianBinding::read(L, 2, angle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        if (argc >= 2)
        {
            Ogre::Node::TransformSpace relativeTo = (Ogre::Node::TransformSpace)luaL_checkinteger(L, 3);
            self->yaw(angle, relativeTo);
            return 0;
        }
        self->yaw(angle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::yaw: %s", error.c_str());
}

// Ogre::Node::rotate(const Ogre::Quaternion & q, Ogre::Node::TransformSpace relativeTo = TS_LOCAL) -> void  [OgreNode.h:502, exported]
static int Node_rotate_0(lua_State* L, Ogre::Node* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Quaternion q;
        checkQuaternion(L, 2, q);
        if (argc >= 2)
        {
            Ogre::Node::TransformSpace relativeTo = (Ogre::Node::TransformSpace)luaL_checkinteger(L, 3);
            self->rotate(q, relativeTo);
            return 0;
        }
        self->rotate(q);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::rotate: %s", error.c_str());
}

// Ogre::Node::rotate(const Ogre::Vector3 & axis, const Ogre::Radian & angle, Ogre::Node::TransformSpace relativeTo = TS_LOCAL) -> void  [OgreNode.h:498, exported]
static int Node_rotate_1(lua_State* L, Ogre::Node* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Vector3 axis;
        checkVector3(L, 2, axis);
        Ogre::Radian angle;
        if (!RadianBinding::read(L, 3, angle)) return luaL_argerror(L, 3, "Ogre.Radian or Ogre.Degree expected");
        if (argc >= 3)
        {
            Ogre::Node::TransformSpace relativeTo = (Ogre::Node::TransformSpace)luaL_checkinteger(L, 4);
            self->rotate(axis, angle, relativeTo);
            return 0;
        }
        self->rotate(axis, angle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::rotate: %s", error.c_str());
}

// Overloads: rotate(Quaternion q, [TransformSpace relativeTo]) and rotate(Vector3 axis, Radian angle, [TransformSpace relativeTo]).
int NodeBinding::rotate(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2) && tableHasField(L, 2, "w")) return Node_rotate_0(L, self, argc);
    if (argc == 2 && lua_istable(L, 2) && tableHasField(L, 2, "w") && lua_type(L, 3) == LUA_TNUMBER) return Node_rotate_0(L, self, argc);
    if (argc == 2 && lua_istable(L, 2) && !tableHasField(L, 2, "w") && testObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName()) != nullptr) return Node_rotate_1(L, self, argc);
    if (argc == 3 && lua_istable(L, 2) && !tableHasField(L, 2, "w") && testObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName()) != nullptr && lua_type(L, 4) == LUA_TNUMBER) return Node_rotate_1(L, self, argc);
    if (argc == 2 && lua_istable(L, 2) && !tableHasField(L, 2, "w") && (testObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName()) != nullptr || testObject<Ogre::Degree>(L, 3, DegreeBinding::getMetatableName()) != nullptr)) return Node_rotate_1(L, self, argc);
    if (argc == 3 && lua_istable(L, 2) && !tableHasField(L, 2, "w") && (testObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName()) != nullptr || testObject<Ogre::Degree>(L, 3, DegreeBinding::getMetatableName()) != nullptr) && lua_type(L, 4) == LUA_TNUMBER) return Node_rotate_1(L, self, argc);
    return luaL_error(L, "Ogre::Node::rotate: no matching overload; expected rotate(Quaternion q, [TransformSpace relativeTo]) or rotate(Vector3 axis, Radian angle, [TransformSpace relativeTo])");
}

// Ogre::Node::getLocalAxes() const -> Ogre::Matrix3  [OgreNode.h:506, exported]
int NodeBinding::getLocalAxes(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Matrix3 result = self->getLocalAxes();
        pushValue<Ogre::Matrix3>(L, result, Matrix3Binding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::getLocalAxes: %s", error.c_str());
}

// Ogre::Node::createChild(Ogre::SceneMemoryMgrTypes sceneType = SCENE_DYNAMIC, const Ogre::Vector3 & translate = Vector3::ZERO, const Ogre::Quaternion & rotate = Quaternion::IDENTITY) -> Ogre::Node *  [OgreNode.h:514, exported]
int NodeBinding::createChild(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Ogre::SceneMemoryMgrTypes sceneType = (Ogre::SceneMemoryMgrTypes)luaL_checkinteger(L, 2);
            if (argc >= 2)
            {
                Ogre::Vector3 translate;
                checkVector3(L, 3, translate);
                if (argc >= 3)
                {
                    Ogre::Quaternion rotate;
                    checkQuaternion(L, 4, rotate);
                    Ogre::Node* result = self->createChild(sceneType, translate, rotate);
                    OgreBindings::pushNode(L, result);
                    return 1;
                }
                Ogre::Node* result = self->createChild(sceneType, translate);
                OgreBindings::pushNode(L, result);
                return 1;
            }
            Ogre::Node* result = self->createChild(sceneType);
            OgreBindings::pushNode(L, result);
            return 1;
        }
        Ogre::Node* result = self->createChild();
        OgreBindings::pushNode(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::createChild: %s", error.c_str());
}

// Ogre::Node::addChild(Ogre::Node * child) -> void  [OgreNode.h:523, exported]
int NodeBinding::addChild(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Node* child = checkObject<Ogre::Node>(L, 2, NodeBinding::getMetatableName());
        self->addChild(child);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::addChild: %s", error.c_str());
}

// Ogre::Node::numChildren() const -> size_t  [OgreNode.h:527, inline]
int NodeBinding::numChildren(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->numChildren();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::numChildren: %s", error.c_str());
}

// Ogre::Node::getChild(size_t index) -> Ogre::Node *  [OgreNode.h:530, inline]
int NodeBinding::getChild(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t index = (size_t)luaL_checkinteger(L, 2);
        Ogre::Node* result = self->getChild(index);
        OgreBindings::pushNode(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::getChild: %s", error.c_str());
}

// Ogre::Node::removeChild(Ogre::Node * child) -> void  [OgreNode.h:564, exported]
int NodeBinding::removeChild(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Node* child = checkObject<Ogre::Node>(L, 2, NodeBinding::getMetatableName());
        self->removeChild(child);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::removeChild: %s", error.c_str());
}

// Ogre::Node::removeAllChildren() -> void  [OgreNode.h:569, exported]
int NodeBinding::removeAllChildren(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeAllChildren();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::removeAllChildren: %s", error.c_str());
}

// Ogre::Node::convertWorldToLocalPosition(const Ogre::Vector3 & worldPos) -> Ogre::Vector3  [OgreNode.h:678, exported]
int NodeBinding::convertWorldToLocalPosition(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 worldPos;
        checkVector3(L, 2, worldPos);
        Ogre::Vector3 result = self->convertWorldToLocalPosition(worldPos);
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::convertWorldToLocalPosition: %s", error.c_str());
}

// Ogre::Node::convertLocalToWorldPosition(const Ogre::Vector3 & localPos) -> Ogre::Vector3  [OgreNode.h:682, exported]
int NodeBinding::convertLocalToWorldPosition(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 localPos;
        checkVector3(L, 2, localPos);
        Ogre::Vector3 result = self->convertLocalToWorldPosition(localPos);
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::convertLocalToWorldPosition: %s", error.c_str());
}

// Ogre::Node::convertWorldToLocalOrientation(const Ogre::Quaternion & worldOrientation) -> Ogre::Quaternion  [OgreNode.h:685, exported]
int NodeBinding::convertWorldToLocalOrientation(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Quaternion worldOrientation;
        checkQuaternion(L, 2, worldOrientation);
        Ogre::Quaternion result = self->convertWorldToLocalOrientation(worldOrientation);
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::convertWorldToLocalOrientation: %s", error.c_str());
}

// Ogre::Node::convertLocalToWorldOrientation(const Ogre::Quaternion & localOrientation) -> Ogre::Quaternion  [OgreNode.h:689, exported]
int NodeBinding::convertLocalToWorldOrientation(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Quaternion localOrientation;
        checkQuaternion(L, 2, localOrientation);
        Ogre::Quaternion result = self->convertLocalToWorldOrientation(localOrientation);
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Node::convertLocalToWorldOrientation: %s", error.c_str());
}

// Ogre::Node::getSquaredViewDepth(const Ogre::Camera * cam) const -> Ogre::Real  [OgreNode.h:692, exported]
int NodeBinding::getSquaredViewDepth(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Node::getSquaredViewDepth: %s", error.c_str());
}

// Ogre::IdObject::getId() const -> Ogre::IdType  [OgreId.h:74, inline]
int NodeBinding::getId(lua_State* L)
{
    Ogre::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::IdType result = self->getId();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::IdObject::getId: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 76: bool operator_call(...) - operator
  line 81: bool operator_call(...) - operator
  line 230: Ogre::Transform & _getTransform(...) - internal API (underscore prefix)
  line 234: void _notifyStaticDirty(...) - internal API (underscore prefix)
  line 543: Ogre::Node::NodeVecIterator getChildIterator(...) - Ogre iterator type
  line 555: Ogre::Node::ConstNodeVecIterator getChildIterator(...) - Ogre iterator type
  line 575: void _setDerivedPosition(...) - internal API (underscore prefix)
  line 582: void _setDerivedOrientation(...) - internal API (underscore prefix)
  line 591: Ogre::Quaternion _getDerivedOrientation(...) - internal API (underscore prefix)
  line 601: Ogre::Quaternion _getDerivedOrientationUpdated(...) - internal API (underscore prefix)
  line 610: Ogre::Vector3 _getDerivedPosition(...) - internal API (underscore prefix)
  line 620: Ogre::Vector3 _getDerivedPositionUpdated(...) - internal API (underscore prefix)
  line 629: Ogre::Vector3 _getDerivedScale(...) - internal API (underscore prefix)
  line 639: Ogre::Vector3 _getDerivedScaleUpdated(...) - internal API (underscore prefix)
  line 651: const Ogre::Matrix4 & _getFullTransform(...) - internal API (underscore prefix)
  line 658: const Ogre::Matrix4 & _getFullTransformUpdated(...) - internal API (underscore prefix)
  line 665: void setListener(...) - requires a C++ listener implementation
  line 669: Ogre::Node::Listener * getListener(...) - requires a C++ listener implementation
  line 675: void updateAllTransforms(...) - returns unbound Ogre type Ogre::Transform (tier 3)
  line 695: Ogre::Node::DebugRenderable * getDebugRenderable(...) - returns unbound Ogre type Ogre::Node::DebugRenderable (tier 3)
  line 704: void setUserAny(...) - deprecated
  line 709: const Ogre::Any & getUserAny(...) - deprecated
  line 715: Ogre::UserObjectBindings & getUserObjectBindings(...) - returns unbound Ogre type Ogre::UserObjectBindings (tier 3)
  line 721: const Ogre::UserObjectBindings & getUserObjectBindings(...) - returns unbound Ogre type Ogre::UserObjectBindings (tier 3)
  line 728: void _setNullNodeMemoryManager(...) - internal API (underscore prefix)
  line 733: void _callMemoryChangeListeners(...) - internal API (underscore prefix)
*/

// Registration

int NodeBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Node", (void*)getInstance(L, 1));
}

void NodeBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", NodeBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setName", NodeBinding::setName },
        { "getName", NodeBinding::getName },
        { "getParent", NodeBinding::getParent },
        { "isStatic", NodeBinding::isStatic },
        { "setStatic", NodeBinding::setStatic },
        { "getDepthLevel", NodeBinding::getDepthLevel },
        { "getOrientation", NodeBinding::getOrientation },
        { "setOrientation", NodeBinding::setOrientation },
        { "resetOrientation", NodeBinding::resetOrientation },
        { "setPosition", NodeBinding::setPosition },
        { "getPosition", NodeBinding::getPosition },
        { "setScale", NodeBinding::setScale },
        { "getScale", NodeBinding::getScale },
        { "setInheritOrientation", NodeBinding::setInheritOrientation },
        { "getInheritOrientation", NodeBinding::getInheritOrientation },
        { "setInheritScale", NodeBinding::setInheritScale },
        { "getInheritScale", NodeBinding::getInheritScale },
        { "scale", NodeBinding::scale },
        { "translate", NodeBinding::translate },
        { "roll", NodeBinding::roll },
        { "pitch", NodeBinding::pitch },
        { "yaw", NodeBinding::yaw },
        { "rotate", NodeBinding::rotate },
        { "getLocalAxes", NodeBinding::getLocalAxes },
        { "createChild", NodeBinding::createChild },
        { "addChild", NodeBinding::addChild },
        { "numChildren", NodeBinding::numChildren },
        { "getChild", NodeBinding::getChild },
        { "removeChild", NodeBinding::removeChild },
        { "removeAllChildren", NodeBinding::removeAllChildren },
        { "convertWorldToLocalPosition", NodeBinding::convertWorldToLocalPosition },
        { "convertLocalToWorldPosition", NodeBinding::convertLocalToWorldPosition },
        { "convertWorldToLocalOrientation", NodeBinding::convertWorldToLocalOrientation },
        { "convertLocalToWorldOrientation", NodeBinding::convertLocalToWorldOrientation },
        { "getSquaredViewDepth", NodeBinding::getSquaredViewDepth },
        { "getId", NodeBinding::getId },
        { 0, 0 }
    };

    registerClass(
        L,
        NodeBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, NodeBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "mGlobalIndex", Node_get_mGlobalIndex);
    registerGetter(L, "mParentIndex", Node_get_mParentIndex);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "mGlobalIndex", Node_set_mGlobalIndex);
    registerSetter(L, "mParentIndex", Node_set_mParentIndex);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
