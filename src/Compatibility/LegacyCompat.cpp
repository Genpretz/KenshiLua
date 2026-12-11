#include "pch.h"
#include "Compatibility/LegacyCompat.h"
#include "Lua/CallerScript.h"
#include "Logger.h"
#include "EventSystem.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Kenshi/RootObjectFactoryBinding.h"
#include "Bindings/Kenshi/CharStatsBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntRectBinding.h"
#include "Bindings/MyGUI/FloatPointBinding.h"
#include "Bindings/MyGUI/FloatSizeBinding.h"
#include "Bindings/MyGUI/FloatCoordBinding.h"
#include "Bindings/MyGUI/ColourBinding.h"
#include <MyGUI.h>

#include <lua.hpp>
#include <cstring>
#include <string>
#include <algorithm>
#include <cmath>

namespace KenshiLua
{
    namespace LegacyCompat
    {
        struct LegacyEventAlias
        {
            const char* legacy;
            const char* canonical;
        };

    static const LegacyEventAlias g_legacyEventAliases[] = {
        { "BaseLayout::initialise", "wraps::BaseLayout::initialise" },
        { "Building::isForSale", "Building::_NV_isForSale" },
        { "Building::isPublic", "Building::_NV_isPublic" },
        { "Character::isItOkForMeToLoot", "Character::_NV_isItOkForMeToLoot" },
        { "chooseAttack", "CharStats::chooseAttack" },
        { "clearHoldLocation", "CharStats::clearHoldLocation" },
        { "onActivePlatoonConstructed", "ActivePlatoon::_CONSTRUCTOR" },
        { "onActivePlatoonCreated", "Faction::createNewEmptyActivePlatoon" },
        { "onArmourConstructed", "Armour::_CONSTRUCTOR" },
        { "onBaseLayoutInitialise", "wraps::BaseLayout::initialise" },
        { "onBountyConstructed", "Bounty::_CONSTRUCTOR" },
        { "onBuildModeConfirm", "BuildModeWindow::confirm" },
        { "onBuildingAddConstructionProgress", "Building::_NV_addConstructionProgress" },
        { "onBuildingAddDismantleProgress", "Building::_NV_addDismantleProgress" },
        { "onBuildingAddInternalBuilding", "Building::addAnInternalBuilding" },
        { "onBuildingBrokenChanged", "Building::_NV_setBroken" },
        { "onBuildingBuyMeCallback", "Building::_NV_buyMeCallback" },
        { "onBuildingCalculateSaleValue", "Building::calculateSaleValue" },
        { "onBuildingCanUpgrade", "Building::_NV_canUpgrade" },
        { "onBuildingConstructed", "Building::_CONSTRUCTOR" },
        { "onBuildingDestroyDoors", "Building::destroyDoors" },
        { "onBuildingIsForSale", "Building::_NV_isForSale" },
        { "onBuildingIsPublic", "Building::_NV_isPublic" },
        { "onBuildingLoadFromSerialise", "Building::_NV_loadFromSerialise" },
        { "onBuildingLoaded", "Building::_NV_onBuildingLoaded" },
        { "onBuildingNotifyConstructionComplete", "Building::_NV_notifyConstructionComplete" },
        { "onBuildingNotifyConstructionDismantling", "Building::_NV_notifyConstructionDismantling" },
        { "onBuildingNotifyEffect", "Building::_NV_notifyEffect" },
        { "onBuildingSerialise", "Building::_NV_serialise" },
        { "onBuildingSetConstructionProgress", "Building::_NV_setConstructionProgress" },
        { "onBuildingSetFaction", "Building::_NV_setFaction" },
        { "onBuildingSetFloorVisibility", "Building::setFloorVisibility" },
        { "onBuildingSetResidentSquad", "Building::setResidentSquad" },
        { "onBuildingSwitchEffects", "Building::_NV_switchEffects" },
        { "onBuildingSwitchLights", "Building::_NV_switchLights" },
        { "onBuildingUpgrade", "Building::_NV_upgrade" },
        { "onBuildingUseCheck", "Ownerships::canIUseThisBuilding" },
        { "onChainedModeChanged", "Character::setChainedMode" },
        { "onCharBodyConstructed", "CharBody::_CONSTRUCTOR" },
        { "onCharMovementConstructed", "CharMovement::_CONSTRUCTOR" },
        { "onCharMovementIsRunning", "CharMovement::isRunning" },
        { "onCharMovementIsRunningAway", "CharMovement::isRunningAway" },
        { "onCharStatsConstructed", "CharStats::_CONSTRUCTOR" },
        { "onCharStatsXpDodgeEvent", "CharStats::xpDodgeEvent" },
        { "onCharStatsXpStatEvent", "CharStats::xpStat_eventBased" },
        { "onCharacterAddGoal", "Character::addGoal" },
        { "onCharacterAddJob", "Character::addJob" },
        { "onCharacterAddOrder", "Character::addOrder" },
        { "onCharacterAnimalConstructed", "CharacterAnimal::_CONSTRUCTOR" },
        { "onCharacterConstructed", "Character::_CONSTRUCTOR" },
        { "onCharacterDeath", "Character::declareDead" },
        { "onCharacterEat", "Character::eatItem" },
        { "onCharacterEquip", "Character::_NV_equipItem" },
        { "onCharacterFactionChanged", "Character::_NV_setFaction" },
        { "onCharacterGetPickedUp", "Character::getPickedUp" },
        { "onCharacterGettingEaten", "Character::_NV_gettingEaten" },
        { "onCharacterHitByMelee", "Character::_NV_hitByMeleeAttack" },
        { "onCharacterHumanConstructed", "CharacterHuman::_CONSTRUCTOR" },
        { "onCharacterInit", "Character::_NV_init" },
        { "onCharacterKnockedOut", "MedicalSystem::knockout" },
        { "onCharacterLoadFromSerialise", "Character::_NV_loadFromSerialise" },
        { "onCharacterLoadFromSerialisePostCreationStage", "Character::_NV_loadFromSerialisePostCreationStage" },
        { "onCharacterLootCheck", "Character::_NV_isItOkForMeToLoot" },
        { "onCharacterPickupObject", "Character::pickupObject" },
        { "onCharacterRemoveJob", "Character::removeJob" },
        { "onCharacterSay", "Character::_NV_say" },
        { "onCharacterSelect", "Character::_NV_select" },
        { "onCharacterSerialise", "Character::_NV_serialise" },
        { "onCharacterStandingOrderChanged", "Character::_NV_setStandingOrder" },
        { "onCharacterTakeMoney", "Character::_NV_takeMoney" },
        { "onCharacterUnequip", "Character::_NV_unequipItem" },
        { "onCharacterUnselect", "Character::_NV_unselect" },
        { "onCharacterWakeUp", "MedicalSystem::canGetUpWakeUp" },
        { "onCharsUpdate", "GameWorld::charsUpdate" },
        { "onChooseMyClothing", "RootObjectFactory::chooseMyClothing" },
        { "onCombatClassConstructed", "CombatClass::_CONSTRUCTOR" },
        { "onCombatTechniqueDataConstructed", "CombatTechniqueData::_CONSTRUCTOR" },
        { "onCraftingBuildingAddFinishedCraftItem", "CraftingBuilding::addFinishedCraftItem" },
        { "onCraftingBuildingConstructed", "CraftingBuilding::_CONSTRUCTOR" },
        { "onCraftingBuildingDestroyProductionItem", "CraftingBuilding::destroyProductionItem" },
        { "onCraftingBuildingNewCraftingButton", "CraftingBuilding::_NV_newCraftingButton" },
        { "onCraftingBuildingNotifyCraftFailure", "CraftingBuilding::notifyCraftFailiure" },
        { "onCraftingBuildingOperate", "CraftingBuilding::_NV_operate" },
        { "onCraftingBuildingRemoveCraft", "CraftingBuilding::_removeCraft" },
        { "onCrimeWitnessed", "BountyManager::notifyCrimeWitnessed" },
        { "onCrossbowConstructed", "Crossbow::_CONSTRUCTOR" },
        { "onDamagesConstructed", "Damages::_CONSTRUCTOR" },
        { "onDataPanelLineButtonPress", "DataPanelLine_Button::pressCallback" },
        { "onDialogLineDataConstructed", "DialogLineData::_CONSTRUCTOR" },
        { "onDialogueCheckCondition", "Dialogue::_checkCondition" },
        { "onDialogueConstructed", "Dialogue::_CONSTRUCTOR" },
        { "onDialogueDoActions", "Dialogue::_doActions" },
        { "onDialogueEndDialogue", "Dialogue::endDialogue" },
        { "onDialogueEndPlayerConversation", "Dialogue::_endPlayerConversation" },
        { "onDialogueSay", "Dialogue::say" },
        { "onDialogueSendEvent", "Dialogue::sendEvent" },
        { "onDialogueStartConversation", "Dialogue::startConversation" },
        { "onDialogueStartPlayerConversation", "Dialogue::startPlayerConversation" },
        { "onDialogueStopEvent", "Dialogue::stopEvent" },
        { "onDialogueWindowShow", "DialogueWindow::show" },
        { "onDoorStuffCloseDoor", "DoorStuff::closeDoor" },
        { "onDoorStuffConstructed", "DoorStuff::_CONSTRUCTOR" },
        { "onDoorStuffHitByMeleeAttack", "DoorStuff::_NV_hitByMeleeAttack" },
        { "onDoorStuffLockDoor", "DoorStuff::lockDoor" },
        { "onDoorStuffOpenDoor", "DoorStuff::openDoor" },
        { "onDoorStuffSetDoorState", "DoorStuff::setDoorState" },
        { "onDoorStuffUnlockDoor", "DoorStuff::unlockDoor" },
        { "onFactionChooseRace", "Faction::chooseARace" },
        { "onFactionConstructed", "Faction::_CONSTRUCTOR" },
        { "onFactionEncountered", "PlayerInterface::encounterFaction" },
        { "onFactionGetBuildingReplacement", "Faction::getBuildingReplacement" },
        { "onFactionLeaderConstructed", "FactionLeader::_CONSTRUCTOR" },
        { "onFactionRelationsAffected", "FactionRelations::affectRelations" },
        { "onFactionRelationsConstructed", "FactionRelations::_CONSTRUCTOR" },
        { "onFactionUniqueSquadManagerConstructed", "FactionUniqueSquadManager::_CONSTRUCTOR" },
        { "onFarmBuildingConstructed", "FarmBuilding::_CONSTRUCTOR" },
        { "onFarmBuildingDestroyAPlant", "FarmBuilding::destroyAPlant" },
        { "onFarmBuildingEat", "FarmBuilding::eat" },
        { "onFarmBuildingOperate", "FarmBuilding::_NV_operate" },
        { "onFurnaceBuildingConstructed", "FurnaceBuilding::_CONSTRUCTOR" },
        { "onFurnaceBuildingOperate", "FurnaceBuilding::_NV_operate" },
        { "onGatewayBuildingConstructed", "GatewayBuilding::_CONSTRUCTOR" },
        { "onGearConstructed", "Gear::_CONSTRUCTOR" },
        { "onGeneratorBuildingConstructed", "GeneratorBuilding::_CONSTRUCTOR" },
        { "onGetFencingChance", "Character::getFencingSuccessChance" },
        { "onGetStat", "CharStats::getStat" },
        { "onInventoryAddItem", "Inventory::_NV_addItem" },
        { "onInventoryAddTradePartner", "InventoryGUI::addTradePartner" },
        { "onInventoryConstructed", "Inventory::_CONSTRUCTOR" },
        { "onInventoryDropItem", "Inventory::_NV_dropItem" },
        { "onInventoryGUIFencingConfirmation", "InventoryGUI::fencingConfirmationCallback" },
        { "onInventoryGetBestFoodItem", "Inventory::getBestFoodItem" },
        { "onInventoryGetSectionOfType", "Inventory::getSectionOfType" },
        { "onInventoryItemBaseConstructed", "InventoryItemBase::_CONSTRUCTOR" },
        { "onInventoryRemoveItem", "Inventory::_NV_removeItemDontDestroy_returnsItem" },
        { "onInventorySectionAddItem", "Inventory::_NV__sectionAddItemCallback" },
        { "onInventorySectionRemoveItem", "Inventory::_NV__sectionRemoveItemCallback" },
        { "onInventorySectionUpdateItem", "Inventory::_NV__sectionUpdateItemCallback" },
        { "onItemBought", "Inventory::buyItem" },
        { "onItemConstructed", "Item::_CONSTRUCTOR" },
        { "onItemGetValueSingle", "InventoryItemBase::getValueSingle" },
        { "onItemStolen", "Item::_NV_notifyTheftFrom" },
        { "onKeyDown", "InputHandler::keyDownEvent" },
        { "onLightBuildingConstructed", "LightBuilding::_CONSTRUCTOR" },
        { "onLimbAmputated", "MedicalSystem::amputate" },
        { "onLockedArmourConstructed", "LockedArmour::_CONSTRUCTOR" },
        { "onManagementScreenMessageAdded", "ManagementScreen::addMessage" },
        { "onMedicalSystemConstructed", "MedicalSystem::_CONSTRUCTOR" },
        { "onOrdersPanelBlockModeButton", "OrdersPanel::blockmodeButton" },
        { "onOrdersPanelChaseButton", "OrdersPanel::chaseButtonCallback" },
        { "onOrdersPanelHoldButton", "OrdersPanel::holdButtonCallback" },
        { "onOrdersPanelLiftButton", "OrdersPanel::liftButton" },
        { "onOrdersPanelMedicButton", "OrdersPanel::medicButton" },
        { "onOrdersPanelPassiveButton", "OrdersPanel::passiveButtonCallback" },
        { "onOrdersPanelProspectingButton", "OrdersPanel::prospectingButton" },
        { "onOrdersPanelTauntButton", "OrdersPanel::tauntButtonCallback" },
        { "onPlatoonConstructed", "Platoon::_CONSTRUCTOR" },
        { "onPlatoonDestroyed", "Faction::destroyPlatoon" },
        { "onPlatoonIBuyIllegalGoods", "Platoon::iBuyIllegalGoods" },
        { "onPlatoonIBuyStolenGoods", "Platoon::iBuyStolenGoods" },
        { "onPlatoonLoadFromSerialise", "Platoon::_NV_loadFromSerialise" },
        { "onPlatoonMemberAdded", "ActivePlatoon::_NV_addActiveObject" },
        { "onPlatoonMemberRemoved", "ActivePlatoon::_NV_removeObject" },
        { "onPlatoonTaskComplete", "Platoon::taskIsComplete" },
        { "onPlayerActivateCharacterEditMode", "PlayerInterface::activateCharacterEditMode" },
        { "onPlayerAddJobSelectedCharacters", "PlayerInterface::addJobSelectedCharacters" },
        { "onPlayerAddOrderSelectedCharacters", "PlayerInterface::addOrderSelectedCharacters" },
        { "onPlayerCreateSquad", "PlayerInterface::createSquad" },
        { "onPlayerLoadFromSerialise", "PlayerInterface::loadFromSerialise" },
        { "onPlayerOrderGiven", "PlayerInterface::newPlayerTaskSelectedCharacters" },
        { "onPlayerRecruit", "PlayerInterface::recruit" },
        { "onPlayerSelectObject", "PlayerInterface::selectObject" },
        { "onPlayerSerialise", "PlayerInterface::serialise" },
        { "onPlayerStealCheck", "Character::_NV_ImStealingDoYouNotice" },
        { "onPreviewBuildingConstructed", "PreviewBuilding::_CONSTRUCTOR" },
        { "onPreviewBuildingPlaceFinalPreviewBuilding", "PreviewBuilding::_NV_placeFinalPreviewBuilding" },
        { "onPreviewBuildingPlacePreview", "PreviewBuilding::_NV_placePreview" },
        { "onPreviewBuildingPlacementVerification", "PreviewBuilding::_NV_placementVerification" },
        { "onProductionBuildingConstructed", "ProductionBuilding::_CONSTRUCTOR" },
        { "onProductionBuildingOperate", "ProductionBuilding::_NV_operate" },
        { "onProsperityManagerConstructed", "ProsperityManager::_CONSTRUCTOR" },
        { "onRainCollectorBuildingConstructed", "RainCollectorBuilding::_CONSTRUCTOR" },
        { "onResearchBuildingConstructed", "ResearchBuilding::_CONSTRUCTOR" },
        { "onResearchBuildingOperate", "ResearchBuilding::_NV_operate" },
        { "onSlaveOwnerChanged", "Character::changeSlaveOwner" },
        { "onSmugglingTradeCheck", "Character::_NV_smugglingTradeCheck" },
        { "onSquadRemoved", "SquadManagementScreen::removeSquad" },
        { "onStorageBuildingConstructed", "StorageBuilding::_CONSTRUCTOR" },
        { "onSwordConstructed", "Sword::_CONSTRUCTOR" },
        { "onTitleScreenLoadGame", "TitleScreen::loadGame" },
        { "onTortureBuildingConstructed", "TortureBuilding::_CONSTRUCTOR" },
        { "onTownBaseConstructed", "TownBase::_CONSTRUCTOR" },
        { "onTownConstructed", "Town::_CONSTRUCTOR" },
        { "onTownLoadFromSerialise", "Town::_NV_loadFromSerialise" },
        { "onTurretBuildingAimAt", "TurretBuilding::aimAt" },
        { "onTurretBuildingConstructed", "TurretBuilding::_CONSTRUCTOR" },
        { "onTurretBuildingOperate", "TurretBuilding::_NV_operate" },
        { "onUseableStuffConstructed", "UseableStuff::_CONSTRUCTOR" },
        { "onUseableStuffCouldIOperate", "UseableStuff::_NV_couldIOperate" },
        { "onUseableStuffDontNeedWork", "UseableStuff::_NV_dontNeedWorkRightNow" },
        { "onUseableStuffGetCostToUse", "UseableStuff::_NV_getCostToUse" },
        { "onUseableStuffGivePower", "UseableStuff::_NV_givePower" },
        { "onUseableStuffHitByMeleeAttack", "UseableStuff::_NV_hitByMeleeAttack" },
        { "onUseableStuffOccupantChanged", "UseableStuff::occupantHandleChangedEvent" },
        { "onUseableStuffPowerSwitched", "UseableStuff::_NV_switchPowerOn" },
        { "onUseableStuffStopOperating", "UseableStuff::stopOperating" },
        { "onUseableStuffTakePowerFrom", "UseableStuff::takePowerFrom" },
        { "onUseableStuffToggleBattButton", "UseableStuff::_NV_toggleBattButton" },
        { "onUseableStuffTogglePowerButton", "UseableStuff::_NV_togglePowerButton" },
        { "onUseableStuffTryOperate", "UseableStuff::_NV_tryOperate" },
        { "onWallBuildingConstructed", "WallBuilding::_CONSTRUCTOR" },
        { "onWallBuildingHitByMeleeAttack", "WallBuilding::_NV_hitByMeleeAttack" },
        { "onWeaponConstructed", "Weapon::_CONSTRUCTOR" },
        { "onWindGeneratorBuildingConstructed", "WindGeneratorBuilding::_CONSTRUCTOR" },
        { "setHoldLocation", "CharStats::setHoldLocation" },
        { "xpEngineering", "CharStats::xpEngineering" },
        { "xpFirstAid", "CharStats::xpFirstAid" },
        { "xpLockpicking", "CharStats::xpLockpicking" },
        { "xpRunning", "CharStats::xpRunning" },
        { "xpStealth", "CharStats::xpStealth" },
        { "xpToughness_GetUpEvent", "CharStats::xpToughness_GetUpEvent" },
        { "xpToughness_PunchSomething", "CharStats::xpToughness_PunchSomething" },
        { "xpToughness_RagdollEvent", "CharStats::xpToughness_RagdollEvent" },
    };
        static const size_t g_legacyEventAliasesCount = sizeof(g_legacyEventAliases) / sizeof(g_legacyEventAliases[0]);

        struct LegacyAliasComparator
        {
            bool operator()(const LegacyEventAlias& a, const char* b) const
            {
                return strcmp(a.legacy, b) < 0;
            }
            bool operator()(const char* a, const LegacyEventAlias& b) const
            {
                return strcmp(a, b.legacy) < 0;
            }
        };

        const char* ResolveEventName(const char* rawEventName, const char* source)
        {
            if (!rawEventName || !rawEventName[0])
                return "";

            const LegacyEventAlias* first = g_legacyEventAliases;
            const LegacyEventAlias* last = g_legacyEventAliases + g_legacyEventAliasesCount;
            const LegacyEventAlias* it = std::lower_bound(first, last, rawEventName, LegacyAliasComparator());

            if (it != last && strcmp(it->legacy, rawEventName) == 0)
            {
                if (strcmp(it->legacy, it->canonical) != 0)
                {
                    std::string src = (source && source[0]) ? source : "unknown";
                    Logger::get().log(LogLevel_Warn, std::string("[EventSystem] Script '") + src +
                        "' registered legacy event '" + it->legacy + "'; please update to '" + it->canonical + "'.");
                }
                return it->canonical;
            }

            return rawEventName;
        }

        static const LegacyEventAlias g_legacyWidgetEventAliases[] = {
            { "ComboAccept", "eventComboAccept" },
            { "ComboChangePosition", "eventComboChangePosition" },
            { "EditTextChange", "eventEditTextChange" },
            { "KeyButtonPressed", "eventKeyButtonPressed" },
            { "KeyButtonReleased", "eventKeyButtonReleased" },
            { "ListChangePosition", "eventListChangePosition" },
            { "ListSelectAccept", "eventListSelectAccept" },
            { "MenuAccept", "eventMenuAccept" },
            { "MenuCtrlAccept", "eventMenuAccept" },
            { "MouseButtonClick", "eventMouseButtonClick" },
            { "MouseButtonPressed", "eventMouseButtonPressed" },
            { "MouseButtonReleased", "eventMouseButtonReleased" },
            { "MouseLostFocus", "eventMouseLostFocus" },
            { "MouseMove", "eventMouseMove" },
            { "MouseSetFocus", "eventMouseSetFocus" },
            { "MouseWheel", "eventMouseWheel" },
            { "OnClick", "eventMouseButtonClick" },
            { "OnComboAccept", "eventComboAccept" },
            { "OnComboChangePosition", "eventComboChangePosition" },
            { "OnKeyButtonPressed", "eventKeyButtonPressed" },
            { "OnKeyButtonReleased", "eventKeyButtonReleased" },
            { "OnListChangePosition", "eventListChangePosition" },
            { "OnListSelectAccept", "eventListSelectAccept" },
            { "OnMenuAccept", "eventMenuAccept" },
            { "OnMouseButtonPressed", "eventMouseButtonPressed" },
            { "OnMouseButtonReleased", "eventMouseButtonReleased" },
            { "OnMouseLostFocus", "eventMouseLostFocus" },
            { "OnMouseMove", "eventMouseMove" },
            { "OnMouseSetFocus", "eventMouseSetFocus" },
            { "OnMouseWheel", "eventMouseWheel" },
            { "OnScrollChangePosition", "eventScrollChangePosition" },
            { "OnTabChangeSelect", "eventTabChangeSelect" },
            { "OnTextChanged", "eventEditTextChange" },
            { "OnWindowButtonPressed", "eventWindowButtonPressed" },
            { "OnWindowChangeCoord", "eventWindowChangeCoord" },
            { "ScrollChangePosition", "eventScrollChangePosition" },
            { "TabChangeSelect", "eventTabChangeSelect" },
            { "WindowButtonPressed", "eventWindowButtonPressed" },
            { "WindowChangeCoord", "eventWindowChangeCoord" },
            { "change", "eventEditTextChange" },
            { "click", "eventMouseButtonClick" },
            { "comboAccept", "eventComboAccept" },
            { "comboChangePosition", "eventComboChangePosition" },
            { "editTextChange", "eventEditTextChange" },
            { "keyButtonPressed", "eventKeyButtonPressed" },
            { "keyButtonReleased", "eventKeyButtonReleased" },
            { "keyDown", "eventKeyButtonPressed" },
            { "keyUp", "eventKeyButtonReleased" },
            { "listChangePosition", "eventListChangePosition" },
            { "listSelectAccept", "eventListSelectAccept" },
            { "menuAccept", "eventMenuAccept" },
            { "mouseButtonClick", "eventMouseButtonClick" },
            { "mouseButtonPressed", "eventMouseButtonPressed" },
            { "mouseButtonReleased", "eventMouseButtonReleased" },
            { "mouseDown", "eventMouseButtonPressed" },
            { "mouseLostFocus", "eventMouseLostFocus" },
            { "mouseMove", "eventMouseMove" },
            { "mouseOut", "eventMouseLostFocus" },
            { "mouseOver", "eventMouseSetFocus" },
            { "mouseSetFocus", "eventMouseSetFocus" },
            { "mouseUp", "eventMouseButtonReleased" },
            { "mouseWheel", "eventMouseWheel" },
            { "onClick", "eventMouseButtonClick" },
            { "onComboAccept", "eventComboAccept" },
            { "onComboChangePosition", "eventComboChangePosition" },
            { "onKeyButtonPressed", "eventKeyButtonPressed" },
            { "onKeyButtonReleased", "eventKeyButtonReleased" },
            { "onListChangePosition", "eventListChangePosition" },
            { "onListSelectAccept", "eventListSelectAccept" },
            { "onMenuAccept", "eventMenuAccept" },
            { "onMouseButtonPressed", "eventMouseButtonPressed" },
            { "onMouseButtonReleased", "eventMouseButtonReleased" },
            { "onMouseLostFocus", "eventMouseLostFocus" },
            { "onMouseMove", "eventMouseMove" },
            { "onMouseSetFocus", "eventMouseSetFocus" },
            { "onMouseWheel", "eventMouseWheel" },
            { "onScrollChangePosition", "eventScrollChangePosition" },
            { "onTabChangeSelect", "eventTabChangeSelect" },
            { "onTextChanged", "eventEditTextChange" },
            { "onWindowButtonPressed", "eventWindowButtonPressed" },
            { "onWindowChangeCoord", "eventWindowChangeCoord" },
            { "scrollChangePosition", "eventScrollChangePosition" },
            { "tabChangeSelect", "eventTabChangeSelect" },
            { "windowButtonPressed", "eventWindowButtonPressed" },
            { "windowChangeCoord", "eventWindowChangeCoord" },
        };
        static const size_t g_legacyWidgetEventAliasesCount = sizeof(g_legacyWidgetEventAliases) / sizeof(g_legacyWidgetEventAliases[0]);

