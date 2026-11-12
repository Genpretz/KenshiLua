#include "pch.h"
#include "Bindings/MyGUI/MyGUIBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Bindings/MyGUI/MyGuiCallbacks.h"
#include "Bindings/MyGUI/EnumeratorWidgetPtrSnapshotBinding.h"
#include "Bindings/MyGUI/EnumeratorLayerSnapshotBinding.h"
#include "Bindings/MyGUI/MyGUIEnumBinding.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

void MyGUIBinding::destroyWidgetsBySource(const std::string& source)
{
    MyGUIBindings::destroyWidgetsBySource(source);
}

void MyGUIBinding::shutdown()
{
    MyGUIBindings::shutdownMyGui();
}

// Called last by the generated MyGUIRegister.cpp. Library-wide hand-written registration for the
// generated MyGUI classes goes here; their deprecated aliases live in Compatibility/LegacyCompat.cpp.
void registerManual_MyGUI(lua_State* L)
{
    (void)L;
}

void MyGUIBinding::registerBinding(lua_State* L)
{
    int initialTop = lua_gettop(L);

#define CHECK_BINDING_STACK(L, name) \
    do { \
        int curTop = lua_gettop(L); \
        if (curTop != initialTop) { \
            KenshiLua::logToFileError(std::string("[MyGUIBinding] ") + (name) + \
                " changed Lua stack from " + std::to_string((long long)initialTop) + " to " + std::to_string((long long)curTop)); \
            lua_settop(L, initialTop); \
        } \
    } while (false)

    // 1. Register enumerator snapshots (the value types are generated; see MyGUIRegister.cpp)
    EnumeratorWidgetPtrSnapshotBinding::registerBinding(L); CHECK_BINDING_STACK(L, "EnumeratorWidgetPtrSnapshotBinding");
    EnumeratorLayerSnapshotBinding::registerBinding(L); CHECK_BINDING_STACK(L, "EnumeratorLayerSnapshotBinding");

    // 2. Register the enum constant tables; the generated classes register in MyGUIRegister.cpp.
    registerMyGUIEnumBindings(L);              CHECK_BINDING_STACK(L, "MyGUIEnumBinding");

#undef CHECK_BINDING_STACK

    // Initialize callback manager
    MyGUIBindings::LuaWidgetCallbackManager::get().setLuaState(L);
}

} // namespace KenshiLua
