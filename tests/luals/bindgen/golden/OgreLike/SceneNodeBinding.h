#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --class SceneNode
// Source: fx/Fx.h class Fx::SceneNode
// Model: tools/bindings/models/OgreLike.json
#include <fx/Fx.h>

struct lua_State;

namespace KenshiLua
{
class SceneNodeBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Fx.SceneNode"; }
    static void registerBinding(lua_State* L);
    static Fx::SceneNode* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int attach(lua_State* L);
    static int detach(lua_State* L);
    static int numAttached(lua_State* L);
    static int createChild(lua_State* L);
};
} // namespace KenshiLua