        const char* ResolveWidgetEventName(const char* rawEventName, const char* source)
        {
            if (!rawEventName || !rawEventName[0])
                return "";

            const LegacyEventAlias* first = g_legacyWidgetEventAliases;
            const LegacyEventAlias* last = g_legacyWidgetEventAliases + g_legacyWidgetEventAliasesCount;
            const LegacyEventAlias* it = std::lower_bound(first, last, rawEventName, LegacyAliasComparator());

            if (it != last && strcmp(it->legacy, rawEventName) == 0)
            {
                if (strcmp(it->legacy, it->canonical) != 0)
                {
                    std::string src = (source && source[0]) ? source : "unknown";
                    Logger::get().log(LogLevel_Warn, std::string("[MyGUI] Script '") + src +
                        "' registered legacy widget event '" + it->legacy + "'; please update to '" + it->canonical + "'.");
                }
                return it->canonical;
            }

            return rawEventName;
        }

        namespace
        {
            // ========================================================================
            // Legacy enum aliases
            // ========================================================================

            struct LegacyEnumDefinition
            {
                const char* canonicalPath;
                const char* memberAliases;
                const char* legacyPaths;
            };

            // Maps legacy enum names and member aliases to their canonical C++ forms.
            // memberAliases uses "legacy=canonical;...". legacyPaths uses ";" separators.
            static const LegacyEnumDefinition s_legacyEnumDefinitions[] = {
                { "AppearanceManager.DataCategory.Enum", "", "AppearanceManager.DataCategory;AppearanceManager_DataCategory" },
                { "AppearanceManager.Gender.Enum", "", "AppearanceManager.Gender;AppearanceManager_Gender;Gender" },
                { "ArmourClass", "CLOTH=GEAR_CLOTH;HEAVY=GEAR_HEAVY;LIGHT=GEAR_LIGHT;MAX=GEAR_MAX;MEDIUM=GEAR_MEDIUM", "" },
                { "AttackDirection.Enum", "", "AttackDirection" },
                { "AttachSlot", "BACK=ATTACH_BACK;BACKPACK=ATTACH_BACKPACK;BEARD=ATTACH_BEARD;BELT=ATTACH_BELT;BODY=ATTACH_BODY;BOOTS=ATTACH_BOOTS;EYES=ATTACH_EYES;GLOVES=ATTACH_GLOVES;HAIR=ATTACH_HAIR;HAT=ATTACH_HAT;LEFT_ARM=ATTACH_LEFT_ARM;LEFT_LEG=ATTACH_LEFT_LEG;LEGS=ATTACH_LEGS;NECK=ATTACH_NECK;NONE=ATTACH_NONE;RIGHT_ARM=ATTACH_RIGHT_ARM;RIGHT_LEG=ATTACH_RIGHT_LEG;SHIRT=ATTACH_SHIRT;WEAPON=ATTACH_WEAPON", "" },
                { "KenshiLib.BinaryVersion.KenshiPlatform", "", "BinaryVersion.KenshiPlatform;BinaryVersion_KenshiPlatform;KenshiPlatform" },
                { "BuildingClassType", "CRAFTING=BCTYPE_CRAFTING;DOOR=BCTYPE_DOOR;FARM=BCTYPE_FARM;FLUFF=BCTYPE_FLUFF;GATEWAY=BCTYPE_GATEWAY;ITEM_FURNACE=BCTYPE_ITEM_FURNACE;LIGHT=BCTYPE_LIGHT;PRODUCTION=BCTYPE_PRODUCTION;RESEARCH=BCTYPE_RESEARCH;SHELL_WITH_INTERIOR=BCTYPE_SHELL_WITH_INTERIOR;STORAGE=BCTYPE_STORAGE;TURRET=BCTYPE_TURRET;USABLE=BCTYPE_USABLE;WALL=BCTYPE_WALL", "" },
                { "BuildingDesignation", "ARMOURY=BD_ARMOURY;BAR=BD_BAR;BARRACKS=BD_BARRACKS;HOSPITAL=BD_HOSPITAL;HQ=BD_HQ;NONE=BD_NONE;PRISON=BD_PRISON;RESIDENTIAL=BD_RESIDENTIAL;RESIDENTIAL_SMALL=BD_RESIDENTIAL_SMALL;SHOP=BD_SHOP;SLAVE_STORAGE=BD_SLAVE_STORAGE;TREASURE=BD_TREASURE", "" },
                { "BuildingFunction", "ANY=BF_ANY;BATTERY=BF_BATTERY;BED=BF_BED;CAGE=BF_CAGE;CHAIR=BF_CHAIR;CORPSE_DISPOSAL=BF_CORPSE_DISPOSAL;CRAFTING=BF_CRAFTING;DOOR=BF_DOOR;ENGINE=BF_ENGINE;FLUFF=BF_FLUFF;GATE=BF_GATE;GENERAL_STORAGE=BF_GENERAL_STORAGE;GENERATOR=BF_GENERATOR;ITEM_FURNACE=BF_ITEM_FURNACE;LIGHT=BF_LIGHT;LIQUID_TANK=BF_LIQUID_TANK;MINE=BF_MINE;MINE_NATURAL=BF_MINE_NATURAL;RAIN_COLLECTOR=BF_RAIN_COLLECTOR;REFINERY=BF_REFINERY;RESEARCH=BF_RESEARCH;RESOURCE_STORAGE=BF_RESOURCE_STORAGE;SHELL_WITH_INTERIOR=BF_SHELL_WITH_INTERIOR;SHOP=BF_SHOP;SKELETON_BED=BF_SKELETON_BED;STEERING=BF_STEERING;TABLE=BF_TABLE;THRONE=BF_THRONE;TRAINING=BF_TRAINING;TURRET=BF_TURRET;WALL=BF_WALL", "" },
                { "BuildingPlacementGroundType.Enum", "", "BuildingPlacementGroundType" },
                { "Character.CharMessage", "CAGE=CHARMESSAGE_CAGE;CARRY=CHARMESSAGE_CARRY;NONE=CHARMESSAGE_NONE", "CharMessage" },
                { "Character.DisguiseGUIFeedback", "I_HATE_YOU=DGF_I_HATE_YOU;MY_SLAVE=DGF_MY_SLAVE;SAME_FACTION=DGF_SAME_FACTION", "DisguiseGUIFeedback" },
                { "CharacterEditMode", "DEBUG=EDIT_DEBUG;MIDGAME=EDIT_MIDGAME;NEWGAME=EDIT_NEWGAME", "CharacterEditWindow_CharacterEditMode" },
                { "CharacterPerceptionTags_LongTerm", "DEFEATED_MY_SQUAD_ONCE=LT_DEFEATED_MY_SQUAD_ONCE;FREED_ME=LT_FREED_ME;FRIENDLY_AQUAINTANCE=LT_FRIENDLY_AQUAINTANCE;I_SCREWED_THIS_GUY=LT_I_SCREWED_THIS_GUY;KILLED_MY_FRIEND=LT_KILLED_MY_FRIEND;MAX=LT_MAX;MY_CAPTOR=LT_MY_CAPTOR;MY_INTRUDER=LT_MY_INTRUDER;MY_LIFESAVER=LT_MY_LIFESAVER;NONE=LT_NONE;SQUAD_LOST_TO_ME_ONCE=LT_SQUAD_LOST_TO_ME_ONCE;STOLE_FROM_ME=LT_STOLE_FROM_ME", "" },
                { "CharacterPerceptionTags_ShortTerm", "AGGRESSOR=ST_AGGRESSOR;CRIMINAL=ST_CRIMINAL;HAS_BEEN_LOOTED=ST_HAS_BEEN_LOOTED;INTRUDER=ST_INTRUDER;NONE=ST_NONE;PRISONER=ST_PRISONER;TEMPORARY_ALLY=ST_TEMPORARY_ALLY;TEMPORARY_ENEMY=ST_TEMPORARY_ENEMY", "" },
                { "CharacterStatsWindow.StatGroup.Group", "", "CharacterStatsWindow.StatGroup;StatGroup" },
                { "CharacterTypeEnum", "ADVENTURER=OT_ADVENTURER;BANDIT=OT_BANDIT;CIVILIAN=OT_CIVILIAN;DIPLOMAT=OT_DIPLOMAT;END=OT_END;LAW_ENFORCEMENT=OT_LAW_ENFORCEMENT;MILITARY=OT_MILITARY;NONE=OT_NONE;SLAVE=OT_SLAVE;SLAVER=OT_SLAVER;TRADER=OT_TRADER", "CharacterType" },
                { "CharStats.DeadTimeState", "", "CharStats_DeadTimeState;DeadTimeState" },
                { "CharStats.GUIStatsDisplayMode", "MARTIALARTIST=GUI_STATS_MARTIALARTIST;NORMAL=GUI_STATS_NORMAL", "CharStats_GUIStatsDisplayMode;GUIStatsDisplayMode" },
                { "ComparisonEnum", "EQUALS=CE_EQUALS;LESS_THAN=CE_LESS_THAN;MORE_THAN=CE_MORE_THAN", "Comparison" },
                { "CrimeEnum", "ASSAULT=CRIME_ASSAULT;ASSAULT_VIP=CRIME_ASSAULT_VIP;END=CRIME_END;ENSLAVING=CRIME_ENSLAVING;ESCAPE_PRISON=CRIME_ESCAPE_PRISON;FARM_EATING=CRIME_FARM_EATING;FENCING=CRIME_FENCING;KIDNAPPING=CRIME_KIDNAPPING;LOCKPICKING=CRIME_LOCKPICKING;LOOTING=CRIME_LOOTING;MURDER=CRIME_MURDER;NONE=CRIME_NONE;SLAVE_FREEING=CRIME_SLAVE_FREEING;SMUGGLING=CRIME_SMUGGLING;STEALING=CRIME_STEALING;TERRORISM=CRIME_TERRORISM;TRESSPASSING=CRIME_TRESSPASSING;UNIFORM_THEFT=CRIME_UNIFORM_THEFT", "Crime" },
                { "CropType", "ARID=CROP_ARID;GREEN=CROP_GREEN;NULL=CROP_NULL;SWAMP=CROP_SWAMP", "" },
                { "CursorType", "ATTACK=ATTACK_CURSOR;BUILD=BUILD_CURSOR;BUY_HOUSE=BUY_HOUSE_CURSOR;DEFAULT=DEFAULT_CURSOR;DOOR_ESCAPE=DOOR_ESCAPE_CURSOR;GREEN=GREEN_CURSOR;GUARD=GUARD_CURSOR;HAND=HAND_CURSOR;INVALID_MOVEMENT=INVALID_MOVEMENT_CURSOR;KNOCKOUT=KNOCKOUT_CURSOR;LIFT=LIFT_CURSOR;LIGHT=LIGHT_CURSOR;LOCKED=LOCKED_CURSOR;LOOT=LOOT_CURSOR;LOOT_RED=LOOT_CURSOR_RED;MEDIC=MEDIC_CURSOR;MINE=MINE_CURSOR;OPEN_DOOR=OPEN_DOOR_CURSOR;PICK_LOCK=PICK_LOCK_CURSOR;PICKUP_ITEM=PICKUP_ITEM_CURSOR;REPAIR=REPAIR_CURSOR;SPECIAL_TALK=SPECIAL_TALK_CURSOR;STEAL=STEAL_CURSOR;TALK=TALK_CURSOR;TRADER=TRADER_CURSOR;USE=USE_CURSOR", "" },
                { "CutDirection", "DEFAULT=CUT_DEFAULT;DOWNWARD=CUT_DOWNWARD;LEFT=CUT_LEFT;PIERCED=CUT_PIERCED;REAR_DOWNWARD=CUT_REAR_DOWNWARD;REAR_LEFT=CUT_REAR_LEFT;REAR_RIGHT=CUT_REAR_RIGHT;RIGHT=CUT_RIGHT;THRUST=CUT_THRUST;UPWARDS=CUT_UPWARDS", "" },
                { "DataObjectContainer.GroupType", "", "GroupType" },
                { "DataPanelLine.LineType", "BASE=DPL_BASE;BUTTON=DPL_BUTTON;CHECK=DPL_CHECK;CUSTOM=DPL_CUSTOM;DROPBOX=DPL_DROPBOX;EDIT=DPL_EDIT;FACTION=DPL_FACTION;MEDICAL=DPL_MEDICAL;PROGRESS=DPL_PROGRESS;RESEARCH=DPL_RESEARCH;SLIDER=DPL_SLIDER;TEXT=DPL_TEXT;TEXT_EDIT=DPL_TEXT_EDIT", "DataPanelsLineType" },
                { "DialogActionEnum", "AFFECT_RELATIONS=DA_AFFECT_RELATIONS;AFFECT_REPUTATION=DA_AFFECT_REPUTATION;ARREST_TARGET=DA_ARREST_TARGET;ARREST_TARGETS_CARRIED_PERSON=DA_ARREST_TARGETS_CARRIED_PERSON;ASSAULT_PHASE=DA_ASSAULT_PHASE;ASSIGN_BOUNTY=DA_ASSIGN_BOUNTY;ATTACK_CHASE_FOREVER=DA_ATTACK_CHASE_FOREVER;ATTACK_IF_NO_COEXIST=DA_ATTACK_IF_NO_COEXIST;ATTACK_STAY_NEAR_HOME=DA_ATTACK_STAY_NEAR_HOME;ATTACK_TOWN=DA_ATTACK_TOWN;CHARACTER_EDITOR=DA_CHARACTER_EDITOR;CLEAR_AI=DA_CLEAR_AI;CLEAR_BOUNTY=DA_CLEAR_BOUNTY;CRIME_ALARM=DA_CRIME_ALARM;DECLARE_WAR=DA_DECLARE_WAR;END=DA_END;END_WAR=DA_END_WAR;ENSLAVE_TARGETS_CARRIED_PERSON=DA_ENSLAVE_TARGETS_CARRIED_PERSON;FLAG_TEMP_ALLY=DA_FLAG_TEMP_ALLY;FLAG_TEMP_ENEMY=DA_FLAG_TEMP_ENEMY;FOLLOW_WHILE_TALKING=DA_FOLLOW_WHILE_TALKING;FORCE_SPEECH_TIMER=DA_FORCE_SPEECH_TIMER;FREE_TARGET_SLAVE=DA_FREE_TARGET_SLAVE;GIVE_MONEY=DA_GIVE_MONEY;GIVE_TARGET_MY_SLAVES=DA_GIVE_TARGET_MY_SLAVES;GO_HOME=DA_GO_HOME;INCREASE_FACTION_RANK=DA_INCREASE_FACTION_RANK;JOIN_SQUAD_FAST=DA_JOIN_SQUAD_FAST;JOIN_SQUAD_WITH_EDIT=DA_JOIN_SQUAD_WITH_EDIT;KNOCKOUT=DA_KNOCKOUT;LOCK_THIS_DIALOG=DA_LOCK_THIS_DIALOG;MAKE_TARGET_RUN_FASTER=DA_MAKE_TARGET_RUN_FASTER;MASSIVE_ALARM=DA_MASSIVE_ALARM;MATES_KILL_ME=DA_MATES_KILL_ME;MERGE_WITH_SIMILAR_SQUADS=DA_MERGE_WITH_SIMILAR_SQUADS;NONE=DA_NONE;OPEN_NEAREST_GATE=DA_OPEN_NEAREST_GATE;PAY_BOUNTY=DA_PAY_BOUNTY;PLAYER_SELL_PRISONERS=DA_PLAYER_SELL_PRISONERS;PLAYER_SURRENDER_MEMBER_DIFFERENT_RACE=DA_PLAYER_SURRENDER_MEMBER_DIFFERENT_RACE;REMEMBER_CHARACTER=DA_REMEMBER_CHARACTER;REMOVE_SLAVE_STATUS=DA_REMOVE_SLAVE_STATUS;RETREAT_PHASE=DA_RETREAT_PHASE;RUN_AWAY=DA_RUN_AWAY;SEPARATE_TO_MY_OWN_SQUAD=DA_SEPARATE_TO_MY_OWN_SQUAD;SUMMON_MY_SQUAD=DA_SUMMON_MY_SQUAD;TAG_ESCAPED_SLAVE=DA_TAG_ESCAPED_SLAVE;TAKE_MONEY=DA_TAKE_MONEY;TALK_TO_LEADER=DA_TALK_TO_LEADER;THUG_HUNTER=DA_THUG_HUNTER;TRADE=DA_TRADE;VICTORY_PHASE=DA_VICTORY_PHASE", "DialogueAction" },
                { "DialogConditionEnum", "BOUNTY_AMOUNT_ACTUAL=DC_BOUNTY_AMOUNT_ACTUAL;BOUNTY_AMOUNT_PERCEIVED=DC_BOUNTY_AMOUNT_PERCEIVED;BROKEN_ARM=DC_BROKEN_ARM;BROKEN_LEG=DC_BROKEN_LEG;BUILDING_IS_CLOSED_AND_SECURED=DC_BUILDING_IS_CLOSED_AND_SECURED;CAN_AFFORD_BOUNTY=DC_CAN_AFFORD_BOUNTY;CARRYING_BOUNTY_ALIVE=DC_CARRYING_BOUNTY_ALIVE;CARRYING_BOUNTY_DEAD=DC_CARRYING_BOUNTY_DEAD;CARRYING_SOMEONE_TO_ENSLAVE=DC_CARRYING_SOMEONE_TO_ENSLAVE;COPS_AROUND=DC_COPS_AROUND;DAMAGED_HEAD=DC_DAMAGED_HEAD;END=DC_END;FACTION_RANK=DC_FACTION_RANK;FACTION_VARIABLE=DC_FACTION_VARIABLE;HAS_A_BASE_NEARBY=DC_HAS_A_BASE_NEARBY;HAS_AI_CONTRACT=DC_HAS_AI_CONTRACT;HAS_ILLEGAL_ITEM=DC_HAS_ILLEGAL_ITEM;HAS_ROBOT_LIMBS=DC_HAS_ROBOT_LIMBS;HAS_TAG=DC_HAS_TAG;I_HATE_THIS_GUY=DC_I_HATE_THIS_GUY;I_LOVE_THIS_GUY=DC_I_LOVE_THIS_GUY;I_SHOULD_HELP_THIS_GUY=DC_I_SHOULD_HELP_THIS_GUY;I_SHOULD_SCREW_THIS_GUY_OVER=DC_I_SHOULD_SCREW_THIS_GUY_OVER;IM_UNARMED=DC_IM_UNARMED;IMPRISONED_BY_OTHER=DC_IMPRISONED_BY_OTHER;IMPRISONED_BY_TARGET=DC_IMPRISONED_BY_TARGET;IMPRISONMENT_IS_DEATHROW=DC_IMPRISONMENT_IS_DEATHROW;IN_A_NON_PLAYER_TOWN=DC_IN_A_NON_PLAYER_TOWN;IN_A_PLAYER_TOWN=DC_IN_A_PLAYER_TOWN;IN_COMBAT=DC_IN_COMBAT;IN_MY_BUILDING=DC_IN_MY_BUILDING;IS_A_TRADER=DC_IS_A_TRADER;IS_ALLY=DC_IS_ALLY;IS_DEAD=DC_IS_DEAD;IS_ENEMY=DC_IS_ENEMY;IS_ESCAPED_SLAVE=DC_IS_ESCAPED_SLAVE;IS_FEMALE=DC_IS_FEMALE;IS_IMPRISONED=DC_IS_IMPRISONED;IS_IN_LOCKED_CAGE=DC_IS_IN_LOCKED_CAGE;IS_INDOORS=DC_IS_INDOORS;IS_KO=DC_IS_KO;IS_LEADER=DC_IS_LEADER;IS_NEARLY_KO=DC_IS_NEARLY_KO;IS_OUTNUMBERED=DC_IS_OUTNUMBERED;IS_PLAYER=DC_IS_PLAYER;IS_RECRUITABLE=DC_IS_RECRUITABLE;IS_RUNNING=DC_IS_RUNNING;IS_SAME_RACE_AS_ME=DC_IS_SAME_RACE_AS_ME;IS_SLAVE=DC_IS_SLAVE;IS_SNEAKING=DC_IS_SNEAKING;MET_TARGET_BEFORE=DC_MET_TARGET_BEFORE;MIXED_GENDER_GROUP=DC_MIXED_GENDER_GROUP;MY_MISSION_IS_FRIENDLY=DC_MY_MISSION_IS_FRIENDLY;NEARLY_KO=DC_NEARLY_KO;NONE=DC_NONE;NUM_BACKPACKS=DC_NUM_BACKPACKS;NUM_DIALOG_EVENT_REPEATS=DC_NUM_DIALOG_EVENT_REPEATS;PERSONALITY_TAG=DC_PERSONALITY_TAG;PLAYER_TECH_LEVEL=DC_PLAYER_TECH_LEVEL;PLAYERMONEY=DC_PLAYERMONEY;PLAYERS_BEST_TOWN_LEVEL=DC_PLAYERS_BEST_TOWN_LEVEL;RELATIONS=DC_RELATIONS;REPUTATION=DC_REPUTATION;SQUAD_IS_DOWN=DC_SQUAD_IS_DOWN;SQUAD_ONLY_ANIMALS=DC_SQUAD_ONLY_ANIMALS;SQUAD_SIZE=DC_SQUAD_SIZE;STARVING=DC_STARVING;STRONGER_THAN_ME=DC_STRONGER_THAN_ME;TARGET_CHARACTER_EXISTS=DC_TARGET_CHARACTER_EXISTS;TARGET_IN_TALKING_RANGE=DC_TARGET_IN_TALKING_RANGE;TARGET_IS_MY_MISSION_TARGET=DC_TARGET_IS_MY_MISSION_TARGET;TARGET_IS_SLAVE_OF_MY_FACTION=DC_TARGET_IS_SLAVE_OF_MY_FACTION;TARGET_LAST_SEEN_X_HOURS_AGO=DC_TARGET_LAST_SEEN_X_HOURS_AGO;TOWN_HAS_FORTIFICATIONS_WALLS=DC_TOWN_HAS_FORTIFICATIONS_WALLS;TOWN_LEVEL_CURRENT_LOCATION=DC_TOWN_LEVEL_CURRENT_LOCATION;TOWN_WALLS_LOCKED_UP=DC_TOWN_WALLS_LOCKED_UP;USING_MY_TRAINING_EQUIPMENT=DC_USING_MY_TRAINING_EQUIPMENT;WEAKER_THAN_ME=DC_WEAKER_THAN_ME;WEARING_LOCKED_SHACKLES=DC_WEARING_LOCKED_SHACKLES;WITHIN_TOWN_WALLS=DC_WITHIN_TOWN_WALLS", "DialogCondition" },
                { "Dialogue.DT_MSG", "CLEAR_RESPONSES=DT_CLEAR_RESPONSES;CLOSEWINDOW=DT_CLOSEWINDOW;END_DIALOG=DT_END_DIALOG;NONE=DT_NONE;OPENWINDOW=DT_OPENWINDOW;SET_NPC_REPLY=DT_SET_NPC_REPLY;SET_RESPONSES=DT_SET_RESPONSES", "Dialogue_DT_MSG;DT_MSG" },
                { "DoorState", "CLOSED=DOORSTATE_CLOSED;CLOSING=DOORSTATE_CLOSING;OPEN=DOORSTATE_OPEN;OPENING=DOORSTATE_OPENING", "" },
                { "DoorStuff.DoorStateInitial", "", "DoorStateInitial" },
                { "EffectType.Enum", "", "EffectType" },
                { "EventTriggerEnum", "______=EV_______;ACID_FEET=EV_ACID_FEET;ACID_RAIN=EV_ACID_RAIN;ACID_WATER=EV_ACID_WATER;ALMOST_WOKE_UP=EV_ALMOST_WOKE_UP;ANNOUNCEMENT=EV_ANNOUNCEMENT;ASSASSINATION_FAILED=EV_ASSASSINATION_FAILED;BAR_TALK=EV_BAR_TALK;BEING_HEALED_FINISHED=EV_BEING_HEALED_FINISHED;BEING_HEALED_START=EV_BEING_HEALED_START;BETRAYAL=EV_BETRAYAL;BOUGHT_ME_FROM_SLAVERY=EV_BOUGHT_ME_FROM_SLAVERY;BOUNTY_SPOTTED=EV_BOUNTY_SPOTTED;BURNING=EV_BURNING;CONTRACT_JOB_ENDED=EV_CONTRACT_JOB_ENDED;CROWD_TRIGGERED=EV_CROWD_TRIGGERED;EATING_MY_CROPS=EV_EATING_MY_CROPS;EATING_SOMETHING_SOUNDS=EV_EATING_SOMETHING_SOUNDS;ENTER_BIOME=EV_ENTER_BIOME;ENTER_TOWN=EV_ENTER_TOWN;ESCAPED_EX_SLAVE_SPOTTED=EV_ESCAPED_EX_SLAVE_SPOTTED;ESCAPED_PRISONER_SPOTTED=EV_ESCAPED_PRISONER_SPOTTED;ESCAPING_SLAVE_SPOTTED=EV_ESCAPING_SLAVE_SPOTTED;FIRSTAID_KIT_EMPTY=EV_FIRSTAID_KIT_EMPTY;GET_UP_FIGHT=EV_GET_UP_FIGHT;GET_UP_PEACE=EV_GET_UP_PEACE;GET_UP_UNNECCESSARY_FIGHT=EV_GET_UP_UNNECCESSARY_FIGHT;GIVE_UP_CHASE=EV_GIVE_UP_CHASE;HARRASSMENT_SHOUTS=EV_HARRASSMENT_SHOUTS;HEALING_OTHER_FINISHED=EV_HEALING_OTHER_FINISHED;HEALING_OTHER_START=EV_HEALING_OTHER_START;I_________=EV_I_________;I_DEFEATED_SQUAD=EV_I_DEFEATED_SQUAD;I_SEE_ALLY_PLAYER=EV_I_SEE_ALLY_PLAYER;I_SEE_ANIMAL_SQUAD=EV_I_SEE_ANIMAL_SQUAD;I_SEE_ENEMY_PLAYER=EV_I_SEE_ENEMY_PLAYER;I_SEE_ILLEGAL_PLAYER_BUILDING=EV_I_SEE_ILLEGAL_PLAYER_BUILDING;I_SEE_NEUTRAL_SQUAD=EV_I_SEE_NEUTRAL_SQUAD;I_SEE_PLAYER_NICE_BUILDING=EV_I_SEE_PLAYER_NICE_BUILDING;I_SEE_RAGDOLL=EV_I_SEE_RAGDOLL;I_SEE_UNIFORM_IMPOSTER=EV_I_SEE_UNIFORM_IMPOSTER;INTRODUCING_NEW_SLAVE=EV_INTRODUCING_NEW_SLAVE;INTRUDER_FOUND=EV_INTRUDER_FOUND;KIDNAPPING_MY_ALLY=EV_KIDNAPPING_MY_ALLY;LAUNCH_ATTACK=EV_LAUNCH_ATTACK;LOOTING_EVERYTHING=EV_LOOTING_EVERYTHING;LOOTING_WEAPON_ONLY=EV_LOOTING_WEAPON_ONLY;LOST_ARM=EV_LOST_ARM;LOST_LEG=EV_LOST_LEG;MARKED_FOR_DEATH=EV_MARKED_FOR_DEATH;MAX=EV_MAX;NONE=EV_NONE;PLAYER_TALK_TO_ME=EV_PLAYER_TALK_TO_ME;POISON_GAS=EV_POISON_GAS;PRISONER_FREE_TO_GO=EV_PRISONER_FREE_TO_GO;RECAPTURED_A_SLAVE=EV_RECAPTURED_A_SLAVE;SCREAMING_TORTURE=EV_SCREAMING_TORTURE;SHOO_FROM_MY_BUILDING=EV_SHOO_FROM_MY_BUILDING;SHOUT_AT_SLAVE_WORKER=EV_SHOUT_AT_SLAVE_WORKER;SLAVE_DELIVERY=EV_SLAVE_DELIVERY;SLAVE_ESCAPE_OPPORTUNITY_ALONE=EV_SLAVE_ESCAPE_OPPORTUNITY_ALONE;SLAVE_ESCAPE_OPPORTUNITY_SAVIOR=EV_SLAVE_ESCAPE_OPPORTUNITY_SAVIOR;SPEECH_INTERRUPTED_ATTACKED_BY_STRANGERS=EV_SPEECH_INTERRUPTED_ATTACKED_BY_STRANGERS;SPEECH_INTERRUPTED_ATTACKED_BY_TARGET=EV_SPEECH_INTERRUPTED_ATTACKED_BY_TARGET;SQUAD_BROKEN=EV_SQUAD_BROKEN;TAKEN_OVER_PLAYER_TOWN=EV_TAKEN_OVER_PLAYER_TOWN;UNLOCK_MY_CAGE_ATTEMPT=EV_UNLOCK_MY_CAGE_ATTEMPT;UNLOCK_MY_CAGE_OR_SHACKLES=EV_UNLOCK_MY_CAGE_OR_SHACKLES;USING_MY_TRAINING_EQUIPMENT=EV_USING_MY_TRAINING_EQUIPMENT;WINDY=EV_WINDY;WITNESS_GENERIC_ASSAULT=EV_WITNESS_GENERIC_ASSAULT;WITNESS_LOOTING_ALLY=EV_WITNESS_LOOTING_ALLY;WITNESS_THIEF_OR_LOCKPICK=EV_WITNESS_THIEF_OR_LOCKPICK;WORSHIPING_SOMETHING=EV_WORSHIPING_SOMETHING", "EventTrigger" },
                { "FactionRelations.FactionEvent", "", "FactionEvent" },
                { "GameData.DataType", "", "GameDataDataType" },
                { "GameWorld.SysMessageEnum", "", "SysMessageEnum" },
                { "GroundType", "CONCRETE=GROUND_CONCRETE;DIRT=GROUND_DIRT;GRASS=GROUND_GRASS;METAL=GROUND_METAL;MUD=GROUND_MUD;SAND=GROUND_SAND;SNOW=GROUND_SNOW;WATER=GROUND_WATER;WOOD=GROUND_WOOD", "" },
                { "HavokCharacter.CharacterState", "", "HavokCharacterState" },
                { "HavokCharacter.PathState", "", "HavokPathState" },
                { "HitMaterialType", "CHAIN=HIT_CHAIN;FLESH=HIT_FLESH;METAL=HIT_METAL;MISSED=HIT_MISSED;SAND=HIT_SAND;SWORD=HIT_SWORD;WOOD=HIT_WOOD", "" },
                { "InputHandler.GameMode", "", "GlobalMode;InputHandlerGameMode" },
                { "InputHandler.Masks", "ALL=ALL_MASK;ALT=ALT_MASK;CTRL=CTRL_MASK;NONE=NONE_MASK;SHIFT=SHIFT_MASK", "Masks" },
                { "InventoryGUI.TradeResult.Enum", "", "InventoryGUI.TradeResult;InventoryGUITradeResult;TradeResult" },
                { "ItemFunction", "___=ITEM____;AMMO=ITEM_AMMO;ANYTHING=ITEM_ANYTHING;BLUEPRINT=ITEM_BLUEPRINT;BOOK=ITEM_BOOK;CLOTHING=ITEM_CLOTHING;CONTAINER=ITEM_CONTAINER;FIRSTAID=ITEM_FIRSTAID;FOOD=ITEM_FOOD;FOOD_RESTRICTED=ITEM_FOOD_RESTRICTED;MEDRIGGING=ITEM_MEDRIGGING;MONEY=ITEM_MONEY;NARCOTIC=ITEM_NARCOTIC;NO_FUNCTION=ITEM_NO_FUNCTION;ROBOTREPAIR=ITEM_ROBOTREPAIR;SEVERED_LIMB=ITEM_SEVERED_LIMB;TOOL=ITEM_TOOL;WEAPON=ITEM_WEAPON", "" },
                { "itemType", "___XXX___=____XXX___", "" },
                { "LeftRight", "BOTH=SIDE_BOTH;LEFT=SIDE_LEFT;NEITHER=SIDE_NEITHER;RIGHT=SIDE_RIGHT", "" },
                { "LimbState", "CRUSHED=LIMB_CRUSHED;ORIGINAL=LIMB_ORIGINAL;REPLACED=LIMB_REPLACED;STUMP=LIMB_STUMP", "" },
                { "Logger.Severity", "DEBUG=Debug;ERROR=Error;FATAL=Fatal;INFO=Info;LOG_ERROR=Error;LOG_INFO=Info;LOG_WARNING=Warning;TRACE=Trace;WARNING=Warning", "LoggerSeverity" },
                { "MapZoomLevel", "CHARACTERS=ZOOM_CHARACTERS;MAX=ZOOM_MAX;MID=ZOOM_MID;MIN=ZOOM_MIN", "" },
                { "MedicalSystem.CollapseStage", "BUT_NO_RAGDOLL=COLLAPSE_BUT_NO_RAGDOLL;KO=COLLAPSE_KO;NONE=COLLAPSE_NONE", "CollapseStage" },
                { "MedicalSystem.HealthPartStatus.PartType", "ARM=PART_ARM;HEAD=PART_HEAD;LEG=PART_LEG;TORSO=PART_TORSO", "MedicalSystem.HealthPartStatus;HealthPartStatus" },
                { "MeshDataLookup.Dir", "", "MeshDataLookup" },
                { "MessageForB.MessageType", "GIVE_TASK=M_GIVE_TASK;UNSELECT_ALL=M_UNSELECT_ALL", "MessageType" },
                { "MessageForB.StandingOrder", "AGG=M_SET_ORDER_AGG;CHASE=M_SET_ORDER_CHASE;DEF=M_SET_ORDER_DEF;DEFENSIVE_COMBAT=M_SET_ORDER_DEFENSIVE_COMBAT;EVADE=M_SET_ORDER_EVADE;FAR=M_SET_ORDER_FAR;GROUP_SPEED=M_SET_ORDER_GROUP_SPEED;HOLD=M_SET_ORDER_HOLD;JOG=M_SET_ORDER_JOG;NEAR=M_SET_ORDER_NEAR;PASSIVE=M_SET_ORDER_PASSIVE;RANGED=M_SET_ORDER_RANGED;RUN=M_SET_ORDER_RUN;STEALTH_OFF=M_SET_ORDER_STEALTH_OFF;STEALTH_ON=M_SET_ORDER_STEALTH_ON;TAUNT=M_SET_ORDER_TAUNT;TOGGLEORDERS__AFTER__THIS=M__TOGGLEORDERS__AFTER__THIS_;WALK=M_SET_ORDER_WALK", "MessageB_StandingOrder" },
                { "MessageLogColor", "NORMAL=ML_NORMAL;PLAYER=ML_PLAYER;SYSTEM=ML_SYSTEM", "" },
                { "MovementMode", "COMBAT=MOVE_COMBAT;DIRECTION=MOVE_DIRECTION;NORMAL=MOVE_NORMAL", "" },
                { "NavMesh.FileMode", "", "NavMeshFileMode" },
                { "NavMesh.State", "", "NavMeshState" },
                { "NXU.NXU_FileType", "", "NXU_FileType" },
                { "NxControllerAction", "NONE=NX_ACTION_NONE;PUSH=NX_ACTION_PUSH", "" },
                { "NxShapesType", "ALL_SHAPES=NX_ALL_SHAPES;DYNAMIC_SHAPES=NX_DYNAMIC_SHAPES;STATIC_SHAPES=NX_STATIC_SHAPES", "" },
                { "PlatoonCreationMessage", "DECIMATE=CM_DECIMATE;DELETE=CM_DELETE;EMPTY=CM_EMPTY;NO_MESSAGE=CM_NO_MESSAGE;REFRESH=CM_REFRESH", "" },
                { "PortraitData.State", "", "PortraitState" },
                { "PreviewBuilding.PlacementResult", "INVALID=PLACEMENT_INVALID;OUTSIDE=PLACEMENT_OUTSIDE;VALID=PLACEMENT_VALID", "PreviewBuildingPlacementResult" },
                { "PreviewBuilding.PreviewBuildingClassType", "NORMAL=PREVIEW_NORMAL;WALL=PREVIEW_WALL", "PreviewBuildingClassType" },
                { "ProductionBuilding.ProductionState", "FULL=PRODUCTION_FULL;IMPOSSIBLE=PRODUCTION_IMPOSSIBLE;NORMAL=PRODUCTION_NORMAL;STARVED=PRODUCTION_STARVED", "ProductionState" },
                { "ProneState", "CRIPPLED=PS_CRIPPLED;KO=PS_KO;NORMAL=PS_NORMAL;PLAYING_DEAD=PS_PLAYING_DEAD;STAYING_LOW=PS_STAYING_LOW", "" },
                { "RagdollPart.Enum", "", "RagdollPart" },
                { "RobotLimbs.Limb", "", "RobotLimbs" },
                { "SaveFileSystem.MessageType", "", "SaveFileSystemMessageType" },
                { "SaveFileSystem.State", "", "SaveFileSystemState" },
                { "SaveManager.Flags", "", "SaveManagerFlags" },
                { "SaveManager.Signal", "", "SaveManagerSignals" },
                { "ScreenLabel.LabelSize", "LARGE=LS_LARGE;MEDIUM=LS_MEDIUM;SMALL=LS_SMALL", "LabelSize" },
                { "ScreenLabel.RisingSpeed", "FAST=RS_FAST;NORMAL=RS_NORMAL;SLOW=RS_SLOW;STOPPED=RS_STOPPED", "RisingSpeed" },
                { "SenseType", "ALLY=SENSE_ALLY;AUTHORITY_FIGURE=SENSE_AUTHORITY_FIGURE;CANT_SEE=SENSE_CANT_SEE;CARRIED=SENSE_CARRIED;CRAWLING=SENSE_CRAWLING;DEAD=SENSE_DEAD;ENEMY=SENSE_ENEMY;ENEMY_OF_MY_SLAVEMASTER=SENSE_ENEMY_OF_MY_SLAVEMASTER;ESCAPED_SLAVE=SENSE_ESCAPED_SLAVE;IN_CAGE=SENSE_IN_CAGE;KO=SENSE_KO;NEUTRAL=SENSE_NEUTRAL;PLAYER=SENSE_PLAYER;ROBOTS=SENSE_ROBOTS;SAME_FACTION=SENSE_SAME_FACTION;SLAVE=SENSE_SLAVE", "" },
                { "SlaveStateEnum", "", "SlaveState" },
                { "SoundRange", "ALWAYS=SOUNDRANGE_ALWAYS;LONG=SOUNDRANGE_LONG;SHORT=SOUNDRANGE_SHORT", "" },
                { "SquadMemberType", "1=SQUAD_1;2=SQUAD_2;LEADER=SQUAD_LEADER;SIGNALS_PLAN=SQUAD_SIGNALS_PLAN;SLAVE=SQUAD_SLAVE", "" },
                { "SquadType", "RESIDENT=SQ_RESIDENT;ROAMING=SQ_ROAMING;UNKNOWN=SQ_UNKNOWN", "" },
                { "StatsEnumerated", "ASSASSINATION=STAT_ASSASSINATION;ATHLETICS=STAT_ATHLETICS;AthleticsXPBonus=_AthleticsXPBonus;AttackSpeedHeavyWeapons=_AttackSpeedHeavyWeapons;BLUNT=STAT_BLUNT;BuildingRate=_BuildingRate;CombatSpeed=_combatSpeed;COOKING=STAT_COOKING;CROSSBOWS=STAT_CROSSBOWS;CurrentRunSpeed=_CurrentRunSpeed;DamageResistance=_DamageResistance;DEXTERITY=STAT_DEXTERITY;DODGE=STAT_DODGE;Encumbrance=_encumbrance;END=STAT_END;ENGINEERING=STAT_ENGINEERING;FARMING=STAT_FARMING;Farming=_Farming;FRIENDLY_FIRE=STAT_FRIENDLY_FIRE;HACKERS=STAT_HACKERS;HEAVYWEAPONS=STAT_HEAVYWEAPONS;HIVEMEDIC=STAT_HIVEMEDIC;KATANAS=STAT_KATANAS;KnockoutTime=_KnockoutTime;LABOURING=STAT_LABOURING;LOCKPICKING=STAT_LOCKPICKING;MARTIALARTS=STAT_MARTIALARTS;MASSCOMBAT=STAT_MASSCOMBAT;MaxCarryWeight=_MaxCarryWeight;MaxRunSpeed=_MaxRunSpeed;MEDIC=STAT_MEDIC;MELEE_ATTACK=STAT_MELEE_ATTACK;MELEE_DEFENCE=STAT_MELEE_DEFENCE;Mining=_Mining;NONE=STAT_NONE;PERCEPTION=STAT_PERCEPTION;POLEARMS=STAT_POLEARMS;PrimaryWeaponDamage=_PrimaryWeaponDamage;PrimaryWeaponSpeed=_PrimaryWeaponSpeed;RepairingRate=_RepairingRate;ROBOTICS=STAT_ROBOTICS;SABRES=STAT_SABRES;SCIENCE=STAT_SCIENCE;SecondaryWeaponDamage=_SecondaryWeaponDamage;SecondaryWeaponSpeed=_SecondaryWeaponSpeed;SMITHING_ARMOUR=STAT_SMITHING_ARMOUR;SMITHING_BOW=STAT_SMITHING_BOW;SMITHING_WEAPON=STAT_SMITHING_WEAPON;STEALTH=STAT_STEALTH;STRENGTH=STAT_STRENGTH;StrengthXPRateCombat=_StrengthXPRateCombat;StrengthXPRateWalk=_StrengthXPRateWalk;SURVIVAL=STAT_SURVIVAL;SWIMMING=STAT_SWIMMING;THIEVING=STAT_THIEVING;TOUGHNESS=STAT_TOUGHNESS;ToughnessKnockoutPoint=_ToughnessKnockoutPoint;ToughnessXPRate=_ToughnessXPRate;TurretAccuracy=_TurretAccuracy;TurretFriendlyFireAvoidance=_TurretFriendlyFireAvoidance;TurretRateOfFire=_TurretRateOfFire;TURRETS=STAT_TURRETS;UsingMachinery=_UsingMachinery;VET=STAT_VET;WEAPONS=STAT_WEAPONS;WoundDeteriorationSpeed=_WoundDeteriorationSpeed", "Stats" },
                { "swordStateEnum", "", "SwordState" },
                { "TalkerEnum", "INTERJECTOR1=T_INTERJECTOR1;INTERJECTOR2=T_INTERJECTOR2;INTERJECTOR3=T_INTERJECTOR3;ME=T_ME;TARGET=T_TARGET;TARGET_IF_PLAYER=T_TARGET_IF_PLAYER;TARGET_WITH_RACE=T_TARGET_WITH_RACE;WHOLE_SQUAD=T_WHOLE_SQUAD", "Talker" },
                { "taskPriority", "FLUFF=TP_FLUFF;JUST_ACTION=TP_JUST_ACTION;MAX_SIZE=TP_MAX_SIZE;NON_URGENT=TP_NON_URGENT;OBEDIENCE=TP_OBEDIENCE;URGENT=TP_URGENT", "" },
                { "TaskType", "LOCK=CUT_LOCK;SHACKLES=CUT_SHACKLES;SLAVE_OBEDIENCE=_SLAVE_OBEDIENCE", "" },
                { "ToolTip.Type", "", "ToolTipType" },
                { "TownAlarmState", "ATTACK=ALARM_ATTACK;ESCAPE=ALARM_ESCAPE;INTRUDER=ALARM_INTRUDER;NONE=ALARM_NONE", "" },
                { "TownType", "MILITARY=TOWN_MILITARY;NEST=TOWN_NEST;NEST_MARKER=TOWN_NEST_MARKER;NULL=TOWN_NULL;OUTPOST=TOWN_OUTPOST;POI=TOWN_POI;PRISON=TOWN_PRISON;RUINS=TOWN_RUINS;SLAVE_CAMP=TOWN_SLAVE_CAMP;TOWN=TOWN_TOWN;VILLAGE=TOWN_VILLAGE", "" },
                { "TradeWindowType", "AUTO=TW_AUTO;LOOTING=TW_LOOTING;MONEY_TRADING=TW_MONEY_TRADING;OFF=TW_OFF", "" },
                { "TutorialGUI.HighlightItem", "", "HighlightItem" },
                { "TutorialItem.State", "", "TutorialItemState" },
                { "UnloadedPlatoonJob", "GOHOME=UPJOB_GOHOME;NONE=UPJOB_NONE;PATROL_LONGRANGE=UPJOB_PATROL_LONGRANGE;PATROL_SHORTRANGE=UPJOB_PATROL_SHORTRANGE;PATROL_TOWN=UPJOB_PATROL_TOWN;TRAVEL_TARGET=UPJOB_TRAVEL_TARGET;TRAVEL_TARGET_FAST=UPJOB_TRAVEL_TARGET_FAST", "" },
                { "UpdatePriority", "HIGH=HIGH_PRIORITY;LOW=LOW_PRIORITY;MED=MED_PRIORITY", "" },
                { "WallSectionLinkType", "CONNECTOR=WALLTYPE_CONNECTOR;LOWER_WEDGE=WALLTYPE_LOWER_WEDGE;NORMAL=WALLTYPE_NORMAL;SHORT=WALLTYPE_SHORT;SINGLE=WALLTYPE_SINGLE", "" },
                { "WaterState.Enum", "DEEP=DEEP_WATER;NONE=NO_WATER;THIGH_DEEP=THIGH_DEEP_WATER;VERY_SHALLOW=VERY_SHALLOW_WATER", "WaterState" },
                { "WeaponCategory", "BLUNT=SKILL_BLUNT;BOW=SKILL_BOW;BULL=ATTACK_BULL;CAGEBEAST=ATTACK_CAGEBEAST;DOG=ATTACK_DOG;DUCK=ATTACK_DUCK;ELEPHANT=ATTACK_ELEPHANT;FROG=ATTACK_FROG;GAR=ATTACK_GAR;GIRAFFE=ATTACK_GIRAFFE;GOAT=ATTACK_GOAT;GORILLA=ATTACK_GORILLA;HACKERS=SKILL_HACKERS;HEAVY=SKILL_HEAVY;KATANAS=SKILL_KATANAS;NULL=ATTACK_NULL;POLEARMS=ATTACK_POLEARMS;ROBOTSPIDER=ATTACK_ROBOTSPIDER;SABRES=SKILL_SABRES;SPIDER=ATTACK_SPIDER;TURRET=SKILL_TURRET;UNARMED=SKILL_UNARMED", "" },
                { "WeatherAffecting", "ACID=WA_ACID;BURNING=WA_BURNING;DUSTSTORM=WA_DUSTSTORM;GAS=WA_GAS;NONE=WA_NONE;RAIN=WA_RAIN", "" },
                { "WorldEventStateQuery.WarStateEnum", "", "WarStateEnum" },
                { "YesNoMaybe.ynm", "", "YesNoMaybe" },
                { "ZoneActivationType", "CAMERA=ACTIVATION_CAMERA;PLAYER_CHARACTER=ACTIVATION_PLAYER_CHARACTER;TOWN=ACTIVATION_TOWN", "" },
                { "ZoneMap.ZONE_MESSAGE", "", "ZoneMessage" },
                { "ZoneSpacialGrid.Result", "", "ZoneManagerResult" },
                { 0, 0, 0 }
            };

