// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --class Node
// Source: fx/Fx.h class Fx::Node
// Model: tools/bindings/models/OgreLike.json
#include "pch.h"
#include <fx/Fx.h>
#include "Bindings/OgreLike/NodeBinding.h"
#include "Bindings/OgreLike/AngleBinding.h"
#include "Bindings/OgreLike/TurnBinding.h"
#include "Bindings/OgreLike/FxBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Fx::Node* NodeBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Fx::Node>(L, idx, NodeBinding::getMetatableName());
}

// Getters and setters

// Fx::Node::scale: Fx::Real  [Fx.h:138]
static int Node_get_scale(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->scale);
    return 1;
}

static int Node_set_scale(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    Fx::Real value = (Fx::Real)luaL_checknumber(L, 2);
    self->scale = value;
    return 0;
}

// Fx::Node::visible: bool  [Fx.h:139]
static int Node_get_visible(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    lua_pushboolean(L, self->visible ? 1 : 0);
    return 1;
}

static int Node_set_visible(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    bool value = lua_toboolean(L, 2) != 0;
    self->visible = value;
    return 0;
}

// Fx::Node::offset: Fx::Vector3f  [Fx.h:140]
static int Node_get_offset(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    pushVector3(L, self->offset);
    return 1;
}

static int Node_set_offset(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    Fx::Vector3f value;
    checkVector3(L, 2, value);
    self->offset = value;
    return 0;
}

// Methods

// Fx::Node::setPosition(const Fx::Vector3f & pos) -> void  [Fx.h:105, exported]
static int Node_setPosition_0(lua_State* L, Fx::Node* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Fx::Vector3f pos;
        checkVector3(L, 2, pos);
        self->setPosition(pos);
        return 0;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::setPosition: %s", error.c_str());
}

// Fx::Node::setPosition(Fx::Real x, Fx::Real y, Fx::Real z) -> void  [Fx.h:106, exported]
static int Node_setPosition_1(lua_State* L, Fx::Node* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Fx::Real x = (Fx::Real)luaL_checknumber(L, 2);
        Fx::Real y = (Fx::Real)luaL_checknumber(L, 3);
        Fx::Real z = (Fx::Real)luaL_checknumber(L, 4);
        self->setPosition(x, y, z);
        return 0;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::setPosition: %s", error.c_str());
}

// Overloads: setPosition(Vector3f pos) and setPosition(number x, number y, number z).
int NodeBinding::setPosition(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_istable(L, 2)) return Node_setPosition_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Node_setPosition_1(L, self, argc);
    return luaL_error(L, "Fx::Node::setPosition: no matching overload; expected setPosition(Vector3f pos) or setPosition(number x, number y, number z)");
}

// Fx::Node::getPosition() const -> const Fx::Vector3f &  [Fx.h:107, exported]
int NodeBinding::getPosition(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Fx::Vector3f& result = self->getPosition();
        pushVector3(L, result);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::getPosition: %s", error.c_str());
}

// Fx::Node::yaw(const Fx::Angle & angle, Fx::Node::TransformSpace relativeTo = TS_LOCAL) -> void  [Fx.h:108, exported]
int NodeBinding::yaw(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Fx::Angle angle;
        if (!AngleBinding::read(L, 2, angle)) return luaL_argerror(L, 2, "Fx.Angle or Fx.Turn expected");
        if (argc >= 2)
        {
            Fx::Node::TransformSpace relativeTo = (Fx::Node::TransformSpace)luaL_checkinteger(L, 3);
            self->yaw(angle, relativeTo);
            return 0;
        }
        self->yaw(angle);
        return 0;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::yaw: %s", error.c_str());
}

// Fx::Node::translate(const Fx::Vector3f & d, Fx::Node::TransformSpace relativeTo = TS_PARENT) -> void  [Fx.h:109, exported]
int NodeBinding::translate(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Fx::Vector3f d;
        checkVector3(L, 2, d);
        if (argc >= 2)
        {
            Fx::Node::TransformSpace relativeTo = (Fx::Node::TransformSpace)luaL_checkinteger(L, 3);
            self->translate(d, relativeTo);
            return 0;
        }
        self->translate(d);
        return 0;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::translate: %s", error.c_str());
}

// Fx::Node::look(const Fx::Vector3f & target, const Fx::Vector3f & up = Vector3f::UNIT_Y) -> void  [Fx.h:110, exported]
int NodeBinding::look(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Fx::Vector3f target;
        checkVector3(L, 2, target);
        if (argc >= 2)
        {
            Fx::Vector3f up;
            checkVector3(L, 3, up);
            self->look(target, up);
            return 0;
        }
        self->look(target);
        return 0;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::look: %s", error.c_str());
}

