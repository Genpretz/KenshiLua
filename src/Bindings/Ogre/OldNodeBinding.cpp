// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class OldNode
// Source: ogre/OgreOldNode.h class Ogre::OldNode
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreOldNode.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/OldNodeBinding.h"
#include "Bindings/Ogre/CameraBinding.h"
#include "Bindings/Ogre/DegreeBinding.h"
#include "Bindings/Ogre/Matrix3Binding.h"
#include "Bindings/Ogre/RadianBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::OldNode* OldNodeBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::OldNode>(L, idx, OldNodeBinding::getMetatableName());
}

// Methods

// Ogre::OldNode::getName() const -> const Ogre::String &  [OgreOldNode.h:250, exported]
int OldNodeBinding::getName(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::OldNode::getName: %s", error.c_str());
}

// Ogre::OldNode::getParent() const -> Ogre::OldNode *  [OgreOldNode.h:254, exported]
int OldNodeBinding::getParent(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::OldNode* result = self->getParent();
        pushObject<Ogre::OldNode>(L, result, OldNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::getParent: %s", error.c_str());
}

// Ogre::OldNode::getOrientation() const -> const Ogre::Quaternion &  [OgreOldNode.h:258, exported]
int OldNodeBinding::getOrientation(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Quaternion& result = self->getOrientation();
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::getOrientation: %s", error.c_str());
}

// Ogre::OldNode::setOrientation(const Ogre::Quaternion & q) -> void  [OgreOldNode.h:273, exported]
static int OldNode_setOrientation_0(lua_State* L, Ogre::OldNode* self, int argc)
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
    return luaL_error(L, "Ogre::OldNode::setOrientation: %s", error.c_str());
}

// Ogre::OldNode::setOrientation(Ogre::Real w, Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreOldNode.h:288, exported]
static int OldNode_setOrientation_1(lua_State* L, Ogre::OldNode* self, int argc)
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
    return luaL_error(L, "Ogre::OldNode::setOrientation: %s", error.c_str());
}

// Overloads: setOrientation(Quaternion q) and setOrientation(number w, number x, number y, number z).
int OldNodeBinding::setOrientation(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return OldNode_setOrientation_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return OldNode_setOrientation_1(L, self, argc);
    return luaL_error(L, "Ogre::OldNode::setOrientation: no matching overload; expected setOrientation(Quaternion q) or setOrientation(number w, number x, number y, number z)");
}

// Ogre::OldNode::resetOrientation() -> void  [OgreOldNode.h:303, exported]
int OldNodeBinding::resetOrientation(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::OldNode::resetOrientation: %s", error.c_str());
}

// Ogre::OldNode::setPosition(const Ogre::Vector3 & pos) -> void  [OgreOldNode.h:307, exported]
static int OldNode_setPosition_0(lua_State* L, Ogre::OldNode* self, int argc)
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
    return luaL_error(L, "Ogre::OldNode::setPosition: %s", error.c_str());
}

// Ogre::OldNode::setPosition(Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreOldNode.h:311, exported]
static int OldNode_setPosition_1(lua_State* L, Ogre::OldNode* self, int argc)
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
    return luaL_error(L, "Ogre::OldNode::setPosition: %s", error.c_str());
}

// Overloads: setPosition(Vector3 pos) and setPosition(number x, number y, number z).
int OldNodeBinding::setPosition(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return OldNode_setPosition_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return OldNode_setPosition_1(L, self, argc);
    return luaL_error(L, "Ogre::OldNode::setPosition: no matching overload; expected setPosition(Vector3 pos) or setPosition(number x, number y, number z)");
}

// Ogre::OldNode::getPosition() const -> const Ogre::Vector3 &  [OgreOldNode.h:315, exported]
int OldNodeBinding::getPosition(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Vector3& result = self->getPosition();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::getPosition: %s", error.c_str());
}

// Ogre::OldNode::setScale(const Ogre::Vector3 & scale) -> void  [OgreOldNode.h:329, exported]
static int OldNode_setScale_0(lua_State* L, Ogre::OldNode* self, int argc)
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
    return luaL_error(L, "Ogre::OldNode::setScale: %s", error.c_str());
}