            static int absoluteIndex(lua_State* L, int index)
            {
                if (index > 0 || index <= LUA_REGISTRYINDEX)
                    return index;
                return lua_gettop(L) + index + 1;
            }

            static bool pushTablePath(lua_State* L, const char* path)
            {
                if (!path || !path[0])
                {
                    lua_pushnil(L);
                    return false;
                }

                const char* segment = path;
                const char* separator = strchr(segment, '.');
                std::string name(segment, separator ? separator - segment : strlen(segment));
                lua_getglobal(L, name.c_str());

                while (separator && lua_istable(L, -1))
                {
                    segment = separator + 1;
                    separator = strchr(segment, '.');
                    name.assign(segment, separator ? separator - segment : strlen(segment));
                    lua_getfield(L, -1, name.c_str());
                    lua_remove(L, -2);
                }

                return lua_istable(L, -1) != 0;
            }

            static void pushLegacyAliasMap(lua_State* L, const char* aliases)
            {
                lua_newtable(L);
                if (!aliases || !aliases[0])
                    return;

                const char* entry = aliases;
                while (*entry)
                {
                    const char* equals = strchr(entry, '=');
                    if (!equals)
                        break;

                    const char* end = strchr(equals + 1, ';');
                    if (!end)
                        end = aliases + strlen(aliases);

                    lua_pushlstring(L, entry, equals - entry);
                    lua_pushlstring(L, equals + 1, end - equals - 1);
                    lua_rawset(L, -3);

                    entry = *end ? end + 1 : end;
                }
            }

            // The nearest Lua function, so an alias reached through another wrapper names the script.
            static std::string getLegacyEnumSource(lua_State* L)
            {
                return callerScript(L);
            }

            // Logs one warning per calling script and legacy syntax. Seen pairs are kept in
            // a registry table so repeated calls from a hot path do not flood the log.
            static void warnLegacyUseOnce(lua_State* L, const char* warningRegistryKey, const char* logTag,
                const char* legacyKind, const std::string& legacySyntax, const std::string& canonicalSyntax)
            {
                const std::string source = getLegacyEnumSource(L);
                const std::string warningKey = source + "\n" + legacySyntax;

                lua_getfield(L, LUA_REGISTRYINDEX, warningRegistryKey);
                if (!lua_istable(L, -1))
                {
                    lua_pop(L, 1);
                    lua_newtable(L);
                    lua_pushvalue(L, -1);
                    lua_setfield(L, LUA_REGISTRYINDEX, warningRegistryKey);
                }

                lua_getfield(L, -1, warningKey.c_str());
                const bool alreadyWarned = lua_toboolean(L, -1) != 0;
                lua_pop(L, 1);

                if (!alreadyWarned)
                {
                    lua_pushboolean(L, 1);
                    lua_setfield(L, -2, warningKey.c_str());

                    Logger::get().log(LogLevel_Warn, std::string(logTag) + " Script '" +
                        source + "' used " + legacyKind + " '" + legacySyntax +
                        "'; please update to '" + canonicalSyntax + "'.");
                }

                lua_pop(L, 1);
            }

