#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class Window
// Source: MyGUI_Window.h class MyGUI::Window
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_Window.h>

struct lua_State;

namespace KenshiLua
{
class WindowBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.Window"; }
    static void registerBinding(lua_State* L);
    static MyGUI::Window* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int setVisible(lua_State* L);
    static int setVisibleSmooth(lua_State* L);
    static int destroySmooth(lua_State* L);
    static int setAutoAlpha(lua_State* L);
    static int getAutoAlpha(lua_State* L);
    static int setCaption(lua_State* L);
    static int getCaption(lua_State* L);
    static int getCaptionWidget(lua_State* L);
    static int setMinSize(lua_State* L);
    static int getMinSize(lua_State* L);
    static int setMaxSize(lua_State* L);
    static int getMaxSize(lua_State* L);
    static int setPosition(lua_State* L);
    static int setSize(lua_State* L);
    static int setCoord(lua_State* L);
    static int setSnap(lua_State* L);
    static int getSnap(lua_State* L);
    static int getActionScale(lua_State* L);
    static int setMovable(lua_State* L);
    static int getMovable(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
