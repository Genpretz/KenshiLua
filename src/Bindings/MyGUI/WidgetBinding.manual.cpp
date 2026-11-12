#include "pch.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/EnumeratorWidgetPtrSnapshotBinding.h"
#include "Bindings/MyGUI/MyGuiCallbacks.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{
// MyGUI::Widget::getEnumerator returns an Enumerator over the child widgets. Lua gets a snapshot
// with the same next() and current(), which drops widgets destroyed while it is held.
// lua: getEnumerator() -> MyGUI.EnumeratorWidgetPtrSnapshot
static int Widget_getEnumerator(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    return MyGUIBindings::pushWidgetEnumerator(L, self->getEnumerator());
}

// Widget events are delegate members in C++ (eventMouseButtonClick += ...), which Lua cannot
// express. Documented deviation: on and registerCallback attach a Lua function and return its id,
// off releases it by id or every handler of an event (MyGuiCallbacks.cpp, MyGUIReference.md).
// lua: on(eventName: MyGUI.WidgetEventName|string, handler: MyGUI.WidgetEventHandler) -> integer
// lua: off(callbackIdOrEventName: integer|MyGUI.WidgetEventName|string) -> boolean
// lua: registerCallback(eventName: MyGUI.WidgetEventName|string, handler: MyGUI.WidgetEventHandler) -> integer
void registerManual_Widget(lua_State* L)
{
    luaL_getmetatable(L, WidgetBinding::getMetatableName());
    static const luaL_Reg methods[] = {
        { "getEnumerator", Widget_getEnumerator },
        { "on", MyGUIBindings::widget_on },
        { "off", MyGUIBindings::widget_off },
        { "registerCallback", MyGUIBindings::widget_registerCallback },
        { 0, 0 }
    };
    luaL_setfuncs(L, methods, 0);
    lua_pop(L, 1);
}
} // namespace KenshiLua
