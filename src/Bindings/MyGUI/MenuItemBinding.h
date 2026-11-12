#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class MenuItem
// Source: MyGUI_MenuItem.h class MyGUI::MenuItem
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_MenuItem.h>

struct lua_State;

namespace KenshiLua
{
class MenuItemBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.MenuItem"; }
    static void registerBinding(lua_State* L);
    static MyGUI::MenuItem* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int setCaption(lua_State* L);
    static int setFontName(lua_State* L);
    static int setFontHeight(lua_State* L);
    static int setItemName(lua_State* L);
    static int getItemName(lua_State* L);
    static int removeItem(lua_State* L);
    static int setItemId(lua_State* L);
    static int getItemId(lua_State* L);
    static int getItemIndex(lua_State* L);
    static int createItemChild(lua_State* L);
    static int setItemType(lua_State* L);
    static int getItemType(lua_State* L);
    static int setItemChildVisible(lua_State* L);
    static int getMenuCtrlParent(lua_State* L);
    static int getItemChild(lua_State* L);
    static int getItemChecked(lua_State* L);
    static int setItemChecked(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
