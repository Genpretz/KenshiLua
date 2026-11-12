#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ScrollBar
// Source: MyGUI_ScrollBar.h class MyGUI::ScrollBar
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_ScrollBar.h>

struct lua_State;

namespace KenshiLua
{
class ScrollBarBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.ScrollBar"; }
    static void registerBinding(lua_State* L);
    static MyGUI::ScrollBar* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int setVerticalAlignment(lua_State* L);
    static int getVerticalAlignment(lua_State* L);
    static int setScrollRange(lua_State* L);
    static int getScrollRange(lua_State* L);
    static int setScrollPosition(lua_State* L);
    static int getScrollPosition(lua_State* L);
    static int setScrollPage(lua_State* L);
    static int getScrollPage(lua_State* L);
    static int setScrollViewPage(lua_State* L);
    static int getScrollViewPage(lua_State* L);
    static int setScrollWheelPage(lua_State* L);
    static int getScrollWheelPage(lua_State* L);
    static int getLineSize(lua_State* L);
    static int setTrackSize(lua_State* L);
    static int getTrackSize(lua_State* L);
    static int setMinTrackSize(lua_State* L);
    static int getMinTrackSize(lua_State* L);
    static int setMoveToClick(lua_State* L);
    static int getMoveToClick(lua_State* L);
    static int setRepeatEnabled(lua_State* L);
    static int getRepeatEnabled(lua_State* L);
    static int setRepeatTriggerTime(lua_State* L);
    static int getRepeatTriggerTime(lua_State* L);
    static int setRepeatStepTime(lua_State* L);
    static int getRepeatStepTime(lua_State* L);
    static int setPosition(lua_State* L);
    static int setSize(lua_State* L);
    static int setCoord(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
