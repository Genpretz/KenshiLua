#include "pch.h"
#include <kenshi/Building/ResearchBuilding.h>
#include "ResearchBuildingInventoryLayoutBinding.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Kenshi/Building/GenericInventoryLayoutBinding.h"
#include "Bindings/Kenshi/Gui/InventoryGUIBinding.h"
#include "Bindings/Kenshi/Gui/InventorySectionGUIBinding.h"
#include "Bindings/Kenshi/InventoryBinding.h"
#include "Bindings/MyGUI/MyGUIBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/Kenshi/Util/StdMapBinding.h"
#include <MyGUI.h>
#include "Util/KenshiLibPlaceholders.h"

namespace KenshiLua
{

typedef std::map<std::string, InventorySectionGUI*, std::less<std::string>, Ogre::STLAllocator<std::pair<std::string const, InventorySectionGUI*>, Ogre::GeneralAllocPolicy>> SectionsMap;

static ResearchBuildingInventoryLayout* getInstance(lua_State* L, int idx)
{
    return checkObject<ResearchBuildingInventoryLayout>(L, idx, ResearchBuildingInventoryLayoutBinding::getMetatableName());
}

// --- Getters for ResearchBuildingInventoryLayout ---
static int ResearchBuildingInventoryLayout_get_researchButton(lua_State* L)
{
    ResearchBuildingInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuildingInventoryLayout is nil");
    return pushObject<MyGUI::Widget>(L, instance->researchButton, WidgetBinding::getMetatableName());
}

// --- Setters for ResearchBuildingInventoryLayout ---
static int ResearchBuildingInventoryLayout_set_researchButton(lua_State* L)
{
    ResearchBuildingInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuildingInventoryLayout is nil");
    instance->researchButton = lua_isnoneornil(L, 2) ? nullptr : (MyGUI::Button*)checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    return 0;
}

int ResearchBuildingInventoryLayoutBinding::getResearchButton(lua_State* L)
{
    ResearchBuildingInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuildingInventoryLayout is nil");

    MyGUI::Widget* result = instance->getResearchButton();
    return pushObject<MyGUI::Widget>(L, result, WidgetBinding::getMetatableName());
}

int ResearchBuildingInventoryLayoutBinding::setupSections(lua_State* L)
{
    ResearchBuildingInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuildingInventoryLayout is nil");

    InventoryGUI* inventoryGUI = testObject<InventoryGUI>(L, 2, InventoryGUIBinding::getMetatableName());
    if (!inventoryGUI) inventoryGUI = (InventoryGUI*)lua_touserdata(L, 2);

    SectionsMap* sections = testObject<SectionsMap>(L, 3, "std::map<std::string, InventorySectionGUI*>");
    if (!sections) sections = (SectionsMap*)lua_touserdata(L, 3);
    if (!sections) return luaL_error(L, "Argument 3 to setupSections must be a valid std::map<std::string, InventorySectionGUI*> or lightuserdata");

    Inventory* inventory = testObject<Inventory>(L, 4, InventoryBinding::getMetatableName());
    if (!inventory) inventory = (Inventory*)lua_touserdata(L, 4);

    instance->setupSections(inventoryGUI, *sections, inventory);
    return 0;
}

int ResearchBuildingInventoryLayoutBinding::_NV_setupSections(lua_State* L)
{
    ResearchBuildingInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuildingInventoryLayout is nil");

    InventoryGUI* inventoryGUI = testObject<InventoryGUI>(L, 2, InventoryGUIBinding::getMetatableName());
    if (!inventoryGUI) inventoryGUI = (InventoryGUI*)lua_touserdata(L, 2);

    SectionsMap* sections = testObject<SectionsMap>(L, 3, "std::map<std::string, InventorySectionGUI*>");
    if (!sections) sections = (SectionsMap*)lua_touserdata(L, 3);
    if (!sections) return luaL_error(L, "Argument 3 to _NV_setupSections must be a valid std::map<std::string, InventorySectionGUI*> or lightuserdata");

    Inventory* inventory = testObject<Inventory>(L, 4, InventoryBinding::getMetatableName());
    if (!inventory) inventory = (Inventory*)lua_touserdata(L, 4);

    PlaceholderFunction<void (*)(ResearchBuildingInventoryLayout*, InventoryGUI*, SectionsMap&, Inventory*)>(&ResearchBuildingInventoryLayout_setupSections_PLACEHOLDER)(instance, inventoryGUI, *sections, inventory);
    return 0;
}

int ResearchBuildingInventoryLayoutBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int ResearchBuildingInventoryLayoutBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.ResearchBuildingInventoryLayout object");
    return 1;
}

void ResearchBuildingInventoryLayoutBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ResearchBuildingInventoryLayoutBinding::gc },
        { "__tostring", ResearchBuildingInventoryLayoutBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getResearchButton", ResearchBuildingInventoryLayoutBinding::getResearchButton },
        { "setupSections", ResearchBuildingInventoryLayoutBinding::setupSections },
        { "_NV_setupSections", ResearchBuildingInventoryLayoutBinding::_NV_setupSections },
        { 0, 0 }
    };

    registerClass(
        L, 
        ResearchBuildingInventoryLayoutBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ResearchBuildingInventoryLayoutBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "researchButton", ResearchBuildingInventoryLayout_get_researchButton);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "researchButton", ResearchBuildingInventoryLayout_set_researchButton);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    // Wire up inheritance to GenericInventoryLayout
    // Inheritance wired in RegisterBindings.cpp::registerInheritance()
    // setMetatableParent(L, ResearchBuildingInventoryLayoutBinding::getMetatableName(), GenericInventoryLayoutBinding::getMetatableName());

    lua_pop(L, 1); // Pop the metatable off the stack

}

} // namespace KenshiLua
