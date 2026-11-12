#include "pch.h"
#include "kenshi\gui\LoadSaveWindow.h"
#include "ImportGameMenuBinding.h"
#include "LoadSaveWindowBinding.h"
#include "NewGameOptionsWindowBinding.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/MyGUI/MyGUIBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"

namespace KenshiLua
{

static ImportGameMenu* getInstance(lua_State* L, int idx)
{
    return checkObject<ImportGameMenu>(L, idx, ImportGameMenuBinding::getMetatableName());
}

// --- Getters for ImportGameMenu ---
static int ImportGameMenu_get_newGameOptions(lua_State* L)
{
    ImportGameMenu* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ImportGameMenu is nil");
    return pushObject<NewGameOptionsWindow>(L, instance->newGameOptions, NewGameOptionsWindowBinding::getMetatableName());
}

// --- Setters for ImportGameMenu ---
static int ImportGameMenu_set_newGameOptions(lua_State* L)
{
    ImportGameMenu* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ImportGameMenu is nil");
    instance->newGameOptions = lua_isnoneornil(L, 2) ? nullptr : checkObject<NewGameOptionsWindow>(L, 2, NewGameOptionsWindowBinding::getMetatableName());
    return 0;
}

int ImportGameMenuBinding::select(lua_State* L)
{
    ImportGameMenu* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ImportGameMenu is nil");

    int index = (int)luaL_checkinteger(L, 2);
    instance->select(index);
    return 0;
}

int ImportGameMenuBinding::_NV_select(lua_State* L)
{
    ImportGameMenu* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ImportGameMenu is nil");

    int index = (int)luaL_checkinteger(L, 2);
    instance->_NV_select(index);
    return 0;
}

int ImportGameMenuBinding::importPress(lua_State* L)
{
    ImportGameMenu* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ImportGameMenu is nil");
    MyGUI::Widget* sender = checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->importPress(sender);
    return 0;
}

int ImportGameMenuBinding::toggleAdvancedOptions(lua_State* L)
{
    ImportGameMenu* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ImportGameMenu is nil");
    MyGUI::Widget* sender = checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->toggleAdvancedOptions(sender);
    return 0;
}

int ImportGameMenuBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int ImportGameMenuBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.ImportGameMenu object");
    return 1;
}

void ImportGameMenuBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ImportGameMenuBinding::gc },
        { "__tostring", ImportGameMenuBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "select", ImportGameMenuBinding::select },
        { "_NV_select", ImportGameMenuBinding::_NV_select },
        { "importPress", ImportGameMenuBinding::importPress },
        { "toggleAdvancedOptions", ImportGameMenuBinding::toggleAdvancedOptions },
        { 0, 0 }
    };

    registerClass(
        L, 
        ImportGameMenuBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ImportGameMenuBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "newGameOptions", ImportGameMenu_get_newGameOptions);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "newGameOptions", ImportGameMenu_set_newGameOptions);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    lua_pop(L, 1); // Pop the metatable off the stack
}

} // namespace KenshiLua