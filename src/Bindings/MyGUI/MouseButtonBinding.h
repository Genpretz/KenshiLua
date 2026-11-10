#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class MouseButton
// Source: MyGUI_MouseButton.h struct MyGUI::MouseButton
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_MouseButton.h>

struct lua_State;

namespace KenshiLua
{
class MouseButtonBinding
{
public:
    static void registerBinding(lua_State* L);

    static int getValue(lua_State* L);
};
} // namespace KenshiLua
