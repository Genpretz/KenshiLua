#include "pch.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "kenshi\gui\LevelEditor.h"
#include "LevelEditorBinding.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Kenshi/Building/BuildingBinding.h"
#include "Bindings/Kenshi/Gui/DataPanelLineBinding.h"
#include "Bindings/Kenshi/Gui/DatapanelGUIBinding.h"
#include "Bindings/Kenshi/Gui/FogEditorBinding.h"
#include "Bindings/Kenshi/Gui/InteriorModeButtonWindowBinding.h"
#include "Bindings/Kenshi/Gui/TownListWindowBinding.h"
#include "Bindings/Kenshi/Gui/FactionListWindowBinding.h"
#include "Bindings/Kenshi/Gui/SquadListWindowBinding.h"
#include "Bindings/Kenshi/Gui/NpcListWindowBinding.h"
#include "Bindings/Kenshi/Gui/ItemListWindowBinding.h"
#include "Bindings/Kenshi/Util/HandBinding.h"
#include "Bindings/Kenshi/GameDataBinding.h"
#include "Bindings/Kenshi/RootObjectBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/WindowBinding.h"
#include "Bindings/MyGUI/ComboBoxBinding.h"
#include "Bindings/Ogre/ManualObjectBinding.h"
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/RayBinding.h"
#include "Bindings/Ogre/SceneNodeBinding.h"
#include "Compatibility/OgreLightuserdataCompat.h"

namespace KenshiLua
{

static LevelEditor* getInstance(lua_State* L, int idx)
{
    return checkObject<LevelEditor>(L, idx, LevelEditorBinding::getMetatableName());
}

// Static methods are registered on the metatable and on the LevelEditor class table, so the first
// argument is a LevelEditor receiver only when called through an instance.
static int staticArgumentBase(lua_State* L)
{
    return testObject<LevelEditor>(L, 1, LevelEditorBinding::getMetatableName()) ? 2 : 1;
}

// --- Getters for LevelEditor ---
static int LevelEditor_get_levelEditModeOn(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    lua_pushboolean(L, instance->levelEditModeOn ? 1 : 0);
    return 1;
}

static int LevelEditor_get_panel(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    lua_pushlightuserdata(L, (void*)instance->panel);
    return 1;
}

static int LevelEditor_get_interiorModeWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    return pushObject<InteriorModeButtonWindow>(L, instance->interiorModeWindow, InteriorModeButtonWindowBinding::getMetatableName());
}

static int LevelEditor_get_selectedLocked(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    lua_pushinteger(L, instance->selectedLocked);
    return 1;
}

static int LevelEditor_get_selectedObject(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    return HandBinding::push(L, instance->selectedObject);
}

static int LevelEditor_get_selectedFeature(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    lua_pushlightuserdata(L, (void*)instance->selectedFeature);
    return 1;
}

static int LevelEditor_get_seedMode(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    lua_pushinteger(L, instance->seedMode);
    return 1;
}

static int LevelEditor_get_roadMode(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    lua_pushinteger(L, instance->roadMode);
    return 1;
}

static int LevelEditor_get_roadIndex(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    lua_pushinteger(L, instance->roadIndex);
    return 1;
}

static int LevelEditor_get_roadMarker(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    if (!instance->roadMarker) { lua_pushnil(L); return 1; }
    pushObject<Ogre::SceneNode>(L, instance->roadMarker, SceneNodeBinding::getMetatableName());
    return 1;
}

static int LevelEditor_get_roadMakerMO(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    if (!instance->roadMakerMO) { lua_pushnil(L); return 1; }
    pushObject<Ogre::ManualObject>(L, instance->roadMakerMO, ManualObjectBinding::getMetatableName());
    return 1;
}

static int LevelEditor_get_foliageEraser(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    lua_pushlightuserdata(L, (void*)instance->foliageEraser);
    return 1;
}

static int LevelEditor_get_fogEditor(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    return pushObject<FogEditor>(L, instance->fogEditor, FogEditorBinding::getMetatableName());
}

static int LevelEditor_get_townListWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    return pushObject<LevelEditor::TownListWindow>(L, instance->townListWindow, TownListWindowBinding::getMetatableName());
}

