#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ScrollView
// Source: MyGUI_ScrollView.h class MyGUI::ScrollView
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_ScrollView.h>

struct lua_State;

namespace KenshiLua
{
class ScrollViewBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.ScrollView"; }
    static void registerBinding(lua_State* L);
    static MyGUI::ScrollView* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int setPosition(lua_State* L);
    static int setSize(lua_State* L);
    static int setCoord(lua_State* L);
    static int setVisibleVScroll(lua_State* L);
    static int isVisibleVScroll(lua_State* L);
    static int setVisibleHScroll(lua_State* L);
    static int isVisibleHScroll(lua_State* L);
    static int setCanvasAlign(lua_State* L);
    static int getCanvasAlign(lua_State* L);
    static int setCanvasSize(lua_State* L);
    static int getCanvasSize(lua_State* L);
    static int getViewCoord(lua_State* L);
    static int setViewOffset(lua_State* L);
    static int getViewOffset(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
