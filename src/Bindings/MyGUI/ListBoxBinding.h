#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ListBox
// Source: MyGUI_ListBox.h class MyGUI::ListBox
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_ListBox.h>

struct lua_State;

namespace KenshiLua
{
class ListBoxBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.ListBox"; }
    static void registerBinding(lua_State* L);
    static MyGUI::ListBox* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int getItemCount(lua_State* L);
    static int insertItemAt(lua_State* L);
    static int addItem(lua_State* L);
    static int removeItemAt(lua_State* L);
    static int removeAllItems(lua_State* L);
    static int swapItemsAt(lua_State* L);
    static int findItemIndexWith(lua_State* L);
    static int getIndexSelected(lua_State* L);
    static int setIndexSelected(lua_State* L);
    static int clearIndexSelected(lua_State* L);
    static int clearItemDataAt(lua_State* L);
    static int setItemNameAt(lua_State* L);
    static int getItemNameAt(lua_State* L);
    static int beginToItemAt(lua_State* L);
    static int beginToItemFirst(lua_State* L);
    static int beginToItemLast(lua_State* L);
    static int beginToItemSelected(lua_State* L);
    static int isItemVisibleAt(lua_State* L);
    static int isItemSelectedVisible(lua_State* L);
    static int setScrollVisible(lua_State* L);
    static int setScrollPosition(lua_State* L);
    static int setPosition(lua_State* L);
    static int setSize(lua_State* L);
    static int setCoord(lua_State* L);
    static int getOptimalHeight(lua_State* L);
    static int setActivateOnClick(lua_State* L);
    static int getWidgetByIndex(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