static int LevelEditor_get_factionListWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    return pushObject<LevelEditor::FactionListWindow>(L, instance->factionListWindow, FactionListWindowBinding::getMetatableName());
}

static int LevelEditor_get_squadListWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    return pushObject<LevelEditor::SquadListWindow>(L, instance->squadListWindow, SquadListWindowBinding::getMetatableName());
}

static int LevelEditor_get_npcListWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    return pushObject<LevelEditor::NpcListWindow>(L, instance->npcListWindow, NpcListWindowBinding::getMetatableName());
}

static int LevelEditor_get_featureListWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    return pushObject<LevelEditor::NpcListWindow>(L, instance->featureListWindow, NpcListWindowBinding::getMetatableName());
}

static int LevelEditor_get_itemListWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    return pushObject<LevelEditor::ItemListWindow>(L, instance->itemListWindow, ItemListWindowBinding::getMetatableName());
}

static int LevelEditor_get_navmeshWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    return pushObject<DatapanelGUI>(L, instance->navmeshWindow, DatapanelGUIBinding::getMetatableName());
}

static int LevelEditor_get_editMapTitleWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    return MyGUIBindings::pushWidget(L, instance->editMapTitleWindow);
}

static int LevelEditor_get_factionTxt(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    return MyGUIBindings::pushWidget(L, instance->factionTxt);
}

static int LevelEditor_get_altitudeTxt(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    return MyGUIBindings::pushWidget(L, instance->altitudeTxt);
}

static int LevelEditor_get_activeModTxt(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    return MyGUIBindings::pushWidget(L, instance->activeModTxt);
}

// --- Setters for LevelEditor ---
static int LevelEditor_set_levelEditModeOn(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->levelEditModeOn = lua_toboolean(L, 2) != 0;
    return 0;
}

static int LevelEditor_set_roadMarker(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->roadMarker = readOgreObjectCompat<Ogre::SceneNode>(L, 2, SceneNodeBinding::getMetatableName(), "LevelEditor.roadMarker");
    return 0;
}

static int LevelEditor_set_roadMakerMO(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->roadMakerMO = readOgreObjectCompat<Ogre::ManualObject>(L, 2, ManualObjectBinding::getMetatableName(), "LevelEditor.roadMakerMO");
    return 0;
}

static int LevelEditor_set_selectedLocked(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->selectedLocked = (int)luaL_checkinteger(L, 2);
    return 0;
}

static int LevelEditor_set_selectedObject(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->selectedObject = *checkObject<hand>(L, 2, HandBinding::getMetatableName());
    return 0;
}

static int LevelEditor_set_seedMode(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->seedMode = (int)luaL_checkinteger(L, 2);
    return 0;
}

static int LevelEditor_set_roadMode(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->roadMode = (int)luaL_checkinteger(L, 2);
    return 0;
}

static int LevelEditor_set_roadIndex(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->roadIndex = (int)luaL_checkinteger(L, 2);
    return 0;
}

static int LevelEditor_set_fogEditor(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->fogEditor = lua_isnoneornil(L, 2) ? nullptr : checkObject<FogEditor>(L, 2, FogEditorBinding::getMetatableName());
    return 0;
}

static int LevelEditor_set_navmeshWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->navmeshWindow = lua_isnoneornil(L, 2) ? nullptr : checkObject<DatapanelGUI>(L, 2, DatapanelGUIBinding::getMetatableName());
    return 0;
}

static int LevelEditor_set_interiorModeWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->interiorModeWindow = lua_isnoneornil(L, 2) ? nullptr : checkObject<InteriorModeButtonWindow>(L, 2, InteriorModeButtonWindowBinding::getMetatableName());
    return 0;
}

static int LevelEditor_set_townListWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->townListWindow = lua_isnoneornil(L, 2) ? nullptr : checkObject<LevelEditor::TownListWindow>(L, 2, TownListWindowBinding::getMetatableName());
    return 0;
}

static int LevelEditor_set_factionListWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->factionListWindow = lua_isnoneornil(L, 2) ? nullptr : checkObject<LevelEditor::FactionListWindow>(L, 2, FactionListWindowBinding::getMetatableName());
    return 0;
}

static int LevelEditor_set_squadListWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->squadListWindow = lua_isnoneornil(L, 2) ? nullptr : checkObject<LevelEditor::SquadListWindow>(L, 2, SquadListWindowBinding::getMetatableName());
    return 0;
}

