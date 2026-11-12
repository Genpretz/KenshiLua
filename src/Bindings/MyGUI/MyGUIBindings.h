#pragma once
// Entry point of the generated MyGUI bindings (docs/in_progress/OgreBindingsPlan.md section 5),
// which follow MyGUI's C++ API. MyGUIBinding::registerBinding registers the hand-written
// enumerator snapshots and enum constant tables; MyGUIBindings::registerAll, generated in
// MyGUIRegister.cpp, registers every MyGUI class after them.
#include "Bindings/MyGUI/MyGuiTypes.h"

struct lua_State;

namespace KenshiLua
{
namespace MyGUIBindings
{
void registerAll(lua_State* L);
}
}
