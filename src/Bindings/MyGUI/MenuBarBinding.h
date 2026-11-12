#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class MenuBar
// Source: MyGUI_MenuBar.h class MyGUI::MenuBar
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_MenuBar.h>

struct lua_State;

namespace KenshiLua
{
class MenuBarBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.MenuBar"; }
    static void registerBinding(lua_State* L);
    static MyGUI::MenuBar* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
