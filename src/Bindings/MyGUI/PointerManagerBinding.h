#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class PointerManager
// Source: MyGUI_PointerManager.h class MyGUI::PointerManager
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_PointerManager.h>

struct lua_State;

namespace KenshiLua
{
class PointerManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.PointerManager"; }
    static void registerBinding(lua_State* L);
    static MyGUI::PointerManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int setVisible(lua_State* L);
    static int isVisible(lua_State* L);
    static int setPointer(lua_State* L);
    static int resetToDefaultPointer(lua_State* L);
    static int getDefaultPointer(lua_State* L);
    static int setDefaultPointer(lua_State* L);
    static int getLayerName(lua_State* L);
    static int setLayerName(lua_State* L);
    static int static_getInstance(lua_State* L);
    static int getInstancePtr(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