            static void warnLegacyEnumLookup(lua_State* L, const std::string& legacySyntax,
                const std::string& canonicalSyntax)
            {
                warnLegacyUseOnce(L, "KenshiLua.LegacyEnumWarnings", "[EnumBinding]", "legacy enum",
                    legacySyntax, canonicalSyntax);
            }

            static int callPreviousIndex(lua_State* L)
            {
                const int previousType = lua_type(L, lua_upvalueindex(6));
                if (previousType == LUA_TFUNCTION)
                {
                    lua_pushvalue(L, lua_upvalueindex(6));
                    lua_pushvalue(L, 1);
                    lua_pushvalue(L, 2);
                    lua_call(L, 2, 1);
                    return 1;
                }
                if (previousType == LUA_TTABLE)
                {
                    lua_pushvalue(L, 2);
                    lua_gettable(L, lua_upvalueindex(6));
                    return 1;
                }

                lua_pushnil(L);
                return 1;
            }

            static int lua_compat_legacyEnumIndex(lua_State* L)
            {
                if (lua_type(L, 2) != LUA_TSTRING)
                    return callPreviousIndex(L);

                const char* legacyMember = lua_tostring(L, 2);
                const char* canonicalMember = 0;

                lua_pushvalue(L, 2);
                lua_rawget(L, lua_upvalueindex(1));
                if (lua_isstring(L, -1))
                    canonicalMember = lua_tostring(L, -1);
                lua_pop(L, 1);

                const bool warnForEveryMember = lua_toboolean(L, lua_upvalueindex(5)) != 0;
                if (!canonicalMember && warnForEveryMember)
                    canonicalMember = legacyMember;
                if (!canonicalMember)
                    return callPreviousIndex(L);

                lua_pushstring(L, canonicalMember);
                lua_rawget(L, lua_upvalueindex(2));
                if (lua_isnil(L, -1))
                {
                    lua_pop(L, 1);
                    return callPreviousIndex(L);
                }

                const char* legacyPath = lua_tostring(L, lua_upvalueindex(3));
                const char* canonicalPath = lua_tostring(L, lua_upvalueindex(4));
                warnLegacyEnumLookup(L,
                    std::string(legacyPath) + "." + legacyMember,
                    std::string(canonicalPath) + "." + canonicalMember);
                return 1;
            }

            static void installLegacyEnumIndex(lua_State* L, int sourceIndex, int targetIndex,
                int aliasMapIndex, const char* sourcePath, const char* targetPath,
                bool warnForEveryMember)
            {
                sourceIndex = absoluteIndex(L, sourceIndex);
                targetIndex = absoluteIndex(L, targetIndex);
                aliasMapIndex = absoluteIndex(L, aliasMapIndex);

                if (!lua_getmetatable(L, sourceIndex))
                    lua_newtable(L);
                const int metatableIndex = absoluteIndex(L, -1);

                lua_getfield(L, metatableIndex, "__index");
                const int previousIndex = absoluteIndex(L, -1);

                lua_pushvalue(L, aliasMapIndex);
                lua_pushvalue(L, targetIndex);
                lua_pushstring(L, sourcePath);
                lua_pushstring(L, targetPath);
                lua_pushboolean(L, warnForEveryMember ? 1 : 0);
                lua_pushvalue(L, previousIndex);
                lua_pushcclosure(L, lua_compat_legacyEnumIndex, 6);
                lua_setfield(L, metatableIndex, "__index");

                lua_pop(L, 1); // previous __index
                lua_setmetatable(L, sourceIndex);
            }

            static void installLegacyEnumPath(lua_State* L, int targetIndex, int aliasMapIndex,
                const char* legacyPath, const char* canonicalPath)
            {
                if (!pushTablePath(L, legacyPath))
                {
                    lua_pop(L, 1);
                    pushGlobalTablePath(L, legacyPath);
                }

                if (lua_istable(L, -1))
                    installLegacyEnumIndex(L, -1, targetIndex, aliasMapIndex,
                        legacyPath, canonicalPath, true);
                lua_pop(L, 1);
            }

            static void installLegacyEnumPaths(lua_State* L, int targetIndex, int aliasMapIndex,
                const LegacyEnumDefinition& definition)
            {
                const char* path = definition.legacyPaths;
                while (path && *path)
                {
                    const char* end = strchr(path, ';');
                    if (!end)
                        end = path + strlen(path);

                    const std::string legacyPath(path, end - path);
                    installLegacyEnumPath(L, targetIndex, aliasMapIndex,
                        legacyPath.c_str(), definition.canonicalPath);
                    path = *end ? end + 1 : end;
                }
            }

            static void installEnumCompatibility(lua_State* L)
            {
                const LegacyEnumDefinition* definition = s_legacyEnumDefinitions;
                for (; definition->canonicalPath; ++definition)
                {
                    if (!pushTablePath(L, definition->canonicalPath))
                    {
                        lua_pop(L, 1);
                        continue;
                    }
                    const int targetIndex = absoluteIndex(L, -1);

                    pushLegacyAliasMap(L, definition->memberAliases);
                    const int aliasMapIndex = absoluteIndex(L, -1);

                    if (definition->memberAliases && definition->memberAliases[0])
                    {
                        installLegacyEnumIndex(L, targetIndex, targetIndex, aliasMapIndex,
                            definition->canonicalPath, definition->canonicalPath, false);
                    }

                    installLegacyEnumPaths(L, targetIndex, aliasMapIndex, *definition);
                    lua_pop(L, 2); // alias map, canonical table
                }
            }

            // ========================================================================
            // Global MyGUI Polyfills
            // ========================================================================

            // Aliases left by the MyGUI regeneration (OgreBindingsPlan.md section 5): the
            // generated bindings follow MyGUI's C++ API, so each invented name logs one warning per
            // script naming the C++ form, then keeps its old behaviour. Remove in KenshiLua 1.0.
            // A helper on the MyGUI table. lib/mygui/ui.lua has it under the same name with the same
            // arguments, so the warning names that first and MyGUI's own form second.
            static void warnGlobalHelper(lua_State* L, const std::string& call, const std::string& cppForm)
            {
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[MyGUI]", "deprecated function", "MyGUI." + call,
                    "ui." + call + " after local ui = require(\"mygui.ui\"), or " + cppForm);
            }

            static int clipboardSetText(lua_State* L, int idx)
            {
                const char* text = luaL_checkstring(L, idx);
                if (MyGUI::ClipboardManager::getInstancePtr())
                {
                    MyGUI::ClipboardManager::getInstance().setClipboardData("Text", text);
                }
                return 0;
            }

            static int clipboardGetText(lua_State* L)
            {
                if (MyGUI::ClipboardManager::getInstancePtr())
                {
                    const std::string data = MyGUI::ClipboardManager::getInstance().getClipboardData("Text");
                    lua_pushlstring(L, data.c_str(), data.size());
                    return 1;
                }
                lua_pushstring(L, "");
                return 1;
            }

            static int lua_compat_clipboardManagerSetText(lua_State* L)
            {
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[MyGUI]", "deprecated function",
                    "ClipboardManager:setText(text)", "ClipboardManager:setClipboardData(\"Text\", text)");
                return clipboardSetText(L, 2);
            }

