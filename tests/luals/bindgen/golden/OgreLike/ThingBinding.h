#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --class Thing
// Source: fx/Fx.h class Fx::Thing
// Model: tools/bindings/models/OgreLike.json
#include <fx/Fx.h>

struct lua_State;

namespace KenshiLua
{
class ThingBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Fx.Thing"; }
    static void registerBinding(lua_State* L);
    static Fx::Thing* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);
};
} // namespace KenshiLua
