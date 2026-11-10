#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class LayoutManager
// Source: MyGUI_LayoutManager.h class MyGUI::LayoutManager
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_LayoutManager.h>

struct lua_State;

namespace KenshiLua
{
class LayoutManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.LayoutManager"; }
    static void registerBinding(lua_State* L);
    static MyGUI::LayoutManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int loadLayout(lua_State* L);
    static int unloadLayout(lua_State* L);
    static int isExist(lua_State* L);
    static int getCurrentLayout(lua_State* L);
    static int static_getInstance(lua_State* L);
    static int getInstancePtr(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