            static int lua_compat_clipboardManagerGetText(lua_State* L)
            {
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[MyGUI]", "deprecated function",
                    "ClipboardManager:getText()", "ClipboardManager:getClipboardData(\"Text\")");
                return clipboardGetText(L);
            }

            static int lua_compat_setClipboardText(lua_State* L)
            {
                warnGlobalHelper(L, "setClipboardText(text)",
                    "MyGUI.ClipboardManager.getInstance():setClipboardData(\"Text\", text)");
                return clipboardSetText(L, 1);
            }

            static int lua_compat_getClipboardText(lua_State* L)
            {
                warnGlobalHelper(L, "getClipboardText()", "MyGUI.ClipboardManager.getInstance():getClipboardData(\"Text\")");
                return clipboardGetText(L);
            }

            // Global helpers and invented names of the Pointer, Render and Skin managers. The old
            // functions accepted a manager receiver or none, so an argument starts after it.
            static int argumentAfterReceiver(lua_State* L)
            {
                return lua_isuserdata(L, 1) ? 2 : 1;
            }

            static void warnManagerAlias(lua_State* L, const char* legacy, const char* canonical)
            {
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[MyGUI]", "deprecated function", legacy, canonical);
            }

            static int lua_compat_setPointer(lua_State* L)
            {
                warnGlobalHelper(L, "setPointer(name)", "MyGUI.PointerManager.getInstance():setPointer(name)");
                const char* name = luaL_checkstring(L, argumentAfterReceiver(L));
                if (MyGUI::PointerManager::getInstancePtr())
                    MyGUI::PointerManager::getInstance().setPointer(name);
                return 0;
            }

            static void resetPointer()
            {
                if (MyGUI::PointerManager::getInstancePtr())
                    MyGUI::PointerManager::getInstance().resetToDefaultPointer();
            }

            static int lua_compat_clearPointer(lua_State* L)
            {
                warnGlobalHelper(L, "clearPointer()", "MyGUI.PointerManager.getInstance():resetToDefaultPointer()");
                resetPointer();
                return 0;
            }

            static int lua_compat_pointerManagerClearPointer(lua_State* L)
            {
                warnManagerAlias(L, "PointerManager:clearPointer()", "PointerManager:resetToDefaultPointer()");
                resetPointer();
                return 0;
            }

            static int lua_compat_pointerManagerGetVisible(lua_State* L)
            {
                warnManagerAlias(L, "PointerManager:getVisible()", "PointerManager:isVisible()");
                lua_pushboolean(L, MyGUI::PointerManager::getInstancePtr() && MyGUI::PointerManager::getInstance().isVisible());
                return 1;
            }

            static MyGUI::IntSize viewSize()
            {
                if (MyGUI::RenderManager::getInstancePtr())
                    return MyGUI::RenderManager::getInstance().getViewSize();
                return MyGUI::IntSize();
            }

            static int lua_compat_getViewSize(lua_State* L)
            {
                warnGlobalHelper(L, "getViewSize()", "MyGUI.RenderManager.getInstance():getViewSize()");
                const MyGUI::IntSize size = viewSize();
                lua_pushinteger(L, size.width);
                lua_pushinteger(L, size.height);
                return 2;
            }

            static int lua_compat_getViewWidth(lua_State* L)
            {
                warnGlobalHelper(L, "getViewWidth()", "MyGUI.RenderManager.getInstance():getViewSize().width");
                lua_pushinteger(L, viewSize().width);
                return 1;
            }

            static int lua_compat_getViewHeight(lua_State* L)
            {
                warnGlobalHelper(L, "getViewHeight()", "MyGUI.RenderManager.getInstance():getViewSize().height");
                lua_pushinteger(L, viewSize().height);
                return 1;
            }

            static int lua_compat_renderManagerGetViewWidth(lua_State* L)
            {
                warnManagerAlias(L, "RenderManager:getViewWidth()", "RenderManager:getViewSize().width");
                lua_pushinteger(L, viewSize().width);
                return 1;
            }

            static int lua_compat_renderManagerGetViewHeight(lua_State* L)
            {
                warnManagerAlias(L, "RenderManager:getViewHeight()", "RenderManager:getViewSize().height");
                lua_pushinteger(L, viewSize().height);
                return 1;
            }

            // The old helper also found layout templates, which is ResourceManager::isExist.
            static int lua_compat_isSkinExist(lua_State* L)
            {
                warnGlobalHelper(L, "isSkinExist(name)", "MyGUI.ResourceManager.getInstance():isExist(name)");
                const char* name = luaL_checkstring(L, argumentAfterReceiver(L));
                bool exists = MyGUI::SkinManager::getInstancePtr() && MyGUI::SkinManager::getInstance().isExist(name);
                if (!exists && MyGUI::ResourceManager::getInstancePtr())
                    exists = MyGUI::ResourceManager::getInstance().isExist(name);
                lua_pushboolean(L, exists ? 1 : 0);
                return 1;
            }

            static int lua_compat_getDefaultSkin(lua_State* L)
            {
                warnGlobalHelper(L, "getDefaultSkin()", "MyGUI.SkinManager.getInstance():getDefaultSkin()");
                if (MyGUI::SkinManager::getInstancePtr())
                {
                    const std::string& skin = MyGUI::SkinManager::getInstance().getDefaultSkin();
                    lua_pushlstring(L, skin.c_str(), skin.size());
                }
                else
                {
                    lua_pushstring(L, "");
                }
                return 1;
            }

            static int lua_compat_setDefaultSkin(lua_State* L)
            {
                warnGlobalHelper(L, "setDefaultSkin(name)", "MyGUI.SkinManager.getInstance():setDefaultSkin(name)");
                const char* skin = luaL_checkstring(L, argumentAfterReceiver(L));
                if (MyGUI::SkinManager::getInstancePtr())
                    MyGUI::SkinManager::getInstance().setDefaultSkin(skin);
                return 0;
            }

            static int lua_compat_getMousePosition(lua_State* L)
            {
                warnGlobalHelper(L, "getMousePosition()", "MyGUI.InputManager.getInstance():getMousePosition()");
                MyGUI::IntPoint position;
                if (MyGUI::InputManager::getInstancePtr())
                    position = MyGUI::InputManager::getInstance().getMousePosition();
                lua_pushinteger(L, position.left);
                lua_pushinteger(L, position.top);
                return 2;
            }

            // InputManager's injectMouseMove(x, y), injectMousePress(x, y) and injectMouseRelease(x, y):
            // the old forms defaulted the last argument, which C++ requires. Upvalues: 1 = the
            // generated method, 2 = its C++ argument count, 3 = the old default, 4 = the old call,
            // 5 = the C++ call.
            static int lua_compat_defaultLastArgument(lua_State* L)
            {
                if (lua_gettop(L) == (int)lua_tointeger(L, lua_upvalueindex(2)))
                {
                    warnManagerAlias(L, lua_tostring(L, lua_upvalueindex(4)), lua_tostring(L, lua_upvalueindex(5)));
                    lua_pushvalue(L, lua_upvalueindex(3));
                }
                lua_pushvalue(L, lua_upvalueindex(1));
                lua_insert(L, 1);
                lua_call(L, lua_gettop(L) - 1, LUA_MULTRET);
                return lua_gettop(L);
            }

            // Gui and LayoutManager forms the generated bindings replaced, with their old behaviour:
            // the receiver is optional, findWidget returns nil for a missing widget, and created
            // widgets are tracked so they are destroyed when the script reloads.
            static bool calledOnInstance(lua_State* L)
            {
                return lua_isuserdata(L, 1) && !MyGUIBindings::toWidget(L, 1);
            }

            static int legacyCreateWidget(lua_State* L, bool relative)
            {
                const int idx = lua_isuserdata(L, 1) ? 2 : 1;
                const char* type = luaL_checkstring(L, idx);
                MyGUIBindings::WidgetCreateParams p = MyGUIBindings::parseWidgetParams(L, idx + 1, "Default", relative);
                MyGUIBindings::validateWidgetSkin(type, p.skin);
                if (!MyGUI::Gui::getInstancePtr())
                    return luaL_error(L, "MyGUI is not initialized");
                MyGUI::Widget* widget = nullptr;
                if (relative)
                {
                    widget = p.parent
                        ? p.parent->createWidgetRealT(type, p.skin, p.relLeft, p.relTop, p.relWidth, p.relHeight, p.align, p.name)
                        : MyGUI::Gui::getInstance().createWidgetRealT(type, p.skin, p.relLeft, p.relTop, p.relWidth, p.relHeight,
                            p.align, p.layer, p.name);
                }
                else
                {
                    widget = p.parent
                        ? p.parent->createWidgetT(type, p.skin, p.left, p.top, p.width, p.height, p.align, p.name)
                        : MyGUI::Gui::getInstance().createWidgetT(type, p.skin, p.left, p.top, p.width, p.height,
                            p.align, p.layer, p.name);
                }
                if (!widget)
                {
                    lua_pushnil(L);
                    return 1;
                }
                MyGUIBindings::trackLuaCreatedWidget(L, widget, p.parent);
                return MyGUIBindings::pushWidget(L, widget);
            }

            static int lua_compat_guiCreateWidget(lua_State* L)
            {
                if (lua_isuserdata(L, 1))
                    warnManagerAlias(L, "Gui:createWidget(type, skin, ...)", "Gui:createWidgetT(type, skin, coord, align, layer, name)");
                else
                    warnGlobalHelper(L, "createWidget(type, skin, ...)",
                        "MyGUI.Gui.getInstance():createWidgetT(type, skin, coord, align, layer, name)");
                return legacyCreateWidget(L, false);
            }

            static int lua_compat_guiCreateWidgetReal(lua_State* L)
            {
                if (lua_isuserdata(L, 1))
                    warnManagerAlias(L, "Gui:createWidgetReal(type, skin, ...)", "Gui:createWidgetRealT(type, skin, coord, align, layer, name)");
                else
                    warnGlobalHelper(L, "createWidgetReal(type, skin, ...)",
                        "MyGUI.Gui.getInstance():createWidgetRealT(type, skin, coord, align, layer, name)");
                return legacyCreateWidget(L, true);
            }

            static int lua_compat_guiFindWidget(lua_State* L)
            {
                if (lua_isuserdata(L, 1))
                    warnManagerAlias(L, "Gui:findWidget(name)", "Gui:findWidgetT(name, false)");
                else
                    warnGlobalHelper(L, "findWidget(name)", "MyGUI.Gui.getInstance():findWidgetT(name, false)");
                const char* name = luaL_checkstring(L, lua_isuserdata(L, 1) ? 2 : 1);
                MyGUI::Widget* widget = MyGUI::Gui::getInstancePtr()
                    ? MyGUI::Gui::getInstance().findWidget<MyGUI::Widget>(name, false) : nullptr;
                if (!widget)
                {
                    lua_pushnil(L);
                    return 1;
                }
                return MyGUIBindings::pushWidget(L, widget);
            }

            static void destroyLegacyWidget(MyGUI::Widget* widget)
            {
                if (!widget || !MyGUI::Gui::getInstancePtr())
                    return;
                MyGUIBindings::cleanupWidgetRecursive(widget);
                try
                {
                    MyGUI::Gui::getInstance().destroyWidget(widget);
                }
                catch (...)
                {
                }
            }

            static int lua_compat_destroyWidget(lua_State* L)
            {
                warnGlobalHelper(L, "destroyWidget(widget)", "MyGUI.Gui.getInstance():destroyWidget(widget)");
                destroyLegacyWidget(MyGUIBindings::toWidget(L, calledOnInstance(L) ? 2 : 1));
                return 0;
            }

            static int lua_compat_destroyWidgets(lua_State* L)
            {
                warnGlobalHelper(L, "destroyWidgets(widgets)", "MyGUI.Gui.getInstance():destroyWidgets(widgets)");
                const int idx = (lua_isuserdata(L, 1) && !lua_istable(L, 1)) ? 2 : 1;
                if (!lua_istable(L, idx))
                    return 0;
                const int count = (int)lua_objlen(L, idx);
                for (int i = 1; i <= count; ++i)
                {
                    lua_rawgeti(L, idx, i);
                    destroyLegacyWidget(MyGUIBindings::toWidget(L, -1));
                    lua_pop(L, 1);
                }
                return 0;
            }

            static void setPointerVisible(bool visible)
            {
                if (MyGUI::PointerManager::getInstancePtr())
                    MyGUI::PointerManager::getInstance().setVisible(visible);
            }

            static int lua_compat_hidePointer(lua_State* L)
            {
                if (lua_isuserdata(L, 1))
                    warnManagerAlias(L, "Gui:hidePointer()", "MyGUI.PointerManager.getInstance():setVisible(false)");
                else
                    warnGlobalHelper(L, "hidePointer()", "MyGUI.PointerManager.getInstance():setVisible(false)");
                setPointerVisible(false);
                return 0;
            }

            static int lua_compat_showPointer(lua_State* L)
            {
                if (lua_isuserdata(L, 1))
                    warnManagerAlias(L, "Gui:showPointer()", "MyGUI.PointerManager.getInstance():setVisible(true)");
                else
                    warnGlobalHelper(L, "showPointer()", "MyGUI.PointerManager.getInstance():setVisible(true)");
                setPointerVisible(true);
                return 0;
            }

            static int lua_compat_isPointerVisible(lua_State* L)
            {
                if (lua_isuserdata(L, 1))
                    warnManagerAlias(L, "Gui:isPointerVisible()", "MyGUI.PointerManager.getInstance():isVisible()");
                else
                    warnGlobalHelper(L, "isPointerVisible()", "MyGUI.PointerManager.getInstance():isVisible()");
                lua_pushboolean(L, MyGUI::PointerManager::getInstancePtr() && MyGUI::PointerManager::getInstance().isVisible());
                return 1;
            }

            // MyGUI.loadLayout(file, prefix, parent): a Lua array of the tracked root widgets.
            static int legacyLoadLayout(lua_State* L, int idx)
            {
                const char* file = luaL_checkstring(L, idx);
                const char* prefix = luaL_optstring(L, idx + 1, "");
                MyGUI::Widget* parent = lua_isnoneornil(L, idx + 2) ? nullptr : MyGUIBindings::toWidget(L, idx + 2);
                if (!MyGUI::LayoutManager::getInstancePtr())
                    return luaL_error(L, "LayoutManager is not initialized");
                const MyGUI::VectorWidgetPtr widgets = MyGUI::LayoutManager::getInstance().loadLayout(file, prefix, parent);
                lua_createtable(L, (int)widgets.size(), 0);
                for (size_t i = 0; i < widgets.size(); ++i)
                {
                    MyGUIBindings::trackLuaCreatedWidget(L, widgets[i], parent);
                    MyGUIBindings::pushWidget(L, widgets[i]);
                    lua_rawseti(L, -2, (int)i + 1);
                }
                return 1;
            }

            static int lua_compat_loadLayout(lua_State* L)
            {
                warnGlobalHelper(L, "loadLayout(file, prefix, parent)",
                    "MyGUI.LayoutManager.getInstance():loadLayout(file, prefix, parent)");
                return legacyLoadLayout(L, lua_isuserdata(L, 1) ? 2 : 1);
            }

            static int lua_compat_unloadLayout(lua_State* L)
            {
                warnGlobalHelper(L, "unloadLayout(widgets)", "MyGUI.LayoutManager.getInstance():unloadLayout(widgets)");
                const int idx = (lua_isuserdata(L, 1) && !lua_istable(L, 1)) ? 2 : 1;
                if (!lua_istable(L, idx) || !MyGUI::LayoutManager::getInstancePtr())
                    return 0;
                MyGUI::VectorWidgetPtr widgets;
                const int count = (int)lua_objlen(L, idx);
                for (int i = 1; i <= count; ++i)
                {
                    lua_rawgeti(L, idx, i);
                    if (MyGUI::Widget* widget = MyGUIBindings::toWidget(L, -1))
                    {
                        MyGUIBindings::cleanupWidgetRecursive(widget);
                        widgets.push_back(widget);
                    }
                    lua_pop(L, 1);
                }
                MyGUI::LayoutManager::getInstance().unloadLayout(widgets);
                return 0;
            }

            // manager:getInstance() on an instance; the old form returned nil without a manager.
            // Upvalue 1 = the class name under MyGUI.
            static int lua_compat_managerGetInstance(lua_State* L)
            {
                const std::string name = lua_tostring(L, lua_upvalueindex(1));
                warnManagerAlias(L, (name + ":getInstance()").c_str(), ("MyGUI." + name + ".getInstance()").c_str());
                lua_getglobal(L, "MyGUI");
                lua_getfield(L, -1, name.c_str());
                lua_getfield(L, -1, "getInstancePtr");
                lua_call(L, 0, 1);
                return 1;
            }

            // Short field names the hand-written value types accepted beside MyGUI's own
            // (IntPoint.x for left). The generated getters run without upvalues, so the alias is
            // resolved in __index and __newindex before the generic property dispatch.
            struct ValueFieldAlias
            {
                const char* metatable;
                const char* legacy;
                const char* field;
            };

            static const ValueFieldAlias g_valueFieldAliases[] = {
                { "KenshiLua.MyGUI.IntPoint", "x", "left" },
                { "KenshiLua.MyGUI.IntPoint", "y", "top" },
                { "KenshiLua.MyGUI.FloatPoint", "x", "left" },
                { "KenshiLua.MyGUI.FloatPoint", "y", "top" },
                { "KenshiLua.MyGUI.IntSize", "w", "width" },
                { "KenshiLua.MyGUI.IntSize", "h", "height" },
                { "KenshiLua.MyGUI.FloatSize", "w", "width" },
                { "KenshiLua.MyGUI.FloatSize", "h", "height" },
                { "KenshiLua.MyGUI.IntCoord", "x", "left" },
                { "KenshiLua.MyGUI.IntCoord", "y", "top" },
                { "KenshiLua.MyGUI.IntCoord", "w", "width" },
                { "KenshiLua.MyGUI.IntCoord", "h", "height" },
                { "KenshiLua.MyGUI.FloatCoord", "x", "left" },
                { "KenshiLua.MyGUI.FloatCoord", "y", "top" },
                { "KenshiLua.MyGUI.FloatCoord", "w", "width" },
                { "KenshiLua.MyGUI.FloatCoord", "h", "height" },
                { "KenshiLua.MyGUI.Colour", "r", "red" },
                { "KenshiLua.MyGUI.Colour", "g", "green" },
                { "KenshiLua.MyGUI.Colour", "b", "blue" },
                { "KenshiLua.MyGUI.Colour", "a", "alpha" }
            };

            static const ValueFieldAlias* findValueFieldAlias(lua_State* L, int objectIndex)
            {
                if (lua_type(L, 2) != LUA_TSTRING || !lua_getmetatable(L, objectIndex))
                    return nullptr;
                const char* key = lua_tostring(L, 2);
                lua_getfield(L, -1, "__name");
                const char* name = lua_tostring(L, -1);
                const ValueFieldAlias* found = nullptr;
                for (size_t i = 0; name && i < sizeof(g_valueFieldAliases) / sizeof(g_valueFieldAliases[0]); ++i)
                {
                    const ValueFieldAlias& alias = g_valueFieldAliases[i];
                    if (strcmp(name, alias.metatable) == 0 && strcmp(key, alias.legacy) == 0)
                    {
                        found = &alias;
                        break;
                    }
                }
                lua_pop(L, 2);
                return found;
            }

            static void warnValueFieldAlias(lua_State* L, const ValueFieldAlias& alias)
            {
                const std::string type(alias.metatable + strlen("KenshiLua."));
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[MyGUI]", "deprecated field",
                    type + "." + alias.legacy, type + "." + alias.field);
            }

            static int lua_compat_valueIndex(lua_State* L)
            {
                if (const ValueFieldAlias* alias = findValueFieldAlias(L, 1))
                {
                    warnValueFieldAlias(L, *alias);
                    lua_settop(L, 1);
                    lua_pushstring(L, alias->field);
                }
                return genericPropertyIndex(L);
            }

            static int lua_compat_valueNewIndex(lua_State* L)
            {
                if (const ValueFieldAlias* alias = findValueFieldAlias(L, 1))
                {
                    warnValueFieldAlias(L, *alias);
                    lua_pushstring(L, alias->field);
                    lua_replace(L, 2);
                }
                return genericPropertyNewIndex(L);
            }

            // MyGUI.IntPoint.new(left, top) and the other value constructors: every argument was
            // optional, defaulting to 0 (1 for Colour). The C++ form is MyGUI.IntPoint(left, top).
            struct ValueConstructorAlias
            {
                const char* name;
                const char* params;
                int argc;
                lua_Number defaultValue;
            };

            static const ValueConstructorAlias g_valueConstructorAliases[] = {
                { "IntPoint", "left, top", 2, 0 },
                { "IntSize", "width, height", 2, 0 },
                { "IntCoord", "left, top, width, height", 4, 0 },
                { "IntRect", "left, top, right, bottom", 4, 0 },
                { "FloatPoint", "left, top", 2, 0 },
                { "FloatSize", "width, height", 2, 0 },
                { "FloatCoord", "left, top, width, height", 4, 0 },
                { "FloatRect", "left, top, right, bottom", 4, 0 },
                { "Colour", "red, green, blue, alpha", 4, 1 }
            };

            // Upvalues: 1 = the class table, 2 = the index into g_valueConstructorAliases.
            static int lua_compat_valueNew(lua_State* L)
            {
                const ValueConstructorAlias& alias = g_valueConstructorAliases[lua_tointeger(L, lua_upvalueindex(2))];
                const std::string type = std::string("MyGUI.") + alias.name;
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[MyGUI]", "deprecated function",
                    type + ".new(" + alias.params + ")", type + "(" + alias.params + ")");
                lua_Number values[4];
                for (int i = 0; i < alias.argc; ++i)
                    values[i] = luaL_optnumber(L, i + 1, alias.defaultValue);
                lua_pushvalue(L, lua_upvalueindex(1));
                for (int i = 0; i < alias.argc; ++i)
                    lua_pushnumber(L, values[i]);
                lua_call(L, alias.argc, 1);
                return 1;
            }

            // The hand-written value types also had new (and parse on Colour) on their instances, which
            // worked as dot calls: point.new(left, top), colour.parse(text).
            static int lua_compat_valueInstanceParse(lua_State* L)
            {
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[MyGUI]", "deprecated function",
                    "colour.parse(text)", "MyGUI.Colour.parse(text)");
                lua_getglobal(L, "MyGUI");
                lua_getfield(L, -1, "Colour");
                lua_getfield(L, -1, "parse");
                lua_pushvalue(L, 1);
                lua_call(L, 1, 1);
                return 1;
            }

            // Manager methods the hand-written bindings also took without the receiver, as dot calls on
            // the instance (input.injectKeyPress(key)). Upvalue 1 is the method, 2 the manager's name, 3
            // the method's name.
            static int lua_compat_managerReceiver(lua_State* L)
            {
                const std::string manager = lua_tostring(L, lua_upvalueindex(2));
                const std::string metatable = "KenshiLua.MyGUI." + manager;
                if (lua_type(L, 1) == LUA_TUSERDATA && lua_getmetatable(L, 1))
                {
                    lua_getfield(L, -1, "__name");
                    const bool receiver = lua_isstring(L, -1) && metatable == lua_tostring(L, -1);
                    lua_pop(L, 2);
                    if (receiver)
                    {
                        lua_pushvalue(L, lua_upvalueindex(1));
                        lua_insert(L, 1);
                        lua_call(L, lua_gettop(L) - 1, LUA_MULTRET);
                        return lua_gettop(L);
                    }
                }
                const std::string method = lua_tostring(L, lua_upvalueindex(3));
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[MyGUI]", "deprecated function",
                    manager + "." + method + "(...)", manager + ":" + method + "(...)");
                lua_getglobal(L, "MyGUI");
                lua_getfield(L, -1, manager.c_str());
                lua_getfield(L, -1, "getInstance");
                lua_call(L, 0, 1);
                lua_replace(L, -3);
                lua_pop(L, 1);
                lua_insert(L, 1);
                lua_pushvalue(L, lua_upvalueindex(1));
                lua_insert(L, 1);
                lua_call(L, lua_gettop(L) - 1, LUA_MULTRET);
                return lua_gettop(L);
            }

            // Invented properties of the widget classes the regeneration replaced. Each read or
            // write logs one warning per script naming the C++ getter or setter, then calls it.
            struct WidgetPropertyAlias
            {
                const char* metatable;   // the class that declared the property
                const char* property;
                const char* getter;
                const char* setter;      // null when the property was read-only
            };

            static const WidgetPropertyAlias g_widgetPropertyAliases[] = {
                { "KenshiLua.MyGUI.Widget", "caption", "getCaption", "setCaption" },
                { "KenshiLua.MyGUI.Widget", "text", "getCaption", "setCaption" },
                { "KenshiLua.MyGUI.Widget", "visible", "getVisible", "setVisible" },
                { "KenshiLua.MyGUI.Widget", "enabled", "getEnabled", "setEnabled" },
                { "KenshiLua.MyGUI.Widget", "alpha", "getAlpha", "setAlpha" },
                { "KenshiLua.MyGUI.Widget", "name", "getName", 0 },
                { "KenshiLua.MyGUI.Widget", "type", "getTypeName", 0 },
                { "KenshiLua.MyGUI.TextBox", "caption", "getCaption", "setCaption" },
                { "KenshiLua.MyGUI.TextBox", "text", "getCaption", "setCaption" },
                { "KenshiLua.MyGUI.TextBox", "fontName", "getFontName", "setFontName" },
                { "KenshiLua.MyGUI.TextBox", "fontHeight", "getFontHeight", "setFontHeight" },
                { "KenshiLua.MyGUI.Button", "stateSelected", "getStateSelected", "setStateSelected" },
                { "KenshiLua.MyGUI.Button", "selected", "getStateSelected", "setStateSelected" },
                { "KenshiLua.MyGUI.EditBox", "readOnly", "getEditReadOnly", "setEditReadOnly" },
                { "KenshiLua.MyGUI.EditBox", "multiLine", "getEditMultiLine", "setEditMultiLine" },
                { "KenshiLua.MyGUI.EditBox", "wordWrap", "getEditWordWrap", "setEditWordWrap" },
                { "KenshiLua.MyGUI.Window", "movable", "getMovable", "setMovable" },
                { "KenshiLua.MyGUI.Window", "autoAlpha", "getAutoAlpha", "setAutoAlpha" },
                { "KenshiLua.MyGUI.Window", "snap", "getSnap", "setSnap" },
                { "KenshiLua.MyGUI.ProgressBar", "progressPosition", "getProgressPosition", "setProgressPosition" },
                { "KenshiLua.MyGUI.ProgressBar", "position", "getProgressPosition", "setProgressPosition" },
                { "KenshiLua.MyGUI.ProgressBar", "progressRange", "getProgressRange", "setProgressRange" },
                { "KenshiLua.MyGUI.ProgressBar", "range", "getProgressRange", "setProgressRange" },
                { "KenshiLua.MyGUI.ScrollBar", "scrollPosition", "getScrollPosition", "setScrollPosition" },
                { "KenshiLua.MyGUI.ScrollBar", "position", "getScrollPosition", "setScrollPosition" },
                { "KenshiLua.MyGUI.ScrollBar", "scrollRange", "getScrollRange", "setScrollRange" },
                { "KenshiLua.MyGUI.ScrollBar", "range", "getScrollRange", "setScrollRange" },
                { "KenshiLua.MyGUI.ListBox", "itemCount", "getItemCount", 0 },
                { "KenshiLua.MyGUI.ListBox", "count", "getItemCount", 0 },
                { "KenshiLua.MyGUI.ListBox", "indexSelected", "getIndexSelected", "setIndexSelected" },
                { "KenshiLua.MyGUI.ListBox", "selectedIndex", "getIndexSelected", "setIndexSelected" },
                { "KenshiLua.MyGUI.ComboBox", "itemCount", "getItemCount", 0 },
                { "KenshiLua.MyGUI.ComboBox", "count", "getItemCount", 0 },
                { "KenshiLua.MyGUI.ComboBox", "indexSelected", "getIndexSelected", "setIndexSelected" },
                { "KenshiLua.MyGUI.ComboBox", "selectedIndex", "getIndexSelected", "setIndexSelected" },
                { "KenshiLua.MyGUI.ComboBox", "comboModeDrop", "getComboModeDrop", "setComboModeDrop" },
                { "KenshiLua.MyGUI.ComboBox", "modeDrop", "getComboModeDrop", "setComboModeDrop" },
                { "KenshiLua.MyGUI.MultiListBox", "itemCount", "getItemCount", 0 },
                { "KenshiLua.MyGUI.MultiListBox", "count", "getItemCount", 0 },
                { "KenshiLua.MyGUI.MultiListBox", "columnCount", "getColumnCount", 0 },
                { "KenshiLua.MyGUI.MultiListBox", "indexSelected", "getIndexSelected", "setIndexSelected" },
                { "KenshiLua.MyGUI.MultiListBox", "selectedIndex", "getIndexSelected", "setIndexSelected" },
                { "KenshiLua.MyGUI.TabControl", "itemCount", "getItemCount", 0 },
                { "KenshiLua.MyGUI.TabControl", "count", "getItemCount", 0 },
                { "KenshiLua.MyGUI.TabControl", "indexSelected", "getIndexSelected", "setIndexSelected" },
                { "KenshiLua.MyGUI.TabControl", "selectedIndex", "getIndexSelected", "setIndexSelected" },
                { "KenshiLua.MyGUI.MenuItem", "itemName", "getItemName", "setItemName" },
                { "KenshiLua.MyGUI.MenuItem", "itemId", "getItemId", "setItemId" },
                { "KenshiLua.MyGUI.MenuItem", "checked", "getItemChecked", "setItemChecked" }
            };

            // The generated widget classes whose instances can carry a deprecated property.
            static const char* const g_generatedWidgets[] = {
                "Widget", "Button", "Canvas", "ComboBox", "DDContainer", "EditBox", "ImageBox", "ItemBox", "ListBox", "MenuBar",
                "MenuControl", "MenuItem", "MultiListBox", "PopupMenu", "ProgressBar", "ScrollBar", "ScrollView",
                "TabControl", "TabItem", "TextBox", "Window"
            };

            // Finds the alias for key 2 on the class of the userdata at 1 or any class it derives from.
            static const WidgetPropertyAlias* findWidgetPropertyAlias(lua_State* L)
            {
                if (lua_type(L, 2) != LUA_TSTRING || !lua_getmetatable(L, 1))
                    return nullptr;
                const char* key = lua_tostring(L, 2);
                const WidgetPropertyAlias* found = nullptr;
                while (!found && lua_istable(L, -1))
                {
                    lua_getfield(L, -1, "__name");
                    const char* name = lua_tostring(L, -1);
                    for (size_t i = 0; name && i < sizeof(g_widgetPropertyAliases) / sizeof(g_widgetPropertyAliases[0]); ++i)
                    {
                        const WidgetPropertyAlias& alias = g_widgetPropertyAliases[i];
                        if (strcmp(name, alias.metatable) == 0 && strcmp(key, alias.property) == 0)
                        {
                            found = &alias;
                            break;
                        }
                    }
                    lua_pop(L, 1);
                    // setMetatableParent links a class to its parent through its own metatable's __index.
                    if (!found && lua_getmetatable(L, -1))
                    {
                        lua_getfield(L, -1, "__index");
                        lua_remove(L, -2);
                        lua_remove(L, -2);
                    }
                    else
                    {
                        break;
                    }
                }
                lua_pop(L, 1);
                return found;
            }

            // Calls the method named by `method` on the widget at index 1 with `argc` arguments above it.
            static int callWidgetMethod(lua_State* L, const char* method, int argc)
            {
                lua_pushstring(L, method);
                lua_gettable(L, 1);
                lua_insert(L, -(argc + 1));
                lua_pushvalue(L, 1);
                lua_insert(L, -(argc + 1));
                const int base = lua_gettop(L) - argc - 2;
                lua_call(L, argc + 1, LUA_MULTRET);
                return lua_gettop(L) - base;
            }

            static int lua_compat_widgetIndex(lua_State* L)
            {
                lua_settop(L, 2);
                genericPropertyIndex(L);
                if (!lua_isnil(L, -1))
                    return 1;
                lua_pop(L, 1);
                const WidgetPropertyAlias* alias = findWidgetPropertyAlias(L);
                if (!alias)
                {
                    lua_pushnil(L);
                    return 1;
                }
                const std::string type(alias->metatable + strlen("KenshiLua."));
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[MyGUI]", "deprecated field",
                    type + "." + alias->property, type + ":" + alias->getter + "()");
                lua_settop(L, 1);
                return callWidgetMethod(L, alias->getter, 0);
            }

            static int lua_compat_widgetNewIndex(lua_State* L)
            {
                lua_settop(L, 3);
                const WidgetPropertyAlias* alias = findWidgetPropertyAlias(L);
                if (!alias || !alias->setter)
                    return genericPropertyNewIndex(L);
                const std::string type(alias->metatable + strlen("KenshiLua."));
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[MyGUI]", "deprecated field",
                    type + "." + alias->property, type + ":" + alias->setter + "(value)");
                lua_remove(L, 2);
                callWidgetMethod(L, alias->setter, 1);
                return 0;
            }

            static void warnWidgetAlias(lua_State* L, const char* legacy, const char* canonical)
            {
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[MyGUI]", "deprecated function", legacy, canonical);
            }

            static int lua_compat_imageBoxSetImageResource(lua_State* L)
            {
                warnWidgetAlias(L, "ImageBox:setImageResource(name)", "ImageBox:setItemResource(name)");
                MyGUI::ImageBox* box = MyGUIBindings::checkWidget<MyGUI::ImageBox>(L, 1);
                box->setItemResource(luaL_checkstring(L, 2));
                return 0;
            }

            static int lua_compat_menuControlSetPopupMode(lua_State* L)
            {
                warnWidgetAlias(L, "MenuControl:setPopupMode(value)", "MenuControl:setPopupAccept(value)");
                MyGUIBindings::checkWidget<MyGUI::MenuControl>(L, 1)->setPopupAccept(lua_toboolean(L, 2) != 0);
                return 0;
            }

            static int lua_compat_menuControlGetPopupMode(lua_State* L)
            {
                warnWidgetAlias(L, "MenuControl:getPopupMode()", "MenuControl:getPopupAccept()");
                lua_pushboolean(L, MyGUIBindings::checkWidget<MyGUI::MenuControl>(L, 1)->getPopupAccept() ? 1 : 0);
                return 1;
            }

            // Item data set from Lua cannot be read back: getItemDataAt is a C++ template.
            static int lua_compat_menuControlSetItemDataAt(lua_State* L)
            {
                warnWidgetAlias(L, "MenuControl:setItemDataAt(index, text)", "nothing; Lua cannot read item data back");
                MyGUI::MenuControl* menu = MyGUIBindings::checkWidget<MyGUI::MenuControl>(L, 1);
                const size_t index = (size_t)luaL_checkinteger(L, 2);
                const char* data = luaL_checkstring(L, 3);
                if (index < menu->getItemCount())
                    menu->setItemDataAt(index, std::string(data));
                return 0;
            }

            static int lua_compat_menuItemSetItemData(lua_State* L)
            {
                warnWidgetAlias(L, "MenuItem:setItemData(text)", "nothing; Lua cannot read item data back");
                MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 1)->setItemData(std::string(luaL_checkstring(L, 2)));
                return 0;
            }

            static int lua_compat_menuItemClearItemData(lua_State* L)
            {
                warnWidgetAlias(L, "MenuItem:clearItemData()", "MenuItem:getMenuCtrlParent():clearItemData(item)");
                MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 1)->setItemData(MyGUI::Any::Null);
                return 0;
            }

            static int lua_compat_menuItemRemoveItemChild(lua_State* L)
            {
                warnWidgetAlias(L, "MenuItem:removeItemChild()", "MenuItem:getMenuCtrlParent():removeItemChild(item)");
                MyGUI::MenuItem* item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 1);
                if (item->getMenuCtrlParent())
                    item->getMenuCtrlParent()->removeItemChild(item);
                return 0;
            }

            // MyGUI's TabControl always selects a tab: the old call passed ITEM_NONE, which MyGUI
            // rejects, so it has always failed. It now fails with MyGUI's message as a Lua error.
            static int lua_compat_tabControlClearIndexSelected(lua_State* L)
            {
                warnWidgetAlias(L, "TabControl:clearIndexSelected()", "nothing; a TabControl always has a selected tab");
                MyGUI::TabControl* tabs = MyGUIBindings::checkWidget<MyGUI::TabControl>(L, 1);
                std::string error;
                try
                {
                    tabs->setIndexSelected(MyGUI::ITEM_NONE);
                    return 0;
                }
                catch (const MyGUI::Exception& e)
                {
                    error = e.what();
                }
                return luaL_error(L, "TabControl:clearIndexSelected: %s", error.c_str());
            }

            // Old argument forms of the setters that take a MyGUI value. The hand-written bindings read the
            // value from a table, a string (Colour), missing or extra numbers or numeric strings; C++ takes
            // the value, or exactly its numbers where MyGUI has that overload. Upvalue 1 is the generated
            // method, 2 the value kind, 3 the Lua name, 4 the value's argument index, 5 whether MyGUI also
            // takes the value's numbers.
            enum LegacyValueKind
            {
                LegacyValue_Point,
                LegacyValue_Size,
                LegacyValue_Coord,
                LegacyValue_Colour,
                LegacyValue_FloatPoint,
                LegacyValue_FloatSize,
                LegacyValue_FloatCoord
            };

            static const struct
            {
                int numbers;
                const char* value;
            } s_legacyValueKinds[] = {
                { 2, "MyGUI.IntPoint(left, top)" },
                { 2, "MyGUI.IntSize(width, height)" },
                { 4, "MyGUI.IntCoord(left, top, width, height)" },
                { 4, "MyGUI.Colour(red, green, blue, alpha)" },
                { 2, "MyGUI.FloatPoint(left, top)" },
                { 2, "MyGUI.FloatSize(width, height)" },
                { 4, "MyGUI.FloatCoord(left, top, width, height)" }
            };

            static bool isCppValueArgument(lua_State* L, int arg, int numbers)
            {
                const int count = lua_gettop(L) - arg + 1;
                if (count == 1 && lua_type(L, arg) == LUA_TUSERDATA)
                    return true;
                if (numbers == 0 || count != numbers)
                    return false;
                for (int i = 0; i < numbers; ++i)
                {
                    if (lua_type(L, arg + i) != LUA_TNUMBER)
                        return false;
                }
                return true;
            }

            static int callUpvalueFunction(lua_State* L)
            {
                lua_pushvalue(L, lua_upvalueindex(1));
                lua_insert(L, 1);
                lua_call(L, lua_gettop(L) - 1, LUA_MULTRET);
                return lua_gettop(L);
            }

            static int lua_compat_valueArgument(lua_State* L)
            {
                const int kind = (int)lua_tointeger(L, lua_upvalueindex(2));
                const int arg = (int)lua_tointeger(L, lua_upvalueindex(4));
                const int numbers = lua_toboolean(L, lua_upvalueindex(5)) ? s_legacyValueKinds[kind].numbers : 0;
                if (isCppValueArgument(L, arg, numbers))
                    return callUpvalueFunction(L);

                const std::string name = lua_tostring(L, lua_upvalueindex(3));
                const std::string before = arg > 2 ? "..., " : "";
                const char* legacy = kind == LegacyValue_Colour ? "a table, a string or numbers" : "a table or numbers";
                warnWidgetAlias(L, (name + "(" + before + legacy + ")").c_str(),
                    (name + "(" + before + s_legacyValueKinds[kind].value + ")").c_str());

                switch (kind)
                {
                case LegacyValue_Point:
                {
                    const MyGUI::IntPoint value = MyGUIBindings::readIntPoint(L, arg);
                    lua_settop(L, arg - 1);
                    pushValue<MyGUI::IntPoint>(L, value, IntPointBinding::getMetatableName());
                    break;
                }
                case LegacyValue_Size:
                {
                    const MyGUI::IntSize value = MyGUIBindings::readIntSize(L, arg);
                    lua_settop(L, arg - 1);
                    pushValue<MyGUI::IntSize>(L, value, IntSizeBinding::getMetatableName());
                    break;
                }
                case LegacyValue_Coord:
                {
                    const MyGUI::IntCoord value = MyGUIBindings::readIntCoord(L, arg);
                    lua_settop(L, arg - 1);
                    pushValue<MyGUI::IntCoord>(L, value, IntCoordBinding::getMetatableName());
                    break;
                }
                case LegacyValue_Colour:
                {
                    const MyGUI::Colour value = MyGUIBindings::readColour(L, arg);
                    lua_settop(L, arg - 1);
                    pushValue<MyGUI::Colour>(L, value, ColourBinding::getMetatableName());
                    break;
                }
                case LegacyValue_FloatPoint:
                {
                    const MyGUI::FloatPoint value((float)luaL_checknumber(L, arg), (float)luaL_checknumber(L, arg + 1));
                    lua_settop(L, arg - 1);
                    pushValue<MyGUI::FloatPoint>(L, value, FloatPointBinding::getMetatableName());
                    break;
                }
                case LegacyValue_FloatSize:
                {
                    const MyGUI::FloatSize value((float)luaL_checknumber(L, arg), (float)luaL_checknumber(L, arg + 1));
                    lua_settop(L, arg - 1);
                    pushValue<MyGUI::FloatSize>(L, value, FloatSizeBinding::getMetatableName());
                    break;
                }
                default:
                {
                    const MyGUI::FloatCoord value((float)luaL_checknumber(L, arg), (float)luaL_checknumber(L, arg + 1),
                        (float)luaL_checknumber(L, arg + 2), (float)luaL_checknumber(L, arg + 3));
                    lua_settop(L, arg - 1);
                    pushValue<MyGUI::FloatCoord>(L, value, FloatCoordBinding::getMetatableName());
                    break;
                }
                }
                return callUpvalueFunction(L);
            }

            // Optional arguments the hand-written bindings read with luaL_opt*, where an explicit nil meant
            // the default. A trailing nil is dropped, so C++ applies its default, and a nil before a later
            // argument takes the default the old binding used. Upvalue 1 is the generated method, 2 the Lua
            // name, 3 the first optional argument, 4 the argument with a middle default (0 for none), 5 it.
            static int lua_compat_optionalNil(lua_State* L)
            {
                const int first = (int)lua_tointeger(L, lua_upvalueindex(3));
                const int middle = (int)lua_tointeger(L, lua_upvalueindex(4));
                bool changed = false;
                int top = lua_gettop(L);
                while (top >= first && lua_isnil(L, top))
                {
                    lua_settop(L, --top);
                    changed = true;
                }
                if (middle && middle < top && lua_isnil(L, middle))
                {
                    lua_pushvalue(L, lua_upvalueindex(5));
                    lua_replace(L, middle);
                    changed = true;
                }
                if (changed)
                {
                    const std::string name = lua_tostring(L, lua_upvalueindex(2));
                    warnWidgetAlias(L, (name + "(..., nil)").c_str(),
                        (name + " with the optional argument left out, or its value").c_str());
                }
                return callUpvalueFunction(L);
            }

            // LayoutManager:loadLayout(file, prefix, parent) read a parent that is not a widget as none.
            static int lua_compat_loadLayoutParent(lua_State* L)
            {
                if (!lua_isnoneornil(L, 4) && !MyGUIBindings::toWidget(L, 4))
                {
                    warnWidgetAlias(L, "LayoutManager:loadLayout(file, prefix, notAWidget)",
                        "LayoutManager:loadLayout(file, prefix) or loadLayout(file, prefix, parentWidget)");
                    lua_settop(L, 3);
                }
                return callUpvalueFunction(L);
            }

            // Gui:destroyWidgets and LayoutManager:unloadLayout ignored an argument that is not a table and
            // skipped the entries that are not widgets. Upvalue 2 is the Lua name.
            static int lua_compat_widgetArray(lua_State* L)
            {
                const std::string name = lua_tostring(L, lua_upvalueindex(2));
                if (!lua_istable(L, 2))
                {
                    warnWidgetAlias(L, (name + "(notATable)").c_str(), (name + "(widgets)").c_str());
                    return 0;
                }
                const int count = (int)lua_objlen(L, 2);
                bool skipped = false;
                for (int i = 1; i <= count && !skipped; ++i)
                {
                    lua_rawgeti(L, 2, i);
                    skipped = !MyGUIBindings::toWidget(L, -1);
                    lua_pop(L, 1);
                }
                if (skipped)
                {
                    warnWidgetAlias(L, (name + "(an array with entries that are not widgets)").c_str(),
                        (name + "(an array of widgets)").c_str());
                    lua_newtable(L);
                    int kept = 0;
                    for (int i = 1; i <= count; ++i)
                    {
                        lua_rawgeti(L, 2, i);
                        if (MyGUIBindings::toWidget(L, -1))
                            lua_rawseti(L, -2, ++kept);
                        else
                            lua_pop(L, 1);
                    }
                    lua_replace(L, 2);
                }
                return callUpvalueFunction(L);
            }

            // InputManager:setKeyFocusWidget(nil) cleared the key focus.
            static int lua_compat_setKeyFocusWidgetNil(lua_State* L)
            {
                if (!lua_isnoneornil(L, 2))
                    return callUpvalueFunction(L);
                warnWidgetAlias(L, "InputManager:setKeyFocusWidget(nil)", "InputManager:resetKeyFocusWidget()");
                MyGUI::InputManager::getInstance().setKeyFocusWidget(nullptr);
                return 0;
            }

            // setTextAlign took an Align name ("Center"), which reached MyGUI's TextAlign property.
            static int lua_compat_setTextAlignName(lua_State* L)
            {
                if (lua_type(L, 2) != LUA_TSTRING || lua_isnumber(L, 2))
                    return callUpvalueFunction(L);
                const std::string name = lua_tostring(L, lua_upvalueindex(2));
                warnWidgetAlias(L, (name + "(\"" + lua_tostring(L, 2) + "\")").c_str(),
                    (name + "(MyGUI.Align." + lua_tostring(L, 2) + ")").c_str());
                WidgetBinding::getInstance(L, 1)->setProperty("TextAlign", lua_tostring(L, 2));
                return 0;
            }

            static int lua_compat_setImageInfo(lua_State* L);
            static int lua_compat_setImageRect(lua_State* L);

            // ImageBox:setImageInfo and setImageRect were shims over setImageTexture, setImageCoord and
            // setImageTile, taking numbers or tables, and setImageRect read its values as a coord.
            static int lua_compat_imageBoxSetImageInfo(lua_State* L)
            {
                if (lua_gettop(L) == 4 && lua_type(L, 2) == LUA_TSTRING &&
                    testObject<MyGUI::IntCoord>(L, 3, IntCoordBinding::getMetatableName()) &&
                    testObject<MyGUI::IntSize>(L, 4, IntSizeBinding::getMetatableName()))
                    return callUpvalueFunction(L);
                warnWidgetAlias(L, "ImageBox:setImageInfo(texture, left, top, width, height[, tileWidth, tileHeight])",
                    "ImageBox:setImageInfo(texture, MyGUI.IntCoord(left, top, width, height), MyGUI.IntSize(tileWidth, tileHeight))");
                return lua_compat_setImageInfo(L);
            }

            static int lua_compat_imageBoxSetImageRect(lua_State* L)
            {
                if (lua_gettop(L) == 2 && testObject<MyGUI::IntRect>(L, 2, IntRectBinding::getMetatableName()))
                    return callUpvalueFunction(L);
                warnWidgetAlias(L, "ImageBox:setImageRect(left, top, width, height)",
                    "ImageBox:setImageCoord(MyGUI.IntCoord(left, top, width, height))");
                return lua_compat_setImageRect(L);
            }

            // Canvas:createTexture() used TRM_PT_VIEW_ALL, and three numbers were (width, height, mode),
            // which C++ cannot tell from (mode, usage, format).
            static int lua_compat_canvasCreateTexture(lua_State* L)
            {
                const int top = lua_gettop(L);
                const bool sized = top == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER &&
                    lua_type(L, 4) == LUA_TNUMBER;
                if (top != 1 && !sized)
                    return callUpvalueFunction(L);
                MyGUI::Canvas* canvas = MyGUIBindings::checkWidget<MyGUI::Canvas>(L, 1);
                if (sized)
                {
                    warnWidgetAlias(L, "Canvas:createTexture(width, height, mode)",
                        "Canvas:createTexture(MyGUI.IntSize(width, height), mode) or createTexture(width, height, mode, usage)");
                }
                else
                {
                    warnWidgetAlias(L, "Canvas:createTexture()",
                        "Canvas:createTexture(MyGUI.Canvas.TextureResizeMode.TRM_PT_VIEW_ALL)");
                }

                std::string error;
                try
                {
                    if (sized)
                    {
                        canvas->createTexture((int)lua_tointeger(L, 2), (int)lua_tointeger(L, 3),
                            (MyGUI::Canvas::TextureResizeMode)lua_tointeger(L, 4));
                    }
                    else
                    {
                        canvas->createTexture(MyGUI::Canvas::TRM_PT_VIEW_ALL);
                    }
                    return 0;
                }
                catch (const MyGUI::Exception& e)
                {
                    error = e.what();
                }
                return luaL_error(L, "MyGUI::Canvas::createTexture: %s", error.c_str());
            }

            // Widget has no caption in C++; the old methods reached TextBox (Button and Window derive
            // from it) or fell back to the Caption property.
            static int lua_compat_widgetGetCaption(lua_State* L)
            {
                warnWidgetAlias(L, "Widget:getCaption()", "TextBox:getCaption()");
                MyGUI::Widget* widget = WidgetBinding::getInstance(L, 1);
                if (MyGUI::TextBox* text = widget->castType<MyGUI::TextBox>(false))
                {
                    lua_pushstring(L, text->getCaption().asUTF8_c_str());
                    return 1;
                }
                lua_pushstring(L, "");
                return 1;
            }

            static int lua_compat_widgetSetCaption(lua_State* L)
            {
                warnWidgetAlias(L, "Widget:setCaption(text)", "TextBox:setCaption(text)");
                MyGUI::Widget* widget = WidgetBinding::getInstance(L, 1);
                const char* caption = luaL_checkstring(L, 2);
                if (MyGUI::TextBox* text = widget->castType<MyGUI::TextBox>(false))
                    text->setCaption(caption);
                else
                    widget->setProperty("Caption", caption);
                return 0;
            }

            // getRealPosition, getRealSize and getRealCoord have no C++ getter: they divide the
            // coordinate by the parent's size, and give zeros for a root widget.
            static int pushRealCoord(lua_State* L, const char* legacy, bool sizeOnly, int count)
            {
                warnWidgetAlias(L, legacy, "Widget:getCoord() divided by Widget:getParentSize()");
                MyGUI::Widget* widget = WidgetBinding::getInstance(L, 1);
                const MyGUI::IntCoord coord = widget->getCoord();
                const int values[4] = {
                    sizeOnly ? coord.width : coord.left,
                    sizeOnly ? coord.height : coord.top,
                    coord.width,
                    coord.height
                };
                MyGUI::IntSize parentSize;
                if (widget->getParent())
                    parentSize = widget->getParentSize();
                const bool scaled = parentSize.width > 0 && parentSize.height > 0;
                for (int i = 0; i < count; ++i)
                {
                    const int extent = i % 2 == 0 ? parentSize.width : parentSize.height;
                    lua_pushnumber(L, scaled ? (lua_Number)((float)values[i] / (float)extent) : 0.0);
                }
                return count;
            }

            static int lua_compat_widgetGetRealPosition(lua_State* L)
            {
                return pushRealCoord(L, "Widget:getRealPosition()", false, 2);
            }

            static int lua_compat_widgetGetRealSize(lua_State* L)
            {
                return pushRealCoord(L, "Widget:getRealSize()", true, 2);
            }

            static int lua_compat_widgetGetRealCoord(lua_State* L)
            {
                return pushRealCoord(L, "Widget:getRealCoord()", false, 4);
            }

            static int lua_compat_widgetGetCoordReal(lua_State* L)
            {
                return pushRealCoord(L, "Widget:getCoordReal()", false, 4);
            }

            static int lua_compat_widgetSetCoordReal(lua_State* L)
            {
                warnWidgetAlias(L, "Widget:setCoordReal(left, top, width, height)", "Widget:setRealCoord(left, top, width, height)");
                MyGUI::Widget* widget = WidgetBinding::getInstance(L, 1);
                widget->setRealCoord((float)luaL_checknumber(L, 2), (float)luaL_checknumber(L, 3),
                    (float)luaL_checknumber(L, 4), (float)luaL_checknumber(L, 5));
                return 0;
            }

            static int lua_compat_widgetGetType(lua_State* L)
            {
                warnWidgetAlias(L, "Widget:getType()", "Widget:getTypeName()");
                const std::string& type = WidgetBinding::getInstance(L, 1)->getTypeName();
                lua_pushlstring(L, type.c_str(), type.size());
                return 1;
            }

            // The old method always returned an empty string; the alias returns the layer's name.
            static int lua_compat_widgetGetLayerName(lua_State* L)
            {
                warnWidgetAlias(L, "Widget:getLayerName()", "Widget:getLayer():getName()");
                MyGUI::ILayer* layer = WidgetBinding::getInstance(L, 1)->getLayer();
                lua_pushstring(L, layer ? layer->getName().c_str() : "");
                return 1;
            }

            static int lua_compat_widgetGetRootWidget(lua_State* L)
            {
                warnWidgetAlias(L, "Widget:getRootWidget()", "Widget:getParent() until Widget:isRootWidget()");
                MyGUI::Widget* widget = WidgetBinding::getInstance(L, 1);
                while (widget->getParent())
                    widget = widget->getParent();
                return MyGUIBindings::pushWidget(L, widget);
            }

            // The old Widget:destroy(): releases the widget's callbacks and tracking, then destroys it.
            static void legacyDestroyWidget(MyGUI::Widget* widget)
            {
                MyGUIBindings::cleanupWidgetRecursive(widget);
                try
                {
                    if (MyGUI::Gui::getInstancePtr())
                        MyGUI::Gui::getInstance().destroyWidget(widget);
                }
                catch (...)
                {
                }
            }

            static int lua_compat_widgetDestroy(lua_State* L)
            {
                warnWidgetAlias(L, "Widget:destroy()", "MyGUI.Gui.getInstance():destroyWidget(widget)");
                legacyDestroyWidget(WidgetBinding::getInstance(L, 1));
                return 0;
            }

            // The old raise went through LayerManager::upLayerItem, kept here.
            static int lua_compat_widgetBringToFront(lua_State* L)
            {
                warnWidgetAlias(L, "Widget:bringToFront()", "Widget:upLayerItem()");
                MyGUI::Widget* widget = WidgetBinding::getInstance(L, 1);
                if (MyGUI::LayerManager::getInstancePtr())
                    MyGUI::LayerManager::getInstance().upLayerItem(widget);
                return 0;
            }

            // Widget:createWidget(type, skin, left, top, width, height[, align][, name]): C++ needs the
            // align. The Real form takes fractions of the parent.
            static int legacyCreateChild(lua_State* L, bool real)
            {
                MyGUI::Widget* parent = WidgetBinding::getInstance(L, 1);
                const char* type = luaL_checkstring(L, 2);
                const char* skin = luaL_checkstring(L, 3);
                int align = (int)MyGUI::Align::Default;
                const char* name = "";
                if (lua_gettop(L) >= 8)
                {
                    if (lua_type(L, 8) == LUA_TNUMBER)
                    {
                        align = (int)lua_tointeger(L, 8);
                        name = luaL_optstring(L, 9, "");
                    }
                    else if (lua_isstring(L, 8))
                    {
                        name = lua_tostring(L, 8);
                    }
                }
                MyGUIBindings::validateWidgetSkin(type, skin);
                const MyGUI::Align alignValue = MyGUI::Align((MyGUI::Align::Enum)align);
                MyGUI::Widget* child = real
                    ? parent->createWidgetRealT(type, skin, (float)luaL_checknumber(L, 4), (float)luaL_checknumber(L, 5),
                        (float)luaL_checknumber(L, 6), (float)luaL_checknumber(L, 7), alignValue, name)
                    : parent->createWidgetT(type, skin, (int)luaL_checkinteger(L, 4), (int)luaL_checkinteger(L, 5),
                        (int)luaL_checkinteger(L, 6), (int)luaL_checkinteger(L, 7), alignValue, name);
                if (!child)
                {
                    lua_pushnil(L);
                    return 1;
                }
                MyGUIBindings::trackLuaCreatedWidget(L, child, parent);
                return MyGUIBindings::pushWidget(L, child);
            }

            static int lua_compat_widgetCreateWidget(lua_State* L)
            {
                warnWidgetAlias(L, "Widget:createWidget(type, skin, left, top, width, height, ...)",
                    "Widget:createWidgetT(type, skin, left, top, width, height, align, name)");
                return legacyCreateChild(L, false);
            }

            static int lua_compat_widgetCreateWidgetReal(lua_State* L)
            {
                warnWidgetAlias(L, "Widget:createWidgetReal(type, skin, left, top, width, height, ...)",
                    "Widget:createWidgetRealT(type, skin, left, top, width, height, align, name)");
                return legacyCreateChild(L, true);
            }

            // MyGUI.createButton, MyGUI.createButtonReal and the other typed factories. Upvalue 1 is
            // the widget type, 2 the default skin, 3 the flags below.
            enum LegacyFactoryFlags
            {
                LegacyFactory_Real = 1,
                LegacyFactory_Caption = 2,
                LegacyFactory_ValidateSkin = 4
            };

            static int lua_compat_typedFactory(lua_State* L)
            {
                const std::string type = lua_tostring(L, lua_upvalueindex(1));
                const std::string defaultSkin = lua_tostring(L, lua_upvalueindex(2));
                const int flags = (int)lua_tointeger(L, lua_upvalueindex(3));
                const bool real = (flags & LegacyFactory_Real) != 0;
                const char* method = real ? "createWidgetRealT" : "createWidgetT";
                const std::string call = "create" + type + (real ? "Real" : "") + "(...)";
                const std::string canonical = std::string("MyGUI.Gui.getInstance():") + method + "(\"" + type +
                    "\", skin, coord, align, layer, name) or parent:" + method + "(\"" + type + "\", skin, coord, align, name)";
                warnGlobalHelper(L, call, canonical);

                int startIdx = 1;
                const char* caption = nullptr;
                if ((flags & LegacyFactory_Caption) && lua_type(L, 1) == LUA_TSTRING && lua_type(L, 2) == LUA_TSTRING)
                {
                    caption = lua_tostring(L, 1);
                    startIdx = 2;
                }
                MyGUIBindings::WidgetCreateParams p = MyGUIBindings::parseWidgetParams(L, startIdx, defaultSkin, real);
                if (flags & LegacyFactory_ValidateSkin)
                    MyGUIBindings::validateWidgetSkin(type, p.skin);
                if (!MyGUI::Gui::getInstancePtr())
                    return luaL_error(L, "MyGUI is not initialized");

                MyGUI::Widget* widget = nullptr;
                if (p.parent)
                {
                    widget = p.isRelative
                        ? p.parent->createWidgetRealT(type, p.skin, p.relLeft, p.relTop, p.relWidth, p.relHeight, p.align, p.name)
                        : p.parent->createWidgetT(type, p.skin, p.left, p.top, p.width, p.height, p.align, p.name);
                }
                else
                {
                    widget = p.isRelative
                        ? MyGUI::Gui::getInstance().createWidgetRealT(type, p.skin, p.relLeft, p.relTop, p.relWidth, p.relHeight, p.align, p.layer, p.name)
                        : MyGUI::Gui::getInstance().createWidgetT(type, p.skin, p.left, p.top, p.width, p.height, p.align, p.layer, p.name);
                }
                if (!widget)
                {
                    lua_pushnil(L);
                    return 1;
                }
                if (caption)
                    widget->setProperty("Caption", caption);
                MyGUIBindings::trackLuaCreatedWidget(L, widget, p.parent);
                return MyGUIBindings::pushWidget(L, widget);
            }

            // Upvalue 1 is the old global's name.
            static int lua_compat_globalUpLayerItem(lua_State* L)
            {
                warnGlobalHelper(L, std::string(lua_tostring(L, lua_upvalueindex(1))) + "(widget)",
                    "MyGUI.LayerManager.getInstance():upLayerItem(widget)");
                MyGUI::Widget* widget = WidgetBinding::getInstance(L, 1);
                if (MyGUI::LayerManager::getInstancePtr())
                    MyGUI::LayerManager::getInstance().upLayerItem(widget);
                return 0;
            }

            static int lua_compat_resetKeyFocus(lua_State* L)
            {
                warnGlobalHelper(L, "resetKeyFocus()", "MyGUI.InputManager.getInstance():resetKeyFocusWidget()");
                if (MyGUI::InputManager::getInstancePtr())
                {
                    if (MyGUI::InputManager::getInstance().getKeyFocusWidget())
                    {
                        MyGUI::InputManager::getInstance().resetKeyFocusWidget();
                    }
                }
                return 0;
            }

            static int lua_compat_setPointerVisible(lua_State* L)
            {
                warnGlobalHelper(L, "setPointerVisible(visible)", "MyGUI.PointerManager.getInstance():setVisible(visible)");
                bool visible = lua_isboolean(L, 1) ? (lua_toboolean(L, 1) != 0) : true;
                if (MyGUI::PointerManager::getInstancePtr())
                {
                    MyGUI::PointerManager::getInstance().setVisible(visible);
                }
                return 0;
            }

            static int lua_compat_isResourceExist(lua_State* L)
            {
                warnGlobalHelper(L, "isResourceExist(name)", "MyGUI.SkinManager.getInstance():isExist(name)");
                const char* name = luaL_optstring(L, 1, "");
                bool exists = false;
                if (MyGUI::SkinManager::getInstancePtr() && name && name[0])
                {
                    exists = MyGUI::SkinManager::getInstance().isExist(name);
                }
                lua_pushboolean(L, exists ? 1 : 0);
                return 1;
            }

            static int lua_compat_loadResource(lua_State* L)
            {
                warnGlobalHelper(L, "loadResource(file, prefix, parent)",
                    "MyGUI.LayoutManager.getInstance():loadLayout(file, prefix, parent)");
                if (!MyGUI::LayoutManager::getInstancePtr() || !lua_isstring(L, 1))
                {
                    lua_pushnil(L);
                    return 1;
                }
                return legacyLoadLayout(L, 1);
            }

            static int lua_compat_createWidget(lua_State* L)
            {
                // Upvalue 1: rawCreateWidget
                int top = lua_gettop(L);
                if (top >= 7 && lua_isstring(L, 7))
                {
                    bool arg8IsUd = (top >= 8 && lua_isuserdata(L, 8));
                    bool arg8IsStrNo9 = (top >= 8 && lua_isstring(L, 8) && (top < 9 || lua_isnil(L, 9)));

                    if (arg8IsUd)
                    {
                        lua_getfield(L, 8, "createWidget");
                        if (lua_isfunction(L, -1))
                        {
                            lua_pushvalue(L, 8); // self (parent)
                            lua_pushvalue(L, 1); // widgetType
                            lua_pushvalue(L, 2); // skin
                            lua_pushvalue(L, 3); // x
                            lua_pushvalue(L, 4); // y
                            lua_pushvalue(L, 5); // w
                            lua_pushvalue(L, 6); // h
                            lua_pushinteger(L, 0); // align
                            lua_pushvalue(L, 7); // name
                            lua_call(L, 8, 1);
                            return 1;
                        }
                        lua_pop(L, 1);
                    }
                    else if (arg8IsStrNo9)
                    {
                        const char* layerStr = lua_tostring(L, 8);
                        const char* layer = (layerStr && layerStr[0]) ? layerStr : "Window";

                        lua_pushvalue(L, lua_upvalueindex(1)); // rawCreateWidget
                        lua_pushvalue(L, 1); // widgetType
                        lua_pushvalue(L, 2); // skin
                        lua_pushvalue(L, 3); // x
                        lua_pushvalue(L, 4); // y
                        lua_pushvalue(L, 5); // w
                        lua_pushvalue(L, 6); // h
                        lua_pushinteger(L, 0); // align
                        lua_pushstring(L, layer); // layer
                        lua_pushvalue(L, 7); // name
                        lua_call(L, 9, 1);
                        return 1;
                    }
                }

                // Default: forward directly to rawCreateWidget
                lua_pushvalue(L, lua_upvalueindex(1));
                for (int i = 1; i <= top; ++i)
                {
                    lua_pushvalue(L, i);
                }
                lua_call(L, top, LUA_MULTRET);
                return lua_gettop(L) - top;
            }

            // ========================================================================
            // Shared Widget Compatibility Methods
            // ========================================================================

            static void getViewportSize(int& vw, int& vh)
            {
                vw = 1920;
                vh = 1080;
                if (MyGUI::RenderManager::getInstancePtr())
                {
                    const MyGUI::IntSize& sz = MyGUI::RenderManager::getInstance().getViewSize();
                    if (sz.width > 0 && sz.height > 0)
                    {
                        vw = sz.width;
                        vh = sz.height;
                    }
                }
            }

            static int lua_compat_setPositionReal(lua_State* L)
            {
                MyGUI::Widget* w = WidgetBinding::getInstance(L, 1);
                int vw = 1920, vh = 1080;
                getViewportSize(vw, vh);

                double x = luaL_optnumber(L, 2, 0.0);
                double y = luaL_optnumber(L, 3, 0.0);
                int px = (int)std::floor(x * vw + 0.5);
                int py = (int)std::floor(y * vh + 0.5);

                if (w)
                {
                    w->setPosition(px, py);
                    if (lua_gettop(L) >= 5 && !lua_isnil(L, 4) && !lua_isnil(L, 5))
                    {
                        double width = luaL_checknumber(L, 4);
                        double height = luaL_checknumber(L, 5);
                        w->setSize((int)std::floor(width * vw + 0.5), (int)std::floor(height * vh + 0.5));
                    }
                }
                else if (lua_istable(L, 1) || lua_isuserdata(L, 1))
                {
                    lua_getfield(L, 1, "setPosition");
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushvalue(L, 1);
                        lua_pushinteger(L, px);
                        lua_pushinteger(L, py);
                        lua_pcall(L, 3, 0, 0);
                    }
                    else
                    {
                        lua_pop(L, 1);
                    }

                    if (lua_gettop(L) >= 5 && !lua_isnil(L, 4) && !lua_isnil(L, 5))
                    {
                        double width = luaL_checknumber(L, 4);
                        double height = luaL_checknumber(L, 5);
                        int pw = (int)std::floor(width * vw + 0.5);
                        int ph = (int)std::floor(height * vh + 0.5);

                        lua_getfield(L, 1, "setSize");
                        if (lua_isfunction(L, -1))
                        {
                            lua_pushvalue(L, 1);
                            lua_pushinteger(L, pw);
                            lua_pushinteger(L, ph);
                            lua_pcall(L, 3, 0, 0);
                        }
                        else
                        {
                            lua_pop(L, 1);
                        }
                    }
                }
                return 0;
            }

            static int lua_compat_getImageSize(lua_State* L)
            {
                MyGUI::Widget* w = WidgetBinding::getInstance(L, 1);
                if (w)
                {
                    MyGUI::IntSize sz = w->getSize();
                    lua_pushinteger(L, sz.width);
                    lua_pushinteger(L, sz.height);
                    return 2;
                }
                else if (lua_istable(L, 1) || lua_isuserdata(L, 1))
                {
                    lua_getfield(L, 1, "getSize");
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushvalue(L, 1);
                        if (lua_pcall(L, 1, 2, 0) == 0)
                        {
                            return 2;
                        }
                        lua_pop(L, 1);
                    }
                    else
                    {
                        lua_pop(L, 1);
                    }
                }
                lua_pushinteger(L, 0);
                lua_pushinteger(L, 0);
                return 2;
            }

            static int lua_compat_setImageInfo(lua_State* L)
            {
                if (!lua_isnoneornil(L, 2))
                {
                    lua_getfield(L, 1, "setImageTexture");
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushvalue(L, 1);
                        lua_pushvalue(L, 2);
                        lua_pcall(L, 2, 0, 0);
                    }
                    else
                    {
                        lua_pop(L, 1);
                    }
                }

                if (!lua_isnoneornil(L, 6)) // a5 ~= nil
                {
                    lua_getfield(L, 1, "setImageCoord");
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushvalue(L, 1);
                        lua_pushvalue(L, 3);
                        lua_pushvalue(L, 4);
                        lua_pushvalue(L, 5);
                        lua_pushvalue(L, 6);
                        lua_pcall(L, 5, 0, 0);
                    }
                    else
                    {
                        lua_pop(L, 1);
                    }

                    if (!lua_isnoneornil(L, 7) && !lua_isnoneornil(L, 8))
                    {
                        lua_getfield(L, 1, "setImageTile");
                        if (lua_isfunction(L, -1))
                        {
                            lua_pushvalue(L, 1);
                            lua_pushvalue(L, 7);
                            lua_pushvalue(L, 8);
                            lua_pcall(L, 3, 0, 0);
                        }
                        else
                        {
                            lua_pop(L, 1);
                        }
                    }
                }
                else
                {
                    if (!lua_isnoneornil(L, 3))
                    {
                        lua_getfield(L, 1, "setImageCoord");
                        if (lua_isfunction(L, -1))
                        {
                            lua_pushvalue(L, 1);
                            lua_pushvalue(L, 3);
                            lua_pcall(L, 2, 0, 0);
                        }
                        else
                        {
                            lua_pop(L, 1);
                        }
                    }
                    if (!lua_isnoneornil(L, 4))
                    {
                        lua_getfield(L, 1, "setImageTile");
                        if (lua_isfunction(L, -1))
                        {
                            lua_pushvalue(L, 1);
                            lua_pushvalue(L, 4);
                            lua_pcall(L, 2, 0, 0);
                        }
                        else
                        {
                            lua_pop(L, 1);
                        }
                    }
                }
                return 0;
            }

            static int lua_compat_setImageRect(lua_State* L)
            {
                lua_getfield(L, 1, "setImageCoord");
                if (lua_isfunction(L, -1))
                {
                    lua_pushvalue(L, 1);
                    if (!lua_isnoneornil(L, 5))
                    {
                        lua_pushvalue(L, 2);
                        lua_pushvalue(L, 3);
                        lua_pushvalue(L, 4);
                        lua_pushvalue(L, 5);
                        lua_pcall(L, 5, 0, 0);
                    }
                    else
                    {
                        lua_pushvalue(L, 2);
                        lua_pcall(L, 2, 0, 0);
                    }
                }
                else
                {
                    lua_pop(L, 1);
                }
                return 0;
            }

            // ========================================================================
            // Base Widget Monolithic Property Fallbacks
            // ========================================================================

            static int lua_compat_prop_setString(lua_State* L)
            {
                const char* prop = lua_tostring(L, lua_upvalueindex(1));
                if (!prop) return 0;

                size_t len = 0;
                const char* val = luaL_tolstring(L, 2, &len);
                const char* valStr = val ? val : "";

                MyGUI::Widget* w = WidgetBinding::getInstance(L, 1);
                if (w)
                {
                    w->setProperty(prop, valStr);
                }
                else if (lua_istable(L, 1) || lua_isuserdata(L, 1))
                {
                    lua_getfield(L, 1, "setProperty");
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushvalue(L, 1);
                        lua_pushstring(L, prop);
                        lua_pushstring(L, valStr);
                        lua_pcall(L, 3, 0, 0);
                    }
                    else
                    {
                        lua_pop(L, 1);
                    }
                }
                lua_pop(L, 1); // pop string pushed by luaL_tolstring
                return 0;
            }

            static int lua_compat_prop_getString(lua_State* L)
            {
                const char* prop = lua_tostring(L, lua_upvalueindex(1));
                if (lua_istable(L, 1) || lua_isuserdata(L, 1))
                {
                    lua_getfield(L, 1, "getProperty");
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushvalue(L, 1);
                        lua_pushstring(L, prop ? prop : "");
                        if (lua_pcall(L, 2, 1, 0) == 0 && lua_isstring(L, -1))
                        {
                            return 1;
                        }
                        lua_pop(L, 1);
                    }
                    else
                    {
                        lua_pop(L, 1);
                    }
                }

                MyGUI::Widget* w = WidgetBinding::getInstance(L, 1);
                if (w && prop && w->isUserString(prop))
                {
                    lua_pushstring(L, w->getUserString(prop).c_str());
                    return 1;
                }

                lua_pushliteral(L, "");
                return 1;
            }

            static int lua_compat_prop_getNumber(lua_State* L)
            {
                const char* prop = lua_tostring(L, lua_upvalueindex(1));
                if (lua_istable(L, 1) || lua_isuserdata(L, 1))
                {
                    lua_getfield(L, 1, "getProperty");
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushvalue(L, 1);
                        lua_pushstring(L, prop ? prop : "");
                        if (lua_pcall(L, 2, 1, 0) == 0)
                        {
                            if (lua_isnumber(L, -1))
                            {
                                return 1;
                            }
                            if (lua_isstring(L, -1))
                            {
                                double d = atof(lua_tostring(L, -1));
                                lua_pop(L, 1);
                                lua_pushnumber(L, d);
                                return 1;
                            }
                        }
                        lua_pop(L, 1);
                    }
                    else
                    {
                        lua_pop(L, 1);
                    }
                }

                MyGUI::Widget* w = WidgetBinding::getInstance(L, 1);
                if (w && prop && w->isUserString(prop))
                {
                    double d = atof(w->getUserString(prop).c_str());
                    lua_pushnumber(L, d);
                    return 1;
                }

                lua_pushnumber(L, 0);
                return 1;
            }

            static int lua_compat_prop_setBool(lua_State* L)
            {
                const char* prop = lua_tostring(L, lua_upvalueindex(1));
                if (!prop) return 0;

                bool b = lua_toboolean(L, 2) != 0;
                const char* valStr = b ? "true" : "false";

                MyGUI::Widget* w = WidgetBinding::getInstance(L, 1);
                if (w)
                {
                    w->setProperty(prop, valStr);
                }
                else if (lua_istable(L, 1) || lua_isuserdata(L, 1))
                {
                    lua_getfield(L, 1, "setProperty");
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushvalue(L, 1);
                        lua_pushstring(L, prop);
                        lua_pushstring(L, valStr);
                        lua_pcall(L, 3, 0, 0);
                    }
                    else
                    {
                        lua_pop(L, 1);
                    }
                }
                return 0;
            }

            static int lua_compat_prop_getBool(lua_State* L)
            {
                const char* prop = lua_tostring(L, lua_upvalueindex(1));
                if (lua_istable(L, 1) || lua_isuserdata(L, 1))
                {
                    lua_getfield(L, 1, "getProperty");
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushvalue(L, 1);
                        lua_pushstring(L, prop ? prop : "");
                        if (lua_pcall(L, 2, 1, 0) == 0 && lua_isstring(L, -1))
                        {
                            bool b = (strcmp(lua_tostring(L, -1), "true") == 0);
                            lua_pop(L, 1);
                            lua_pushboolean(L, b ? 1 : 0);
                            return 1;
                        }
                        lua_pop(L, 1);
                    }
                    else
                    {
                        lua_pop(L, 1);
                    }
                }

                MyGUI::Widget* w = WidgetBinding::getInstance(L, 1);
                if (w && prop && w->isUserString(prop))
                {
                    bool b = (w->getUserString(prop) == "true");
                    lua_pushboolean(L, b ? 1 : 0);
                    return 1;
                }

                lua_pushboolean(L, 0);
                return 1;
            }

            static int lua_compat_prop_setSize(lua_State* L)
            {
                const char* prop = lua_tostring(L, lua_upvalueindex(1));
                if (!prop) return 0;

                int width = (int)luaL_optinteger(L, 2, 0);
                int height = (int)luaL_optinteger(L, 3, 0);
                char buf[64];
                _snprintf(buf, sizeof(buf), "%d %d", width, height);

                MyGUI::Widget* w = WidgetBinding::getInstance(L, 1);
                if (w)
                {
                    w->setProperty(prop, buf);
                }
                else if (lua_istable(L, 1) || lua_isuserdata(L, 1))
                {
                    lua_getfield(L, 1, "setProperty");
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushvalue(L, 1);
                        lua_pushstring(L, prop);
                        lua_pushstring(L, buf);
                        lua_pcall(L, 3, 0, 0);
                    }
                    else
                    {
                        lua_pop(L, 1);
                    }
                }
                return 0;
            }

            static int lua_compat_prop_getSize(lua_State* L)
            {
                const char* prop = lua_tostring(L, lua_upvalueindex(1));
                std::string val;
                if (lua_istable(L, 1) || lua_isuserdata(L, 1))
                {
                    lua_getfield(L, 1, "getProperty");
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushvalue(L, 1);
                        lua_pushstring(L, prop ? prop : "");
                        if (lua_pcall(L, 2, 1, 0) == 0 && lua_isstring(L, -1))
                        {
                            val = lua_tostring(L, -1);
                        }
                        lua_pop(L, 1);
                    }
                    else
                    {
                        lua_pop(L, 1);
                    }
                }

                if (val.empty())
                {
                    MyGUI::Widget* w = WidgetBinding::getInstance(L, 1);
                    if (w && prop && w->isUserString(prop))
                    {
                        val = w->getUserString(prop);
                    }
                }

                int w = 0, h = 0;
                if (!val.empty())
                {
                    sscanf(val.c_str(), "%d %d", &w, &h);
                }
                lua_pushinteger(L, w);
                lua_pushinteger(L, h);
                return 2;
            }

            static int lua_compat_setVisibleSmooth(lua_State* L)
            {
                MyGUI::Widget* w = WidgetBinding::getInstance(L, 1);
                if (w)
                {
                    w->setVisible(lua_toboolean(L, 2) != 0);
                    return 0;
                }
                if (lua_istable(L, 1) || lua_isuserdata(L, 1))
                {
                    lua_getfield(L, 1, "setVisible");
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushvalue(L, 1);
                        lua_pushvalue(L, 2);
                        lua_pcall(L, 2, 0, 0);
                        return 0;
                    }
                    lua_pop(L, 1);
                }
                return 0;
            }

            static int lua_compat_destroySmooth(lua_State* L)
            {
                MyGUI::Widget* w = WidgetBinding::getInstance(L, 1);
                if (w)
                {
                    legacyDestroyWidget(w);
                    return 0;
                }
                if (lua_istable(L, 1) || lua_isuserdata(L, 1))
                {
                    lua_getfield(L, 1, "destroy");
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushvalue(L, 1);
                        lua_pcall(L, 1, 0, 0);
                        return 0;
                    }
                    lua_pop(L, 1);
                }
                return 0;
            }

            enum FallbackPropType
            {
                PropType_String,
                PropType_Number,
                PropType_Bool,
                PropType_Size,
            };

            struct FallbackPropRegistration
            {
                const char* setterName;
                const char* getterName;
                const char* propName;
                FallbackPropType type;
            };

            static const FallbackPropRegistration s_fallbackProps[] = {
                { "setFontName",        "getFontName",        "FontName",        PropType_String },
                { "setFontHeight",      "getFontHeight",      "FontHeight",      PropType_Number },
                { "setTextAlign",       "getTextAlign",       "TextAlign",       PropType_Number },
                { "setTextColour",      "getTextColour",      "TextColour",      PropType_String },
                { "setEditReadOnly",    "getEditReadOnly",    "EditReadOnly",    PropType_Bool },
                { "setEditPassword",    "getEditPassword",    "EditPassword",    PropType_Bool },
                { "setEditMultiLine",   "getEditMultiLine",   "EditMultiLine",   PropType_Bool },
                { "setEditStatic",      "getEditStatic",      "EditStatic",      PropType_Bool },
                { "setPasswordChar",    nullptr,              "PasswordChar",    PropType_String },
                { "setOnlyText",        "getOnlyText",        "OnlyText",        PropType_Bool },
                { "setMinSize",         "getMinSize",         "MinSize",         PropType_Size },
                { "setMaxSize",         "getMaxSize",         "MaxSize",         PropType_Size },
                { "setMovable",         "getMovable",         "Movable",         PropType_Bool },
                { "setStateSelected",   "getStateSelected",   "StateSelected",   PropType_Bool },
                { "setImageTexture",    nullptr,              "ImageTexture",    PropType_String },
                { "setImageCoord",      nullptr,              "ImageCoord",      PropType_String },
                { "setImageTile",       nullptr,              "ImageTile",       PropType_String },
                { "setImageIndex",      "getImageIndex",      "ImageIndex",      PropType_Number },
            };
        }

        void InstallEnumCompatibility(lua_State* L)
        {
            if (!L) return;
            installEnumCompatibility(L);
        }

        void InstallMyGUICompatibility(lua_State* L)
        {
            if (!L) return;

            // 1. Global MyGUI convenience helpers
            lua_getglobal(L, "MyGUI");
            if (lua_istable(L, -1))
            {
                auto installGlobalIfMissing = [&](const char* name, lua_CFunction fn) {
                    lua_getfield(L, -1, name);
                    if (lua_isnil(L, -1))
                    {
                        lua_pop(L, 1);
                        lua_pushcfunction(L, fn);
                        lua_setfield(L, -2, name);
                    }
                    else
                    {
                        lua_pop(L, 1);
                    }
                };

                installGlobalIfMissing("resetKeyFocus", lua_compat_resetKeyFocus);
                installGlobalIfMissing("setPointerVisible", lua_compat_setPointerVisible);
                installGlobalIfMissing("isResourceExist", lua_compat_isResourceExist);
                installGlobalIfMissing("loadResource", lua_compat_loadResource);
                installGlobalIfMissing("setClipboardText", lua_compat_setClipboardText);
                installGlobalIfMissing("getClipboardText", lua_compat_getClipboardText);
                installGlobalIfMissing("setPointer", lua_compat_setPointer);
                installGlobalIfMissing("clearPointer", lua_compat_clearPointer);
                installGlobalIfMissing("getViewSize", lua_compat_getViewSize);
                installGlobalIfMissing("getViewWidth", lua_compat_getViewWidth);
                installGlobalIfMissing("getViewHeight", lua_compat_getViewHeight);
                installGlobalIfMissing("isSkinExist", lua_compat_isSkinExist);
                installGlobalIfMissing("getDefaultSkin", lua_compat_getDefaultSkin);
                installGlobalIfMissing("setDefaultSkin", lua_compat_setDefaultSkin);
                installGlobalIfMissing("getMousePosition", lua_compat_getMousePosition);
                installGlobalIfMissing("createWidget", lua_compat_guiCreateWidget);
                installGlobalIfMissing("createWidgetReal", lua_compat_guiCreateWidgetReal);
                installGlobalIfMissing("findWidget", lua_compat_guiFindWidget);
                installGlobalIfMissing("findWidgetT", lua_compat_guiFindWidget);
                installGlobalIfMissing("destroyWidget", lua_compat_destroyWidget);
                installGlobalIfMissing("destroyWidgets", lua_compat_destroyWidgets);
                installGlobalIfMissing("hidePointer", lua_compat_hidePointer);
                installGlobalIfMissing("showPointer", lua_compat_showPointer);
                installGlobalIfMissing("isPointerVisible", lua_compat_isPointerVisible);
                installGlobalIfMissing("loadLayout", lua_compat_loadLayout);
                installGlobalIfMissing("unloadLayout", lua_compat_unloadLayout);

                // The typed factories (MyGUI.createButton, createButtonReal, ...) and the layer raise.
                static const struct {
                    const char* type;
                    const char* defaultSkin;
                    int flags;
                } s_typedFactories[] = {
                    { "Button", "Button", LegacyFactory_Caption | LegacyFactory_ValidateSkin },
                    { "Window", "WindowCS", LegacyFactory_Caption | LegacyFactory_ValidateSkin },
                    { "TextBox", "TextBox", LegacyFactory_Caption | LegacyFactory_ValidateSkin },
                    { "EditBox", "EditBox", LegacyFactory_Caption | LegacyFactory_ValidateSkin },
                    { "ListBox", "ListBox", LegacyFactory_ValidateSkin },
                    { "ComboBox", "ComboBox", LegacyFactory_ValidateSkin },
                    { "TabControl", "TabControl", 0 },
                    { "MultiListBox", "MultiListBox", 0 },
                    { "ScrollBar", "ScrollBarH", 0 },
                    { "ScrollView", "ScrollView", 0 },
                    { "ProgressBar", "ProgressBar", 0 },
                    { "ImageBox", "ImageBox", 0 },
                    { "ItemBox", "ItemBox", 0 },
                    { "DDContainer", "DDContainer", 0 },
                    { "Canvas", "Canvas", 0 },
                    { "MenuBar", "MenuBar", 0 },
                    { "PopupMenu", "PopupMenu", 0 }
                };
                for (size_t i = 0; i < sizeof(s_typedFactories) / sizeof(s_typedFactories[0]); ++i)
                {
                    for (int real = 0; real <= 1; ++real)
                    {
                        const std::string name = std::string("create") + s_typedFactories[i].type + (real ? "Real" : "");
                        lua_getfield(L, -1, name.c_str());
                        const bool missing = lua_isnil(L, -1);
                        lua_pop(L, 1);
                        if (!missing)
                            continue;
                        lua_pushstring(L, s_typedFactories[i].type);
                        lua_pushstring(L, s_typedFactories[i].defaultSkin);
                        lua_pushinteger(L, s_typedFactories[i].flags | (real ? LegacyFactory_Real : 0));
                        lua_pushcclosure(L, lua_compat_typedFactory, 3);
                        lua_setfield(L, -2, name.c_str());
                    }
                }
                static const char* const s_upLayerItemGlobals[] = { "upLayerItem", "bringToFront" };
                for (size_t i = 0; i < sizeof(s_upLayerItemGlobals) / sizeof(s_upLayerItemGlobals[0]); ++i)
                {
                    lua_getfield(L, -1, s_upLayerItemGlobals[i]);
                    const bool missing = lua_isnil(L, -1);
                    lua_pop(L, 1);
                    if (!missing)
                        continue;
                    lua_pushstring(L, s_upLayerItemGlobals[i]);
                    lua_pushcclosure(L, lua_compat_globalUpLayerItem, 1);
                    lua_setfield(L, -2, s_upLayerItemGlobals[i]);
                }

                // createWidget adapter
                lua_getfield(L, -1, "createWidget");
                if (lua_isfunction(L, -1))
                {
                    if (lua_tocfunction(L, -1) != lua_compat_createWidget)
                    {
                        lua_pushcclosure(L, lua_compat_createWidget, 1);
                        lua_setfield(L, -2, "createWidget");
                    }
                    else
                    {
                        lua_pop(L, 1);
                    }
                }
                else
                {
                    lua_pop(L, 1);
                }
            }
            lua_pop(L, 1);

            // Deprecated names on classes the regeneration has replaced.
            luaL_getmetatable(L, "KenshiLua.MyGUI.ClipboardManager");
            if (lua_istable(L, -1))
            {
                lua_pushcfunction(L, lua_compat_clipboardManagerSetText);
                lua_setfield(L, -2, "setText");
                lua_pushcfunction(L, lua_compat_clipboardManagerGetText);
                lua_setfield(L, -2, "getText");
            }
            lua_pop(L, 1);

            static const struct {
                const char* metatable;
                const char* name;
                lua_CFunction fn;
            } s_managerAliases[] = {
                { "KenshiLua.MyGUI.PointerManager", "getVisible", lua_compat_pointerManagerGetVisible },
                { "KenshiLua.MyGUI.PointerManager", "clearPointer", lua_compat_pointerManagerClearPointer },
                { "KenshiLua.MyGUI.RenderManager", "getViewWidth", lua_compat_renderManagerGetViewWidth },
                { "KenshiLua.MyGUI.RenderManager", "getViewHeight", lua_compat_renderManagerGetViewHeight },
                { "KenshiLua.MyGUI.Gui", "createWidget", lua_compat_guiCreateWidget },
                { "KenshiLua.MyGUI.Gui", "createWidgetReal", lua_compat_guiCreateWidgetReal },
                { "KenshiLua.MyGUI.Gui", "findWidget", lua_compat_guiFindWidget },
                { "KenshiLua.MyGUI.Gui", "hidePointer", lua_compat_hidePointer },
                { "KenshiLua.MyGUI.Gui", "showPointer", lua_compat_showPointer },
                { "KenshiLua.MyGUI.Gui", "isPointerVisible", lua_compat_isPointerVisible }
            };
            for (size_t i = 0; i < sizeof(s_managerAliases) / sizeof(s_managerAliases[0]); ++i)
            {
                luaL_getmetatable(L, s_managerAliases[i].metatable);
                if (lua_istable(L, -1))
                {
                    lua_pushcfunction(L, s_managerAliases[i].fn);
                    lua_setfield(L, -2, s_managerAliases[i].name);
                }
                lua_pop(L, 1);
            }

            static const struct {
                const char* name;
                lua_Integer argc;
                lua_Integer defaultValue;
                const char* legacy;
                const char* canonical;
            } s_defaultedArguments[] = {
                { "injectMouseMove", 3, 0, "InputManager:injectMouseMove(x, y)", "InputManager:injectMouseMove(x, y, z)" },
                { "injectMousePress", 3, MyGUI::MouseButton::Left, "InputManager:injectMousePress(x, y)",
                  "InputManager:injectMousePress(x, y, MyGUI.MouseButton.Left)" },
                { "injectMouseRelease", 3, MyGUI::MouseButton::Left, "InputManager:injectMouseRelease(x, y)",
                  "InputManager:injectMouseRelease(x, y, MyGUI.MouseButton.Left)" }
            };
            luaL_getmetatable(L, "KenshiLua.MyGUI.InputManager");
            if (lua_istable(L, -1))
            {
                for (size_t i = 0; i < sizeof(s_defaultedArguments) / sizeof(s_defaultedArguments[0]); ++i)
                {
                    lua_getfield(L, -1, s_defaultedArguments[i].name);
                    if (!lua_isfunction(L, -1))
                    {
                        lua_pop(L, 1);
                        continue;
                    }
                    lua_pushinteger(L, s_defaultedArguments[i].argc);
                    lua_pushinteger(L, s_defaultedArguments[i].defaultValue);
                    lua_pushstring(L, s_defaultedArguments[i].legacy);
                    lua_pushstring(L, s_defaultedArguments[i].canonical);
                    lua_pushcclosure(L, lua_compat_defaultLastArgument, 5);
                    lua_setfield(L, -2, s_defaultedArguments[i].name);
                }
            }
            lua_pop(L, 1);

            static const char* const s_generatedManagers[] = {
                "ClipboardManager", "Gui", "InputManager", "LayerManager", "LayoutManager", "PointerManager", "RenderManager",
                "SkinManager"
            };
            for (size_t i = 0; i < sizeof(s_generatedManagers) / sizeof(s_generatedManagers[0]); ++i)
            {
                const std::string metatable = std::string("KenshiLua.MyGUI.") + s_generatedManagers[i];
                luaL_getmetatable(L, metatable.c_str());
                if (lua_istable(L, -1))
                {
                    lua_pushstring(L, s_generatedManagers[i]);
                    lua_pushcclosure(L, lua_compat_managerGetInstance, 1);
                    lua_setfield(L, -2, "getInstance");
                }
                lua_pop(L, 1);
            }

            // Runs before any value is pushed, so the owned metatables pushValue derives later
            // copy these __index and __newindex functions.
            for (size_t i = 0; i < sizeof(g_valueConstructorAliases) / sizeof(g_valueConstructorAliases[0]); ++i)
            {
                const std::string metatable = std::string("KenshiLua.MyGUI.") + g_valueConstructorAliases[i].name;
                luaL_getmetatable(L, metatable.c_str());
                if (lua_istable(L, -1))
                {
                    lua_pushcfunction(L, lua_compat_valueIndex);
                    lua_setfield(L, -2, "__index");
                    lua_pushcfunction(L, lua_compat_valueNewIndex);
                    lua_setfield(L, -2, "__newindex");
                }
                lua_pop(L, 1);

                lua_getglobal(L, "MyGUI");
                if (lua_istable(L, -1))
                {
                    lua_getfield(L, -1, g_valueConstructorAliases[i].name);
                    if (lua_istable(L, -1))
                    {
                        lua_getfield(L, -1, "new");
                        const bool hasNew = !lua_isnil(L, -1);
                        lua_pop(L, 1);
                        if (!hasNew)
                        {
                            lua_pushvalue(L, -1);
                            lua_pushinteger(L, (lua_Integer)i);
                            lua_pushcclosure(L, lua_compat_valueNew, 2);
                            lua_pushvalue(L, -1);
                            lua_setfield(L, -3, "new");
                            // The instances had new too, and Colour instances parse.
                            luaL_getmetatable(L, metatable.c_str());
                            if (lua_istable(L, -1))
                            {
                                lua_pushvalue(L, -2);
                                lua_setfield(L, -2, "new");
                                if (strcmp(g_valueConstructorAliases[i].name, "Colour") == 0)
                                {
                                    lua_pushcfunction(L, lua_compat_valueInstanceParse);
                                    lua_setfield(L, -2, "parse");
                                }
                            }
                            lua_pop(L, 2);
                        }
                    }
                    lua_pop(L, 1);
                }
                lua_pop(L, 1);
            }

            // Generated widget classes: deprecated properties resolve in __index and __newindex.
            for (size_t i = 0; i < sizeof(g_generatedWidgets) / sizeof(g_generatedWidgets[0]); ++i)
            {
                const std::string metatable = std::string("KenshiLua.MyGUI.") + g_generatedWidgets[i];
                luaL_getmetatable(L, metatable.c_str());
                if (lua_istable(L, -1))
                {
                    lua_pushcfunction(L, lua_compat_widgetIndex);
                    lua_setfield(L, -2, "__index");
                    lua_pushcfunction(L, lua_compat_widgetNewIndex);
                    lua_setfield(L, -2, "__newindex");
                }
                lua_pop(L, 1);
            }

            static const struct {
                const char* metatable;
                const char* name;
                lua_CFunction fn;
            } s_widgetAliases[] = {
                { "KenshiLua.MyGUI.ImageBox", "setImageResource", lua_compat_imageBoxSetImageResource },
                { "KenshiLua.MyGUI.MenuControl", "setPopupMode", lua_compat_menuControlSetPopupMode },
                { "KenshiLua.MyGUI.MenuControl", "getPopupMode", lua_compat_menuControlGetPopupMode },
                { "KenshiLua.MyGUI.MenuControl", "setItemDataAt", lua_compat_menuControlSetItemDataAt },
                { "KenshiLua.MyGUI.MenuItem", "setItemData", lua_compat_menuItemSetItemData },
                { "KenshiLua.MyGUI.MenuItem", "clearItemData", lua_compat_menuItemClearItemData },
                { "KenshiLua.MyGUI.MenuItem", "removeItemChild", lua_compat_menuItemRemoveItemChild },
                { "KenshiLua.MyGUI.TabControl", "clearIndexSelected", lua_compat_tabControlClearIndexSelected }
            };
            for (size_t i = 0; i < sizeof(s_widgetAliases) / sizeof(s_widgetAliases[0]); ++i)
            {
                luaL_getmetatable(L, s_widgetAliases[i].metatable);
                if (lua_istable(L, -1))
                {
                    lua_pushcfunction(L, s_widgetAliases[i].fn);
                    lua_setfield(L, -2, s_widgetAliases[i].name);
                }
                lua_pop(L, 1);
            }

            // Invented Widget methods. Installed before the older shared shims below, which only fill
            // names still missing, so these keep the old Widget behaviour of each name.
            static const struct {
                const char* name;
                lua_CFunction fn;
            } s_widgetMethodAliases[] = {
                { "getCaption", lua_compat_widgetGetCaption },
                { "setCaption", lua_compat_widgetSetCaption },
                { "getRealPosition", lua_compat_widgetGetRealPosition },
                { "getRealSize", lua_compat_widgetGetRealSize },
                { "getRealCoord", lua_compat_widgetGetRealCoord },
                { "getCoordReal", lua_compat_widgetGetCoordReal },
                { "setCoordReal", lua_compat_widgetSetCoordReal },
                { "getType", lua_compat_widgetGetType },
                { "getLayerName", lua_compat_widgetGetLayerName },
                { "getRootWidget", lua_compat_widgetGetRootWidget },
                { "destroy", lua_compat_widgetDestroy },
                { "bringToFront", lua_compat_widgetBringToFront },
                { "createWidget", lua_compat_widgetCreateWidget },
                { "createWidgetReal", lua_compat_widgetCreateWidgetReal }
            };
            luaL_getmetatable(L, "KenshiLua.MyGUI.Widget");
            if (lua_istable(L, -1))
            {
                for (size_t i = 0; i < sizeof(s_widgetMethodAliases) / sizeof(s_widgetMethodAliases[0]); ++i)
                {
                    lua_pushcfunction(L, s_widgetMethodAliases[i].fn);
                    lua_setfield(L, -2, s_widgetMethodAliases[i].name);
                }
            }
            lua_pop(L, 1);

            // The old argument forms of the value setters. A null class installs on every generated widget
            // class that registers its own C++ override of the setter.
            static const struct {
                const char* type;
                const char* name;
                int kind;
                bool numbers;
                int arg;
            } s_valueArguments[] = {
                { 0, "setPosition", LegacyValue_Point, true, 2 },
                { 0, "setSize", LegacyValue_Size, true, 2 },
                { 0, "setCoord", LegacyValue_Coord, true, 2 },
                { 0, "setColour", LegacyValue_Colour, false, 2 },
                { 0, "setRealPosition", LegacyValue_FloatPoint, true, 2 },
                { 0, "setRealSize", LegacyValue_FloatSize, true, 2 },
                { 0, "setRealCoord", LegacyValue_FloatCoord, true, 2 },
                { 0, "setTextColour", LegacyValue_Colour, false, 2 },
                { "Window", "setMinSize", LegacyValue_Size, true, 2 },
                { "Window", "setMaxSize", LegacyValue_Size, true, 2 },
                { "ScrollView", "setCanvasSize", LegacyValue_Size, true, 2 },
                { "ScrollView", "setViewOffset", LegacyValue_Point, false, 2 },
                { "ImageBox", "setImageCoord", LegacyValue_Coord, false, 2 },
                { "ImageBox", "setImageTile", LegacyValue_Size, false, 2 },
                { "EditBox", "setTextSelectionColour", LegacyValue_Colour, false, 2 },
                { "EditBox", "setTextIntervalColour", LegacyValue_Colour, false, 4 }
            };
            for (size_t i = 0; i < sizeof(g_generatedWidgets) / sizeof(g_generatedWidgets[0]); ++i)
            {
                const std::string metatable = std::string("KenshiLua.MyGUI.") + g_generatedWidgets[i];
                luaL_getmetatable(L, metatable.c_str());
                if (lua_istable(L, -1))
                {
                    for (size_t j = 0; j < sizeof(s_valueArguments) / sizeof(s_valueArguments[0]); ++j)
                    {
                        if (s_valueArguments[j].type && strcmp(s_valueArguments[j].type, g_generatedWidgets[i]) != 0)
                            continue;
                        lua_pushstring(L, s_valueArguments[j].name);
                        lua_rawget(L, -2);
                        if (!lua_iscfunction(L, -1) || lua_tocfunction(L, -1) == lua_compat_valueArgument)
                        {
                            lua_pop(L, 1);
                            continue;
                        }
                        lua_pushinteger(L, s_valueArguments[j].kind);
                        lua_pushstring(L, (std::string(g_generatedWidgets[i]) + ":" + s_valueArguments[j].name).c_str());
                        lua_pushinteger(L, s_valueArguments[j].arg);
                        lua_pushboolean(L, s_valueArguments[j].numbers ? 1 : 0);
                        lua_pushcclosure(L, lua_compat_valueArgument, 5);
                        lua_setfield(L, -2, s_valueArguments[j].name);
                    }
                }
                lua_pop(L, 1);
            }

            // Explicit nils for optional arguments.
            enum { NilDefault_None, NilDefault_EmptyString, NilDefault_NormalItem };
            static const struct {
                const char* type;
                const char* name;
                int first;
                int middle;
                int middleDefault;
            } s_optionalNils[] = {
                { "Widget", "setWidgetStyle", 3, 0, NilDefault_None },
                { "Gui", "findWidgetT", 3, 0, NilDefault_None },
                { "InputManager", "injectKeyPress", 3, 0, NilDefault_None },
                { "InputManager", "injectMouseMove", 4, 0, NilDefault_None },
                { "InputManager", "injectMousePress", 4, 0, NilDefault_None },
                { "InputManager", "injectMouseRelease", 4, 0, NilDefault_None },
                { "InputManager", "resetKeyFocusWidget", 2, 0, NilDefault_None },
                { "LayoutManager", "loadLayout", 3, 3, NilDefault_EmptyString },
                { "MenuControl", "addItem", 3, 3, NilDefault_NormalItem },
                { "MenuControl", "insertItemAt", 4, 4, NilDefault_NormalItem },
                { "MultiListBox", "addColumn", 3, 0, NilDefault_None },
                { "MultiListBox", "insertColumnAt", 4, 0, NilDefault_None },
                { "EditBox", "insertText", 3, 0, NilDefault_None },
                { "EditBox", "eraseText", 3, 0, NilDefault_None },
                { "TabItem", "setButtonWidth", 2, 0, NilDefault_None },
                { "ListBox", "isItemVisibleAt", 3, 0, NilDefault_None },
                { "ListBox", "isItemSelectedVisible", 2, 0, NilDefault_None },
                { "ItemBox", "removeItemAt", 3, 0, NilDefault_None }
            };
            for (size_t i = 0; i < sizeof(s_optionalNils) / sizeof(s_optionalNils[0]); ++i)
            {
                const std::string metatable = std::string("KenshiLua.MyGUI.") + s_optionalNils[i].type;
                luaL_getmetatable(L, metatable.c_str());
                if (lua_istable(L, -1))
                {
                    lua_pushstring(L, s_optionalNils[i].name);
                    lua_rawget(L, -2);
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushstring(L, (std::string(s_optionalNils[i].type) + ":" + s_optionalNils[i].name).c_str());
                        lua_pushinteger(L, s_optionalNils[i].first);
                        lua_pushinteger(L, s_optionalNils[i].middle);
                        if (s_optionalNils[i].middleDefault == NilDefault_EmptyString)
                            lua_pushstring(L, "");
                        else if (s_optionalNils[i].middleDefault == NilDefault_NormalItem)
                            lua_pushinteger(L, MyGUI::MenuItemType::Normal);
                        else
                            lua_pushnil(L);
                        lua_pushcclosure(L, lua_compat_optionalNil, 5);
                        lua_setfield(L, -2, s_optionalNils[i].name);
                    }
                    else
                    {
                        lua_pop(L, 1);
                        logToFileWarn("LegacyCompat: " + metatable + " has no " + s_optionalNils[i].name);
                    }
                }
                lua_pop(L, 1);
            }

            // Other old argument forms, each wrapping the generated method; upvalue 2 is the Lua name.
            static const struct {
                const char* type;
                const char* name;
                lua_CFunction fn;
            } s_argumentAliases[] = {
                { "LayoutManager", "loadLayout", lua_compat_loadLayoutParent },
                { "LayoutManager", "unloadLayout", lua_compat_widgetArray },
                { "Gui", "destroyWidgets", lua_compat_widgetArray },
                { "InputManager", "setKeyFocusWidget", lua_compat_setKeyFocusWidgetNil },
                { "TextBox", "setTextAlign", lua_compat_setTextAlignName },
                { "EditBox", "setTextAlign", lua_compat_setTextAlignName },
                { "ImageBox", "setImageInfo", lua_compat_imageBoxSetImageInfo },
                { "ImageBox", "setImageRect", lua_compat_imageBoxSetImageRect },
                { "Canvas", "createTexture", lua_compat_canvasCreateTexture }
            };
            for (size_t i = 0; i < sizeof(s_argumentAliases) / sizeof(s_argumentAliases[0]); ++i)
            {
                const std::string metatable = std::string("KenshiLua.MyGUI.") + s_argumentAliases[i].type;
                luaL_getmetatable(L, metatable.c_str());
                if (lua_istable(L, -1))
                {
                    lua_pushstring(L, s_argumentAliases[i].name);
                    lua_rawget(L, -2);
                    if (lua_isfunction(L, -1))
                    {
                        lua_pushstring(L, (std::string(s_argumentAliases[i].type) + ":" + s_argumentAliases[i].name).c_str());
                        lua_pushcclosure(L, s_argumentAliases[i].fn, 2);
                        lua_setfield(L, -2, s_argumentAliases[i].name);
                    }
                    else
                    {
                        lua_pop(L, 1);
                        logToFileWarn("LegacyCompat: " + metatable + " has no " + s_argumentAliases[i].name);
                    }
                }
                lua_pop(L, 1);
            }

            // 2. Metatable methods across all MyGUI widget types
            static const char* const s_widgetMetatables[] = {
                "KenshiLua.MyGUI.Widget",
                "KenshiLua.MyGUI.Window",
                "KenshiLua.MyGUI.Button",
                "KenshiLua.MyGUI.EditBox",
                "KenshiLua.MyGUI.TextBox",
                "KenshiLua.MyGUI.ListBox",
                "KenshiLua.MyGUI.ComboBox",
                "KenshiLua.MyGUI.MultiListBox",
                "KenshiLua.MyGUI.ImageBox",
                "KenshiLua.MyGUI.ProgressBar",
                "KenshiLua.MyGUI.ScrollView",
                "KenshiLua.MyGUI.TabControl"
            };

            static const struct {
                const char* name;
                lua_CFunction fn;
            } s_sharedCompatMethods[] = {
                { "setPositionReal",  lua_compat_setPositionReal },
                { "setCoordReal",     lua_compat_setPositionReal },
                { "getImageSize",     lua_compat_getImageSize },
                { "setImageInfo",     lua_compat_setImageInfo },
                { "setImageRect",     lua_compat_setImageRect }
            };

            const size_t numMetatables = sizeof(s_widgetMetatables) / sizeof(s_widgetMetatables[0]);
            const size_t numShared = sizeof(s_sharedCompatMethods) / sizeof(s_sharedCompatMethods[0]);
            const size_t numFallbacks = sizeof(s_fallbackProps) / sizeof(s_fallbackProps[0]);

            for (size_t i = 0; i < numMetatables; ++i)
            {
                const char* metaName = s_widgetMetatables[i];
                luaL_getmetatable(L, metaName);
                if (lua_istable(L, -1))
                {
                    for (size_t j = 0; j < numShared; ++j)
                    {
                        const char* methodName = s_sharedCompatMethods[j].name;
                        lua_CFunction methodFn = s_sharedCompatMethods[j].fn;

                        lua_getfield(L, -1, methodName);
                        if (lua_isnil(L, -1))
                        {
                            lua_pop(L, 1);
                            lua_pushcfunction(L, methodFn);
                            lua_setfield(L, -2, methodName);
                        }
                        else
                        {
                            lua_pop(L, 1);
                        }
                    }

                    if (strcmp(metaName, "KenshiLua.MyGUI.Widget") == 0)
                    {
                        // Install property fallback getters and setters
                        for (size_t k = 0; k < numFallbacks; ++k)
                        {
                            const FallbackPropRegistration& propReg = s_fallbackProps[k];
                            if (propReg.setterName)
                            {
                                lua_getfield(L, -1, propReg.setterName);
                                if (lua_isnil(L, -1))
                                {
                                    lua_pop(L, 1);
                                    lua_pushstring(L, propReg.propName);
                                    lua_CFunction fn = 0;
                                    switch (propReg.type)
                                    {
                                    case PropType_Bool: fn = lua_compat_prop_setBool; break;
                                    case PropType_Size: fn = lua_compat_prop_setSize; break;
                                    default:            fn = lua_compat_prop_setString; break;
                                    }
                                    lua_pushcclosure(L, fn, 1);
                                    lua_setfield(L, -2, propReg.setterName);
                                }
                                else
                                {
                                    lua_pop(L, 1);
                                }
                            }

                            if (propReg.getterName)
                            {
                                lua_getfield(L, -1, propReg.getterName);
                                if (lua_isnil(L, -1))
                                {
                                    lua_pop(L, 1);
                                    lua_pushstring(L, propReg.propName);
                                    lua_CFunction fn = 0;
                                    switch (propReg.type)
                                    {
                                    case PropType_Bool:   fn = lua_compat_prop_getBool; break;
                                    case PropType_Number: fn = lua_compat_prop_getNumber; break;
                                    case PropType_Size:   fn = lua_compat_prop_getSize; break;
                                    default:              fn = lua_compat_prop_getString; break;
                                    }
                                    lua_pushcclosure(L, fn, 1);
                                    lua_setfield(L, -2, propReg.getterName);
                                }
                                else
                                {
                                    lua_pop(L, 1);
                                }
                            }
                        }

                        // Install special methods
                        lua_getfield(L, -1, "setVisibleSmooth");
                        if (lua_isnil(L, -1))
                        {
                            lua_pop(L, 1);
                            lua_pushcfunction(L, lua_compat_setVisibleSmooth);
                            lua_setfield(L, -2, "setVisibleSmooth");
                        }
                        else
                        {
                            lua_pop(L, 1);
                        }

                        lua_getfield(L, -1, "destroySmooth");
                        if (lua_isnil(L, -1))
                        {
                            lua_pop(L, 1);
                            lua_pushcfunction(L, lua_compat_destroySmooth);
                            lua_setfield(L, -2, "destroySmooth");
                        }
                        else
                        {
                            lua_pop(L, 1);
                        }
                    }
                }
                lua_pop(L, 1);
            }
        }

        namespace
        {
            // ========================================================================
            // Deprecated KenshiLua.on / KenshiLua.off
            // ========================================================================

            static int lua_compat_kenshiLuaOn(lua_State* L)
            {
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[KenshiLua]", "deprecated function",
                    "KenshiLua.on", "Events.on");
                // Direct C call keeps the script as stack level 1, which
                // luaRegisterHandler records as the handler's source.
                return luaRegisterHandler(L);
            }

            static int lua_compat_kenshiLuaOff(lua_State* L)
            {
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[KenshiLua]", "deprecated function",
                    "KenshiLua.off", "Events.off");
                return luaEventsOff(L);
            }
        }

        void InstallEventCompatibility(lua_State* L)
        {
            if (!L) return;

            lua_getglobal(L, "KenshiLua");
            if (lua_istable(L, -1))
            {
                lua_pushcfunction(L, lua_compat_kenshiLuaOn);
                lua_setfield(L, -2, "on");
                lua_pushcfunction(L, lua_compat_kenshiLuaOff);
                lua_setfield(L, -2, "off");
            }
            lua_pop(L, 1);
        }

        namespace
        {
            static int lua_compat_chooseClothingItemFromList(lua_State* L)
            {
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[KenshiLua]", "deprecated function",
                    "RootObjectFactory.chooseClothingItemFromList", "RootObjectFactory._chooseClothingItemFromList");
                return RootObjectFactoryBinding::_chooseClothingItemFromList(L);
            }

            // Upvalues: the binding the old name now forwards to, the old form and its replacement.
            static int lua_compat_renamedMember(lua_State* L)
            {
                warnLegacyUseOnce(L, "KenshiLua.LegacyApiWarnings", "[KenshiLua]", "deprecated function",
                    lua_tostring(L, lua_upvalueindex(2)), lua_tostring(L, lua_upvalueindex(3)));
                return lua_tocfunction(L, lua_upvalueindex(1))(L);
            }

            // CharStats methods that were bound under names the SDK does not have. Each forwards to
            // the SDK-named method, or to the getter of the field it read.
            static const struct {
                const char* legacy;
                lua_CFunction method;
                const char* field;
                bool onClassTable;
                const char* legacySyntax;
                const char* canonicalSyntax;
            } s_charStatsAliases[] = {
                { "getStrength", CharStatsBinding::strengthActual, 0, false, "CharStats:getStrength()", "CharStats:strengthActual()" },
                { "getStrengthRaw", CharStatsBinding::strengthBase, 0, false, "CharStats:getStrengthRaw()", "CharStats:strengthBase()" },
                { "getDexterity", CharStatsBinding::dexterityActual, 0, false, "CharStats:getDexterity()", "CharStats:dexterityActual()" },
                { "getDexterityRaw", CharStatsBinding::dexterityBase, 0, false, "CharStats:getDexterityRaw()", "CharStats:dexterityBase()" },
                { "getToughness", CharStatsBinding::toughness, 0, false, "CharStats:getToughness()", "CharStats:toughness()" },
                { "getPerception", 0, "perception", false, "CharStats:getPerception()", "CharStats.perception" },
                { "getAthletics", 0, "_athletics", false, "CharStats:getAthletics()", "CharStats._athletics" },
                { "getThieving", 0, "thieving", false, "CharStats:getThieving()", "CharStats.thieving" },
                { "chooseAttacks", CharStatsBinding::_chooseAttacks, 0, false, "CharStats:chooseAttacks", "CharStats:_chooseAttacks" },
                { "convertWeaponWeightToBluntMultiplier", CharStatsBinding::_convertWeaponWeightToBluntMultiplier, 0, true,
                  "CharStats.convertWeaponWeightToBluntMultiplier", "CharStats._convertWeaponWeightToBluntMultiplier" },
                { "convertBluntMultiplierToWeaponWeight", CharStatsBinding::_convertBluntMultiplierToWeaponWeight, 0, true,
                  "CharStats.convertBluntMultiplierToWeaponWeight", "CharStats._convertBluntMultiplierToWeaponWeight" }
            };

            // Pushes a renamed-member closure for s_charStatsAliases[i]; the CharStats metatable is
            // at the top of the stack. Returns false when the field's getter is not registered.
            static bool pushCharStatsAlias(lua_State* L, size_t i)
            {
                if (s_charStatsAliases[i].method)
                {
                    lua_pushcfunction(L, s_charStatsAliases[i].method);
                }
                else
                {
                    lua_getfield(L, -1, "__getters");
                    if (!lua_istable(L, -1))
                    {
                        lua_pop(L, 1);
                        return false;
                    }
                    lua_getfield(L, -1, s_charStatsAliases[i].field);
                    lua_remove(L, -2);
                    if (!lua_iscfunction(L, -1))
                    {
                        lua_pop(L, 1);
                        return false;
                    }
                }
                lua_pushstring(L, s_charStatsAliases[i].legacySyntax);
                lua_pushstring(L, s_charStatsAliases[i].canonicalSyntax);
                lua_pushcclosure(L, lua_compat_renamedMember, 3);
                return true;
            }
        }

        void InstallKenshiAliases(lua_State* L)
        {
            if (!L) return;

            lua_getglobal(L, "RootObjectFactory");
            if (lua_istable(L, -1))
            {
                lua_pushcfunction(L, lua_compat_chooseClothingItemFromList);
                lua_setfield(L, -2, "chooseClothingItemFromList");
            }
            lua_pop(L, 1);

            luaL_getmetatable(L, CharStatsBinding::getMetatableName());
            lua_getglobal(L, "CharStats");
            if (lua_istable(L, -2))
            {
                for (size_t i = 0; i < sizeof(s_charStatsAliases) / sizeof(s_charStatsAliases[0]); ++i)
                {
                    lua_pushvalue(L, -2);
                    if (!pushCharStatsAlias(L, i))
                    {
                        lua_pop(L, 1);
                        logToFileWarn(std::string("LegacyCompat: KenshiLua.CharStats has no getter for ") +
                            s_charStatsAliases[i].field);
                        continue;
                    }
                    lua_remove(L, -2);
                    if (s_charStatsAliases[i].onClassTable && lua_istable(L, -2))
                    {
                        lua_pushvalue(L, -1);
                        lua_setfield(L, -3, s_charStatsAliases[i].legacy);
                    }
                    lua_setfield(L, -3, s_charStatsAliases[i].legacy);
                }
            }
            lua_pop(L, 2);
        }

        void InstallMyGUIReceiverAliases(lua_State* L)
        {
            if (!L) return;

            // The manager methods of the hand-written bindings that also took no receiver. Installed
            // last, outside every other wrapper of these methods, which expect the receiver first.
            static const struct {
                const char* manager;
                const char* methods;
            } s_receiverless[] = {
                { "InputManager", "injectMouseMove injectMousePress injectMouseRelease injectKeyPress injectKeyRelease "
                  "isControlPressed isShiftPressed isFocusMouse isFocusKey isCaptureMouse setKeyFocusWidget resetKeyFocusWidget "
                  "getMouseFocusWidget getKeyFocusWidget getMousePosition addWidgetModal removeWidgetModal isModalAny "
                  "resetMouseCaptureWidget" },
                { "ClipboardManager", "setClipboardData clearClipboardData getClipboardData" },
                { "PointerManager", "setPointer setVisible isVisible getDefaultPointer setDefaultPointer getLayerName setLayerName" },
                { "SkinManager", "isExist getDefaultSkin setDefaultSkin" },
                { "LayoutManager", "loadLayout unloadLayout" },
                { "LayerManager", "attachToLayerNode detachFromLayer upLayerItem isExist getEnumerator getByName getLayerCount "
                  "getLayer getWidgetFromPoint getCategoryName" }
            };
            for (size_t i = 0; i < sizeof(s_receiverless) / sizeof(s_receiverless[0]); ++i)
            {
                const std::string metatable = std::string("KenshiLua.MyGUI.") + s_receiverless[i].manager;
                luaL_getmetatable(L, metatable.c_str());
                if (lua_istable(L, -1))
                {
                    const char* name = s_receiverless[i].methods;
                    while (*name)
                    {
                        const char* end = strchr(name, ' ');
                        const std::string method = end ? std::string(name, end - name) : std::string(name);
                        lua_pushstring(L, method.c_str());
                        lua_rawget(L, -2);
                        if (lua_isfunction(L, -1))
                        {
                            lua_pushstring(L, s_receiverless[i].manager);
                            lua_pushstring(L, method.c_str());
                            lua_pushcclosure(L, lua_compat_managerReceiver, 3);
                            lua_setfield(L, -2, method.c_str());
                        }
                        else
                        {
                            lua_pop(L, 1);
                            logToFileWarn("LegacyCompat: " + metatable + " has no " + method);
                        }
                        name = end ? end + 1 : name + strlen(name);
                    }
                }
                lua_pop(L, 1);
            }
        }

        void Initialize(lua_State* L)
        {
            InstallEnumCompatibility(L);
            InstallMyGUICompatibility(L);
            InstallMyGUIReceiverAliases(L);
            InstallEventCompatibility(L);
            InstallKenshiAliases(L);
        }

        void ResetWarnings(lua_State* L)
        {
            if (!L) return;
            lua_pushnil(L);
            lua_setfield(L, LUA_REGISTRYINDEX, "KenshiLua.LegacyEnumWarnings");
            lua_pushnil(L);
            lua_setfield(L, LUA_REGISTRYINDEX, "KenshiLua.LegacyApiWarnings");
        }
    }
}
