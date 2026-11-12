#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class MenuControl
// Source: MyGUI_MenuControl.h class MyGUI::MenuControl
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_MenuControl.h>

struct lua_State;

namespace KenshiLua
{
class MenuControlBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.MenuControl"; }
    static void registerBinding(lua_State* L);
    static MyGUI::MenuControl* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int setVisible(lua_State* L);
    static int setVisibleSmooth(lua_State* L);
    static int getItemCount(lua_State* L);
    static int insertItemAt(lua_State* L);
    static int insertItem(lua_State* L);
    static int addItem(lua_State* L);
    static int removeItemAt(lua_State* L);
    static int removeItem(lua_State* L);
    static int removeAllItems(lua_State* L);
    static int getItemAt(lua_State* L);
    static int getItemIndex(lua_State* L);
    static int findItemIndex(lua_State* L);
    static int findItemWith(lua_State* L);
    static int clearItemDataAt(lua_State* L);
    static int clearItemData(lua_State* L);
    static int setItemIdAt(lua_State* L);
    static int setItemId(lua_State* L);
    static int getItemIdAt(lua_State* L);
    static int getItemId(lua_State* L);
    static int getItemById(lua_State* L);
    static int findItemById(lua_State* L);
    static int getItemIndexById(lua_State* L);
    static int setItemNameAt(lua_State* L);
    static int setItemName(lua_State* L);
    static int getItemNameAt(lua_State* L);
    static int getItemName(lua_State* L);
    static int findItemIndexWith(lua_State* L);
    static int setItemChildVisibleAt(lua_State* L);
    static int setItemChildVisible(lua_State* L);
    static int getItemChildAt(lua_State* L);
    static int getItemChild(lua_State* L);
    static int createItemChildAt(lua_State* L);
    static int createItemChild(lua_State* L);
    static int removeItemChildAt(lua_State* L);
    static int removeItemChild(lua_State* L);
    static int getItemTypeAt(lua_State* L);
    static int getItemType(lua_State* L);
    static int setItemTypeAt(lua_State* L);
    static int setItemType(lua_State* L);
    static int setPopupAccept(lua_State* L);
    static int getPopupAccept(lua_State* L);
    static int getMenuItemParent(lua_State* L);
    static int setVerticalAlignment(lua_State* L);
    static int getVerticalAlignment(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
