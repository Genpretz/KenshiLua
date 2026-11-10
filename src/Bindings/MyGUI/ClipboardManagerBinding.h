#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ClipboardManager
// Source: MyGUI_ClipboardManager.h class MyGUI::ClipboardManager
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_ClipboardManager.h>

struct lua_State;

namespace KenshiLua
{
class ClipboardManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.ClipboardManager"; }
    static void registerBinding(lua_State* L);
    static MyGUI::ClipboardManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int setClipboardData(lua_State* L);
    static int clearClipboardData(lua_State* L);
    static int getClipboardData(lua_State* L);
    static int static_getInstance(lua_State* L);
    static int getInstancePtr(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