// Ogre::OldNode::setScale(Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreOldNode.h:343, exported]
static int OldNode_setScale_1(lua_State* L, Ogre::OldNode* self, int argc)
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
    return luaL_error(L, "Ogre::OldNode::setScale: %s", error.c_str());
}

// Overloads: setScale(Vector3 scale) and setScale(number x, number y, number z).
int OldNodeBinding::setScale(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return OldNode_setScale_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return OldNode_setScale_1(L, self, argc);
    return luaL_error(L, "Ogre::OldNode::setScale: no matching overload; expected setScale(Vector3 scale) or setScale(number x, number y, number z)");
}

// Ogre::OldNode::getScale() const -> const Ogre::Vector3 &  [OgreOldNode.h:347, exported]
int OldNodeBinding::getScale(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Vector3& result = self->getScale();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::getScale: %s", error.c_str());
}

// Ogre::OldNode::setInheritOrientation(bool inherit) -> void  [OgreOldNode.h:362, exported]
int OldNodeBinding::setInheritOrientation(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::OldNode::setInheritOrientation: %s", error.c_str());
}

// Ogre::OldNode::getInheritOrientation() const -> bool  [OgreOldNode.h:377, exported]
int OldNodeBinding::getInheritOrientation(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::OldNode::getInheritOrientation: %s", error.c_str());
}

// Ogre::OldNode::setInheritScale(bool inherit) -> void  [OgreOldNode.h:391, exported]
int OldNodeBinding::setInheritScale(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::OldNode::setInheritScale: %s", error.c_str());
}

// Ogre::OldNode::getInheritScale() const -> bool  [OgreOldNode.h:397, exported]
int OldNodeBinding::getInheritScale(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::OldNode::getInheritScale: %s", error.c_str());
}

// Ogre::OldNode::scale(const Ogre::Vector3 & scale) -> void  [OgreOldNode.h:408, exported]
static int OldNode_scale_0(lua_State* L, Ogre::OldNode* self, int argc)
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
    return luaL_error(L, "Ogre::OldNode::scale: %s", error.c_str());
}

// Ogre::OldNode::scale(Ogre::Real x, Ogre::Real y, Ogre::Real z) -> void  [OgreOldNode.h:419, exported]
static int OldNode_scale_1(lua_State* L, Ogre::OldNode* self, int argc)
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
    return luaL_error(L, "Ogre::OldNode::scale: %s", error.c_str());
}

// Overloads: scale(Vector3 scale) and scale(number x, number y, number z).
int OldNodeBinding::scale(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return OldNode_scale_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return OldNode_scale_1(L, self, argc);
    return luaL_error(L, "Ogre::OldNode::scale: no matching overload; expected scale(Vector3 scale) or scale(number x, number y, number z)");
}

