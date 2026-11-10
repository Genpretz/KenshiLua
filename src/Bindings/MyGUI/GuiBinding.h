#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class Gui
// Source: MyGUI_Gui.h class MyGUI::Gui
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_Gui.h>

struct lua_State;

namespace KenshiLua
{
class GuiBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.Gui"; }
    static void registerBinding(lua_State* L);
    static MyGUI::Gui* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int createWidgetT(lua_State* L);
    static int createWidgetRealT(lua_State* L);
    static int destroyWidget(lua_State* L);
    static int destroyWidgets(lua_State* L);
    static int findWidgetT(lua_State* L);
    static int destroyChildWidget(lua_State* L);
    static int static_getInstance(lua_State* L);
    static int getInstancePtr(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
