#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class FloatRect
// Source: MyGUI_TRect.h class MyGUI::types::TRect<float>
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_TRect.h>

struct lua_State;

namespace KenshiLua
{
class FloatRectBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.FloatRect"; }
    static void registerBinding(lua_State* L);
    static MyGUI::types::TRect<float>* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int operator_sub_assign(lua_State* L);
    static int operator_add_assign(lua_State* L);
    static int operator_sub(lua_State* L);
    static int operator_add(lua_State* L);
    static int operator_eq(lua_State* L);
    static int width(lua_State* L);
    static int height(lua_State* L);
    static int clear(lua_State* L);
    static int set(lua_State* L);
    static int swap(lua_State* L);
    static int empty(lua_State* L);
    static int inside(lua_State* L);
    static int intersect(lua_State* L);
    static int print(lua_State* L);
    static int parse(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
