#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ItemBox
// Source: MyGUI_ItemBox.h class MyGUI::ItemBox
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_ItemBox.h>

struct lua_State;

namespace KenshiLua
{
class ItemBoxBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.ItemBox"; }
    static void registerBinding(lua_State* L);
    static MyGUI::ItemBox* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int getItemCount(lua_State* L);
    static int insertItemAt(lua_State* L);
    static int addItem(lua_State* L);
    static int removeItemAt(lua_State* L);
    static int removeAllItems(lua_State* L);
    static int redrawItemAt(lua_State* L);
    static int redrawAllItems(lua_State* L);
    static int getIndexSelected(lua_State* L);
    static int setIndexSelected(lua_State* L);
    static int clearIndexSelected(lua_State* L);
    static int clearItemDataAt(lua_State* L);
    static int setVerticalAlignment(lua_State* L);
    static int getVerticalAlignment(lua_State* L);
    static int getIndexByWidget(lua_State* L);
    static int getWidgetDrag(lua_State* L);
    static int getWidgetByIndex(lua_State* L);
    static int resetDrag(lua_State* L);
    static int setPosition(lua_State* L);
    static int setSize(lua_State* L);
    static int setCoord(lua_State* L);
    static int setViewOffset(lua_State* L);
    static int getViewOffset(lua_State* L);
    static int getViewSize(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
