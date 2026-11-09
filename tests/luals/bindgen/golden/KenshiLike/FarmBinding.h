#pragma once
// GENERATED SCAFFOLD. Regenerate with: python tools/bindings/generate.py emit --library KenshiLike --class Farm --out tools/generated/
// Source: kl/Farm.h class Farm
// Model: tools/bindings/models/KenshiLike.json
#include "kl/Farm.h"

struct lua_State;

namespace KenshiLua
{
class FarmBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Farm"; }
    static void registerBinding(lua_State* L);

    static int tostring(lua_State* L);

    static int update(lua_State* L);
    static int destroyAPlant(lua_State* L);
    static int getCropMult(lua_State* L);
};
} // namespace KenshiLua
