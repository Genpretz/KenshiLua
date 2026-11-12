#include "pch.h"
#include "kenshi\gui\ForgottenGUI.h"
#include "ForgottenGUIBinding.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Kenshi/Gui/CharacterEditWindowBinding.h"
#include "Bindings/Kenshi/Gui/DatapanelGUIBinding.h"
#include "Bindings/Kenshi/Gui/DialogueWindowBinding.h"
#include "Bindings/Kenshi/Gui/FloatingProgressBarBinding.h"
#include "Bindings/Kenshi/Gui/GUIWindowBinding.h"
#include "Bindings/Kenshi/InventoryBinding.h"
#include "Bindings/Kenshi/Gui/InventoryGUIBinding.h"
#include "Bindings/Kenshi/Gui/InventoryLayoutBinding.h"
#include "Bindings/Kenshi/Gui/MainBarGUIBinding.h"
#include "Bindings/Kenshi/RootObjectBinding.h"
#include "Bindings/Kenshi/Gui/ToolTipBinding.h"
#include "Bindings/Kenshi/TownBinding.h"
#include "Bindings/Kenshi/Gui/TutorialGUIBinding.h"
#include "Bindings/Kenshi/Gui/TutorialpediaGUIBinding.h"
#include "Bindings/Kenshi/Gui/ScreenLabelBinding.h"
#include "Bindings/Kenshi/Gui/ScreenLabelInterfaceBinding.h"
#include "Bindings/Kenshi/Util/HandBinding.h"
#include "Bindings/Kenshi/Util/LektorBinding.h"
#include "Lua/Containers/ArraysTypes.h"
#include "Bindings/Kenshi/Util/OgreUnorderedBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/WindowBinding.h"
#include "Bindings/MyGUI/GuiBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Bindings/Ogre/RenderWindowBinding.h"
#include "Bindings/Ogre/RootBinding.h"
#include "Compatibility/OgreLightuserdataCompat.h"

