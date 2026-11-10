#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class KeyCode
// Source: MyGUI_KeyCode.h struct MyGUI::KeyCode
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_KeyCode.h>

struct lua_State;

namespace KenshiLua
{
class KeyCodeBinding
{
public:
    static void registerBinding(lua_State* L);

    static int getValue(lua_State* L);
};
} // namespace KenshiLua
