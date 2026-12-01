// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class SceneNode
// Source: ogre/OgreSceneNode.h class Ogre::SceneNode
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSceneNode.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/SceneNodeBinding.h"
#include "Bindings/Ogre/DegreeBinding.h"
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/NodeBinding.h"
#include "Bindings/Ogre/RadianBinding.h"
#include "Bindings/Ogre/SceneManagerBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::SceneNode* SceneNodeBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::SceneNode>(L, idx, SceneNodeBinding::getMetatableName());
}

// Methods

// Ogre::SceneNode::setStatic(bool bStatic) -> bool  [OgreSceneNode.h:93, exported]
int SceneNodeBinding::setStatic(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SceneNode::setStatic: %s", error.c_str());
}

// Ogre::SceneNode::attachObject(Ogre::MovableObject * obj) -> void  [OgreSceneNode.h:103, exported]
int SceneNodeBinding::attachObject(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::MovableObject* obj = checkObject<Ogre::MovableObject>(L, 2, MovableObjectBinding::getMetatableName());
        self->attachObject(obj);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::attachObject: %s", error.c_str());
}

// Ogre::SceneNode::numAttachedObjects() const -> size_t  [OgreSceneNode.h:107, inline]
int SceneNodeBinding::numAttachedObjects(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->numAttachedObjects();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::numAttachedObjects: %s", error.c_str());
}

// Ogre::SceneNode::getAttachedObject(const Ogre::String & name) -> Ogre::MovableObject *  [OgreSceneNode.h:119, exported]
static int SceneNode_getAttachedObject_0(lua_State* L, Ogre::SceneNode* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::MovableObject* result = self->getAttachedObject(name);
        OgreBindings::pushMovableObject(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::getAttachedObject: %s", error.c_str());
}

// Ogre::SceneNode::getAttachedObject(size_t index) -> Ogre::MovableObject *  [OgreSceneNode.h:113, inline]
static int SceneNode_getAttachedObject_1(lua_State* L, Ogre::SceneNode* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        size_t index = (size_t)luaL_checkinteger(L, 2);
        Ogre::MovableObject* result = self->getAttachedObject(index);
        OgreBindings::pushMovableObject(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::getAttachedObject: %s", error.c_str());
}

// Overloads: getAttachedObject(string name) and getAttachedObject(integer index).
int SceneNodeBinding::getAttachedObject(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return SceneNode_getAttachedObject_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return SceneNode_getAttachedObject_1(L, self, argc);
    return luaL_error(L, "Ogre::SceneNode::getAttachedObject: no matching overload; expected getAttachedObject(string name) or getAttachedObject(integer index)");
}

// Ogre::SceneNode::detachObject(Ogre::MovableObject * obj) -> void  [OgreSceneNode.h:125, exported]
int SceneNodeBinding::detachObject(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::MovableObject* obj = checkObject<Ogre::MovableObject>(L, 2, MovableObjectBinding::getMetatableName());
        self->detachObject(obj);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::detachObject: %s", error.c_str());
}

// Ogre::SceneNode::detachAllObjects() -> void  [OgreSceneNode.h:129, exported]
int SceneNodeBinding::detachAllObjects(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->detachAllObjects();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::detachAllObjects: %s", error.c_str());
}

// Ogre::SceneNode::getCreator() const -> Ogre::SceneManager *  [OgreSceneNode.h:162, inline]
int SceneNodeBinding::getCreator(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneManager* result = self->getCreator();
        pushObject<Ogre::SceneManager>(L, result, SceneManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::getCreator: %s", error.c_str());
}

// Ogre::SceneNode::removeAndDestroyChild(Ogre::SceneNode * sceneNode) -> void  [OgreSceneNode.h:176, exported]
int SceneNodeBinding::removeAndDestroyChild(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneNode* sceneNode = checkObject<Ogre::SceneNode>(L, 2, SceneNodeBinding::getMetatableName());
        self->removeAndDestroyChild(sceneNode);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::removeAndDestroyChild: %s", error.c_str());
}

// Ogre::SceneNode::removeAndDestroyAllChildren() -> void  [OgreSceneNode.h:184, exported]
int SceneNodeBinding::removeAndDestroyAllChildren(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeAndDestroyAllChildren();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::removeAndDestroyAllChildren: %s", error.c_str());
}

// Ogre::SceneNode::createChildSceneNode(Ogre::SceneMemoryMgrTypes sceneType = SCENE_DYNAMIC, const Ogre::Vector3 & translate = Vector3::ZERO, const Ogre::Quaternion & rotate = Quaternion::IDENTITY) -> Ogre::SceneNode *  [OgreSceneNode.h:192, exported]
int SceneNodeBinding::createChildSceneNode(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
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
                    Ogre::SceneNode* result = self->createChildSceneNode(sceneType, translate, rotate);
                    pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
                    return 1;
                }
                Ogre::SceneNode* result = self->createChildSceneNode(sceneType, translate);
                pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
                return 1;
            }
            Ogre::SceneNode* result = self->createChildSceneNode(sceneType);
            pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
            return 1;
        }
        Ogre::SceneNode* result = self->createChildSceneNode();
        pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::createChildSceneNode: %s", error.c_str());
}

