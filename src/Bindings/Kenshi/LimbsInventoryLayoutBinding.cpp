#include "pch.h"
#include "kenshi\MedicalSystem.h"
#include "LimbsInventoryLayoutBinding.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Kenshi/CharacterBinding.h"
#include "Bindings/Kenshi/InventoryBinding.h"
#include "Bindings/Kenshi/Gui/InventoryGUIBinding.h"
#include "Bindings/Kenshi/Gui/InventoryLayoutBinding.h"
#include "Bindings/Kenshi/Gui/InventorySectionGUIBinding.h"
#include "Bindings/Kenshi/Util/StdMapBinding.h"
#include "Util/KenshiLibPlaceholders.h"

namespace KenshiLua
{

static LimbsInventoryLayout* getInstance(lua_State* L, int idx)
{
    return checkObject<LimbsInventoryLayout>(L, idx, LimbsInventoryLayoutBinding::getMetatableName());
}

// --- Getters for LimbsInventoryLayout ---
static int LimbsInventoryLayout_get_character(lua_State* L)
{
    LimbsInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LimbsInventoryLayout is nil");
    return pushObject<Character>(L, instance->character, CharacterBinding::getMetatableName());
}

// --- Setters for LimbsInventoryLayout ---
static int LimbsInventoryLayout_set_character(lua_State* L)
{
    LimbsInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LimbsInventoryLayout is nil");
    instance->character = lua_isnoneornil(L, 2) ? nullptr : checkObject<Character>(L, 2, CharacterBinding::getMetatableName());
    return 0;
}

typedef StdMapBinding<std::string, InventorySectionGUI*> InventorySectionsMapBinding;

int LimbsInventoryLayoutBinding::setupSections(lua_State* L)
{
    LimbsInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LimbsInventoryLayout is nil");

    InventoryGUI* gui = checkObject<InventoryGUI>(L, 2, InventoryGUIBinding::getMetatableName());
    if (!gui) return luaL_error(L, "Argument 2 to setupSections must be InventoryGUI");
    auto* sections = InventorySectionsMapBinding::getInstance(L, 3);
    if (!sections) return luaL_error(L, "Argument 3 to setupSections must be std::map<std::string, InventorySectionGUI*>");
    Inventory* inv = checkObject<Inventory>(L, 4, InventoryBinding::getMetatableName());
    if (!inv) return luaL_error(L, "Argument 4 to setupSections must be Inventory");

    instance->setupSections(gui, *sections, inv);
    return 0;
}

int LimbsInventoryLayoutBinding::_NV_setupSections(lua_State* L)
{
    LimbsInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LimbsInventoryLayout is nil");

    InventoryGUI* gui = checkObject<InventoryGUI>(L, 2, InventoryGUIBinding::getMetatableName());
    if (!gui) return luaL_error(L, "Argument 2 to _NV_setupSections must be InventoryGUI");
    auto* sections = InventorySectionsMapBinding::getInstance(L, 3);
    if (!sections) return luaL_error(L, "Argument 3 to _NV_setupSections must be std::map<std::string, InventorySectionGUI*>");
    Inventory* inv = checkObject<Inventory>(L, 4, InventoryBinding::getMetatableName());
    if (!inv) return luaL_error(L, "Argument 4 to _NV_setupSections must be Inventory");

    PlaceholderFunction<void (*)(LimbsInventoryLayout*, InventoryGUI*, InventorySectionsMapBinding::MapType&, Inventory*)>(&LimbsInventoryLayout_setupSections_PLACEHOLDER)(instance, gui, *sections, inv);
    return 0;
}

int LimbsInventoryLayoutBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int LimbsInventoryLayoutBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.LimbsInventoryLayout object");
    return 1;
}

void LimbsInventoryLayoutBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       LimbsInventoryLayoutBinding::gc },
        { "__tostring", LimbsInventoryLayoutBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setupSections", LimbsInventoryLayoutBinding::setupSections },
        { "_NV_setupSections", LimbsInventoryLayoutBinding::_NV_setupSections },
        { 0, 0 }
    };


    registerClass(
        L, 
        LimbsInventoryLayoutBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, LimbsInventoryLayoutBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "character", LimbsInventoryLayout_get_character);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "character", LimbsInventoryLayout_set_character);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    // Wire up inheritance to InventoryLayout
    // Inheritance wired in RegisterBindings.cpp::registerInheritance()
    // setMetatableParent(L, LimbsInventoryLayoutBinding::getMetatableName(), InventoryLayoutBinding::getMetatableName());

    lua_pop(L, 1); // Pop the metatable off the stack
}

} // namespace KenshiLua
