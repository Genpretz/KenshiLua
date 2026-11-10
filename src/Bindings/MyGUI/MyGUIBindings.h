#pragma once
// Entry point of the generated MyGUI bindings (docs/in_progress/OgreBindingsPlan.md section 5).
// MyGUI migrates class by class from hand-written to generated bindings that follow its C++ API.
// MyGUIBinding::registerBinding registers the hand-written classes; MyGUIBindings::registerAll,
// generated in MyGUIRegister.cpp, registers the generated ones after them so they can name a
// hand-written class as their metatable parent.
#include "Bindings/MyGUI/MyGuiTypes.h"

struct lua_State;

namespace KenshiLua
{
namespace MyGUIBindings
{
void registerAll(lua_State* L);
}
}