static int LevelEditor_set_npcListWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->npcListWindow = lua_isnoneornil(L, 2) ? nullptr : checkObject<LevelEditor::NpcListWindow>(L, 2, NpcListWindowBinding::getMetatableName());
    return 0;
}

static int LevelEditor_set_featureListWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->featureListWindow = lua_isnoneornil(L, 2) ? nullptr : checkObject<LevelEditor::NpcListWindow>(L, 2, NpcListWindowBinding::getMetatableName());
    return 0;
}

static int LevelEditor_set_itemListWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");
    instance->itemListWindow = lua_isnoneornil(L, 2) ? nullptr : checkObject<LevelEditor::ItemListWindow>(L, 2, ItemListWindowBinding::getMetatableName());
    return 0;
}

int LevelEditorBinding::close(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    instance->close();
    return 0;
}

int LevelEditorBinding::update(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    instance->update();
    return 0;
}

int LevelEditorBinding::updateGizmo(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    bool result = instance->updateGizmo();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int LevelEditorBinding::levelEditMode(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    bool on = lua_toboolean(L, 2) != 0;
    instance->levelEditMode(on);
    return 0;
}

int LevelEditorBinding::isInteriorEditMode(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    bool result = instance->isInteriorEditMode();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int LevelEditorBinding::getActiveModIndex(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    int result = instance->getActiveModIndex();
    lua_pushinteger(L, result);
    return 1;
}

int LevelEditorBinding::getActiveMod(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    std::string result = instance->getActiveMod();
    lua_pushstring(L, result.c_str());
    return 1;
}

int LevelEditorBinding::isBaseActive(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    bool result = instance->isBaseActive();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int LevelEditorBinding::setEditSquad(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    GameData* squad = checkObject<GameData>(L, 2, GameDataBinding::getMetatableName());
    instance->setEditSquad(squad);
    return 0;
}

int LevelEditorBinding::repath(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    DataPanelLine* _a1 = checkObject<DataPanelLine>(L, 2, DataPanelLineBinding::getMetatableName());
    instance->repath(_a1);
    return 0;
}

int LevelEditorBinding::toggleSeedMode(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    DataPanelLine* line = checkObject<DataPanelLine>(L, 2, DataPanelLineBinding::getMetatableName());
    instance->toggleSeedMode(line);
    return 0;
}

int LevelEditorBinding::clearSeedPoints(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    DataPanelLine* _a1 = checkObject<DataPanelLine>(L, 2, DataPanelLineBinding::getMetatableName());
    instance->clearSeedPoints(_a1);
    return 0;
}

int LevelEditorBinding::setSeedMode(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    int mode = (int)luaL_checkinteger(L, 2);
    instance->setSeedMode(mode);
    return 0;
}

int LevelEditorBinding::toggleRoadEditor(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    DatapanelGUI* _a1 = checkObject<DatapanelGUI>(L, 2, DatapanelGUIBinding::getMetatableName());
    int tab = (int)luaL_checkinteger(L, 3);
    instance->toggleRoadEditor(_a1, tab);
    return 0;
}

int LevelEditorBinding::toggleFoliageRemoval(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    DataPanelLine* line = checkObject<DataPanelLine>(L, 2, DataPanelLineBinding::getMetatableName());
    instance->toggleFoliageRemoval(line);
    return 0;
}

int LevelEditorBinding::clearChanges(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    RootObject* object = checkObject<RootObject>(L, 2, RootObjectBinding::getMetatableName());
    bool result = instance->clearChanges(object);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int LevelEditorBinding::deleteDuplicateBuildings(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    int result = instance->deleteDuplicateBuildings();
    lua_pushinteger(L, result);
    return 1;
}

int LevelEditorBinding::fixMountedBuildings(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    int result = instance->fixMountedBuildings();
    lua_pushinteger(L, result);
    return 1;
}

int LevelEditorBinding::deleteAll(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    GameData* data = checkObject<GameData>(L, 2, GameDataBinding::getMetatableName());
    bool confirmed = lua_toboolean(L, 3) != 0;
    int result = instance->deleteAll(data, confirmed);
    lua_pushinteger(L, result);
    return 1;
}

int LevelEditorBinding::adjustAltitudeSpeed(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    float s = (float)luaL_checknumber(L, 2);
    instance->adjustAltitudeSpeed(s);
    return 0;
}

int LevelEditorBinding::fixInvalidInteriorFurnitureStates(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    int result = instance->fixInvalidInteriorFurnitureStates();
    lua_pushinteger(L, result);
    return 1;
}

int LevelEditorBinding::fixBuildingFloorState(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    Building* b = checkObject<Building>(L, 2, BuildingBinding::getMetatableName());
    Building* parent = checkObject<Building>(L, 3, BuildingBinding::getMetatableName());
    bool result = instance->fixBuildingFloorState(b, parent);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int LevelEditorBinding::setSelectedObject(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    RootObject* obj = checkObject<RootObject>(L, 2, RootObjectBinding::getMetatableName());
    instance->setSelectedObject(obj);
    return 0;
}

int LevelEditorBinding::updateRoadEditor(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    instance->updateRoadEditor();
    return 0;
}

int LevelEditorBinding::setRoadWidth(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    DataPanelLine* l = checkObject<DataPanelLine>(L, 2, DataPanelLineBinding::getMetatableName());
    instance->setRoadWidth(l);
    return 0;
}

int LevelEditorBinding::setRoadHidden(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    DataPanelLine* l = checkObject<DataPanelLine>(L, 2, DataPanelLineBinding::getMetatableName());
    instance->setRoadHidden(l);
    return 0;
}

int LevelEditorBinding::drawRoads(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    DataPanelLine* _a1 = checkObject<DataPanelLine>(L, 2, DataPanelLineBinding::getMetatableName());
    instance->drawRoads(_a1);
    return 0;
}

int LevelEditorBinding::eraseRoads(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    DataPanelLine* _a1 = checkObject<DataPanelLine>(L, 2, DataPanelLineBinding::getMetatableName());
    instance->eraseRoads(_a1);
    return 0;
}

int LevelEditorBinding::drawAllRoads(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    DataPanelLine* _a1 = checkObject<DataPanelLine>(L, 2, DataPanelLineBinding::getMetatableName());
    instance->drawAllRoads(_a1);
    return 0;
}

int LevelEditorBinding::projectRoads(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    DataPanelLine* _a1 = checkObject<DataPanelLine>(L, 2, DataPanelLineBinding::getMetatableName());
    instance->projectRoads(_a1);
    return 0;
}

int LevelEditorBinding::validateRoads(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    DataPanelLine* _a1 = checkObject<DataPanelLine>(L, 2, DataPanelLineBinding::getMetatableName());
    instance->validateRoads(_a1);
    return 0;
}

int LevelEditorBinding::createRoadMarker(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    instance->createRoadMarker();
    return 0;
}

int LevelEditorBinding::destroyRoadMaker(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    instance->destroyRoadMaker();
    return 0;
}

int LevelEditorBinding::updateFoliageRemoval(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    instance->updateFoliageRemoval();
    return 0;
}

int LevelEditorBinding::updateSeedEditor(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    instance->updateSeedEditor();
    return 0;
}

int LevelEditorBinding::deleteObject(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    hand* h = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!h) return luaL_error(L, "Argument 2 to deleteObject must be hand");
    instance->deleteObject(*h);
    return 0;
}

int LevelEditorBinding::saveMod(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::Widget* sender = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->saveMod(sender);
    return 0;
}

int LevelEditorBinding::regenerate(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::Widget* sender = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->regenerate(sender);
    return 0;
}

int LevelEditorBinding::closeNavmeshWindow(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::Window* a1 = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Window>(L, 2, WindowBinding::getMetatableName());
    std::string a2 = luaL_checkstring(L, 3);
    instance->closeNavmeshWindow(a1, a2);
    return 0;
}

int LevelEditorBinding::fixBuildings(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::Widget* a1 = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->fixBuildings(a1);
    return 0;
}

int LevelEditorBinding::factionButton(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::Widget* sender = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->factionButton(sender);
    return 0;
}

int LevelEditorBinding::npcButton(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::Widget* sender = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->npcButton(sender);
    return 0;
}

int LevelEditorBinding::townButton(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::Widget* sender = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->townButton(sender);
    return 0;
}

int LevelEditorBinding::squadButton(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::Widget* sender = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->squadButton(sender);
    return 0;
}

int LevelEditorBinding::featureButton(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::Widget* sender = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->featureButton(sender);
    return 0;
}

int LevelEditorBinding::fogButton(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::Widget* sender = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->fogButton(sender);
    return 0;
}

int LevelEditorBinding::itemsButton(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::Widget* sender = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->itemsButton(sender);
    return 0;
}

int LevelEditorBinding::buildingsButton(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::Widget* sender = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->buildingsButton(sender);
    return 0;
}

int LevelEditorBinding::navmeshButton(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::Widget* a1 = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->navmeshButton(a1);
    return 0;
}

int LevelEditorBinding::exitLevelEditMode(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::Widget* sender = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    instance->exitLevelEditMode(sender);
    return 0;
}

int LevelEditorBinding::activeModChanged(lua_State* L)
{
    LevelEditor* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "LevelEditor is nil");

    MyGUI::ComboBox* sender = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::ComboBox>(L, 2, ComboBoxBinding::getMetatableName());
    unsigned __int64 a2 = static_cast<unsigned __int64>(luaL_checkinteger(L, 3));
    instance->activeModChanged(sender, a2);
    return 0;
}

// The ray is in world coordinates: the game subtracts the scene's relative origin from it. A nil
// object is a miss ({false, 0}), as it is in C++; only an Entity or InstancedEntity can be hit.
// The std::pair<bool, float> result is a value with first and second fields, as Ogre's pair results are.
int LevelEditorBinding::hitOgreMesh(lua_State* L)
{
    int idx = staticArgumentBase(L);
    Ogre::Ray* ray = readOgreValueCompat<Ogre::Ray>(L, idx, RayBinding::getMetatableName(), "LevelEditor.hitOgreMesh");
    float max = (float)luaL_checknumber(L, idx + 1);
    Ogre::MovableObject* e = readOgreObjectCompat<Ogre::MovableObject>(L, idx + 2, MovableObjectBinding::getMetatableName(), "LevelEditor.hitOgreMesh");
    std::pair<bool, float> result = LevelEditor::hitOgreMesh(*ray, max, e);
    lua_createtable(L, 0, 2);
    lua_pushboolean(L, result.first ? 1 : 0);
    lua_setfield(L, -2, "first");
    lua_pushnumber(L, (lua_Number)result.second);
    lua_setfield(L, -2, "second");
    return 1;
}

// The game reads the building's entity lists without a null check, so the building is required.
int LevelEditorBinding::hitBuildingMesh(lua_State* L)
{
    int idx = staticArgumentBase(L);
    Ogre::Ray* ray = readOgreValueCompat<Ogre::Ray>(L, idx, RayBinding::getMetatableName(), "LevelEditor.hitBuildingMesh");
    float max = (float)luaL_checknumber(L, idx + 1);
    Building* b = checkObject<Building>(L, idx + 2, BuildingBinding::getMetatableName());
    std::pair<bool, float> result = LevelEditor::hitBuildingMesh(*ray, max, b);
    lua_createtable(L, 0, 2);
    lua_pushboolean(L, result.first ? 1 : 0);
    lua_setfield(L, -2, "first");
    lua_pushnumber(L, (lua_Number)result.second);
    lua_setfield(L, -2, "second");
    return 1;
}

/*
Skipped methods needing manual binding:
  line 34: RootObject* hitFurnitureOrItemGroup(...) - editor only: it searches the building open in the interior editor and reads interiorModeWindow->currentBuilding without a null check; the LevelEditor constructor leaves interiorModeWindow null until the editor UI is built, so a call before then crashes
  line 204: bool paintRoads(...) - unsupported arg type
  line 205: bool paintFoliageEraser(...) - unsupported arg type
  line 206: void selectRoad(...) - unsupported arg type
*/

/*
LIGHTUSERDATA DEPENDENCIES:
  - LevelEditor_get_panel: LevelEditorPanel* (unbound pointer)
  - LevelEditor_get_selectedFeature: MapFeature* (unbound pointer)
  - LevelEditor_get_foliageEraser: FoliageEraser* (unbound pointer)
  - LevelEditor_get_editMapTitleWindow: MyGUI::Window* (unbound pointer)
  - LevelEditor_get_factionTxt: MyGUI::TextBox* (unbound pointer)
  - LevelEditor_get_altitudeTxt: MyGUI::TextBox* (unbound pointer)
  - LevelEditor_get_activeModTxt: MyGUI::ComboBox* (unbound pointer)
*/

/*
Skipped properties needing manual binding:
  line 71: selectedRoads (lektor<Road*>) - unsupported type
*/

int LevelEditorBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int LevelEditorBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.LevelEditor object");
    return 1;
}

void LevelEditorBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       LevelEditorBinding::gc },
        { "__tostring", LevelEditorBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "close", LevelEditorBinding::close },
        { "update", LevelEditorBinding::update },
        { "updateGizmo", LevelEditorBinding::updateGizmo },
        { "levelEditMode", LevelEditorBinding::levelEditMode },
        { "isInteriorEditMode", LevelEditorBinding::isInteriorEditMode },
        { "getActiveModIndex", LevelEditorBinding::getActiveModIndex },
        { "getActiveMod", LevelEditorBinding::getActiveMod },
        { "isBaseActive", LevelEditorBinding::isBaseActive },
        { "setEditSquad", LevelEditorBinding::setEditSquad },
        { "repath", LevelEditorBinding::repath },
        { "toggleSeedMode", LevelEditorBinding::toggleSeedMode },
        { "clearSeedPoints", LevelEditorBinding::clearSeedPoints },
        { "setSeedMode", LevelEditorBinding::setSeedMode },
        { "toggleRoadEditor", LevelEditorBinding::toggleRoadEditor },
        { "toggleFoliageRemoval", LevelEditorBinding::toggleFoliageRemoval },
        { "clearChanges", LevelEditorBinding::clearChanges },
        { "deleteDuplicateBuildings", LevelEditorBinding::deleteDuplicateBuildings },
        { "fixMountedBuildings", LevelEditorBinding::fixMountedBuildings },
        { "deleteAll", LevelEditorBinding::deleteAll },
        { "adjustAltitudeSpeed", LevelEditorBinding::adjustAltitudeSpeed },
        { "fixInvalidInteriorFurnitureStates", LevelEditorBinding::fixInvalidInteriorFurnitureStates },
        { "fixBuildingFloorState", LevelEditorBinding::fixBuildingFloorState },
        { "setSelectedObject", LevelEditorBinding::setSelectedObject },
        { "updateRoadEditor", LevelEditorBinding::updateRoadEditor },
        { "setRoadWidth", LevelEditorBinding::setRoadWidth },
        { "setRoadHidden", LevelEditorBinding::setRoadHidden },
        { "drawRoads", LevelEditorBinding::drawRoads },
        { "eraseRoads", LevelEditorBinding::eraseRoads },
        { "drawAllRoads", LevelEditorBinding::drawAllRoads },
        { "projectRoads", LevelEditorBinding::projectRoads },
        { "validateRoads", LevelEditorBinding::validateRoads },
        { "createRoadMarker", LevelEditorBinding::createRoadMarker },
        { "destroyRoadMaker", LevelEditorBinding::destroyRoadMaker },
        { "updateFoliageRemoval", LevelEditorBinding::updateFoliageRemoval },
        { "updateSeedEditor", LevelEditorBinding::updateSeedEditor },
        { "deleteObject", LevelEditorBinding::deleteObject },
        { "saveMod", LevelEditorBinding::saveMod },
        { "regenerate", LevelEditorBinding::regenerate },
        { "closeNavmeshWindow", LevelEditorBinding::closeNavmeshWindow },
        { "fixBuildings", LevelEditorBinding::fixBuildings },
        { "factionButton", LevelEditorBinding::factionButton },
        { "npcButton", LevelEditorBinding::npcButton },
        { "townButton", LevelEditorBinding::townButton },
        { "squadButton", LevelEditorBinding::squadButton },
        { "featureButton", LevelEditorBinding::featureButton },
        { "fogButton", LevelEditorBinding::fogButton },
        { "itemsButton", LevelEditorBinding::itemsButton },
        { "buildingsButton", LevelEditorBinding::buildingsButton },
        { "navmeshButton", LevelEditorBinding::navmeshButton },
        { "exitLevelEditMode", LevelEditorBinding::exitLevelEditMode },
        { "activeModChanged", LevelEditorBinding::activeModChanged },
        { "hitOgreMesh", LevelEditorBinding::hitOgreMesh },
        { "hitBuildingMesh", LevelEditorBinding::hitBuildingMesh },
        { 0, 0 }
    };

    registerClass(
        L, 
        LevelEditorBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, LevelEditorBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "levelEditModeOn", LevelEditor_get_levelEditModeOn);
    registerGetter(L, "panel", LevelEditor_get_panel);
    registerGetter(L, "interiorModeWindow", LevelEditor_get_interiorModeWindow);
    registerGetter(L, "selectedLocked", LevelEditor_get_selectedLocked);
    registerGetter(L, "selectedObject", LevelEditor_get_selectedObject);
    registerGetter(L, "selectedFeature", LevelEditor_get_selectedFeature);
    registerGetter(L, "seedMode", LevelEditor_get_seedMode);
    registerGetter(L, "roadMode", LevelEditor_get_roadMode);
    registerGetter(L, "roadIndex", LevelEditor_get_roadIndex);
    registerGetter(L, "roadMarker", LevelEditor_get_roadMarker);
    registerGetter(L, "roadMakerMO", LevelEditor_get_roadMakerMO);
    registerGetter(L, "foliageEraser", LevelEditor_get_foliageEraser);
    registerGetter(L, "fogEditor", LevelEditor_get_fogEditor);
    registerGetter(L, "townListWindow", LevelEditor_get_townListWindow);
    registerGetter(L, "factionListWindow", LevelEditor_get_factionListWindow);
    registerGetter(L, "squadListWindow", LevelEditor_get_squadListWindow);
    registerGetter(L, "npcListWindow", LevelEditor_get_npcListWindow);
    registerGetter(L, "featureListWindow", LevelEditor_get_featureListWindow);
    registerGetter(L, "itemListWindow", LevelEditor_get_itemListWindow);
    registerGetter(L, "navmeshWindow", LevelEditor_get_navmeshWindow);
    registerGetter(L, "editMapTitleWindow", LevelEditor_get_editMapTitleWindow);
    registerGetter(L, "factionTxt", LevelEditor_get_factionTxt);
    registerGetter(L, "altitudeTxt", LevelEditor_get_altitudeTxt);
    registerGetter(L, "activeModTxt", LevelEditor_get_activeModTxt);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "levelEditModeOn", LevelEditor_set_levelEditModeOn);
    registerSetter(L, "roadMarker", LevelEditor_set_roadMarker);
    registerSetter(L, "roadMakerMO", LevelEditor_set_roadMakerMO);
    registerSetter(L, "interiorModeWindow", LevelEditor_set_interiorModeWindow);
    registerSetter(L, "selectedLocked", LevelEditor_set_selectedLocked);
    registerSetter(L, "selectedObject", LevelEditor_set_selectedObject);
    registerSetter(L, "seedMode", LevelEditor_set_seedMode);
    registerSetter(L, "roadMode", LevelEditor_set_roadMode);
    registerSetter(L, "roadIndex", LevelEditor_set_roadIndex);
    registerSetter(L, "fogEditor", LevelEditor_set_fogEditor);
    registerSetter(L, "townListWindow", LevelEditor_set_townListWindow);
    registerSetter(L, "factionListWindow", LevelEditor_set_factionListWindow);
    registerSetter(L, "squadListWindow", LevelEditor_set_squadListWindow);
    registerSetter(L, "npcListWindow", LevelEditor_set_npcListWindow);
    registerSetter(L, "featureListWindow", LevelEditor_set_featureListWindow);
    registerSetter(L, "itemListWindow", LevelEditor_set_itemListWindow);
    registerSetter(L, "navmeshWindow", LevelEditor_set_navmeshWindow);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    lua_pop(L, 1); // Pop the metatable off the stack

    pushGlobalTable(L, "LevelEditor");
    registerStaticMethod(L, "hitOgreMesh", LevelEditorBinding::hitOgreMesh);
    registerStaticMethod(L, "hitBuildingMesh", LevelEditorBinding::hitBuildingMesh);
    lua_setglobal(L, "LevelEditor");
}

} // namespace KenshiLua