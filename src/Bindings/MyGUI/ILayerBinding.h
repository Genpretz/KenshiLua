#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ILayer
// Source: MyGUI_ILayer.h class MyGUI::ILayer
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_ILayer.h>

struct lua_State;

namespace KenshiLua
{
class ILayerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.ILayer"; }
    static void registerBinding(lua_State* L);
    static MyGUI::ILayer* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int getName(lua_State* L);
    static int getLayerNodeCount(lua_State* L);
    static int getPosition(lua_State* L);
    static int getSize(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
