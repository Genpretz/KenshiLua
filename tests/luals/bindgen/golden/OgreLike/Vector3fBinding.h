#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --class Vector3f
// Source: fx/Fx.h class Fx::Vector3f
// Model: tools/bindings/models/OgreLike.json
#include <fx/Fx.h>

struct lua_State;

namespace KenshiLua
{
class Vector3fBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Fx.Vector3f"; }
    static void registerBinding(lua_State* L);

    static int tostring(lua_State* L);

    static int length(lua_State* L);
    static int operator_index(lua_State* L);
    static int operator_add(lua_State* L);
    static int operator_add_assign(lua_State* L);
    static int operator_mul(lua_State* L);
    static int operator_unm(lua_State* L);
    static int operator_eq(lua_State* L);
    static int normalise(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