// Ogre::SceneNode::setFixedYawAxis(bool useFixed, const Ogre::Vector3 & fixedAxis = Vector3::UNIT_Y) -> void  [OgreSceneNode.h:213, exported]
int SceneNodeBinding::setFixedYawAxis(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        bool useFixed = lua_toboolean(L, 2) != 0;
        if (argc >= 2)
        {
            Ogre::Vector3 fixedAxis;
            checkVector3(L, 3, fixedAxis);
            self->setFixedYawAxis(useFixed, fixedAxis);
            return 0;
        }
        self->setFixedYawAxis(useFixed);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::setFixedYawAxis: %s", error.c_str());
}

// Ogre::SceneNode::isYawFixed() const -> bool  [OgreSceneNode.h:215, inline]
int SceneNodeBinding::isYawFixed(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isYawFixed();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::isYawFixed: %s", error.c_str());
}

// Ogre::SceneNode::yaw(const Ogre::Radian & angle, Ogre::Node::TransformSpace relativeTo = TS_LOCAL) -> void  [OgreSceneNode.h:219, exported]
int SceneNodeBinding::yaw(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SceneNode::yaw: %s", error.c_str());
}

// Ogre::SceneNode::setDirection(const Ogre::Vector3 & vec, Ogre::Node::TransformSpace relativeTo = TS_LOCAL, const Ogre::Vector3 & localDirectionVector = Vector3::NEGATIVE_UNIT_Z) -> void  [OgreSceneNode.h:244, exported]
static int SceneNode_setDirection_0(lua_State* L, Ogre::SceneNode* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Vector3 vec;
        checkVector3(L, 2, vec);
        if (argc >= 2)
        {
            Ogre::Node::TransformSpace relativeTo = (Ogre::Node::TransformSpace)luaL_checkinteger(L, 3);
            if (argc >= 3)
            {
                Ogre::Vector3 localDirectionVector;
                checkVector3(L, 4, localDirectionVector);
                self->setDirection(vec, relativeTo, localDirectionVector);
                return 0;
            }
            self->setDirection(vec, relativeTo);
            return 0;
        }
        self->setDirection(vec);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::setDirection: %s", error.c_str());
}

