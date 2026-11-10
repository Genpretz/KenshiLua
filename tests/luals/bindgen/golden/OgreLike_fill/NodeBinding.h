#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --class Node
// Source: fx/Fx.h class Fx::Node
// Model: tools/bindings/models/OgreLike.json
#include <fx/Fx.h>

struct lua_State;

namespace KenshiLua
{
class NodeBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Fx.Node"; }
    static void registerBinding(lua_State* L);
    static Fx::Node* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int setPosition(lua_State* L);
    static int getPosition(lua_State* L);
    static int yaw(lua_State* L);
    static int translate(lua_State* L);
    static int look(lua_State* L);
    static int orient(lua_State* L);
    static int getParent(lua_State* L);
    static int getChild(lua_State* L);
    static int intersects(lua_State* L);
    static int getAxes(lua_State* L);
    static int cast(lua_State* L);
    static int getExtents(lua_State* L);
    static int isVisible(lua_State* L);
    static int view(lua_State* L);
    static int hit(lua_State* L);
    static int getName(lua_State* L);
    static int setName(lua_State* L);
    static int setParent(lua_State* L);
    static int baseScale(lua_State* L);
    static int getId(lua_State* L);
    static int find(lua_State* L);
    static int count(lua_State* L);
};
} // namespace KenshiLua
