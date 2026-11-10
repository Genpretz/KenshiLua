// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --all
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include "Bindings/MyGUI/MyGUIBindings.h"
#include "Bindings/MyGUI/AlignBinding.h"
#include "Bindings/MyGUI/ClipboardManagerBinding.h"
#include "Bindings/MyGUI/ColourBinding.h"
#include "Bindings/MyGUI/DDItemStateBinding.h"
#include "Bindings/MyGUI/FloatCoordBinding.h"
#include "Bindings/MyGUI/FloatPointBinding.h"
#include "Bindings/MyGUI/FloatRectBinding.h"
#include "Bindings/MyGUI/FloatSizeBinding.h"
#include "Bindings/MyGUI/FlowDirectionBinding.h"
#include "Bindings/MyGUI/GuiBinding.h"
#include "Bindings/MyGUI/ILayerBinding.h"
#include "Bindings/MyGUI/InputManagerBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntRectBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/KeyCodeBinding.h"
#include "Bindings/MyGUI/LayerManagerBinding.h"
#include "Bindings/MyGUI/LayoutManagerBinding.h"
#include "Bindings/MyGUI/LogLevelBinding.h"
#include "Bindings/MyGUI/MenuItemTypeBinding.h"
#include "Bindings/MyGUI/MouseButtonBinding.h"
#include "Bindings/MyGUI/PixelFormatBinding.h"
#include "Bindings/MyGUI/PointerManagerBinding.h"
#include "Bindings/MyGUI/RenderManagerBinding.h"
#include "Bindings/MyGUI/ResizingPolicyBinding.h"
#include "Bindings/MyGUI/MyGUIResourceManagerBinding.h"
#include "Bindings/MyGUI/SkinManagerBinding.h"
#include "Bindings/MyGUI/TextureUsageBinding.h"
#include "Bindings/MyGUI/VertexColourTypeBinding.h"
#include "Bindings/MyGUI/WidgetStyleBinding.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{
void registerManual_MyGUI(lua_State* L);
void registerManual_Gui(lua_State* L);
void registerManual_LayerManager(lua_State* L);

static void registerInheritance(lua_State* L)
{
    (void)L;
}

void MyGUIBindings::registerAll(lua_State* L)
{
    AlignBinding::registerBinding(L);
    ClipboardManagerBinding::registerBinding(L);
    ColourBinding::registerBinding(L);
    DDItemStateBinding::registerBinding(L);
    FloatCoordBinding::registerBinding(L);
    FloatPointBinding::registerBinding(L);
    FloatRectBinding::registerBinding(L);
    FloatSizeBinding::registerBinding(L);
    FlowDirectionBinding::registerBinding(L);
    GuiBinding::registerBinding(L);
    registerManual_Gui(L);
    ILayerBinding::registerBinding(L);
    InputManagerBinding::registerBinding(L);
    IntCoordBinding::registerBinding(L);
    IntPointBinding::registerBinding(L);
    IntRectBinding::registerBinding(L);
    IntSizeBinding::registerBinding(L);
    KeyCodeBinding::registerBinding(L);
    LayerManagerBinding::registerBinding(L);
    registerManual_LayerManager(L);
    LayoutManagerBinding::registerBinding(L);
    LogLevelBinding::registerBinding(L);
    MenuItemTypeBinding::registerBinding(L);
    MouseButtonBinding::registerBinding(L);
    PixelFormatBinding::registerBinding(L);
    PointerManagerBinding::registerBinding(L);
    RenderManagerBinding::registerBinding(L);
    ResizingPolicyBinding::registerBinding(L);
    MyGUIResourceManagerBinding::registerBinding(L);
    SkinManagerBinding::registerBinding(L);
    TextureUsageBinding::registerBinding(L);
    VertexColourTypeBinding::registerBinding(L);
    WidgetStyleBinding::registerBinding(L);
    registerInheritance(L);
    registerManual_MyGUI(L);
}
} // namespace KenshiLua
