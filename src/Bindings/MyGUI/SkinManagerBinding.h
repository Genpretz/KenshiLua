#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class SkinManager
// Source: MyGUI_SkinManager.h class MyGUI::SkinManager
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_SkinManager.h>

struct lua_State;

namespace KenshiLua
{
class SkinManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.SkinManager"; }
    static void registerBinding(lua_State* L);
    static MyGUI::SkinManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int isExist(lua_State* L);
    static int getDefaultSkin(lua_State* L);
    static int setDefaultSkin(lua_State* L);
    static int static_getInstance(lua_State* L);
    static int getInstancePtr(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
