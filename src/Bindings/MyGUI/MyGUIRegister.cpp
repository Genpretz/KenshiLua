// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --all
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include "Bindings/MyGUI/MyGUIBindings.h"
#include "Bindings/MyGUI/ClipboardManagerBinding.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{
void registerManual_MyGUI(lua_State* L);

static void registerInheritance(lua_State* L)
{
    (void)L;
}

void MyGUIBindings::registerAll(lua_State* L)
{
    ClipboardManagerBinding::registerBinding(L);
    registerInheritance(L);
    registerManual_MyGUI(L);
}
} // namespace KenshiLua
