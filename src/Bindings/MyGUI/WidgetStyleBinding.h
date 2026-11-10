#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class WidgetStyle
// Source: MyGUI_WidgetStyle.h struct MyGUI::WidgetStyle
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_WidgetStyle.h>

struct lua_State;

namespace KenshiLua
{
class WidgetStyleBinding
{
public:
    static void registerBinding(lua_State* L);

    static int print(lua_State* L);
    static int getValue(lua_State* L);
    static int parse(lua_State* L);
};
} // namespace KenshiLua