// Fx::Node::orient(const Fx::Vector3f & target, const Fx::Vector3f & up = Vector3f::ZERO) -> void  [Fx.h:111, exported]
int NodeBinding::orient(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Vector3f target;
        checkVector3(L, 2, target);
        Fx::Vector3f up;
        checkVector3(L, 3, up);
        self->orient(target, up);
        return 0;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::orient: %s", error.c_str());
}

// Fx::Node::getParent() const -> Fx::Node *  [Fx.h:112, exported]
int NodeBinding::getParent(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Node* result = self->getParent();
        FxBindings::pushNode(L, result);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::getParent: %s", error.c_str());
}

// Fx::Node::getChild(unsigned int index) const -> Fx::Node *  [Fx.h:113, exported]
int NodeBinding::getChild(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned int index = (unsigned int)luaL_checkinteger(L, 2);
        Fx::Node* result = self->getChild(index);
        FxBindings::pushNode(L, result);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::getChild: %s", error.c_str());
}

// Fx::Node::intersects(const Fx::Vector3f & point, Fx::Real * distance) const -> bool  [Fx.h:119, exported]
int NodeBinding::intersects(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Vector3f point;
        checkVector3(L, 2, point);
        Fx::Real distance = 0;
        bool result = self->intersects(point, &distance);
        lua_pushboolean(L, result ? 1 : 0);
        lua_pushnumber(L, (lua_Number)distance);
        return 2;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::intersects: %s", error.c_str());
}

// Fx::Node::getAxes(Fx::Vector3f & axis, Fx::Angle & angle) const -> void  [Fx.h:120, inline]
int NodeBinding::getAxes(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Vector3f axis;
        checkVector3(L, 2, axis);
        Fx::Angle* angle = checkObject<Fx::Angle>(L, 3, AngleBinding::getMetatableName());
        self->getAxes(axis, *angle);
        storeVector3(L, 2, axis);
        return 0;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::getAxes: %s", error.c_str());
}

// Fx::Node::cast(const Fx::Vector3f & direction) const -> std::pair<bool, Fx::Real>  [Fx.h:121, inline]
int NodeBinding::cast(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Vector3f direction;
        checkVector3(L, 2, direction);
        std::pair<bool, Fx::Real> result = self->cast(direction);
        lua_createtable(L, 0, 2);
        lua_pushboolean(L, result.first ? 1 : 0);
        lua_setfield(L, -2, "first");
        lua_pushnumber(L, (lua_Number)result.second);
        lua_setfield(L, -2, "second");
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::cast: %s", error.c_str());
}

// Fx::Node::getExtents(Fx::Real & left, Fx::Real & right) const -> void  [Fx.h:122, inline]
int NodeBinding::getExtents(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Real left = 0;
        Fx::Real right = 0;
        self->getExtents(left, right);
        lua_pushnumber(L, (lua_Number)left);
        lua_pushnumber(L, (lua_Number)right);
        return 2;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::getExtents: %s", error.c_str());
}

// Fx::Node::isVisible(const Fx::Vector3f & point, Fx::Node::TransformSpace * space = 0) const -> bool  [Fx.h:123, inline]
int NodeBinding::isVisible(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Vector3f point;
        checkVector3(L, 2, point);
        Fx::Node::TransformSpace space = (Fx::Node::TransformSpace)0;
        bool result = self->isVisible(point, &space);
        lua_pushboolean(L, result ? 1 : 0);
        lua_pushinteger(L, (lua_Integer)space);
        return 2;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::isVisible: %s", error.c_str());
}

// Fx::Node::view(const Fx::Vector3f & eye, const Fx::Angle * tilt = 0) const -> void  [Fx.h:124, inline]
int NodeBinding::view(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Fx::Vector3f eye;
        checkVector3(L, 2, eye);
        if (argc >= 2)
        {
            const Fx::Angle* tilt = lua_isnoneornil(L, 3) ? nullptr : checkObject<Fx::Angle>(L, 3, AngleBinding::getMetatableName());
            self->view(eye, tilt);
            return 0;
        }
        self->view(eye);
        return 0;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::view: %s", error.c_str());
}

// Fx::Node::hit(const Fx::Vector3f & point) const -> std::pair<bool, Fx::Real>  [Fx.h:127, inline]
int NodeBinding::hit(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Vector3f point;
        checkVector3(L, 2, point);
        std::pair<bool, Fx::Real> result = self->hit(point);
        lua_createtable(L, 0, 2);
        lua_pushboolean(L, result.first ? 1 : 0);
        lua_setfield(L, -2, "first");
        lua_pushnumber(L, (lua_Number)result.second);
        lua_setfield(L, -2, "second");
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::hit: %s", error.c_str());
}

