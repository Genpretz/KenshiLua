#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class FlowDirection
// Source: MyGUI_FlowDirection.h struct MyGUI::FlowDirection
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_FlowDirection.h>

struct lua_State;

namespace KenshiLua
{
class FlowDirectionBinding
{
public:
    static void registerBinding(lua_State* L);

    static int isHorizontal(lua_State* L);
    static int isVertical(lua_State* L);
    static int print(lua_State* L);
    static int getValue(lua_State* L);
    static int parse(lua_State* L);
};
} // namespace KenshiLua
