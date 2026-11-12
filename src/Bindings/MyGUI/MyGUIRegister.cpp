// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --all
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include "Bindings/MyGUI/MyGUIBindings.h"
#include "Bindings/MyGUI/AlignBinding.h"
#include "Bindings/MyGUI/ButtonBinding.h"
#include "Bindings/MyGUI/CanvasBinding.h"
#include "Bindings/MyGUI/ClipboardManagerBinding.h"
#include "Bindings/MyGUI/ColourBinding.h"
#include "Bindings/MyGUI/ComboBoxBinding.h"
#include "Bindings/MyGUI/DDContainerBinding.h"
#include "Bindings/MyGUI/DDItemStateBinding.h"
#include "Bindings/MyGUI/EditBoxBinding.h"
#include "Bindings/MyGUI/FloatCoordBinding.h"
#include "Bindings/MyGUI/FloatPointBinding.h"
#include "Bindings/MyGUI/FloatRectBinding.h"
#include "Bindings/MyGUI/FloatSizeBinding.h"
#include "Bindings/MyGUI/FlowDirectionBinding.h"
#include "Bindings/MyGUI/GuiBinding.h"
#include "Bindings/MyGUI/ILayerBinding.h"
#include "Bindings/MyGUI/ImageBoxBinding.h"
#include "Bindings/MyGUI/InputManagerBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntRectBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/ItemBoxBinding.h"
#include "Bindings/MyGUI/KeyCodeBinding.h"
#include "Bindings/MyGUI/LayerManagerBinding.h"
#include "Bindings/MyGUI/LayoutManagerBinding.h"
#include "Bindings/MyGUI/ListBoxBinding.h"
#include "Bindings/MyGUI/LogLevelBinding.h"
#include "Bindings/MyGUI/MenuBarBinding.h"
#include "Bindings/MyGUI/MenuControlBinding.h"
#include "Bindings/MyGUI/MenuItemBinding.h"
#include "Bindings/MyGUI/MenuItemTypeBinding.h"
#include "Bindings/MyGUI/MouseButtonBinding.h"
#include "Bindings/MyGUI/MultiListBoxBinding.h"
#include "Bindings/MyGUI/PixelFormatBinding.h"
#include "Bindings/MyGUI/PointerManagerBinding.h"
#include "Bindings/MyGUI/PopupMenuBinding.h"
#include "Bindings/MyGUI/ProgressBarBinding.h"
#include "Bindings/MyGUI/RenderManagerBinding.h"
#include "Bindings/MyGUI/ResizingPolicyBinding.h"
#include "Bindings/MyGUI/MyGUIResourceManagerBinding.h"
#include "Bindings/MyGUI/ScrollBarBinding.h"
#include "Bindings/MyGUI/ScrollViewBinding.h"
#include "Bindings/MyGUI/SkinManagerBinding.h"
#include "Bindings/MyGUI/TabControlBinding.h"
#include "Bindings/MyGUI/TabItemBinding.h"
#include "Bindings/MyGUI/TextBoxBinding.h"
#include "Bindings/MyGUI/TextureUsageBinding.h"
#include "Bindings/MyGUI/VertexColourTypeBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/WidgetStyleBinding.h"
#include "Bindings/MyGUI/WindowBinding.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{
void registerManual_MyGUI(lua_State* L);
void registerManual_Gui(lua_State* L);
void registerManual_LayerManager(lua_State* L);
void registerManual_Widget(lua_State* L);

