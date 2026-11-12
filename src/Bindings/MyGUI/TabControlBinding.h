#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class TabControl
// Source: MyGUI_TabControl.h class MyGUI::TabControl
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_TabControl.h>

struct lua_State;

namespace KenshiLua
{
class TabControlBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.TabControl"; }
    static void registerBinding(lua_State* L);
    static MyGUI::TabControl* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int setPosition(lua_State* L);
    static int setSize(lua_State* L);
    static int setCoord(lua_State* L);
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
    static int findItemIndexWith(lua_State* L);
    static int findItemWith(lua_State* L);
    static int swapItems(lua_State* L);
    static int getIndexSelected(lua_State* L);
    static int getItemSelected(lua_State* L);
    static int setIndexSelected(lua_State* L);
    static int setItemSelected(lua_State* L);
    static int clearItemDataAt(lua_State* L);
    static int clearItemData(lua_State* L);
    static int setItemNameAt(lua_State* L);
    static int setItemName(lua_State* L);
    static int getItemNameAt(lua_State* L);
    static int getItemName(lua_State* L);
    static int beginToItemAt(lua_State* L);
    static int beginToItem(lua_State* L);
    static int beginToItemFirst(lua_State* L);
    static int beginToItemLast(lua_State* L);
    static int beginToItemSelected(lua_State* L);
    static int setButtonWidthAt(lua_State* L);
    static int setButtonWidth(lua_State* L);
    static int getButtonWidthAt(lua_State* L);
    static int getButtonWidth(lua_State* L);
    static int setButtonDefaultWidth(lua_State* L);
    static int getButtonDefaultWidth(lua_State* L);
    static int setButtonAutoWidth(lua_State* L);
    static int getButtonAutoWidth(lua_State* L);
    static int setSmoothShow(lua_State* L);
    static int getSmoothShow(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
