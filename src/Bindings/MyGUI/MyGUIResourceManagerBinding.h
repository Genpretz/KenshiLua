#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ResourceManager
// Source: MyGUI_ResourceManager.h class MyGUI::ResourceManager
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_ResourceManager.h>

struct lua_State;

namespace KenshiLua
{
class MyGUIResourceManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.ResourceManager"; }
    static void registerBinding(lua_State* L);
    static MyGUI::ResourceManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int load(lua_State* L);
    static int isExist(lua_State* L);
    static int removeByName(lua_State* L);
    static int getCount(lua_State* L);
    static int getCategoryName(lua_State* L);
    static int static_getInstance(lua_State* L);
    static int getInstancePtr(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