// Ogre::SceneNode::setDirection(Ogre::Real x, Ogre::Real y, Ogre::Real z, Ogre::Node::TransformSpace relativeTo = TS_LOCAL, const Ogre::Vector3 & localDirectionVector = Vector3::NEGATIVE_UNIT_Z) -> void  [OgreSceneNode.h:230, exported]
static int SceneNode_setDirection_1(lua_State* L, Ogre::SceneNode* self, int argc)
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
            if (argc >= 5)
            {
                Ogre::Vector3 localDirectionVector;
                checkVector3(L, 6, localDirectionVector);
                self->setDirection(x, y, z, relativeTo, localDirectionVector);
                return 0;
            }
            self->setDirection(x, y, z, relativeTo);
            return 0;
        }
        self->setDirection(x, y, z);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::setDirection: %s", error.c_str());
}

// Overloads: setDirection(Vector3 vec, [TransformSpace relativeTo], [Vector3 localDirectionVector]) and setDirection(number x, number y, number z, [TransformSpace relativeTo], [Vector3 localDirectionVector]).
int SceneNodeBinding::setDirection(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return SceneNode_setDirection_0(L, self, argc);
    if (argc == 2 && lua_istable(L, 2) && lua_type(L, 3) == LUA_TNUMBER) return SceneNode_setDirection_0(L, self, argc);
    if (argc == 3 && lua_istable(L, 2) && lua_type(L, 3) == LUA_TNUMBER && lua_istable(L, 4)) return SceneNode_setDirection_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return SceneNode_setDirection_1(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return SceneNode_setDirection_1(L, self, argc);
    if (argc == 5 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_istable(L, 6)) return SceneNode_setDirection_1(L, self, argc);
    return luaL_error(L, "Ogre::SceneNode::setDirection: no matching overload; expected setDirection(Vector3 vec, [TransformSpace relativeTo], [Vector3 localDirectionVector]) or setDirection(number x, number y, number z, [TransformSpace relativeTo], [Vector3 localDirectionVector])");
}

// Ogre::SceneNode::lookAt(const Ogre::Vector3 & targetPoint, Ogre::Node::TransformSpace relativeTo, const Ogre::Vector3 & localDirectionVector = Vector3::NEGATIVE_UNIT_Z) -> void  [OgreSceneNode.h:252, exported]
int SceneNodeBinding::lookAt(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::Vector3 targetPoint;
        checkVector3(L, 2, targetPoint);
        Ogre::Node::TransformSpace relativeTo = (Ogre::Node::TransformSpace)luaL_checkinteger(L, 3);
        if (argc >= 3)
        {
            Ogre::Vector3 localDirectionVector;
            checkVector3(L, 4, localDirectionVector);
            self->lookAt(targetPoint, relativeTo, localDirectionVector);
            return 0;
        }
        self->lookAt(targetPoint, relativeTo);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::lookAt: %s", error.c_str());
}

// Ogre::SceneNode::setAutoTracking(bool enabled, Ogre::SceneNode *const target = 0, const Ogre::Vector3 & localDirectionVector = Vector3::NEGATIVE_UNIT_Z, const Ogre::Vector3 & offset = Vector3::ZERO) -> void  [OgreSceneNode.h:272, exported]
int SceneNodeBinding::setAutoTracking(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        if (argc >= 2)
        {
            Ogre::SceneNode* target = lua_isnoneornil(L, 3) ? nullptr : checkObject<Ogre::SceneNode>(L, 3, SceneNodeBinding::getMetatableName());
            if (argc >= 3)
            {
                Ogre::Vector3 localDirectionVector;
                checkVector3(L, 4, localDirectionVector);
                if (argc >= 4)
                {
                    Ogre::Vector3 offset;
                    checkVector3(L, 5, offset);
                    self->setAutoTracking(enabled, target, localDirectionVector, offset);
                    return 0;
                }
                self->setAutoTracking(enabled, target, localDirectionVector);
                return 0;
            }
            self->setAutoTracking(enabled, target);
            return 0;
        }
        self->setAutoTracking(enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::setAutoTracking: %s", error.c_str());
}

// Ogre::SceneNode::getParentSceneNode() const -> Ogre::SceneNode *  [OgreSceneNode.h:277, exported]
int SceneNodeBinding::getParentSceneNode(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneNode* result = self->getParentSceneNode();
        pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::getParentSceneNode: %s", error.c_str());
}

// Ogre::SceneNode::setVisible(bool visible, bool cascade = true) -> void  [OgreSceneNode.h:286, exported]
int SceneNodeBinding::setVisible(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        bool visible = lua_toboolean(L, 2) != 0;
        if (argc >= 2)
        {
            bool cascade = lua_toboolean(L, 3) != 0;
            self->setVisible(visible, cascade);
            return 0;
        }
        self->setVisible(visible);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::setVisible: %s", error.c_str());
}

// Ogre::SceneNode::flipVisibility(bool cascade = true) -> void  [OgreSceneNode.h:294, exported]
int SceneNodeBinding::flipVisibility(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool cascade = lua_toboolean(L, 2) != 0;
            self->flipVisibility(cascade);
            return 0;
        }
        self->flipVisibility();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::flipVisibility: %s", error.c_str());
}

// Ogre::SceneNode::setDebugDisplayEnabled(bool enabled, bool cascade = true) -> void  [OgreSceneNode.h:305, exported]
int SceneNodeBinding::setDebugDisplayEnabled(lua_State* L)
{
    Ogre::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        if (argc >= 2)
        {
            bool cascade = lua_toboolean(L, 3) != 0;
            self->setDebugDisplayEnabled(enabled, cascade);
            return 0;
        }
        self->setDebugDisplayEnabled(enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneNode::setDebugDisplayEnabled: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 96: void _notifyStaticDirty(...) - internal API (underscore prefix)
  line 132: void _callMemoryChangeListeners(...) - internal API (underscore prefix)
  line 144: Ogre::SceneNode::ObjectIterator getAttachedObjectIterator(...) - Ogre iterator type
  line 155: Ogre::SceneNode::ConstObjectIterator getAttachedObjectIterator(...) - Ogre iterator type
  line 197: void setListener(...) - requires a C++ listener implementation
*/

// Registration

int SceneNodeBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.SceneNode", (void*)getInstance(L, 1));
}

void SceneNodeBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", SceneNodeBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setStatic", SceneNodeBinding::setStatic },
        { "attachObject", SceneNodeBinding::attachObject },
        { "numAttachedObjects", SceneNodeBinding::numAttachedObjects },
        { "getAttachedObject", SceneNodeBinding::getAttachedObject },
        { "detachObject", SceneNodeBinding::detachObject },
        { "detachAllObjects", SceneNodeBinding::detachAllObjects },
        { "getCreator", SceneNodeBinding::getCreator },
        { "removeAndDestroyChild", SceneNodeBinding::removeAndDestroyChild },
        { "removeAndDestroyAllChildren", SceneNodeBinding::removeAndDestroyAllChildren },
        { "createChildSceneNode", SceneNodeBinding::createChildSceneNode },
        { "setFixedYawAxis", SceneNodeBinding::setFixedYawAxis },
        { "isYawFixed", SceneNodeBinding::isYawFixed },
        { "yaw", SceneNodeBinding::yaw },
        { "setDirection", SceneNodeBinding::setDirection },
        { "lookAt", SceneNodeBinding::lookAt },
        { "setAutoTracking", SceneNodeBinding::setAutoTracking },
        { "getParentSceneNode", SceneNodeBinding::getParentSceneNode },
        { "setVisible", SceneNodeBinding::setVisible },
        { "flipVisibility", SceneNodeBinding::flipVisibility },
        { "setDebugDisplayEnabled", SceneNodeBinding::setDebugDisplayEnabled },
        { 0, 0 }
    };

    registerClass(
        L,
        SceneNodeBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, SceneNodeBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.SceneNode -> Ogre.Node) is wired in Register.cpp
    // setMetatableParent(L, SceneNodeBinding::getMetatableName(), NodeBinding::getMetatableName());
    lua_pop(L, 1);
}

} // namespace KenshiLua
