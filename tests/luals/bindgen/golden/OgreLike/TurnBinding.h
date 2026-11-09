#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --class Turn
// Source: fx/Fx.h class Fx::Turn
// Model: tools/bindings/models/OgreLike.json
#include <fx/Fx.h>

struct lua_State;

namespace KenshiLua
{
class TurnBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Fx.Turn"; }
    static void registerBinding(lua_State* L);
    static Fx::Turn* getInstance(lua_State* L, int idx);
    static bool read(lua_State* L, int idx, Fx::Turn& out);

    static int tostring(lua_State* L);

    static int value(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
