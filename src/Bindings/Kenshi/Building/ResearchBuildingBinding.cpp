#include "pch.h"
#include <kenshi/Building/ResearchBuilding.h>
#include "ResearchBuildingBinding.h"
#include "Bindings/Kenshi/Gui/InventoryLayoutBinding.h"
#include "Bindings/Kenshi/Building/UseableStuffBinding.h"
#include "Bindings/Kenshi/CharacterBinding.h"
#include "Bindings/Kenshi/Gui/DatapanelGUIBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Kenshi/Building/UseableStuffBinding.h"

namespace KenshiLua
{

static ResearchBuilding* getInstance(lua_State* L, int idx)
{
    return checkObject<ResearchBuilding>(L, idx, ResearchBuildingBinding::getMetatableName());
}

// --- Getters for ResearchBuilding ---
// --- Setters for ResearchBuilding ---
int ResearchBuildingBinding::dontNeedWorkRightNow(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");

    bool result = instance->dontNeedWorkRightNow();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ResearchBuildingBinding::_NV_dontNeedWorkRightNow(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");

    bool result = instance->_NV_dontNeedWorkRightNow();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ResearchBuildingBinding::getDefaultTask(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");

    TaskType result = instance->getDefaultTask();
    lua_pushinteger(L, (lua_Integer)result);
    return 1;
}

int ResearchBuildingBinding::_NV_getDefaultTask(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");

    TaskType result = instance->_NV_getDefaultTask();
    lua_pushinteger(L, (lua_Integer)result);
    return 1;
}

int ResearchBuildingBinding::update(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");

    instance->update();
    return 0;
}

int ResearchBuildingBinding::_NV_update(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");

    instance->_NV_update();
    return 0;
}

int ResearchBuildingBinding::notifyConstructionComplete(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");

    instance->notifyConstructionComplete();
    return 0;
}

int ResearchBuildingBinding::_NV_notifyConstructionComplete(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");

    instance->_NV_notifyConstructionComplete();
    return 0;
}

int ResearchBuildingBinding::getTechLevel(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");

    int result = instance->getTechLevel();
    lua_pushinteger(L, result);
    return 1;
}

int ResearchBuildingBinding::_NV_getTechLevel(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");

    int result = instance->_NV_getTechLevel();
    lua_pushinteger(L, result);
    return 1;
}

int ResearchBuildingBinding::createInventoryLayout(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");

    InventoryLayout* result = instance->createInventoryLayout();
    return pushObject<InventoryLayout>(L, result, InventoryLayoutBinding::getMetatableName());
}

int ResearchBuildingBinding::_NV_createInventoryLayout(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");

    InventoryLayout* result = instance->_NV_createInventoryLayout();
    return pushObject<InventoryLayout>(L, result, InventoryLayoutBinding::getMetatableName());
}

int ResearchBuildingBinding::operate(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");
    Character* stats = checkObject<Character>(L, 2, CharacterBinding::getMetatableName());
    float amount = (float)luaL_checknumber(L, 3);
    instance->operate(stats, amount);
    return 0;
}

int ResearchBuildingBinding::_NV_operate(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");
    Character* stats = checkObject<Character>(L, 2, CharacterBinding::getMetatableName());
    float amount = (float)luaL_checknumber(L, 3);
    instance->_NV_operate(stats, amount);
    return 0;
}

int ResearchBuildingBinding::getGUIData(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");
    DatapanelGUI* datapanel = checkObject<DatapanelGUI>(L, 2, DatapanelGUIBinding::getMetatableName());
    int category = (int)luaL_checkinteger(L, 3);
    instance->getGUIData(datapanel, category);
    return 0;
}

int ResearchBuildingBinding::_NV_getGUIData(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");
    DatapanelGUI* datapanel = checkObject<DatapanelGUI>(L, 2, DatapanelGUIBinding::getMetatableName());
    int category = (int)luaL_checkinteger(L, 3);
    instance->_NV_getGUIData(datapanel, category);
    return 0;
}

int ResearchBuildingBinding::showResearchWindow(lua_State* L)
{
    ResearchBuilding* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResearchBuilding is nil");
    MyGUI::Widget* widget = WidgetBinding::getInstance(L, 2);
    if (!widget) return luaL_error(L, "Argument 2 to showResearchWindow must be a Widget");
    instance->showResearchWindow(widget);
    return 0;
}

int ResearchBuildingBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int ResearchBuildingBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.ResearchBuilding object");
    return 1;
}

void ResearchBuildingBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ResearchBuildingBinding::gc },
        { "__tostring", ResearchBuildingBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "dontNeedWorkRightNow", ResearchBuildingBinding::dontNeedWorkRightNow },
        { "_NV_dontNeedWorkRightNow", ResearchBuildingBinding::_NV_dontNeedWorkRightNow },
        { "getDefaultTask", ResearchBuildingBinding::getDefaultTask },
        { "_NV_getDefaultTask", ResearchBuildingBinding::_NV_getDefaultTask },
        { "update", ResearchBuildingBinding::update },
        { "_NV_update", ResearchBuildingBinding::_NV_update },
        { "notifyConstructionComplete", ResearchBuildingBinding::notifyConstructionComplete },
        { "_NV_notifyConstructionComplete", ResearchBuildingBinding::_NV_notifyConstructionComplete },
        { "getTechLevel", ResearchBuildingBinding::getTechLevel },
        { "_NV_getTechLevel", ResearchBuildingBinding::_NV_getTechLevel },
        { "createInventoryLayout", ResearchBuildingBinding::createInventoryLayout },
        { "_NV_createInventoryLayout", ResearchBuildingBinding::_NV_createInventoryLayout },
        { "operate", ResearchBuildingBinding::operate },
        { "_NV_operate", ResearchBuildingBinding::_NV_operate },
        { "getGUIData", ResearchBuildingBinding::getGUIData },
        { "_NV_getGUIData", ResearchBuildingBinding::_NV_getGUIData },
        { "showResearchWindow", ResearchBuildingBinding::showResearchWindow },
        { 0, 0 }
    };

    registerClass(
        L, 
        ResearchBuildingBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ResearchBuildingBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    // Wire up inheritance to UseableStuff
    // Inheritance wired in RegisterBindings.cpp::registerInheritance()
    // setMetatableParent(L, ResearchBuildingBinding::getMetatableName(), UseableStuffBinding::getMetatableName());

    lua_pop(L, 1); // Pop the metatable off the stack
}

} // namespace KenshiLua