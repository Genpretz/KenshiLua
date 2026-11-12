#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class Button
// Source: MyGUI_Button.h class MyGUI::Button
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_Button.h>

struct lua_State;

namespace KenshiLua
{
class ButtonBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.Button"; }
    static void registerBinding(lua_State* L);
    static MyGUI::Button* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int setStateSelected(lua_State* L);
    static int getStateSelected(lua_State* L);
    static int setModeImage(lua_State* L);
    static int getModeImage(lua_State* L);
    static int setImageResource(lua_State* L);
    static int setImageGroup(lua_State* L);
    static int setImageName(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
