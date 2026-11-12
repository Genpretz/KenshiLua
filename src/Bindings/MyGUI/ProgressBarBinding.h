#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ProgressBar
// Source: MyGUI_ProgressBar.h class MyGUI::ProgressBar
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_ProgressBar.h>

struct lua_State;

namespace KenshiLua
{
class ProgressBarBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.ProgressBar"; }
    static void registerBinding(lua_State* L);
    static MyGUI::ProgressBar* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int setProgressRange(lua_State* L);
    static int getProgressRange(lua_State* L);
    static int setProgressPosition(lua_State* L);
    static int getProgressPosition(lua_State* L);
    static int setProgressAutoTrack(lua_State* L);
    static int getProgressAutoTrack(lua_State* L);
    static int setFlowDirection(lua_State* L);
    static int getFlowDirection(lua_State* L);
    static int setPosition(lua_State* L);
    static int setSize(lua_State* L);
    static int setCoord(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
