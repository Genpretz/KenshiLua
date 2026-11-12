#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class TabItem
// Source: MyGUI_TabItem.h class MyGUI::TabItem
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_TabItem.h>

struct lua_State;

namespace KenshiLua
{
class TabItemBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.TabItem"; }
    static void registerBinding(lua_State* L);
    static MyGUI::TabItem* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int setCaption(lua_State* L);
    static int getCaption(lua_State* L);
    static int setButtonWidth(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
