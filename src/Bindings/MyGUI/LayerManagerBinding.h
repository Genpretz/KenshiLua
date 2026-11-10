#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class LayerManager
// Source: MyGUI_LayerManager.h class MyGUI::LayerManager
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_LayerManager.h>

struct lua_State;

namespace KenshiLua
{
class LayerManagerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.LayerManager"; }
    static void registerBinding(lua_State* L);
    static MyGUI::LayerManager* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int attachToLayerNode(lua_State* L);
    static int detachFromLayer(lua_State* L);
    static int upLayerItem(lua_State* L);
    static int isExist(lua_State* L);
    static int createLayerAt(lua_State* L);
    static int getByName(lua_State* L);
    static int getLayerCount(lua_State* L);
    static int getLayer(lua_State* L);
    static int getWidgetFromPoint(lua_State* L);
    static int getCategoryName(lua_State* L);
    static int static_getInstance(lua_State* L);
    static int getInstancePtr(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