// Fx::Node::getName() const -> const char *  [Fx.h:128, exported]
int NodeBinding::getName(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* result = self->getName();
        lua_pushstring(L, result ? result : "");
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::getName: %s", error.c_str());
}

// Fx::Node::setName(const char * name) -> void  [Fx.h:129, exported]
int NodeBinding::setName(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* name = luaL_checkstring(L, 2);
        self->setName(name);
        return 0;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::setName: %s", error.c_str());
}

// Fx::Node::setParent(Fx::Node * parent = 0) -> void  [Fx.h:130, exported]
int NodeBinding::setParent(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Fx::Node* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<Fx::Node>(L, 2, NodeBinding::getMetatableName());
            self->setParent(parent);
            return 0;
        }
        self->setParent();
        return 0;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::setParent: %s", error.c_str());
}

// Fx::Positioned::baseScale() const -> Fx::Real  [Fx.h:91, inline]
int NodeBinding::baseScale(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Real result = self->baseScale();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Positioned::baseScale: %s", error.c_str());
}

// Fx::Thing::getId() const -> Fx::uint32  [Fx.h:76, inline]
int NodeBinding::getId(lua_State* L)
{
    Fx::Node* self = NodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::uint32 result = self->getId();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Thing::getId: %s", error.c_str());
}

// Statics and constructors

// Fx::Node::find(const char * name) -> Fx::Node *  [Fx.h:136, exported]
int NodeBinding::find(lua_State* L)
{
    std::string error;
    try
    {
        const char* name = luaL_checkstring(L, 1);
        Fx::Node* result = Fx::Node::find(name);
        FxBindings::pushNode(L, result);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::find: %s", error.c_str());
}

// Fx::Node::count() -> unsigned int  [Fx.h:137, exported]
int NodeBinding::count(lua_State* L)
{
    std::string error;
    try
    {
        unsigned int result = Fx::Node::count();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::Node::count: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 114: Fx::Node * getChild(...) - not exported from Fx_x64
  line 115: void setListener(...) - requires a C++ listener implementation
  line 116: Fx::Deferred * getDeferred(...) - returns unbound OgreLike type Fx::Deferred (tier 3)
  line 117: int pick(...) - ambiguous overload: pick(integer a) vs pick(number a)
  line 118: int pick(...) - ambiguous overload: pick(integer a) vs pick(number a)
  line 125: void getCorners(...) - pointer not confirmed as one value (Fx::Vector3f * corners)
  line 126: bool hit(...) - ambiguous overload: same Lua arguments as hit(Vector3f point), which has no out arguments
  line 131: T * as(...) - template method
  line 132: void trace(...) - variadic
  line 133: void legacy(...) - deprecated
  line 134: void hiddenImpl(...) - macro-generated member (FX_DECLARE_IMPL)
  line 135: void _notifyMoved(...) - internal API (underscore prefix)
  line 111: void orient(...) - default argument needs unexported symbol Fx::Vector3f::ZERO
*/

/*
Skipped properties needing manual binding:
  line 141: listener (Fx::Listener *) - returns unbound OgreLike type Fx::Listener (tier 3)
*/

// Registration

int NodeBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Fx.Node", (void*)getInstance(L, 1));
}

void NodeBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", NodeBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setPosition", NodeBinding::setPosition },
        { "getPosition", NodeBinding::getPosition },
        { "yaw", NodeBinding::yaw },
        { "translate", NodeBinding::translate },
        { "look", NodeBinding::look },
        { "orient", NodeBinding::orient },
        { "getParent", NodeBinding::getParent },
        { "getChild", NodeBinding::getChild },
        { "intersects", NodeBinding::intersects },
        { "getAxes", NodeBinding::getAxes },
        { "cast", NodeBinding::cast },
        { "getExtents", NodeBinding::getExtents },
        { "isVisible", NodeBinding::isVisible },
        { "view", NodeBinding::view },
        { "hit", NodeBinding::hit },
        { "getName", NodeBinding::getName },
        { "setName", NodeBinding::setName },
        { "setParent", NodeBinding::setParent },
        { "baseScale", NodeBinding::baseScale },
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
    registerGetter(L, "scale", Node_get_scale);
    registerGetter(L, "visible", Node_get_visible);
    registerGetter(L, "offset", Node_get_offset);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "scale", Node_set_scale);
    registerSetter(L, "visible", Node_set_visible);
    registerSetter(L, "offset", Node_set_offset);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Fx.Node");
    registerStaticMethod(L, "find", NodeBinding::find);
    registerStaticMethod(L, "count", NodeBinding::count);
    lua_pop(L, 1);
}

} // namespace KenshiLua
