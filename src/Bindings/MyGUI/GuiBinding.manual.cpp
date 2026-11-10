#include "pch.h"
#include "Bindings/MyGUI/GuiBinding.h"
#include "Bindings/MyGUI/EnumeratorWidgetPtrSnapshotBinding.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{
// MyGUI::Gui::getEnumerator returns an Enumerator over the root widgets. Lua gets a snapshot
// with the same next() and current(), which drops widgets destroyed while it is held.
// lua: getEnumerator() -> MyGUI.EnumeratorWidgetPtrSnapshot
static int Gui_getEnumerator(lua_State* L)
{
    MyGUI::Gui* self = GuiBinding::getInstance(L, 1);
    return MyGUIBindings::pushWidgetEnumerator(L, self->getEnumerator());
}

void registerManual_Gui(lua_State* L)
{
    luaL_getmetatable(L, GuiBinding::getMetatableName());
    static const luaL_Reg methods[] = {
        { "getEnumerator", Gui_getEnumerator },
        { 0, 0 }
    };
    luaL_setfuncs(L, methods, 0);
    lua_pop(L, 1);
}
} // namespace KenshiLua