namespace KenshiLua
{

typedef OgreUnorderedMapBinding<hand, InventoryGUI*> ForgottenInventoryWindowsOpenMapBinding;
typedef OgreUnorderedSetBinding<hand> ForgottenInventoryWindowsPermanentSetBinding;

static ForgottenGUI* getInstance(lua_State* L, int idx)
{
    return checkObject<ForgottenGUI>(L, idx, ForgottenGUIBinding::getMetatableName());
}

// --- Getters for ForgottenGUI ---
static int ForgottenGUI_get_hasMouse(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    lua_pushboolean(L, instance->hasMouse ? 1 : 0);
    return 1;
}

static int ForgottenGUI_get_mainbar(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return pushObject<MainBarGUI>(L, instance->mainbar, MainBarGUIBinding::getMetatableName());
}

static int ForgottenGUI_get_tooltip(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return pushObject<ToolTip>(L, instance->tooltip, ToolTipBinding::getMetatableName());
}

static int ForgottenGUI_get_dialogue(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return pushObject<DialogueWindow>(L, instance->dialogue, DialogueWindowBinding::getMetatableName());
}

static int ForgottenGUI_get_tutorial(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return pushObject<TutorialGUI>(L, instance->tutorial, TutorialGUIBinding::getMetatableName());
}

static int ForgottenGUI_get_tutorialpedia(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return pushObject<TutorialpediaGUI>(L, instance->tutorialpedia, TutorialpediaGUIBinding::getMetatableName());
}

static int ForgottenGUI_get_currentCursor(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    lua_pushinteger(L, (lua_Integer)instance->currentCursor);
    return 1;
}

static int ForgottenGUI_get_Scale(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    pushVector2(L, instance->Scale);
    return 1;
}

static int ForgottenGUI_get_manager(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return pushObject<MyGUI::Gui>(L, instance->manager, GuiBinding::getMetatableName());
}

static int ForgottenGUI_get_guiPlatform(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    lua_pushlightuserdata(L, (void*)instance->guiPlatform);
    return 1;
}

static int ForgottenGUI_get__closeTradeWindowMsg(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    lua_pushboolean(L, instance->_closeTradeWindowMsg ? 1 : 0);
    return 1;
}

static int ForgottenGUI_get__showTradeWindowMsg(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    lua_pushinteger(L, (lua_Integer)instance->_showTradeWindowMsg);
    return 1;
}

static int ForgottenGUI_get_tradeA(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return HandBinding::push(L, instance->tradeA);
}

static int ForgottenGUI_get_tradeB(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return HandBinding::push(L, instance->tradeB);
}

static int ForgottenGUI_get_inventoryWindowBuilding(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return HandBinding::push(L, instance->inventoryWindowBuilding);
}

static int ForgottenGUI_get_inventoryWindowCharacter(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return HandBinding::push(L, instance->inventoryWindowCharacter);
}

static int ForgottenGUI_get_inventoryWindowTrader(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return HandBinding::push(L, instance->inventoryWindowTrader);
}

static int ForgottenGUI_get_inventoryWindowNPC(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return HandBinding::push(L, instance->inventoryWindowNPC);
}

static int ForgottenGUI_get_characterEditor(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return pushObject<CharacterEditWindow>(L, instance->characterEditor, CharacterEditWindowBinding::getMetatableName());
}

static int ForgottenGUI_get_guiScreenLabelsMutex(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    lua_pushlightuserdata(L, (void*)&instance->guiScreenLabelsMutex);
    return 1;
}

static int ForgottenGUI_get_selectedObject(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return HandBinding::push(L, instance->selectedObject);
}

static int ForgottenGUI_get_selectedPlayerCharacter(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return HandBinding::push(L, instance->selectedPlayerCharacter);
}

static int ForgottenGUI_get_cursorPanel(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return pushObject<DatapanelGUI>(L, instance->cursorPanel, DatapanelGUIBinding::getMetatableName());
}

static int ForgottenGUI_get_cursorAction(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    lua_pushboolean(L, instance->cursorAction ? 1 : 0);
    return 1;
}

static int ForgottenGUI_get_cursorActionPlayer(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return HandBinding::push(L, instance->cursorActionPlayer);
}

static int ForgottenGUI_get_cursorActionTarget(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return HandBinding::push(L, instance->cursorActionTarget);
}

static int ForgottenGUI_get_visible(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    lua_pushboolean(L, instance->visible ? 1 : 0);
    return 1;
}

static int ForgottenGUI_get_created(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    lua_pushboolean(L, instance->created ? 1 : 0);
    return 1;
}

static int ForgottenGUI_get_inventoryWindowsOpen(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return pushObject<ForgottenInventoryWindowsOpenMapBinding::MapType>(L, &instance->inventoryWindowsOpen, ForgottenInventoryWindowsOpenMapBinding::getMetatableName());
}

static int ForgottenGUI_get_inventoryWindowsPermanent(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return pushObject<ForgottenInventoryWindowsPermanentSetBinding::SetType>(L, &instance->inventoryWindowsPermanent, ForgottenInventoryWindowsPermanentSetBinding::getMetatableName());
}

static int ForgottenGUI_get_guiWindows(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return pushObject<lektor<GUIWindow*>>(L, &instance->guiWindows, LektorPtrBinding<GUIWindow*>::metaName);
}

static int ForgottenGUI_get_guiDatapanels(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return pushObject<lektor<DatapanelGUI*>>(L, &instance->guiDatapanels, LektorPtrBinding<DatapanelGUI*>::metaName);
}

static int ForgottenGUI_get_guiScreenLabels(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    return pushObject<lektor<ScreenLabelInterface*>>(L, &instance->guiScreenLabels, LektorPtrBinding<ScreenLabelInterface*>::metaName);
}

// --- Setters for ForgottenGUI ---
static int ForgottenGUI_set_inventoryWindowsOpen(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    auto* val = checkObject<ForgottenInventoryWindowsOpenMapBinding::MapType>(L, 2, ForgottenInventoryWindowsOpenMapBinding::getMetatableName());
    if (val) instance->inventoryWindowsOpen = *val;
    return 0;
}

static int ForgottenGUI_set_inventoryWindowsPermanent(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    auto* val = checkObject<ForgottenInventoryWindowsPermanentSetBinding::SetType>(L, 2, ForgottenInventoryWindowsPermanentSetBinding::getMetatableName());
    if (val) instance->inventoryWindowsPermanent = *val;
    return 0;
}

static int ForgottenGUI_set_hasMouse(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->hasMouse = lua_toboolean(L, 2) != 0;
    return 0;
}

static int ForgottenGUI_set_mainbar(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->mainbar = lua_isnoneornil(L, 2) ? nullptr : checkObject<MainBarGUI>(L, 2, MainBarGUIBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_tooltip(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->tooltip = lua_isnoneornil(L, 2) ? nullptr : checkObject<ToolTip>(L, 2, ToolTipBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_dialogue(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->dialogue = lua_isnoneornil(L, 2) ? nullptr : checkObject<DialogueWindow>(L, 2, DialogueWindowBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_tutorial(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->tutorial = lua_isnoneornil(L, 2) ? nullptr : checkObject<TutorialGUI>(L, 2, TutorialGUIBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_tutorialpedia(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->tutorialpedia = lua_isnoneornil(L, 2) ? nullptr : checkObject<TutorialpediaGUI>(L, 2, TutorialpediaGUIBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_currentCursor(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->currentCursor = (CursorType)luaL_checkinteger(L, 2);
    return 0;
}

static int ForgottenGUI_set_Scale(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    readVector2(L, 2, instance->Scale);
    return 0;
}

static int ForgottenGUI_set__closeTradeWindowMsg(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->_closeTradeWindowMsg = lua_toboolean(L, 2) != 0;
    return 0;
}

static int ForgottenGUI_set__showTradeWindowMsg(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->_showTradeWindowMsg = (TradeWindowType)luaL_checkinteger(L, 2);
    return 0;
}

static int ForgottenGUI_set_tradeA(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->tradeA = *checkObject<hand>(L, 2, HandBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_tradeB(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->tradeB = *checkObject<hand>(L, 2, HandBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_inventoryWindowBuilding(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->inventoryWindowBuilding = *checkObject<hand>(L, 2, HandBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_inventoryWindowCharacter(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->inventoryWindowCharacter = *checkObject<hand>(L, 2, HandBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_inventoryWindowTrader(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->inventoryWindowTrader = *checkObject<hand>(L, 2, HandBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_inventoryWindowNPC(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->inventoryWindowNPC = *checkObject<hand>(L, 2, HandBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_characterEditor(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->characterEditor = lua_isnoneornil(L, 2) ? nullptr : checkObject<CharacterEditWindow>(L, 2, CharacterEditWindowBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_guiScreenLabelsMutex(lua_State* L)
{
    return luaL_error(L, "guiScreenLabelsMutex is read-only");
}

static int ForgottenGUI_set_guiWindows(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    auto* val = checkObject<lektor<GUIWindow*>>(L, 2, LektorPtrBinding<GUIWindow*>::metaName);
    if (val) instance->guiWindows = *val;
    return 0;
}

static int ForgottenGUI_set_guiDatapanels(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    auto* val = checkObject<lektor<DatapanelGUI*>>(L, 2, LektorPtrBinding<DatapanelGUI*>::metaName);
    if (val) instance->guiDatapanels = *val;
    return 0;
}

static int ForgottenGUI_set_guiScreenLabels(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    auto* val = checkObject<lektor<ScreenLabelInterface*>>(L, 2, LektorPtrBinding<ScreenLabelInterface*>::metaName);
    if (val) instance->guiScreenLabels = *val;
    return 0;
}

static int ForgottenGUI_set_selectedObject(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->selectedObject = *checkObject<hand>(L, 2, HandBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_selectedPlayerCharacter(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->selectedPlayerCharacter = *checkObject<hand>(L, 2, HandBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_cursorPanel(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->cursorPanel = lua_isnoneornil(L, 2) ? nullptr : checkObject<DatapanelGUI>(L, 2, DatapanelGUIBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_cursorAction(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->cursorAction = lua_toboolean(L, 2) != 0;
    return 0;
}

static int ForgottenGUI_set_cursorActionPlayer(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->cursorActionPlayer = *checkObject<hand>(L, 2, HandBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_cursorActionTarget(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->cursorActionTarget = *checkObject<hand>(L, 2, HandBinding::getMetatableName());
    return 0;
}

static int ForgottenGUI_set_visible(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->visible = lua_toboolean(L, 2) != 0;
    return 0;
}

static int ForgottenGUI_set_created(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    instance->created = lua_toboolean(L, 2) != 0;
    return 0;
}

int ForgottenGUIBinding::clearGUI(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->clearGUI();
    return 0;
}

int ForgottenGUIBinding::shutDown(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->shutDown();
    return 0;
}

int ForgottenGUIBinding::restart(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->restart();
    return 0;
}

int ForgottenGUIBinding::setupGuiScaling(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->setupGuiScaling();
    return 0;
}

int ForgottenGUIBinding::init(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->init();
    return 0;
}

int ForgottenGUIBinding::getTopOfScreenMessagePosition(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    float result = instance->getTopOfScreenMessagePosition();
    lua_pushnumber(L, result);
    return 1;
}

int ForgottenGUIBinding::showLoadingMessage(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool on = lua_toboolean(L, 2) != 0;
    instance->showLoadingMessage(on);
    return 0;
}

int ForgottenGUIBinding::isLoadingMessageVisible(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool result = instance->isLoadingMessageVisible();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ForgottenGUIBinding::showPauseMessage(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool on = lua_toboolean(L, 2) != 0;
    instance->showPauseMessage(on);
    return 0;
}

int ForgottenGUIBinding::isLoading(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool result = instance->isLoading();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ForgottenGUIBinding::setLoading(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool value = lua_toboolean(L, 2) != 0;
    instance->setLoading(value);
    return 0;
}

int ForgottenGUIBinding::isPaused(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool result = instance->isPaused();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ForgottenGUIBinding::inDialogue(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool result = instance->inDialogue();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ForgottenGUIBinding::hideMessageBox(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool enter = lua_toboolean(L, 2) != 0;
    bool result = instance->hideMessageBox(enter);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ForgottenGUIBinding::hasModalMessage(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool result = instance->hasModalMessage();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ForgottenGUIBinding::showMainbar(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool on = lua_toboolean(L, 2) != 0;
    instance->showMainbar(on);
    return 0;
}

int ForgottenGUIBinding::updateBountyPanelVisibility(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->updateBountyPanelVisibility();
    return 0;
}

int ForgottenGUIBinding::getInDialogue(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool result = instance->getInDialogue();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ForgottenGUIBinding::getToolTip(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    ToolTip* result = instance->getToolTip();
    return pushObject<ToolTip>(L, result, ToolTipBinding::getMetatableName());
}

int ForgottenGUIBinding::isVisible(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool result = instance->isVisible();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ForgottenGUIBinding::toggle(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->toggle();
    return 0;
}

int ForgottenGUIBinding::showNames(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool on = lua_toboolean(L, 2) != 0;
    instance->showNames(on);
    return 0;
}

int ForgottenGUIBinding::showPrintOutput(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool v = lua_toboolean(L, 2) != 0;
    instance->showPrintOutput(v);
    return 0;
}

int ForgottenGUIBinding::closeCharacterEditor(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->closeCharacterEditor();
    return 0;
}

int ForgottenGUIBinding::isCharacterEditorMode(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool result = instance->isCharacterEditorMode();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ForgottenGUIBinding::closeAllCharacterStatsWindows(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->closeAllCharacterStatsWindows();
    return 0;
}

int ForgottenGUIBinding::isStatsWindowOpen(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool result = instance->isStatsWindowOpen();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ForgottenGUIBinding::characterStatsWindowVisible(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool result = instance->characterStatsWindowVisible();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ForgottenGUIBinding::selectedObjectsChanged(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->selectedObjectsChanged();
    return 0;
}

int ForgottenGUIBinding::updateToOrdersPanel(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->updateToOrdersPanel();
    return 0;
}

int ForgottenGUIBinding::notifyTownDeleted(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    Town* t = checkObject<Town>(L, 2, TownBinding::getMetatableName());
    instance->notifyTownDeleted(t);
    return 0;
}

int ForgottenGUIBinding::update(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->update();
    return 0;
}

int ForgottenGUIBinding::closeTradeWindow(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->closeTradeWindow();
    return 0;
}

int ForgottenGUIBinding::closeInventoryBuilding(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->closeInventoryBuilding();
    return 0;
}

int ForgottenGUIBinding::closeAllInventories(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->closeAllInventories();
    return 0;
}

int ForgottenGUIBinding::closeAllWindows(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->closeAllWindows();
    return 0;
}

int ForgottenGUIBinding::getNumOpenInventoryWindows(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    int result = instance->getNumOpenInventoryWindows();
    lua_pushinteger(L, result);
    return 1;
}

int ForgottenGUIBinding::getInventoryWindowWithMouse(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    InventoryGUI* result = instance->getInventoryWindowWithMouse();
    return pushObject<InventoryGUI>(L, result, InventoryGUIBinding::getMetatableName());
}

int ForgottenGUIBinding::isAnyInventoryWindowOpen(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool result = instance->isAnyInventoryWindowOpen();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ForgottenGUIBinding::toggleHelpWindow(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    instance->toggleHelpWindow();
    return 0;
}

int ForgottenGUIBinding::addWindowToUpdateList(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    GUIWindow* win = checkObject<GUIWindow>(L, 2, GUIWindowBinding::getMetatableName());
    instance->addWindowToUpdateList(win);
    return 0;
}

int ForgottenGUIBinding::removeWindowFromUpdateList(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    GUIWindow* win = checkObject<GUIWindow>(L, 2, GUIWindowBinding::getMetatableName());
    instance->removeWindowFromUpdateList(win);
    return 0;
}

int ForgottenGUIBinding::addDatapanelToUpdateList(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    DatapanelGUI* datapanel = checkObject<DatapanelGUI>(L, 2, DatapanelGUIBinding::getMetatableName());
    instance->addDatapanelToUpdateList(datapanel);
    return 0;
}

int ForgottenGUIBinding::removeDatapanelFromUpdateList(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    DatapanelGUI* datapanel = checkObject<DatapanelGUI>(L, 2, DatapanelGUIBinding::getMetatableName());
    instance->removeDatapanelFromUpdateList(datapanel);
    return 0;
}

int ForgottenGUIBinding::setMouseCursorVisible(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    bool visible = lua_toboolean(L, 2) != 0;
    instance->setMouseCursorVisible(visible);
    return 0;
}

int ForgottenGUIBinding::getGuiManager(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    MyGUI::Gui* result = instance->getGuiManager();
    return pushObject<MyGUI::Gui>(L, result, GuiBinding::getMetatableName());
}

int ForgottenGUIBinding::createPanel(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    const char* name = luaL_checkstring(L, 2);
    float top = (float)luaL_checknumber(L, 3);
    float left = (float)luaL_checknumber(L, 4);
    float width = (float)luaL_checknumber(L, 5);
    float height = (float)luaL_checknumber(L, 6);
    const char* layer = luaL_checkstring(L, 7);
    std::string skin = luaL_checkstring(L, 8);
    MyGUI::Window* result = instance->createPanel(name, top, left, width, height, layer, skin);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createPanelAbs(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    const char* name = luaL_checkstring(L, 2);
    float top = (float)luaL_checknumber(L, 3);
    float left = (float)luaL_checknumber(L, 4);
    float width = (float)luaL_checknumber(L, 5);
    float height = (float)luaL_checknumber(L, 6);
    const char* layer = luaL_checkstring(L, 7);
    std::string skin = luaL_checkstring(L, 8);
    MyGUI::Window* result = instance->createPanelAbs(name, top, left, width, height, layer, skin);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createTabPanel(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    const char* name = luaL_checkstring(L, 2);
    float top = (float)luaL_checknumber(L, 3);
    float left = (float)luaL_checknumber(L, 4);
    float width = (float)luaL_checknumber(L, 5);
    float height = (float)luaL_checknumber(L, 6);
    const char* layer = luaL_checkstring(L, 7);
    const std::string skin = luaL_checkstring(L, 8);
    MyGUI::TabControl* result = instance->createTabPanel(name, top, left, width, height, layer, skin);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createFloatingImage(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    const char* image = luaL_checkstring(L, 2);
    float top = (float)luaL_checknumber(L, 3);
    float left = (float)luaL_checknumber(L, 4);
    float width = (float)luaL_checknumber(L, 5);
    float height = (float)luaL_checknumber(L, 6);
    std::string layer = luaL_checkstring(L, 7);
    MyGUI::Window* result = instance->createFloatingImage(image, top, left, width, height, layer);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createFloatingImageAbs(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    const char* image = luaL_checkstring(L, 2);
    float top = (float)luaL_checknumber(L, 3);
    float left = (float)luaL_checknumber(L, 4);
    float width = (float)luaL_checknumber(L, 5);
    float height = (float)luaL_checknumber(L, 6);
    std::string layer = luaL_checkstring(L, 7);
    MyGUI::Window* result = instance->createFloatingImageAbs(image, top, left, width, height, layer);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createFloatingProgressBar(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    FloatingProgressBar* result = instance->createFloatingProgressBar();
    return pushObject<FloatingProgressBar>(L, result, FloatingProgressBarBinding::getMetatableName());
}

int ForgottenGUIBinding::createScreenLabel(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    const char* text = luaL_checkstring(L, 2);
    MyGUI::Colour textColour = MyGUIBindings::readColour(L, 3);
    ScreenLabel::LabelSize textSize = (ScreenLabel::LabelSize)luaL_checkinteger(L, 4);
    ScreenLabel::RisingSpeed risingSpeed = (ScreenLabel::RisingSpeed)luaL_checkinteger(L, 5);
    ScreenLabel* result = instance->createScreenLabel(text, textColour, textSize, risingSpeed);
    return pushObject<ScreenLabel>(L, result, ScreenLabelBinding::getMetatableName());
}

int ForgottenGUIBinding::createScreenLabelD(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    const char* text = luaL_checkstring(L, 2);
    float time = (float)luaL_checknumber(L, 3);
    ScreenLabelDebug* result = instance->createScreenLabelD(text, time);
    lua_pushlightuserdata(L, (void*)result);
    return 1;
}

int ForgottenGUIBinding::showCharacterStatsWindow(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* owner = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!owner) return luaL_error(L, "Argument 2 to showCharacterStatsWindow must be hand");
    instance->showCharacterStatsWindow(*owner);
    return 0;
}

int ForgottenGUIBinding::closeCharacterStatsWindow(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* owner = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!owner) return luaL_error(L, "Argument 2 to closeCharacterStatsWindow must be hand");
    instance->closeCharacterStatsWindow(*owner);
    return 0;
}

int ForgottenGUIBinding::toggleStatsWindow(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* owner = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!owner) return luaL_error(L, "Argument 2 to toggleStatsWindow must be hand");
    instance->toggleStatsWindow(*owner);
    return 0;
}

int ForgottenGUIBinding::toggleCharacterStatsWindowPermanent(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* owner = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!owner) return luaL_error(L, "Argument 2 to toggleCharacterStatsWindowPermanent must be hand");
    instance->toggleCharacterStatsWindowPermanent(*owner);
    return 0;
}

int ForgottenGUIBinding::showInventory(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* owner = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!owner) return luaL_error(L, "Argument 2 to showInventory must be hand");
    bool autoPosition = lua_toboolean(L, 3) != 0;
    float x = (float)luaL_optnumber(L, 4, 0.0f);
    float y = (float)luaL_optnumber(L, 5, 0.0f);
    InventoryGUI* result = instance->showInventory(*owner, autoPosition, x, y);
    return pushObject<InventoryGUI>(L, result, InventoryGUIBinding::getMetatableName());
}

int ForgottenGUIBinding::showTraderInventory(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* owner = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!owner) return luaL_error(L, "Argument 2 to showTraderInventory must be hand");
    InventoryGUI* result = instance->showTraderInventory(*owner);
    return pushObject<InventoryGUI>(L, result, InventoryGUIBinding::getMetatableName());
}

int ForgottenGUIBinding::showInventoryBuilding(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* owner = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!owner) return luaL_error(L, "Argument 2 to showInventoryBuilding must be hand");
    InventoryGUI* result = instance->showInventoryBuilding(*owner);
    return pushObject<InventoryGUI>(L, result, InventoryGUIBinding::getMetatableName());
}

int ForgottenGUIBinding::showInventoryNPC(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* owner = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!owner) return luaL_error(L, "Argument 2 to showInventoryNPC must be hand");
    InventoryGUI* result = instance->showInventoryNPC(*owner);
    return pushObject<InventoryGUI>(L, result, InventoryGUIBinding::getMetatableName());
}

int ForgottenGUIBinding::closeInventory(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* owner = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!owner) return luaL_error(L, "Argument 2 to closeInventory must be hand");
    instance->closeInventory(*owner);
    return 0;
}

int ForgottenGUIBinding::getInventoryWindow(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* who = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!who) return luaL_error(L, "Argument 2 to getInventoryWindow must be hand");
    InventoryGUI* result = instance->getInventoryWindow(*who);
    return pushObject<InventoryGUI>(L, result, InventoryGUIBinding::getMetatableName());
}

int ForgottenGUIBinding::hasInventoryWindowOpen(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* obj = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!obj) return luaL_error(L, "Argument 2 to hasInventoryWindowOpen must be hand");
    bool result = instance->hasInventoryWindowOpen(*obj);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ForgottenGUIBinding::toggleInventoryWindowPermanent(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* owner = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!owner) return luaL_error(L, "Argument 2 to toggleInventoryWindowPermanent must be hand");
    instance->toggleInventoryWindowPermanent(*owner);
    return 0;
}

int ForgottenGUIBinding::getSelectedObject(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    return HandBinding::push(L, instance->getSelectedObject());
}

int ForgottenGUIBinding::getSelectedPlayerCharacter(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    return HandBinding::push(L, instance->getSelectedPlayerCharacter());
}

int ForgottenGUIBinding::showTradeWindow(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* a = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    hand* b = checkObject<hand>(L, 3, HandBinding::getMetatableName());
    if (!a || !b) return luaL_error(L, "Arguments 2 and 3 to showTradeWindow must be hand");
    TradeWindowType type = (TradeWindowType)luaL_checkinteger(L, 4);
    instance->showTradeWindow(*a, *b, type);
    return 0;
}

int ForgottenGUIBinding::changeFontSize(lua_State* L)
{
    ForgottenGUI::changeFontSize();
    return 0;
}

int ForgottenGUIBinding::destroy(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    if (testObject<DatapanelGUI>(L, 2, DatapanelGUIBinding::getMetatableName()))
    {
        DatapanelGUI* dp = checkObject<DatapanelGUI>(L, 2, DatapanelGUIBinding::getMetatableName());
        instance->destroy(dp);
        return 0;
    }
    else if (testObject<GUIWindow>(L, 2, GUIWindowBinding::getMetatableName()))
    {
        GUIWindow* win = checkObject<GUIWindow>(L, 2, GUIWindowBinding::getMetatableName());
        instance->destroy(win);
        return 0;
    }
    else if (testObject<ScreenLabelInterface>(L, 2, ScreenLabelInterfaceBinding::getMetatableName()))
    {
        ScreenLabelInterface* label = checkObject<ScreenLabelInterface>(L, 2, ScreenLabelInterfaceBinding::getMetatableName());
        instance->destroy(label);
        return 0;
    }

    return luaL_error(L, "Invalid argument for ForgottenGUI:destroy");
}

int ForgottenGUIBinding::createDatapanel(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    if (lua_type(L, 2) == LUA_TSTRING)
    {
        // createDatapanel(name, win, scrolls)
        const char* name = luaL_checkstring(L, 2);
        MyGUI::Widget* win = WidgetBinding::getInstance(L, 3);
        if (!win) return luaL_argerror(L, 3, "ForgottenGUI:createDatapanel expects a MyGUI widget");
        bool scrolls = lua_toboolean(L, 4) != 0;
        DatapanelGUI* result = instance->createDatapanel(name, win, scrolls);
        return pushObject<DatapanelGUI>(L, result, DatapanelGUIBinding::getMetatableName());
    }
    else if (lua_type(L, 2) == LUA_TNUMBER)
    {
        // createDatapanel(top, left, width, height, scrolls, layer, window)
        float top = (float)luaL_checknumber(L, 2);
        float left = (float)luaL_checknumber(L, 3);
        float width = (float)luaL_checknumber(L, 4);
        float height = (float)luaL_checknumber(L, 5);
        bool scrolls = lua_toboolean(L, 6) != 0;
        const char* layer = luaL_checkstring(L, 7);
        bool window = lua_toboolean(L, 8) != 0;
        DatapanelGUI* result = instance->createDatapanel(top, left, width, height, scrolls, layer, window);
        return pushObject<DatapanelGUI>(L, result, DatapanelGUIBinding::getMetatableName());
    }

    return luaL_error(L, "Invalid arguments for ForgottenGUI:createDatapanel");
}

int ForgottenGUIBinding::changeMouseCursor(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    CursorType cursor = (CursorType)luaL_checkinteger(L, 2);
    if (lua_gettop(L) >= 4)
    {
        hand* player = checkObject<hand>(L, 3, HandBinding::getMetatableName());
        hand* target = checkObject<hand>(L, 4, HandBinding::getMetatableName());
        if (!player || !target) return luaL_error(L, "Arguments 3 and 4 to changeMouseCursor must be hand");
        instance->changeMouseCursor(cursor, *player, *target);
        return 0;
    }
    else
    {
        instance->changeMouseCursor(cursor);
        return 0;
    }
}

int ForgottenGUIBinding::createInventoryWindow(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* owner = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!owner) return luaL_error(L, "Argument 2 to createInventoryWindow must be hand");

    if (lua_gettop(L) >= 5)
    {
        Inventory* inventory = checkObject<Inventory>(L, 3, InventoryBinding::getMetatableName());
        InventoryLayout* layout = checkObject<InventoryLayout>(L, 4, InventoryLayoutBinding::getMetatableName());
        RootObject* trader = lua_isnoneornil(L, 5) ? nullptr : checkObject<RootObject>(L, 5, RootObjectBinding::getMetatableName());
        InventoryGUI* result = instance->createInventoryWindow(*owner, inventory, layout, trader);
        return pushObject<InventoryGUI>(L, result, InventoryGUIBinding::getMetatableName());
    }
    else
    {
        InventoryLayout* layout = checkObject<InventoryLayout>(L, 3, InventoryLayoutBinding::getMetatableName());
        InventoryGUI* result = instance->createInventoryWindow(*owner, layout);
        return pushObject<InventoryGUI>(L, result, InventoryGUIBinding::getMetatableName());
    }
}

int ForgottenGUIBinding::toggleInventory(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* owner = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!owner) return luaL_error(L, "Argument 2 to toggleInventory must be hand");
    InventoryGUI* parentInv = lua_isnoneornil(L, 3) ? nullptr : checkObject<InventoryGUI>(L, 3, InventoryGUIBinding::getMetatableName());
    bool attached = lua_toboolean(L, 4) != 0;

    InventoryGUI* result = instance->toggleInventory(*owner, parentInv, attached);
    return pushObject<InventoryGUI>(L, result, InventoryGUIBinding::getMetatableName());
}

int ForgottenGUIBinding::widgetHasMouse(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    MyGUI::Widget* w = WidgetBinding::getInstance(L, 2);
    bool result = instance->widgetHasMouse(w);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ForgottenGUIBinding::destroyWidget(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    MyGUI::Widget* w = WidgetBinding::getInstance(L, 2);
    instance->destroyWidget(w);
    return 0;
}

int ForgottenGUIBinding::getDataLineColor(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    int actualVal = (int)luaL_checkinteger(L, 2);
    int normalVal = (int)luaL_checkinteger(L, 3);
    const std::string& result = instance->getDataLineColor(actualVal, normalVal);
    lua_pushlstring(L, result.data(), result.size());
    return 1;
}

int ForgottenGUIBinding::addScreenLabel(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    ScreenLabelInterface* label = checkObject<ScreenLabelInterface>(L, 2, ScreenLabelInterfaceBinding::getMetatableName());
    instance->addScreenLabel(label);
    return 0;
}

int ForgottenGUIBinding::keepWindownOnScreen(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    MyGUI::Widget* win = WidgetBinding::getInstance(L, 2);
    instance->keepWindownOnScreen(win);
    return 0;
}

int ForgottenGUIBinding::setInventoryPosition(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* owner = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!owner) return luaL_error(L, "Argument 2 to setInventoryPosition must be hand");
    InventoryGUI* inventory = checkObject<InventoryGUI>(L, 3, InventoryGUIBinding::getMetatableName());

    instance->setInventoryPosition(*owner, inventory);
    return 0;
}

int ForgottenGUIBinding::inventoriesSelectedObjectUpdate(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    hand* obj = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!obj) return luaL_error(L, "Argument 2 to inventoriesSelectedObjectUpdate must be hand");

    instance->inventoriesSelectedObjectUpdate(*obj);
    return 0;
}

int ForgottenGUIBinding::_showTradeWindow(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    RootObject* a = lua_isnoneornil(L, 2) ? nullptr : checkObject<RootObject>(L, 2, RootObjectBinding::getMetatableName());
    RootObject* b = lua_isnoneornil(L, 3) ? nullptr : checkObject<RootObject>(L, 3, RootObjectBinding::getMetatableName());
    TradeWindowType tradeType = (TradeWindowType)luaL_checkinteger(L, 4);
    instance->_showTradeWindow(a, b, tradeType);
    return 0;
}

int ForgottenGUIBinding::createFloatingLabel(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    float top = (float)luaL_checknumber(L, 2);
    float left = (float)luaL_checknumber(L, 3);
    float width = (float)luaL_checknumber(L, 4);
    float height = (float)luaL_checknumber(L, 5);
    const char* text = luaL_checkstring(L, 6);
    MyGUI::Align a = MyGUI::Align::Enum((int)luaL_checkinteger(L, 7));
    std::string layer = luaL_checkstring(L, 8);
    MyGUI::Window* result = instance->createFloatingLabel(top, left, width, height, text, a, layer);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createImage(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    float top = (float)luaL_checknumber(L, 3);
    float left = (float)luaL_checknumber(L, 4);
    float width = (float)luaL_checknumber(L, 5);
    float height = (float)luaL_checknumber(L, 6);
    const std::string image = luaL_checkstring(L, 7);
    MyGUI::ImageBox* result = instance->createImage(parent, top, left, width, height, image);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createImageAbs(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    int top = (int)luaL_checkinteger(L, 3);
    int left = (int)luaL_checkinteger(L, 4);
    int width = (int)luaL_checkinteger(L, 5);
    int height = (int)luaL_checkinteger(L, 6);
    const std::string image = luaL_checkstring(L, 7);
    MyGUI::ImageBox* result = instance->createImageAbs(parent, top, left, width, height, image);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createRotatableImageAbs(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    int top = (int)luaL_checkinteger(L, 3);
    int left = (int)luaL_checkinteger(L, 4);
    int width = (int)luaL_checkinteger(L, 5);
    int height = (int)luaL_checkinteger(L, 6);
    const std::string image = luaL_checkstring(L, 7);
    MyGUI::ImageBox* result = instance->createRotatableImageAbs(parent, top, left, width, height, image);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createButton(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    float top = (float)luaL_checknumber(L, 3);
    float left = (float)luaL_checknumber(L, 4);
    float width = (float)luaL_checknumber(L, 5);
    float height = (float)luaL_checknumber(L, 6);
    const char* name = luaL_checkstring(L, 7);
    const char* text = luaL_checkstring(L, 8);
    const std::string skin = luaL_optstring(L, 9, "");
    MyGUI::Button* result = instance->createButton(parent, top, left, width, height, name, text, skin);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createButtonAbs(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    int top = (int)luaL_checkinteger(L, 3);
    int left = (int)luaL_checkinteger(L, 4);
    int width = (int)luaL_checkinteger(L, 5);
    int height = (int)luaL_checkinteger(L, 6);
    const char* name = luaL_checkstring(L, 7);
    const char* text = luaL_checkstring(L, 8);
    const std::string skin = luaL_optstring(L, 9, "");
    MyGUI::Button* result = instance->createButtonAbs(parent, top, left, width, height, name, text, skin);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createCheckbox(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    int left = (int)luaL_checkinteger(L, 3);
    int top = (int)luaL_checkinteger(L, 4);
    int width = (int)luaL_checkinteger(L, 5);
    int height = (int)luaL_checkinteger(L, 6);
    const std::string caption = luaL_checkstring(L, 7);
    MyGUI::Button* result = instance->createCheckbox(parent, left, top, width, height, caption);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createDropBox(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    const char* name = luaL_checkstring(L, 3);
    float top = (float)luaL_checknumber(L, 4);
    float left = (float)luaL_checknumber(L, 5);
    float width = (float)luaL_checknumber(L, 6);
    float height = (float)luaL_checknumber(L, 7);
    MyGUI::ComboBox* result = instance->createDropBox(parent, name, top, left, width, height);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createDropBoxAbs(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    const char* name = luaL_checkstring(L, 3);
    int top = (int)luaL_checkinteger(L, 4);
    int left = (int)luaL_checkinteger(L, 5);
    int width = (int)luaL_checkinteger(L, 6);
    int height = (int)luaL_checkinteger(L, 7);
    MyGUI::ComboBox* result = instance->createDropBoxAbs(parent, name, top, left, width, height);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createProgressBar(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    float top = (float)luaL_checknumber(L, 3);
    float left = (float)luaL_checknumber(L, 4);
    float width = (float)luaL_checknumber(L, 5);
    float height = (float)luaL_checknumber(L, 6);
    const std::string type = luaL_checkstring(L, 7);
    MyGUI::ProgressBar* result = instance->createProgressBar(parent, top, left, width, height, type);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createProgressBarAbs(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    float top = (float)luaL_checknumber(L, 3);
    float left = (float)luaL_checknumber(L, 4);
    float width = (float)luaL_checknumber(L, 5);
    float height = (float)luaL_checknumber(L, 6);
    const std::string type = luaL_checkstring(L, 7);
    MyGUI::ProgressBar* result = instance->createProgressBarAbs(parent, top, left, width, height, type);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createLabel(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    float top = (float)luaL_checknumber(L, 3);
    float left = (float)luaL_checknumber(L, 4);
    float width = (float)luaL_checknumber(L, 5);
    float height = (float)luaL_checknumber(L, 6);
    const char* text = luaL_checkstring(L, 7);
    if (lua_isnumber(L, 8))
    {
        MyGUI::Align a = MyGUI::Align::Enum((int)luaL_checkinteger(L, 8));
        MyGUI::TextBox* result = instance->createLabel(parent, top, left, width, height, text, a);
        return MyGUIBindings::pushWidget(L, result);
    }
    else
    {
        const std::string skin = luaL_optstring(L, 8, "");
        MyGUI::EditBox* result = instance->createLabel(parent, top, left, width, height, text, skin);
        return MyGUIBindings::pushWidget(L, result);
    }
}

int ForgottenGUIBinding::createLabelAbs(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    int top = (int)luaL_checkinteger(L, 3);
    int left = (int)luaL_checkinteger(L, 4);
    int width = (int)luaL_checkinteger(L, 5);
    int height = (int)luaL_checkinteger(L, 6);
    const char* text = luaL_checkstring(L, 7);
    if (lua_isnumber(L, 8))
    {
        MyGUI::Align a = MyGUI::Align::Enum((int)luaL_checkinteger(L, 8));
        MyGUI::TextBox* result = instance->createLabelAbs(parent, top, left, width, height, text, a);
        return MyGUIBindings::pushWidget(L, result);
    }
    else
    {
        const std::string skin = luaL_optstring(L, 8, "");
        MyGUI::EditBox* result = instance->createLabelAbs(parent, top, left, width, height, text, skin);
        return MyGUIBindings::pushWidget(L, result);
    }
}

int ForgottenGUIBinding::createValueEdit(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    float top = (float)luaL_checknumber(L, 3);
    float left = (float)luaL_checknumber(L, 4);
    float width = (float)luaL_checknumber(L, 5);
    float height = (float)luaL_checknumber(L, 6);
    const std::string name = luaL_checkstring(L, 7);
    MyGUI::EditBox* result = instance->createValueEdit(parent, top, left, width, height, name);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createValueEditTransparent(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    float top = (float)luaL_checknumber(L, 3);
    float left = (float)luaL_checknumber(L, 4);
    float width = (float)luaL_checknumber(L, 5);
    float height = (float)luaL_checknumber(L, 6);
    const std::string name = luaL_checkstring(L, 7);
    MyGUI::EditBox* result = instance->createValueEditTransparent(parent, top, left, width, height, name);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createEditBox(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    float top = (float)luaL_checknumber(L, 3);
    float left = (float)luaL_checknumber(L, 4);
    float width = (float)luaL_checknumber(L, 5);
    float height = (float)luaL_checknumber(L, 6);
    const char* name = luaL_checkstring(L, 7);
    if (lua_gettop(L) >= 9)
    {
        const std::string skin = luaL_checkstring(L, 8);
        bool multiLine = lua_toboolean(L, 9) != 0;
        MyGUI::EditBox* result = instance->createEditBox(parent, top, left, width, height, name, skin, multiLine);
        return MyGUIBindings::pushWidget(L, result);
    }
    else
    {
        bool multiLine = lua_toboolean(L, 8) != 0;
        MyGUI::EditBox* result = instance->createEditBox(parent, top, left, width, height, name, multiLine);
        return MyGUIBindings::pushWidget(L, result);
    }
}

int ForgottenGUIBinding::createEditBoxAbs(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    int top = (int)luaL_checkinteger(L, 3);
    int left = (int)luaL_checkinteger(L, 4);
    int width = (int)luaL_checkinteger(L, 5);
    int height = (int)luaL_checkinteger(L, 6);
    const char* name = luaL_checkstring(L, 7);
    if (lua_gettop(L) >= 9)
    {
        const std::string skin = luaL_checkstring(L, 8);
        bool multiLine = lua_toboolean(L, 9) != 0;
        MyGUI::EditBox* result = instance->createEditBoxAbs(parent, top, left, width, height, name, skin, multiLine);
        return MyGUIBindings::pushWidget(L, result);
    }
    else
    {
        bool multiLine = lua_toboolean(L, 8) != 0;
        MyGUI::EditBox* result = instance->createEditBoxAbs(parent, top, left, width, height, name, multiLine);
        return MyGUIBindings::pushWidget(L, result);
    }
}

int ForgottenGUIBinding::createScrollBarAbs(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Widget* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName());
    int top = (int)luaL_checkinteger(L, 3);
    int left = (int)luaL_checkinteger(L, 4);
    int width = (int)luaL_checkinteger(L, 5);
    int height = (int)luaL_checkinteger(L, 6);
    int range = (int)luaL_checkinteger(L, 7);
    int value = (int)luaL_checkinteger(L, 8);
    MyGUI::ScrollBar* result = instance->createScrollBarAbs(parent, top, left, width, height, range, value);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::createListbox(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    MyGUI::Window* parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<MyGUI::Window>(L, 2, WindowBinding::getMetatableName());
    float top = (float)luaL_checknumber(L, 3);
    float left = (float)luaL_checknumber(L, 4);
    float width = (float)luaL_checknumber(L, 5);
    float height = (float)luaL_checknumber(L, 6);
    MyGUI::ListBox* result = instance->createListbox(parent, top, left, width, height);
    return MyGUIBindings::pushWidget(L, result);
}

int ForgottenGUIBinding::setup(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");
    Ogre::Root* mRoot = readOgreObjectCompat<Ogre::Root>(L, 2, RootBinding::getMetatableName(), "ForgottenGUI:setup");
    Ogre::RenderWindow* window = readOgreObjectCompat<Ogre::RenderWindow>(L, 3, RenderWindowBinding::getMetatableName(), "ForgottenGUI:setup");
    instance->setup(mRoot, window);
    return 0;
}

int ForgottenGUIBinding::showCharacterEditor(lua_State* L)
{
    ForgottenGUI* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ForgottenGUI is nil");

    lektor<Character*>* characters = LektorPtrBinding<Character*>::getInstance(L, 2);
    if (!characters) return luaL_argerror(L, 2, "lektor<Character*> expected");
    CharacterEditMode mode = (CharacterEditMode)luaL_checkinteger(L, 3);
    const Ogre::vector<GameDataReference>::type* races = nullptr;
    if (!lua_isnoneornil(L, 4))
    {
        races = Containers::OgreVectorValue_GameDataReferenceBinding::getInstance(L, 4);
        if (!races) return luaL_argerror(L, 4, "ogre_vector<GameDataReference> expected");
    }
    instance->showCharacterEditor(*characters, mode, races);
    return 0;
}

/*
Skipped methods needing manual binding:
  line 70: MyGUI::Window* messageBox(...) - unsupported arg type
  line 122: void destroyWidgets(...) - overloaded method
  line 123: void destroyWidgets(...) - overloaded method
*/

/*
LIGHTUSERDATA DEPENDENCIES:
  - ForgottenGUI_get_guiPlatform: MyGUI::OgrePlatform* (unbound pointer)
  - ForgottenGUIBinding::createScreenLabelD: ScreenLabelDebug* (unbound pointer)
*/

/*
Skipped properties needing manual binding:
  line 156: inventoryWindowsKillList (Ogre::vector<InventoryGUI*>::type) - unsupported type
  line 158: characterStatsWindows (Ogre::vector<CharacterStatsWindow*>::type) - unsupported type
  line 159: characterStatsWindowsKillList (Ogre::vector<CharacterStatsWindow*>::type) - unsupported type
  line 164: guiScreenLabelsToAdd (lektor<ScreenLabelInterface*>) - unsupported type
  line 165: guiScreenLabelsToRemove (lektor<ScreenLabelInterface*>) - unsupported type
*/

int ForgottenGUIBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int ForgottenGUIBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.ForgottenGUI object");
    return 1;
}

void ForgottenGUIBinding::registerBinding(lua_State* L)
{

    static const luaL_Reg meta[] = {
        { "__gc",       ForgottenGUIBinding::gc },
        { "__tostring", ForgottenGUIBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "clearGUI", ForgottenGUIBinding::clearGUI },
        { "shutDown", ForgottenGUIBinding::shutDown },
        { "restart", ForgottenGUIBinding::restart },
        { "setupGuiScaling", ForgottenGUIBinding::setupGuiScaling },
        { "init", ForgottenGUIBinding::init },
        { "getTopOfScreenMessagePosition", ForgottenGUIBinding::getTopOfScreenMessagePosition },
        { "showLoadingMessage", ForgottenGUIBinding::showLoadingMessage },
        { "isLoadingMessageVisible", ForgottenGUIBinding::isLoadingMessageVisible },
        { "showPauseMessage", ForgottenGUIBinding::showPauseMessage },
        { "isLoading", ForgottenGUIBinding::isLoading },
        { "setLoading", ForgottenGUIBinding::setLoading },
        { "isPaused", ForgottenGUIBinding::isPaused },
        { "inDialogue", ForgottenGUIBinding::inDialogue },
        { "hideMessageBox", ForgottenGUIBinding::hideMessageBox },
        { "hasModalMessage", ForgottenGUIBinding::hasModalMessage },
        { "showMainbar", ForgottenGUIBinding::showMainbar },
        { "updateBountyPanelVisibility", ForgottenGUIBinding::updateBountyPanelVisibility },
        { "getInDialogue", ForgottenGUIBinding::getInDialogue },
        { "getToolTip", ForgottenGUIBinding::getToolTip },
        { "isVisible", ForgottenGUIBinding::isVisible },
        { "toggle", ForgottenGUIBinding::toggle },
        { "showNames", ForgottenGUIBinding::showNames },
        { "showPrintOutput", ForgottenGUIBinding::showPrintOutput },
        { "closeCharacterEditor", ForgottenGUIBinding::closeCharacterEditor },
        { "isCharacterEditorMode", ForgottenGUIBinding::isCharacterEditorMode },
        { "closeAllCharacterStatsWindows", ForgottenGUIBinding::closeAllCharacterStatsWindows },
        { "isStatsWindowOpen", ForgottenGUIBinding::isStatsWindowOpen },
        { "characterStatsWindowVisible", ForgottenGUIBinding::characterStatsWindowVisible },
        { "selectedObjectsChanged", ForgottenGUIBinding::selectedObjectsChanged },
        { "updateToOrdersPanel", ForgottenGUIBinding::updateToOrdersPanel },
        { "notifyTownDeleted", ForgottenGUIBinding::notifyTownDeleted },
        { "update", ForgottenGUIBinding::update },
        { "closeTradeWindow", ForgottenGUIBinding::closeTradeWindow },
        { "closeInventoryBuilding", ForgottenGUIBinding::closeInventoryBuilding },
        { "closeAllInventories", ForgottenGUIBinding::closeAllInventories },
        { "closeAllWindows", ForgottenGUIBinding::closeAllWindows },
        { "getNumOpenInventoryWindows", ForgottenGUIBinding::getNumOpenInventoryWindows },
        { "getInventoryWindowWithMouse", ForgottenGUIBinding::getInventoryWindowWithMouse },
        { "isAnyInventoryWindowOpen", ForgottenGUIBinding::isAnyInventoryWindowOpen },
        { "toggleHelpWindow", ForgottenGUIBinding::toggleHelpWindow },
        { "addWindowToUpdateList", ForgottenGUIBinding::addWindowToUpdateList },
        { "removeWindowFromUpdateList", ForgottenGUIBinding::removeWindowFromUpdateList },
        { "addDatapanelToUpdateList", ForgottenGUIBinding::addDatapanelToUpdateList },
        { "removeDatapanelFromUpdateList", ForgottenGUIBinding::removeDatapanelFromUpdateList },
        { "setMouseCursorVisible", ForgottenGUIBinding::setMouseCursorVisible },
        { "getGuiManager", ForgottenGUIBinding::getGuiManager },
        { "createPanel", ForgottenGUIBinding::createPanel },
        { "createPanelAbs", ForgottenGUIBinding::createPanelAbs },
        { "createTabPanel", ForgottenGUIBinding::createTabPanel },
        { "createFloatingImage", ForgottenGUIBinding::createFloatingImage },
        { "createFloatingImageAbs", ForgottenGUIBinding::createFloatingImageAbs },
        { "createFloatingProgressBar", ForgottenGUIBinding::createFloatingProgressBar },
        { "createScreenLabel", ForgottenGUIBinding::createScreenLabel },
        { "createScreenLabelD", ForgottenGUIBinding::createScreenLabelD },
        { "showCharacterStatsWindow", ForgottenGUIBinding::showCharacterStatsWindow },
        { "closeCharacterStatsWindow", ForgottenGUIBinding::closeCharacterStatsWindow },
        { "toggleStatsWindow", ForgottenGUIBinding::toggleStatsWindow },
        { "toggleCharacterStatsWindowPermanent", ForgottenGUIBinding::toggleCharacterStatsWindowPermanent },
        { "showInventory", ForgottenGUIBinding::showInventory },
        { "showTraderInventory", ForgottenGUIBinding::showTraderInventory },
        { "showInventoryBuilding", ForgottenGUIBinding::showInventoryBuilding },
        { "showInventoryNPC", ForgottenGUIBinding::showInventoryNPC },
        { "closeInventory", ForgottenGUIBinding::closeInventory },
        { "getInventoryWindow", ForgottenGUIBinding::getInventoryWindow },
        { "hasInventoryWindowOpen", ForgottenGUIBinding::hasInventoryWindowOpen },
        { "toggleInventoryWindowPermanent", ForgottenGUIBinding::toggleInventoryWindowPermanent },
        { "getSelectedObject", ForgottenGUIBinding::getSelectedObject },
        { "getSelectedPlayerCharacter", ForgottenGUIBinding::getSelectedPlayerCharacter },
        { "showTradeWindow", ForgottenGUIBinding::showTradeWindow },
        { "changeFontSize", ForgottenGUIBinding::changeFontSize },
        { "destroy", ForgottenGUIBinding::destroy },
        { "createDatapanel", ForgottenGUIBinding::createDatapanel },
        { "changeMouseCursor", ForgottenGUIBinding::changeMouseCursor },
        { "createInventoryWindow", ForgottenGUIBinding::createInventoryWindow },
        { "toggleInventory", ForgottenGUIBinding::toggleInventory },
        { "widgetHasMouse", ForgottenGUIBinding::widgetHasMouse },
        { "destroyWidget", ForgottenGUIBinding::destroyWidget },
        { "getDataLineColor", ForgottenGUIBinding::getDataLineColor },
        { "addScreenLabel", ForgottenGUIBinding::addScreenLabel },
        { "keepWindownOnScreen", ForgottenGUIBinding::keepWindownOnScreen },
        { "setInventoryPosition", ForgottenGUIBinding::setInventoryPosition },
        { "inventoriesSelectedObjectUpdate", ForgottenGUIBinding::inventoriesSelectedObjectUpdate },
        { "_showTradeWindow", ForgottenGUIBinding::_showTradeWindow },
        { "createFloatingLabel", ForgottenGUIBinding::createFloatingLabel },
        { "createImage", ForgottenGUIBinding::createImage },
        { "createImageAbs", ForgottenGUIBinding::createImageAbs },
        { "createRotatableImageAbs", ForgottenGUIBinding::createRotatableImageAbs },
        { "createButton", ForgottenGUIBinding::createButton },
        { "createButtonAbs", ForgottenGUIBinding::createButtonAbs },
        { "createCheckbox", ForgottenGUIBinding::createCheckbox },
        { "createDropBox", ForgottenGUIBinding::createDropBox },
        { "createDropBoxAbs", ForgottenGUIBinding::createDropBoxAbs },
        { "createProgressBar", ForgottenGUIBinding::createProgressBar },
        { "createProgressBarAbs", ForgottenGUIBinding::createProgressBarAbs },
        { "createLabel", ForgottenGUIBinding::createLabel },
        { "createLabelAbs", ForgottenGUIBinding::createLabelAbs },
        { "createValueEdit", ForgottenGUIBinding::createValueEdit },
        { "createValueEditTransparent", ForgottenGUIBinding::createValueEditTransparent },
        { "createEditBox", ForgottenGUIBinding::createEditBox },
        { "createEditBoxAbs", ForgottenGUIBinding::createEditBoxAbs },
        { "createScrollBarAbs", ForgottenGUIBinding::createScrollBarAbs },
        { "createListbox", ForgottenGUIBinding::createListbox },
        { "setup", ForgottenGUIBinding::setup },
        { "showCharacterEditor", ForgottenGUIBinding::showCharacterEditor },
        { 0, 0 }
    };

    registerClass(
        L, 
        ForgottenGUIBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ForgottenGUIBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "hasMouse", ForgottenGUI_get_hasMouse);
    registerGetter(L, "mainbar", ForgottenGUI_get_mainbar);
    registerGetter(L, "tooltip", ForgottenGUI_get_tooltip);
    registerGetter(L, "dialogue", ForgottenGUI_get_dialogue);
    registerGetter(L, "tutorial", ForgottenGUI_get_tutorial);
    registerGetter(L, "tutorialpedia", ForgottenGUI_get_tutorialpedia);
    registerGetter(L, "currentCursor", ForgottenGUI_get_currentCursor);
    registerGetter(L, "Scale", ForgottenGUI_get_Scale);
    registerGetter(L, "manager", ForgottenGUI_get_manager);
    registerGetter(L, "guiPlatform", ForgottenGUI_get_guiPlatform);
    registerGetter(L, "_closeTradeWindowMsg", ForgottenGUI_get__closeTradeWindowMsg);
    registerGetter(L, "_showTradeWindowMsg", ForgottenGUI_get__showTradeWindowMsg);
    registerGetter(L, "tradeA", ForgottenGUI_get_tradeA);
    registerGetter(L, "tradeB", ForgottenGUI_get_tradeB);
    registerGetter(L, "inventoryWindowsOpen", ForgottenGUI_get_inventoryWindowsOpen);
    registerGetter(L, "inventoryWindowBuilding", ForgottenGUI_get_inventoryWindowBuilding);
    registerGetter(L, "inventoryWindowCharacter", ForgottenGUI_get_inventoryWindowCharacter);
    registerGetter(L, "inventoryWindowTrader", ForgottenGUI_get_inventoryWindowTrader);
    registerGetter(L, "inventoryWindowNPC", ForgottenGUI_get_inventoryWindowNPC);
    registerGetter(L, "inventoryWindowsPermanent", ForgottenGUI_get_inventoryWindowsPermanent);
    registerGetter(L, "guiWindows", ForgottenGUI_get_guiWindows);
    registerGetter(L, "guiDatapanels", ForgottenGUI_get_guiDatapanels);
    registerGetter(L, "guiScreenLabels", ForgottenGUI_get_guiScreenLabels);
    registerGetter(L, "characterEditor", ForgottenGUI_get_characterEditor);
    registerGetter(L, "guiScreenLabelsMutex", ForgottenGUI_get_guiScreenLabelsMutex);
    registerGetter(L, "selectedObject", ForgottenGUI_get_selectedObject);
    registerGetter(L, "selectedPlayerCharacter", ForgottenGUI_get_selectedPlayerCharacter);
    registerGetter(L, "cursorPanel", ForgottenGUI_get_cursorPanel);
    registerGetter(L, "cursorAction", ForgottenGUI_get_cursorAction);
    registerGetter(L, "cursorActionPlayer", ForgottenGUI_get_cursorActionPlayer);
    registerGetter(L, "cursorActionTarget", ForgottenGUI_get_cursorActionTarget);
    registerGetter(L, "visible", ForgottenGUI_get_visible);
    registerGetter(L, "created", ForgottenGUI_get_created);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "hasMouse", ForgottenGUI_set_hasMouse);
    registerSetter(L, "mainbar", ForgottenGUI_set_mainbar);
    registerSetter(L, "tooltip", ForgottenGUI_set_tooltip);
    registerSetter(L, "dialogue", ForgottenGUI_set_dialogue);
    registerSetter(L, "tutorial", ForgottenGUI_set_tutorial);
    registerSetter(L, "tutorialpedia", ForgottenGUI_set_tutorialpedia);
    registerSetter(L, "currentCursor", ForgottenGUI_set_currentCursor);
    registerSetter(L, "Scale", ForgottenGUI_set_Scale);
    registerSetter(L, "_closeTradeWindowMsg", ForgottenGUI_set__closeTradeWindowMsg);
    registerSetter(L, "_showTradeWindowMsg", ForgottenGUI_set__showTradeWindowMsg);
    registerSetter(L, "tradeA", ForgottenGUI_set_tradeA);
    registerSetter(L, "tradeB", ForgottenGUI_set_tradeB);
    registerSetter(L, "inventoryWindowsOpen", ForgottenGUI_set_inventoryWindowsOpen);
    registerSetter(L, "inventoryWindowBuilding", ForgottenGUI_set_inventoryWindowBuilding);
    registerSetter(L, "inventoryWindowCharacter", ForgottenGUI_set_inventoryWindowCharacter);
    registerSetter(L, "inventoryWindowTrader", ForgottenGUI_set_inventoryWindowTrader);
    registerSetter(L, "inventoryWindowNPC", ForgottenGUI_set_inventoryWindowNPC);
    registerSetter(L, "inventoryWindowsPermanent", ForgottenGUI_set_inventoryWindowsPermanent);
    registerSetter(L, "guiWindows", ForgottenGUI_set_guiWindows);
    registerSetter(L, "guiDatapanels", ForgottenGUI_set_guiDatapanels);
    registerSetter(L, "guiScreenLabels", ForgottenGUI_set_guiScreenLabels);
    registerSetter(L, "characterEditor", ForgottenGUI_set_characterEditor);
    registerSetter(L, "guiScreenLabelsMutex", ForgottenGUI_set_guiScreenLabelsMutex);
    registerSetter(L, "selectedObject", ForgottenGUI_set_selectedObject);
    registerSetter(L, "selectedPlayerCharacter", ForgottenGUI_set_selectedPlayerCharacter);
    registerSetter(L, "cursorPanel", ForgottenGUI_set_cursorPanel);
    registerSetter(L, "cursorAction", ForgottenGUI_set_cursorAction);
    registerSetter(L, "cursorActionPlayer", ForgottenGUI_set_cursorActionPlayer);
    registerSetter(L, "cursorActionTarget", ForgottenGUI_set_cursorActionTarget);
    registerSetter(L, "visible", ForgottenGUI_set_visible);
    registerSetter(L, "created", ForgottenGUI_set_created);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    // Wire up inheritance to Ogre::GeneralAllocatedObject
    // setMetatableParent(L, ForgottenGUIBinding::getMetatableName(), Ogre::GeneralAllocatedObjectBinding::getMetatableName());

    lua_pop(L, 1); // Pop the metatable off the stack

    // Register global class table for static methods
    pushGlobalTable(L, "ForgottenGUI");
    registerStaticMethod(L, "changeFontSize", ForgottenGUIBinding::changeFontSize);
    lua_setglobal(L, "ForgottenGUI");
}

} // namespace KenshiLua