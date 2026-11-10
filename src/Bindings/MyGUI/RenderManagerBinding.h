#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class RenderManager
// Source: MyGUI_RenderManager.h class MyGUI::RenderManager
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_RenderManager.h>

struct lua_State;

namespace KenshiLua
{
class RenderManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.RenderManager"; }
    static void registerBinding(lua_State* L);
    static MyGUI::RenderManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getViewSize(lua_State* L);
    static int getVertexFormat(lua_State* L);
    static int isFormatSupported(lua_State* L);
    static int static_getInstance(lua_State* L);
    static int getInstancePtr(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
