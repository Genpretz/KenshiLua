#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class DDItemState
// Source: MyGUI_DDItemInfo.h struct MyGUI::DDItemState
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_DDItemInfo.h>

struct lua_State;

namespace KenshiLua
{
class DDItemStateBinding
{
public:
    static void registerBinding(lua_State* L);

    static int getValue(lua_State* L);
};
} // namespace KenshiLua
