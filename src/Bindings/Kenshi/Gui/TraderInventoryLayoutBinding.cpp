#include "pch.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "kenshi\gui\InventoryTraderGUI.h"
#include "TraderInventoryLayoutBinding.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Kenshi/InventoryBinding.h"
#include "Bindings/Kenshi/Gui/InventoryGUIBinding.h"
#include "Bindings/Kenshi/Gui/InventoryLayoutBinding.h"
#include "Bindings/Kenshi/Gui/InventorySectionGUIBinding.h"
#include "Bindings/Kenshi/Util/StdMapBinding.h"
#include "Bindings/MyGUI/MyGUIBinding.h" 
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Util/KenshiLibPlaceholders.h"

namespace KenshiLua
{

static TraderInventoryLayout* getInstance(lua_State* L, int idx)
{
    return checkObject<TraderInventoryLayout>(L, idx, TraderInventoryLayoutBinding::getMetatableName());
}

// --- Getters for TraderInventoryLayout ---
static int TraderInventoryLayout_get_scrollBackpack(lua_State* L)
{
    TraderInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TraderInventoryLayout is nil");
    return MyGUIBindings::pushWidget(L, instance->scrollBackpack);
}

// --- Setters for TraderInventoryLayout ---
typedef StdMapBinding<std::string, InventorySectionGUI*> InventorySectionsMapBinding;

int TraderInventoryLayoutBinding::setupSections(lua_State* L)
{
    TraderInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TraderInventoryLayout is nil");

    InventoryGUI* gui = checkObject<InventoryGUI>(L, 2, InventoryGUIBinding::getMetatableName());
    if (!gui) return luaL_error(L, "Argument 2 to setupSections must be InventoryGUI");
    auto* sections = InventorySectionsMapBinding::getInstance(L, 3);
    if (!sections) return luaL_error(L, "Argument 3 to setupSections must be std::map<std::string, InventorySectionGUI*>");
    Inventory* inv = checkObject<Inventory>(L, 4, InventoryBinding::getMetatableName());
    if (!inv) return luaL_error(L, "Argument 4 to setupSections must be Inventory");

    instance->setupSections(gui, *sections, inv);
    return 0;
}

int TraderInventoryLayoutBinding::_NV_setupSections(lua_State* L)
{
    TraderInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TraderInventoryLayout is nil");

    InventoryGUI* gui = checkObject<InventoryGUI>(L, 2, InventoryGUIBinding::getMetatableName());
    if (!gui) return luaL_error(L, "Argument 2 to _NV_setupSections must be InventoryGUI");
    auto* sections = InventorySectionsMapBinding::getInstance(L, 3);
    if (!sections) return luaL_error(L, "Argument 3 to _NV_setupSections must be std::map<std::string, InventorySectionGUI*>");
    Inventory* inv = checkObject<Inventory>(L, 4, InventoryBinding::getMetatableName());
    if (!inv) return luaL_error(L, "Argument 4 to _NV_setupSections must be Inventory");

    PlaceholderFunction<void (*)(TraderInventoryLayout*, InventoryGUI*, InventorySectionsMapBinding::MapType&, Inventory*)>(&TraderInventoryLayout_setupSections_PLACEHOLDER)(instance, gui, *sections, inv);
    return 0;
}

int TraderInventoryLayoutBinding::resize(lua_State* L)
{
    TraderInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TraderInventoryLayout is nil");

    auto* sections = InventorySectionsMapBinding::getInstance(L, 2);
    if (!sections) return luaL_error(L, "Argument 2 to resize must be std::map<std::string, InventorySectionGUI*>");
    Inventory* inv = checkObject<Inventory>(L, 3, InventoryBinding::getMetatableName());
    if (!inv) return luaL_error(L, "Argument 3 to resize must be Inventory");

    PlaceholderFunction<void (*)(TraderInventoryLayout*, InventorySectionsMapBinding::MapType&, Inventory*)>(&TraderInventoryLayout_resize_PLACEHOLDER)(instance, *sections, inv);
    return 0;
}

int TraderInventoryLayoutBinding::notifyMouseWheel(lua_State* L)
{
    TraderInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TraderInventoryLayout is nil");

    MyGUI::Widget* widget = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    int rel = (int)luaL_checkinteger(L, 3);
    instance->notifyMouseWheel(widget, rel);
    return 0;
}


/*
LIGHTUSERDATA DEPENDENCIES:
  - TraderInventoryLayout_get_scrollBackpack: MyGUI::ScrollView* (unbound pointer)
*/

int TraderInventoryLayoutBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int TraderInventoryLayoutBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.TraderInventoryLayout object");
    return 1;
}

void TraderInventoryLayoutBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       TraderInventoryLayoutBinding::gc },
        { "__tostring", TraderInventoryLayoutBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setupSections", TraderInventoryLayoutBinding::setupSections },
        { "_NV_setupSections", TraderInventoryLayoutBinding::_NV_setupSections },
        { "resize", TraderInventoryLayoutBinding::resize },
        { "notifyMouseWheel", TraderInventoryLayoutBinding::notifyMouseWheel },
        { 0, 0 }
    };


    registerClass(
        L, 
        TraderInventoryLayoutBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, TraderInventoryLayoutBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "scrollBackpack", TraderInventoryLayout_get_scrollBackpack);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    // Wire up inheritance to InventoryLayout
    // Inheritance wired in RegisterBindings.cpp::registerInheritance()
    // setMetatableParent(L, TraderInventoryLayoutBinding::getMetatableName(), InventoryLayoutBinding::getMetatableName());

    lua_pop(L, 1); // Pop the metatable off the stack
}

} // namespace KenshiLua