// Ogre::OldNode::translate(const Ogre::Vector3 & d, Ogre::OldNode::TransformSpace relativeTo = TS_PARENT) -> void  [OgreOldNode.h:430, exported]
static int OldNode_translate_0(lua_State* L, Ogre::OldNode* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Vector3 d;
        checkVector3(L, 2, d);
        if (argc >= 2)
        {
            Ogre::OldNode::TransformSpace relativeTo = (Ogre::OldNode::TransformSpace)luaL_checkinteger(L, 3);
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
    return luaL_error(L, "Ogre::OldNode::translate: %s", error.c_str());
}

// Ogre::OldNode::translate(const Ogre::Matrix3 & axes, const Ogre::Vector3 & move, Ogre::OldNode::TransformSpace relativeTo = TS_PARENT) -> void  [OgreOldNode.h:464, exported]
static int OldNode_translate_1(lua_State* L, Ogre::OldNode* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Matrix3 axes = *checkObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName());
        Ogre::Vector3 move;
        checkVector3(L, 3, move);
        if (argc >= 3)
        {
            Ogre::OldNode::TransformSpace relativeTo = (Ogre::OldNode::TransformSpace)luaL_checkinteger(L, 4);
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
    return luaL_error(L, "Ogre::OldNode::translate: %s", error.c_str());
}

// Ogre::OldNode::translate(Ogre::Real x, Ogre::Real y, Ogre::Real z, Ogre::OldNode::TransformSpace relativeTo = TS_PARENT) -> void  [OgreOldNode.h:444, exported]
static int OldNode_translate_2(lua_State* L, Ogre::OldNode* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Real x = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real y = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real z = (Ogre::Real)luaL_checknumber(L, 4);
        if (argc >= 4)
        {
            Ogre::OldNode::TransformSpace relativeTo = (Ogre::OldNode::TransformSpace)luaL_checkinteger(L, 5);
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
    return luaL_error(L, "Ogre::OldNode::translate: %s", error.c_str());
}

// Ogre::OldNode::translate(const Ogre::Matrix3 & axes, Ogre::Real x, Ogre::Real y, Ogre::Real z, Ogre::OldNode::TransformSpace relativeTo = TS_PARENT) -> void  [OgreOldNode.h:488, exported]
static int OldNode_translate_3(lua_State* L, Ogre::OldNode* self, int argc)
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
            Ogre::OldNode::TransformSpace relativeTo = (Ogre::OldNode::TransformSpace)luaL_checkinteger(L, 6);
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
    return luaL_error(L, "Ogre::OldNode::translate: %s", error.c_str());
}

// Overloads: translate(Vector3 d, [TransformSpace relativeTo]), translate(Matrix3 axes, Vector3 move, [TransformSpace relativeTo]), translate(number x, number y, number z, [TransformSpace relativeTo]) and translate(Matrix3 axes, number x, number y, number z, [TransformSpace relativeTo]).
int OldNodeBinding::translate(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return OldNode_translate_0(L, self, argc);
    if (argc == 2 && lua_istable(L, 2) && lua_type(L, 3) == LUA_TNUMBER) return OldNode_translate_0(L, self, argc);
    if (argc == 2 && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr && lua_istable(L, 3)) return OldNode_translate_1(L, self, argc);
    if (argc == 3 && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr && lua_istable(L, 3) && lua_type(L, 4) == LUA_TNUMBER) return OldNode_translate_1(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return OldNode_translate_2(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return OldNode_translate_2(L, self, argc);
    if (argc == 4 && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return OldNode_translate_3(L, self, argc);
    if (argc == 5 && testObject<Ogre::Matrix3>(L, 2, Matrix3Binding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER) return OldNode_translate_3(L, self, argc);
    return luaL_error(L, "Ogre::OldNode::translate: no matching overload; expected translate(Vector3 d, [TransformSpace relativeTo]) or translate(Matrix3 axes, Vector3 move, [TransformSpace relativeTo]) or translate(number x, number y, number z, [TransformSpace relativeTo]) or translate(Matrix3 axes, number x, number y, number z, [TransformSpace relativeTo])");
}

// Ogre::OldNode::roll(const Ogre::Radian & angle, Ogre::OldNode::TransformSpace relativeTo = TS_LOCAL) -> void  [OgreOldNode.h:492, exported]
int OldNodeBinding::roll(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::Radian angle;
        if (!RadianBinding::read(L, 2, angle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        if (argc >= 2)
        {
            Ogre::OldNode::TransformSpace relativeTo = (Ogre::OldNode::TransformSpace)luaL_checkinteger(L, 3);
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
    return luaL_error(L, "Ogre::OldNode::roll: %s", error.c_str());
}

// Ogre::OldNode::pitch(const Ogre::Radian & angle, Ogre::OldNode::TransformSpace relativeTo = TS_LOCAL) -> void  [OgreOldNode.h:496, exported]
int OldNodeBinding::pitch(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::Radian angle;
        if (!RadianBinding::read(L, 2, angle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        if (argc >= 2)
        {
            Ogre::OldNode::TransformSpace relativeTo = (Ogre::OldNode::TransformSpace)luaL_checkinteger(L, 3);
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
    return luaL_error(L, "Ogre::OldNode::pitch: %s", error.c_str());
}

// Ogre::OldNode::yaw(const Ogre::Radian & angle, Ogre::OldNode::TransformSpace relativeTo = TS_LOCAL) -> void  [OgreOldNode.h:500, exported]
int OldNodeBinding::yaw(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::Radian angle;
        if (!RadianBinding::read(L, 2, angle)) return luaL_argerror(L, 2, "Ogre.Radian or Ogre.Degree expected");
        if (argc >= 2)
        {
            Ogre::OldNode::TransformSpace relativeTo = (Ogre::OldNode::TransformSpace)luaL_checkinteger(L, 3);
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
    return luaL_error(L, "Ogre::OldNode::yaw: %s", error.c_str());
}

// Ogre::OldNode::rotate(const Ogre::Quaternion & q, Ogre::OldNode::TransformSpace relativeTo = TS_LOCAL) -> void  [OgreOldNode.h:508, exported]
static int OldNode_rotate_0(lua_State* L, Ogre::OldNode* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Quaternion q;
        checkQuaternion(L, 2, q);
        if (argc >= 2)
        {
            Ogre::OldNode::TransformSpace relativeTo = (Ogre::OldNode::TransformSpace)luaL_checkinteger(L, 3);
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
    return luaL_error(L, "Ogre::OldNode::rotate: %s", error.c_str());
}

// Ogre::OldNode::rotate(const Ogre::Vector3 & axis, const Ogre::Radian & angle, Ogre::OldNode::TransformSpace relativeTo = TS_LOCAL) -> void  [OgreOldNode.h:504, exported]
static int OldNode_rotate_1(lua_State* L, Ogre::OldNode* self, int argc)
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
            Ogre::OldNode::TransformSpace relativeTo = (Ogre::OldNode::TransformSpace)luaL_checkinteger(L, 4);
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
    return luaL_error(L, "Ogre::OldNode::rotate: %s", error.c_str());
}

// Overloads: rotate(Quaternion q, [TransformSpace relativeTo]) and rotate(Vector3 axis, Radian angle, [TransformSpace relativeTo]).
int OldNodeBinding::rotate(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2) && tableHasField(L, 2, "w")) return OldNode_rotate_0(L, self, argc);
    if (argc == 2 && lua_istable(L, 2) && tableHasField(L, 2, "w") && lua_type(L, 3) == LUA_TNUMBER) return OldNode_rotate_0(L, self, argc);
    if (argc == 2 && lua_istable(L, 2) && !tableHasField(L, 2, "w") && testObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName()) != nullptr) return OldNode_rotate_1(L, self, argc);
    if (argc == 3 && lua_istable(L, 2) && !tableHasField(L, 2, "w") && testObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName()) != nullptr && lua_type(L, 4) == LUA_TNUMBER) return OldNode_rotate_1(L, self, argc);
    if (argc == 2 && lua_istable(L, 2) && !tableHasField(L, 2, "w") && (testObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName()) != nullptr || testObject<Ogre::Degree>(L, 3, DegreeBinding::getMetatableName()) != nullptr)) return OldNode_rotate_1(L, self, argc);
    if (argc == 3 && lua_istable(L, 2) && !tableHasField(L, 2, "w") && (testObject<Ogre::Radian>(L, 3, RadianBinding::getMetatableName()) != nullptr || testObject<Ogre::Degree>(L, 3, DegreeBinding::getMetatableName()) != nullptr) && lua_type(L, 4) == LUA_TNUMBER) return OldNode_rotate_1(L, self, argc);
    return luaL_error(L, "Ogre::OldNode::rotate: no matching overload; expected rotate(Quaternion q, [TransformSpace relativeTo]) or rotate(Vector3 axis, Radian angle, [TransformSpace relativeTo])");
}

// Ogre::OldNode::getLocalAxes() const -> Ogre::Matrix3  [OgreOldNode.h:512, exported]
int OldNodeBinding::getLocalAxes(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::OldNode::getLocalAxes: %s", error.c_str());
}

// Ogre::OldNode::createChild(const Ogre::Vector3 & translate = Vector3::ZERO, const Ogre::Quaternion & rotate = Quaternion::IDENTITY) -> Ogre::OldNode *  [OgreOldNode.h:520, exported]
static int OldNode_createChild_0(lua_State* L, Ogre::OldNode* self, int argc)
{
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Ogre::Vector3 translate;
            checkVector3(L, 2, translate);
            if (argc >= 2)
            {
                Ogre::Quaternion rotate;
                checkQuaternion(L, 3, rotate);
                Ogre::OldNode* result = self->createChild(translate, rotate);
                pushObject<Ogre::OldNode>(L, result, OldNodeBinding::getMetatableName());
                return 1;
            }
            Ogre::OldNode* result = self->createChild(translate);
            pushObject<Ogre::OldNode>(L, result, OldNodeBinding::getMetatableName());
            return 1;
        }
        Ogre::OldNode* result = self->createChild();
        pushObject<Ogre::OldNode>(L, result, OldNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::createChild: %s", error.c_str());
}

// Ogre::OldNode::createChild(const Ogre::String & name, const Ogre::Vector3 & translate = Vector3::ZERO, const Ogre::Quaternion & rotate = Quaternion::IDENTITY) -> Ogre::OldNode *  [OgreOldNode.h:533, exported]
static int OldNode_createChild_1(lua_State* L, Ogre::OldNode* self, int argc)
{
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::Vector3 translate;
            checkVector3(L, 3, translate);
            if (argc >= 3)
            {
                Ogre::Quaternion rotate;
                checkQuaternion(L, 4, rotate);
                Ogre::OldNode* result = self->createChild(name, translate, rotate);
                pushObject<Ogre::OldNode>(L, result, OldNodeBinding::getMetatableName());
                return 1;
            }
            Ogre::OldNode* result = self->createChild(name, translate);
            pushObject<Ogre::OldNode>(L, result, OldNodeBinding::getMetatableName());
            return 1;
        }
        Ogre::OldNode* result = self->createChild(name);
        pushObject<Ogre::OldNode>(L, result, OldNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::createChild: %s", error.c_str());
}

// Overloads: createChild([Vector3 translate], [Quaternion rotate]) and createChild(string name, [Vector3 translate], [Quaternion rotate]).
int OldNodeBinding::createChild(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return OldNode_createChild_0(L, self, argc);
    if (argc == 1 && lua_istable(L, 2)) return OldNode_createChild_0(L, self, argc);
    if (argc == 2 && lua_istable(L, 2) && lua_istable(L, 3) && tableHasField(L, 3, "w")) return OldNode_createChild_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return OldNode_createChild_1(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TSTRING && lua_istable(L, 3) && !tableHasField(L, 3, "w")) return OldNode_createChild_1(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TSTRING && lua_istable(L, 3) && !tableHasField(L, 3, "w") && lua_istable(L, 4)) return OldNode_createChild_1(L, self, argc);
    return luaL_error(L, "Ogre::OldNode::createChild: no matching overload; expected createChild([Vector3 translate], [Quaternion rotate]) or createChild(string name, [Vector3 translate], [Quaternion rotate])");
}

// Ogre::OldNode::addChild(Ogre::OldNode * child) -> void  [OgreOldNode.h:539, exported]
int OldNodeBinding::addChild(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::OldNode* child = checkObject<Ogre::OldNode>(L, 2, OldNodeBinding::getMetatableName());
        self->addChild(child);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::addChild: %s", error.c_str());
}

// Ogre::OldNode::numChildren() const -> unsigned short  [OgreOldNode.h:543, exported]
int OldNodeBinding::numChildren(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short result = self->numChildren();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::numChildren: %s", error.c_str());
}

// Ogre::OldNode::getChild(const Ogre::String & name) const -> Ogre::OldNode *  [OgreOldNode.h:553, exported]
static int OldNode_getChild_0(lua_State* L, Ogre::OldNode* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::OldNode* result = self->getChild(name);
        pushObject<Ogre::OldNode>(L, result, OldNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::getChild: %s", error.c_str());
}

// Ogre::OldNode::getChild(unsigned short index) const -> Ogre::OldNode *  [OgreOldNode.h:549, exported]
static int OldNode_getChild_1(lua_State* L, Ogre::OldNode* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        unsigned short index = (unsigned short)luaL_checkinteger(L, 2);
        Ogre::OldNode* result = self->getChild(index);
        pushObject<Ogre::OldNode>(L, result, OldNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::getChild: %s", error.c_str());
}

// Overloads: getChild(string name) and getChild(integer index).
int OldNodeBinding::getChild(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return OldNode_getChild_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return OldNode_getChild_1(L, self, argc);
    return luaL_error(L, "Ogre::OldNode::getChild: no matching overload; expected getChild(string name) or getChild(integer index)");
}

// Ogre::OldNode::removeChild(Ogre::OldNode * child) -> Ogre::OldNode *  [OgreOldNode.h:594, exported]
static int OldNode_removeChild_0(lua_State* L, Ogre::OldNode* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::OldNode* child = checkObject<Ogre::OldNode>(L, 2, OldNodeBinding::getMetatableName());
        Ogre::OldNode* result = self->removeChild(child);
        pushObject<Ogre::OldNode>(L, result, OldNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::removeChild: %s", error.c_str());
}

// Ogre::OldNode::removeChild(const Ogre::String & name) -> Ogre::OldNode *  [OgreOldNode.h:601, exported]
static int OldNode_removeChild_1(lua_State* L, Ogre::OldNode* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::OldNode* result = self->removeChild(name);
        pushObject<Ogre::OldNode>(L, result, OldNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::removeChild: %s", error.c_str());
}

// Ogre::OldNode::removeChild(unsigned short index) -> Ogre::OldNode *  [OgreOldNode.h:586, exported]
static int OldNode_removeChild_2(lua_State* L, Ogre::OldNode* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        unsigned short index = (unsigned short)luaL_checkinteger(L, 2);
        Ogre::OldNode* result = self->removeChild(index);
        pushObject<Ogre::OldNode>(L, result, OldNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::removeChild: %s", error.c_str());
}

// Overloads: removeChild(Ogre.OldNode child), removeChild(string name) and removeChild(integer index).
int OldNodeBinding::removeChild(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::OldNode>(L, 2, OldNodeBinding::getMetatableName()) != nullptr) return OldNode_removeChild_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return OldNode_removeChild_1(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return OldNode_removeChild_2(L, self, argc);
    return luaL_error(L, "Ogre::OldNode::removeChild: no matching overload; expected removeChild(Ogre.OldNode child) or removeChild(string name) or removeChild(integer index)");
}

// Ogre::OldNode::removeAllChildren() -> void  [OgreOldNode.h:605, exported]
int OldNodeBinding::removeAllChildren(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::OldNode::removeAllChildren: %s", error.c_str());
}

// Ogre::OldNode::setInitialState() -> void  [OgreOldNode.h:679, exported]
int OldNodeBinding::setInitialState(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->setInitialState();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::setInitialState: %s", error.c_str());
}

// Ogre::OldNode::resetToInitialState() -> void  [OgreOldNode.h:682, exported]
int OldNodeBinding::resetToInitialState(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->resetToInitialState();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::resetToInitialState: %s", error.c_str());
}

// Ogre::OldNode::getInitialPosition() const -> const Ogre::Vector3 &  [OgreOldNode.h:688, exported]
int OldNodeBinding::getInitialPosition(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Vector3& result = self->getInitialPosition();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::getInitialPosition: %s", error.c_str());
}

// Ogre::OldNode::convertWorldToLocalPosition(const Ogre::Vector3 & worldPos) -> Ogre::Vector3  [OgreOldNode.h:691, exported]
int OldNodeBinding::convertWorldToLocalPosition(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::OldNode::convertWorldToLocalPosition: %s", error.c_str());
}

// Ogre::OldNode::convertLocalToWorldPosition(const Ogre::Vector3 & localPos) -> Ogre::Vector3  [OgreOldNode.h:695, exported]
int OldNodeBinding::convertLocalToWorldPosition(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::OldNode::convertLocalToWorldPosition: %s", error.c_str());
}

// Ogre::OldNode::convertWorldToLocalOrientation(const Ogre::Quaternion & worldOrientation) -> Ogre::Quaternion  [OgreOldNode.h:698, exported]
int OldNodeBinding::convertWorldToLocalOrientation(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::OldNode::convertWorldToLocalOrientation: %s", error.c_str());
}

// Ogre::OldNode::convertLocalToWorldOrientation(const Ogre::Quaternion & localOrientation) -> Ogre::Quaternion  [OgreOldNode.h:702, exported]
int OldNodeBinding::convertLocalToWorldOrientation(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::OldNode::convertLocalToWorldOrientation: %s", error.c_str());
}

// Ogre::OldNode::getInitialOrientation() const -> const Ogre::Quaternion &  [OgreOldNode.h:705, exported]
int OldNodeBinding::getInitialOrientation(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Quaternion& result = self->getInitialOrientation();
        pushQuaternion(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::getInitialOrientation: %s", error.c_str());
}

// Ogre::OldNode::getInitialScale() const -> const Ogre::Vector3 &  [OgreOldNode.h:708, exported]
int OldNodeBinding::getInitialScale(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::Vector3& result = self->getInitialScale();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::getInitialScale: %s", error.c_str());
}

// Ogre::OldNode::getSquaredViewDepth(const Ogre::Camera * cam) const -> Ogre::Real  [OgreOldNode.h:711, exported]
int OldNodeBinding::getSquaredViewDepth(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::OldNode::getSquaredViewDepth: %s", error.c_str());
}

// Ogre::OldNode::needUpdate(bool forceParentUpdate = false) -> void  [OgreOldNode.h:720, exported]
int OldNodeBinding::needUpdate(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool forceParentUpdate = lua_toboolean(L, 2) != 0;
            self->needUpdate(forceParentUpdate);
            return 0;
        }
        self->needUpdate();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::needUpdate: %s", error.c_str());
}

// Ogre::OldNode::requestUpdate(Ogre::OldNode * child, bool forceParentUpdate = false) -> void  [OgreOldNode.h:725, exported]
int OldNodeBinding::requestUpdate(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::OldNode* child = checkObject<Ogre::OldNode>(L, 2, OldNodeBinding::getMetatableName());
        if (argc >= 2)
        {
            bool forceParentUpdate = lua_toboolean(L, 3) != 0;
            self->requestUpdate(child, forceParentUpdate);
            return 0;
        }
        self->requestUpdate(child);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::requestUpdate: %s", error.c_str());
}

// Ogre::OldNode::cancelUpdate(Ogre::OldNode * child) -> void  [OgreOldNode.h:727, exported]
int OldNodeBinding::cancelUpdate(lua_State* L)
{
    Ogre::OldNode* self = OldNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::OldNode* child = checkObject<Ogre::OldNode>(L, 2, OldNodeBinding::getMetatableName());
        self->cancelUpdate(child);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::cancelUpdate: %s", error.c_str());
}

// Statics and constructors

// Ogre::OldNode::queueNeedUpdate(Ogre::OldNode * n) -> void  [OgreOldNode.h:739, exported]
int OldNodeBinding::queueNeedUpdate(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::OldNode* n = checkObject<Ogre::OldNode>(L, 1, OldNodeBinding::getMetatableName());
        Ogre::OldNode::queueNeedUpdate(n);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::queueNeedUpdate: %s", error.c_str());
}

// Ogre::OldNode::processQueuedUpdates() -> void  [OgreOldNode.h:741, exported]
int OldNodeBinding::processQueuedUpdates(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::OldNode::processQueuedUpdates();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldNode::processQueuedUpdates: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 565: Ogre::OldNode::ChildOldNodeIterator getChildIterator(...) - not exported from OgreMain_x64
  line 577: Ogre::OldNode::ConstChildOldNodeIterator getChildIterator(...) - not exported from OgreMain_x64
  line 611: void _setDerivedPosition(...) - internal API (underscore prefix)
  line 618: void _setDerivedOrientation(...) - internal API (underscore prefix)
  line 622: const Ogre::Quaternion & _getDerivedOrientation(...) - internal API (underscore prefix)
  line 626: const Ogre::Vector3 & _getDerivedPosition(...) - internal API (underscore prefix)
  line 630: const Ogre::Vector3 & _getDerivedScale(...) - internal API (underscore prefix)
  line 641: const Ogre::Matrix4 & _getFullTransform(...) - internal API (underscore prefix)
  line 655: void _update(...) - internal API (underscore prefix)
  line 662: void setListener(...) - requires a C++ listener implementation
  line 666: Ogre::OldNode::Listener * getListener(...) - requires a C++ listener implementation
  line 730: Ogre::OldNode::DebugRenderable * getDebugRenderable(...) - returns unbound Ogre type Ogre::OldNode::DebugRenderable (tier 3)
  line 751: void setUserAny(...) - returns unbound Ogre type Ogre::Any (tier 3)
  line 756: const Ogre::Any & getUserAny(...) - returns unbound Ogre type Ogre::Any (tier 3)
  line 762: Ogre::UserObjectBindings & getUserObjectBindings(...) - returns unbound Ogre type Ogre::UserObjectBindings (tier 3)
  line 768: const Ogre::UserObjectBindings & getUserObjectBindings(...) - returns unbound Ogre type Ogre::UserObjectBindings (tier 3)
*/

// Registration

int OldNodeBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.OldNode", (void*)getInstance(L, 1));
}

void OldNodeBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", OldNodeBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getName", OldNodeBinding::getName },
        { "getParent", OldNodeBinding::getParent },
        { "getOrientation", OldNodeBinding::getOrientation },
        { "setOrientation", OldNodeBinding::setOrientation },
        { "resetOrientation", OldNodeBinding::resetOrientation },
        { "setPosition", OldNodeBinding::setPosition },
        { "getPosition", OldNodeBinding::getPosition },
        { "setScale", OldNodeBinding::setScale },
        { "getScale", OldNodeBinding::getScale },
        { "setInheritOrientation", OldNodeBinding::setInheritOrientation },
        { "getInheritOrientation", OldNodeBinding::getInheritOrientation },
        { "setInheritScale", OldNodeBinding::setInheritScale },
        { "getInheritScale", OldNodeBinding::getInheritScale },
        { "scale", OldNodeBinding::scale },
        { "translate", OldNodeBinding::translate },
        { "roll", OldNodeBinding::roll },
        { "pitch", OldNodeBinding::pitch },
        { "yaw", OldNodeBinding::yaw },
        { "rotate", OldNodeBinding::rotate },
        { "getLocalAxes", OldNodeBinding::getLocalAxes },
        { "createChild", OldNodeBinding::createChild },
        { "addChild", OldNodeBinding::addChild },
        { "numChildren", OldNodeBinding::numChildren },
        { "getChild", OldNodeBinding::getChild },
        { "removeChild", OldNodeBinding::removeChild },
        { "removeAllChildren", OldNodeBinding::removeAllChildren },
        { "setInitialState", OldNodeBinding::setInitialState },
        { "resetToInitialState", OldNodeBinding::resetToInitialState },
        { "getInitialPosition", OldNodeBinding::getInitialPosition },
        { "convertWorldToLocalPosition", OldNodeBinding::convertWorldToLocalPosition },
        { "convertLocalToWorldPosition", OldNodeBinding::convertLocalToWorldPosition },
        { "convertWorldToLocalOrientation", OldNodeBinding::convertWorldToLocalOrientation },
        { "convertLocalToWorldOrientation", OldNodeBinding::convertLocalToWorldOrientation },
        { "getInitialOrientation", OldNodeBinding::getInitialOrientation },
        { "getInitialScale", OldNodeBinding::getInitialScale },
        { "getSquaredViewDepth", OldNodeBinding::getSquaredViewDepth },
        { "needUpdate", OldNodeBinding::needUpdate },
        { "requestUpdate", OldNodeBinding::requestUpdate },
        { "cancelUpdate", OldNodeBinding::cancelUpdate },
        { 0, 0 }
    };

    registerClass(
        L,
        OldNodeBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, OldNodeBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.OldNode");
    registerStaticMethod(L, "queueNeedUpdate", OldNodeBinding::queueNeedUpdate);
    registerStaticMethod(L, "processQueuedUpdates", OldNodeBinding::processQueuedUpdates);
    lua_pop(L, 1);
}

} // namespace KenshiLua
