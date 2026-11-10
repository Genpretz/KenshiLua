#pragma once

#include "kenshi/gui/ForgottenGUI.h"

extern "C" {
#include <lua.h>
#include <lauxlib.h>
}

namespace KenshiLua
{
class ForgottenGUIBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.ForgottenGUI"; }
    static void registerBinding(lua_State* L);

    static int gc(lua_State* L);
    static int tostring(lua_State* L);

    static int clearGUI(lua_State* L);
    static int shutDown(lua_State* L);
    static int restart(lua_State* L);
    static int setupGuiScaling(lua_State* L);
    static int init(lua_State* L);
    static int getTopOfScreenMessagePosition(lua_State* L);
    static int showLoadingMessage(lua_State* L);
    static int isLoadingMessageVisible(lua_State* L);
    static int showPauseMessage(lua_State* L);
    static int isLoading(lua_State* L);
    static int setLoading(lua_State* L);
    static int isPaused(lua_State* L);
    static int inDialogue(lua_State* L);
    static int hideMessageBox(lua_State* L);
    static int hasModalMessage(lua_State* L);
    static int showMainbar(lua_State* L);
    static int updateBountyPanelVisibility(lua_State* L);
    static int getInDialogue(lua_State* L);
    static int getToolTip(lua_State* L);
    static int isVisible(lua_State* L);
    static int toggle(lua_State* L);
    static int showNames(lua_State* L);
    static int showPrintOutput(lua_State* L);
    static int closeCharacterEditor(lua_State* L);
    static int isCharacterEditorMode(lua_State* L);
    static int closeAllCharacterStatsWindows(lua_State* L);
    static int isStatsWindowOpen(lua_State* L);
    static int characterStatsWindowVisible(lua_State* L);
    static int selectedObjectsChanged(lua_State* L);
    static int updateToOrdersPanel(lua_State* L);
    static int notifyTownDeleted(lua_State* L);
    static int update(lua_State* L);
    static int closeTradeWindow(lua_State* L);
    static int closeInventoryBuilding(lua_State* L);
    static int closeAllInventories(lua_State* L);
    static int closeAllWindows(lua_State* L);
    static int getNumOpenInventoryWindows(lua_State* L);
    static int getInventoryWindowWithMouse(lua_State* L);
    static int isAnyInventoryWindowOpen(lua_State* L);
    static int toggleHelpWindow(lua_State* L);
    static int addWindowToUpdateList(lua_State* L);
    static int removeWindowFromUpdateList(lua_State* L);
    static int addDatapanelToUpdateList(lua_State* L);
    static int removeDatapanelFromUpdateList(lua_State* L);
    static int setMouseCursorVisible(lua_State* L);
    static int getGuiManager(lua_State* L);
    static int createPanel(lua_State* L);
    static int createPanelAbs(lua_State* L);
    static int createTabPanel(lua_State* L);
    static int createFloatingImage(lua_State* L);
    static int createFloatingImageAbs(lua_State* L);
    static int createFloatingProgressBar(lua_State* L);
    static int createScreenLabel(lua_State* L);
    static int createScreenLabelD(lua_State* L);
    static int showCharacterStatsWindow(lua_State* L);
    static int closeCharacterStatsWindow(lua_State* L);
    static int toggleStatsWindow(lua_State* L);
    static int toggleCharacterStatsWindowPermanent(lua_State* L);
    static int showInventory(lua_State* L);
    static int showTraderInventory(lua_State* L);
    static int showInventoryBuilding(lua_State* L);
    static int showInventoryNPC(lua_State* L);
    static int closeInventory(lua_State* L);
    static int getInventoryWindow(lua_State* L);
    static int toggleInventory(lua_State* L);
    static int hasInventoryWindowOpen(lua_State* L);
    static int toggleInventoryWindowPermanent(lua_State* L);
    static int getSelectedObject(lua_State* L);
    static int getSelectedPlayerCharacter(lua_State* L);
    static int showTradeWindow(lua_State* L);
    static int changeFontSize(lua_State* L);
    static int destroy(lua_State* L);
    static int createDatapanel(lua_State* L);
    static int changeMouseCursor(lua_State* L);
    static int createInventoryWindow(lua_State* L);
    static int widgetHasMouse(lua_State* L);
    static int destroyWidget(lua_State* L);
    static int getDataLineColor(lua_State* L);
    static int addScreenLabel(lua_State* L);
    static int keepWindownOnScreen(lua_State* L);
    static int setInventoryPosition(lua_State* L);
    static int inventoriesSelectedObjectUpdate(lua_State* L);
    static int _showTradeWindow(lua_State* L);
    static int createFloatingLabel(lua_State* L);
    static int createImage(lua_State* L);
    static int createImageAbs(lua_State* L);
    static int createRotatableImageAbs(lua_State* L);
    static int createButton(lua_State* L);
    static int createButtonAbs(lua_State* L);
    static int createCheckbox(lua_State* L);
    static int createDropBox(lua_State* L);
    static int createDropBoxAbs(lua_State* L);
    static int createProgressBar(lua_State* L);
    static int createProgressBarAbs(lua_State* L);
    static int createLabel(lua_State* L);
    static int createLabelAbs(lua_State* L);
    static int createValueEdit(lua_State* L);
    static int createValueEditTransparent(lua_State* L);
    static int createEditBox(lua_State* L);
    static int createEditBoxAbs(lua_State* L);
    static int createScrollBarAbs(lua_State* L);
    static int createListbox(lua_State* L);
    static int setup(lua_State* L);
    static int showCharacterEditor(lua_State* L);
};
}