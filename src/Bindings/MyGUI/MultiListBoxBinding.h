#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class MultiListBox
// Source: MyGUI_MultiListBox.h class MyGUI::MultiListBox
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_MultiListBox.h>

struct lua_State;

namespace KenshiLua
{
class MultiListBoxBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.MultiListBox"; }
    static void registerBinding(lua_State* L);
    static MyGUI::MultiListBox* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int setPosition(lua_State* L);
    static int setSize(lua_State* L);
    static int setCoord(lua_State* L);
    static int getColumnCount(lua_State* L);
    static int insertColumnAt(lua_State* L);
    static int addColumn(lua_State* L);
    static int removeColumnAt(lua_State* L);
    static int removeAllColumns(lua_State* L);
    static int swapColumnsAt(lua_State* L);
    static int setColumnNameAt(lua_State* L);
    static int setColumnWidthAt(lua_State* L);
    static int getColumnNameAt(lua_State* L);
    static int getColumnWidthAt(lua_State* L);
    static int sortByColumn(lua_State* L);
    static int setColumnResizingPolicyAt(lua_State* L);
    static int clearColumnDataAt(lua_State* L);
    static int getItemCount(lua_State* L);
    static int insertItemAt(lua_State* L);
    static int addItem(lua_State* L);
    static int removeItemAt(lua_State* L);
    static int removeAllItems(lua_State* L);
    static int swapItemsAt(lua_State* L);
    static int setItemNameAt(lua_State* L);
    static int getItemNameAt(lua_State* L);
    static int getIndexSelected(lua_State* L);
    static int setIndexSelected(lua_State* L);
    static int clearIndexSelected(lua_State* L);
    static int clearItemDataAt(lua_State* L);
    static int setSubItemNameAt(lua_State* L);
    static int getSubItemNameAt(lua_State* L);
    static int findSubItemWith(lua_State* L);
    static int clearSubItemDataAt(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
