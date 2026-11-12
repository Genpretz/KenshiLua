#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class PopupMenu
// Source: MyGUI_PopupMenu.h class MyGUI::PopupMenu
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_PopupMenu.h>

struct lua_State;

namespace KenshiLua
{
class PopupMenuBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.PopupMenu"; }
    static void registerBinding(lua_State* L);
    static MyGUI::PopupMenu* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
