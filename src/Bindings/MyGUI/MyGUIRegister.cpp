// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --all
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include "Bindings/MyGUI/MyGUIBindings.h"
#include "Bindings/MyGUI/ClipboardManagerBinding.h"
#include "Bindings/MyGUI/ColourBinding.h"
#include "Bindings/MyGUI/FloatCoordBinding.h"
#include "Bindings/MyGUI/FloatPointBinding.h"
#include "Bindings/MyGUI/FloatRectBinding.h"
#include "Bindings/MyGUI/FloatSizeBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntRectBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/PointerManagerBinding.h"
#include "Bindings/MyGUI/RenderManagerBinding.h"
#include "Bindings/MyGUI/MyGUIResourceManagerBinding.h"
#include "Bindings/MyGUI/SkinManagerBinding.h"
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
    ColourBinding::registerBinding(L);
    FloatCoordBinding::registerBinding(L);
    FloatPointBinding::registerBinding(L);
    FloatRectBinding::registerBinding(L);
    FloatSizeBinding::registerBinding(L);
    IntCoordBinding::registerBinding(L);
    IntPointBinding::registerBinding(L);
    IntRectBinding::registerBinding(L);
    IntSizeBinding::registerBinding(L);
    PointerManagerBinding::registerBinding(L);
    RenderManagerBinding::registerBinding(L);
    MyGUIResourceManagerBinding::registerBinding(L);
    SkinManagerBinding::registerBinding(L);
    registerInheritance(L);
    registerManual_MyGUI(L);
}
} // namespace KenshiLua
