#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class DDContainer
// Source: MyGUI_DDContainer.h class MyGUI::DDContainer
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_DDContainer.h>

struct lua_State;

namespace KenshiLua
{
class DDContainerBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.DDContainer"; }
    static void registerBinding(lua_State* L);
    static MyGUI::DDContainer* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int setNeedDragDrop(lua_State* L);
    static int getNeedDragDrop(lua_State* L);
    static int resetDrag(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
