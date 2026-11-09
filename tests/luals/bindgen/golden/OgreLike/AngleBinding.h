#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --class Angle
// Source: fx/Fx.h class Fx::Angle
// Model: tools/bindings/models/OgreLike.json
#include <fx/Fx.h>

struct lua_State;

namespace KenshiLua
{
class AngleBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Fx.Angle"; }
    static void registerBinding(lua_State* L);
    static Fx::Angle* getInstance(lua_State* L, int idx);
    static bool read(lua_State* L, int idx, Fx::Angle& out);

    static int tostring(lua_State* L);

    static int value(lua_State* L);
    static int operator_add(lua_State* L);
    static int operator_add_assign(lua_State* L);
    static int operator_mul(lua_State* L);
    static int operator_lt(lua_State* L);
    static int operator_eq(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