static void registerInheritance(lua_State* L)
{
    setMetatableParent(L, ButtonBinding::getMetatableName(), TextBoxBinding::getMetatableName());
    setMetatableParent(L, CanvasBinding::getMetatableName(), WidgetBinding::getMetatableName());
    setMetatableParent(L, ComboBoxBinding::getMetatableName(), EditBoxBinding::getMetatableName());
    setMetatableParent(L, DDContainerBinding::getMetatableName(), WidgetBinding::getMetatableName());
    setMetatableParent(L, EditBoxBinding::getMetatableName(), TextBoxBinding::getMetatableName());
    setMetatableParent(L, ImageBoxBinding::getMetatableName(), WidgetBinding::getMetatableName());
    setMetatableParent(L, ItemBoxBinding::getMetatableName(), DDContainerBinding::getMetatableName());
    setMetatableParent(L, ListBoxBinding::getMetatableName(), WidgetBinding::getMetatableName());
    setMetatableParent(L, MenuBarBinding::getMetatableName(), MenuControlBinding::getMetatableName());
    setMetatableParent(L, MenuControlBinding::getMetatableName(), WidgetBinding::getMetatableName());
    setMetatableParent(L, MenuItemBinding::getMetatableName(), ButtonBinding::getMetatableName());
    setMetatableParent(L, MultiListBoxBinding::getMetatableName(), WidgetBinding::getMetatableName());
    setMetatableParent(L, PopupMenuBinding::getMetatableName(), MenuControlBinding::getMetatableName());
    setMetatableParent(L, ProgressBarBinding::getMetatableName(), WidgetBinding::getMetatableName());
    setMetatableParent(L, ScrollBarBinding::getMetatableName(), WidgetBinding::getMetatableName());
    setMetatableParent(L, ScrollViewBinding::getMetatableName(), WidgetBinding::getMetatableName());
    setMetatableParent(L, TabControlBinding::getMetatableName(), WidgetBinding::getMetatableName());
    setMetatableParent(L, TabItemBinding::getMetatableName(), TextBoxBinding::getMetatableName());
    setMetatableParent(L, TextBoxBinding::getMetatableName(), WidgetBinding::getMetatableName());
    setMetatableParent(L, WindowBinding::getMetatableName(), TextBoxBinding::getMetatableName());
}

void MyGUIBindings::registerAll(lua_State* L)
{
    AlignBinding::registerBinding(L);
    ButtonBinding::registerBinding(L);
    CanvasBinding::registerBinding(L);
    ClipboardManagerBinding::registerBinding(L);
    ColourBinding::registerBinding(L);
    ComboBoxBinding::registerBinding(L);
    DDContainerBinding::registerBinding(L);
    DDItemStateBinding::registerBinding(L);
    EditBoxBinding::registerBinding(L);
    FloatCoordBinding::registerBinding(L);
    FloatPointBinding::registerBinding(L);
    FloatRectBinding::registerBinding(L);
    FloatSizeBinding::registerBinding(L);
    FlowDirectionBinding::registerBinding(L);
    GuiBinding::registerBinding(L);
    registerManual_Gui(L);
    ILayerBinding::registerBinding(L);
    ImageBoxBinding::registerBinding(L);
    InputManagerBinding::registerBinding(L);
    IntCoordBinding::registerBinding(L);
    IntPointBinding::registerBinding(L);
    IntRectBinding::registerBinding(L);
    IntSizeBinding::registerBinding(L);
    ItemBoxBinding::registerBinding(L);
    KeyCodeBinding::registerBinding(L);
    LayerManagerBinding::registerBinding(L);
    registerManual_LayerManager(L);
    LayoutManagerBinding::registerBinding(L);
    ListBoxBinding::registerBinding(L);
    LogLevelBinding::registerBinding(L);
    MenuBarBinding::registerBinding(L);
    MenuControlBinding::registerBinding(L);
    MenuItemBinding::registerBinding(L);
    MenuItemTypeBinding::registerBinding(L);
    MouseButtonBinding::registerBinding(L);
    MultiListBoxBinding::registerBinding(L);
    PixelFormatBinding::registerBinding(L);
    PointerManagerBinding::registerBinding(L);
    PopupMenuBinding::registerBinding(L);
    ProgressBarBinding::registerBinding(L);
    RenderManagerBinding::registerBinding(L);
    ResizingPolicyBinding::registerBinding(L);
    MyGUIResourceManagerBinding::registerBinding(L);
    ScrollBarBinding::registerBinding(L);
    ScrollViewBinding::registerBinding(L);
    SkinManagerBinding::registerBinding(L);
    TabControlBinding::registerBinding(L);
    TabItemBinding::registerBinding(L);
    TextBoxBinding::registerBinding(L);
    TextureUsageBinding::registerBinding(L);
    VertexColourTypeBinding::registerBinding(L);
    WidgetBinding::registerBinding(L);
    registerManual_Widget(L);
    WidgetStyleBinding::registerBinding(L);
    WindowBinding::registerBinding(L);
    registerInheritance(L);
    registerManual_MyGUI(L);
}
} // namespace KenshiLua
