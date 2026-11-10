#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class LogLevel
// Source: MyGUI_LogLevel.h struct MyGUI::LogLevel
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_LogLevel.h>

struct lua_State;

namespace KenshiLua
{
class LogLevelBinding
{
public:
    static void registerBinding(lua_State* L);

    static int print(lua_State* L);
    static int getValue(lua_State* L);
    static int parse(lua_State* L);
};
} // namespace KenshiLua
