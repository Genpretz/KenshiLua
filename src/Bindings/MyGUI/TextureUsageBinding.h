#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class TextureUsage
// Source: MyGUI_RenderFormat.h struct MyGUI::TextureUsage
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_RenderFormat.h>

struct lua_State;

namespace KenshiLua
{
class TextureUsageBinding
{
public:
    static void registerBinding(lua_State* L);

    static int isValue(lua_State* L);
    static int getValue(lua_State* L);
};
} // namespace KenshiLua
