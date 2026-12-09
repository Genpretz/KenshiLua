#include "pch.h"
#include "kenshi\Character.h"
#include "CharacterInventoryLayoutBinding.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Kenshi/InventoryBinding.h"
#include "Bindings/Kenshi/Gui/InventoryGUIBinding.h"
#include "Bindings/Kenshi/Gui/InventoryLayoutBinding.h"
#include "Bindings/Kenshi/Gui/InventorySectionGUIBinding.h"
#include "Bindings/Kenshi/Util/StdMapBinding.h"
#include "Util/KenshiLibPlaceholders.h"

namespace KenshiLua
{

static CharacterInventoryLayout* getInstance(lua_State* L, int idx)
{
    return checkObject<CharacterInventoryLayout>(L, idx, CharacterInventoryLayoutBinding::getMetatableName());
}

// --- Getters for CharacterInventoryLayout ---
// --- Setters for CharacterInventoryLayout ---

typedef StdMapBinding<std::string, InventorySectionGUI*> InventorySectionsMapBinding;

int CharacterInventoryLayoutBinding::setupSections(lua_State* L)
{
    CharacterInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "CharacterInventoryLayout is nil");

    InventoryGUI* gui = checkObject<InventoryGUI>(L, 2, InventoryGUIBinding::getMetatableName());
    if (!gui) return luaL_error(L, "Argument 2 to setupSections must be InventoryGUI");
    auto* sections = InventorySectionsMapBinding::getInstance(L, 3);
    if (!sections) return luaL_error(L, "Argument 3 to setupSections must be std::map<std::string, InventorySectionGUI*>");
    Inventory* inv = checkObject<Inventory>(L, 4, InventoryBinding::getMetatableName());
    if (!inv) return luaL_error(L, "Argument 4 to setupSections must be Inventory");

    instance->setupSections(gui, *sections, inv);
    return 0;
}

int CharacterInventoryLayoutBinding::_NV_setupSections(lua_State* L)
{
    CharacterInventoryLayout* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "CharacterInventoryLayout is nil");

    InventoryGUI* gui = checkObject<InventoryGUI>(L, 2, InventoryGUIBinding::getMetatableName());
    if (!gui) return luaL_error(L, "Argument 2 to _NV_setupSections must be InventoryGUI");
    auto* sections = InventorySectionsMapBinding::getInstance(L, 3);
    if (!sections) return luaL_error(L, "Argument 3 to _NV_setupSections must be std::map<std::string, InventorySectionGUI*>");
    Inventory* inv = checkObject<Inventory>(L, 4, InventoryBinding::getMetatableName());
    if (!inv) return luaL_error(L, "Argument 4 to _NV_setupSections must be Inventory");

    PlaceholderFunction<void (*)(CharacterInventoryLayout*, InventoryGUI*, InventorySectionsMapBinding::MapType&, Inventory*)>(&CharacterInventoryLayout_setupSections_PLACEHOLDER)(instance, gui, *sections, inv);
    return 0;
}

int CharacterInventoryLayoutBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int CharacterInventoryLayoutBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.CharacterInventoryLayout object");
    return 1;
}

void CharacterInventoryLayoutBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       CharacterInventoryLayoutBinding::gc },
        { "__tostring", CharacterInventoryLayoutBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setupSections", CharacterInventoryLayoutBinding::setupSections },
        { "_NV_setupSections", CharacterInventoryLayoutBinding::_NV_setupSections },
        { 0, 0 }
    };


    registerClass(
        L, 
        CharacterInventoryLayoutBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, CharacterInventoryLayoutBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    // Wire up inheritance to InventoryLayout
    // Inheritance wired in RegisterBindings.cpp::registerInheritance()
    // setMetatableParent(L, CharacterInventoryLayoutBinding::getMetatableName(), InventoryLayoutBinding::getMetatableName());

    lua_pop(L, 1); // Pop the metatable off the stack
}

} // namespace KenshiLua
