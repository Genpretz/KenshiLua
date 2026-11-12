// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --class SceneNode
// Source: fx/Fx.h class Fx::SceneNode
// Model: tools/bindings/models/OgreLike.json
#include "pch.h"
#include <fx/Fx.h>
#include "Bindings/OgreLike/SceneNodeBinding.h"
#include "Bindings/OgreLike/NodeBinding.h"
#include "Bindings/OgreLike/ThingBinding.h"
#include "Bindings/OgreLike/FxBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Fx::SceneNode* SceneNodeBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Fx::SceneNode>(L, idx, SceneNodeBinding::getMetatableName());
}

// Methods

// Fx::SceneNode::attach(Fx::Thing * thing) -> void  [Fx.h:149, exported]
int SceneNodeBinding::attach(lua_State* L)
{
    Fx::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Thing* thing = checkObject<Fx::Thing>(L, 2, ThingBinding::getMetatableName());
        self->attach(thing);
        return 0;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::SceneNode::attach: %s", error.c_str());
}

// Fx::SceneNode::detach(Fx::Thing * thing) -> void  [Fx.h:150, exported]
int SceneNodeBinding::detach(lua_State* L)
{
    Fx::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Thing* thing = checkObject<Fx::Thing>(L, 2, ThingBinding::getMetatableName());
        self->detach(thing);
        return 0;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::SceneNode::detach: %s", error.c_str());
}

// Fx::SceneNode::numAttached() const -> unsigned int  [Fx.h:151, exported]
int SceneNodeBinding::numAttached(lua_State* L)
{
    Fx::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned int result = self->numAttached();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::SceneNode::numAttached: %s", error.c_str());
}

// Fx::SceneNode::createChild(Fx::Node::TransformSpace space = TS_LOCAL, const Fx::Vector3f & translate = Vector3f::ZERO) -> Fx::SceneNode *  [Fx.h:152, exported]
int SceneNodeBinding::createChild(lua_State* L)
{
    Fx::SceneNode* self = SceneNodeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Fx::Node::TransformSpace space = (Fx::Node::TransformSpace)luaL_checkinteger(L, 2);
        Fx::Vector3f translate;
        checkVector3(L, 3, translate);
        Fx::SceneNode* result = self->createChild(space, translate);
        pushObject<Fx::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Fx::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "Fx::SceneNode::createChild: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 152: Fx::SceneNode * createChild(...) - default argument needs unexported symbol Fx::Vector3f::ZERO
  line 152: Fx::SceneNode * createChild(...) - default argument needs unexported symbol Fx::Vector3f::ZERO
*/

// Registration

int SceneNodeBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Fx.SceneNode", (void*)getInstance(L, 1));
}

void SceneNodeBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", SceneNodeBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "attach", SceneNodeBinding::attach },
        { "detach", SceneNodeBinding::detach },
        { "numAttached", SceneNodeBinding::numAttached },
        { "createChild", SceneNodeBinding::createChild },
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

    // Inheritance (Fx.SceneNode -> Fx.Node) is wired in Register.cpp
    // setMetatableParent(L, SceneNodeBinding::getMetatableName(), NodeBinding::getMetatableName());
    lua_pop(L, 1);
}

} // namespace KenshiLua
