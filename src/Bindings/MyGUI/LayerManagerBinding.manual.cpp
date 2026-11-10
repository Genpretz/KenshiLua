#include "pch.h"
#include "Bindings/MyGUI/LayerManagerBinding.h"
#include "Bindings/MyGUI/EnumeratorLayerSnapshotBinding.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{
// MyGUI::LayerManager::getEnumerator returns an Enumerator over the layers. Lua gets a snapshot
// with the same next() and current().
// lua: getEnumerator() -> MyGUI.EnumeratorLayerSnapshot
static int LayerManager_getEnumerator(lua_State* L)
{
    MyGUI::LayerManager* self = LayerManagerBinding::getInstance(L, 1);
    return MyGUIBindings::pushLayerEnumerator(L, self->getEnumerator());
}

void registerManual_LayerManager(lua_State* L)
{
    luaL_getmetatable(L, LayerManagerBinding::getMetatableName());
    static const luaL_Reg methods[] = {
        { "getEnumerator", LayerManager_getEnumerator },
        { 0, 0 }
    };
    luaL_setfuncs(L, methods, 0);
    lua_pop(L, 1);
}
} // namespace KenshiLua
