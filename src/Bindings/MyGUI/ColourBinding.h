#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class Colour
// Source: MyGUI_Colour.h struct MyGUI::Colour
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_Colour.h>

struct lua_State;

namespace KenshiLua
{
class ColourBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.Colour"; }
    static void registerBinding(lua_State* L);
    static MyGUI::Colour* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int operator_eq(lua_State* L);
    static int set(lua_State* L);
    static int clear(lua_State* L);
    static int print(lua_State* L);
    static int parse(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
