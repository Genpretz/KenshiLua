#include "pch.h"
#include "Hooks_Common.h"
#include "Hooks_Internal.h"
#include "EventSystem.h"
#include <string>
#include <cstring>
#include <algorithm>
#include <vector>

// ---------------------------------------------------------------------------
// Hook registry mapping Lua event names to domain-specific hook installer functions.
// ---------------------------------------------------------------------------

namespace KenshiLua
{
    // Whether an event runs handlers registered with { workerThread = true } when
    // the engine raises it on a game worker thread. Mark an event WorkerDispatch
    // only after confirming in game which threads raise it and that its handlers
    // receive the expected arguments there.
    enum EventThreading
    {
        OwnerThreadOnly = 0,
        WorkerDispatch = 1
    };

    struct EventHookRegistryEntry
    {
        const char* eventName;
        bool (*install)();
        EventThreading threading;
    };

    static const EventHookRegistryEntry g_eventHookRegistry[] = {
        // InputHandler.h
        { "InputHandler::keyDownEvent",                                      InstallHook_InputHandler_KeyDown },

        // GameWorld.h          
        { "GameWorld::charsUpdate",                                          InstallHook_GameWorld_CharsUpdate },
        { "GameWorld::resetGame",                                            InstallHook_GameWorld_resetGame },
        { "GameWorld::dailyUpdates",                                         InstallHook_GameWorld_dailyUpdates },
        { "GameWorld::initialiseNewGameWorld",                               InstallHook_GameWorld_initialiseNewGameWorld },
        { "GameWorld::destroy",                                              InstallHook_GameWorld_destroy },
        { "GameWorld::userPause",                                            InstallHook_GameWorld_userPause },
        { "GameWorld::setGameSpeed",                                         InstallHook_GameWorld_setGameSpeed },

        // AITaskSystem.h
        { "OrdersReceiver::_NV_serialise",                                   InstallHook_OrdersReceiver_NV_serialise },

        // Character.h          
        { "Character::_NV_say",                                              InstallHook_Character_Say, WorkerDispatch },
        { "Character::_NV_select",                                           InstallHook_Character_Select },
        { "Character::_NV_unselect",                                         InstallHook_Character_Unselect },
        { "Character::declareDead",                                          InstallHook_Character_DeclareDead, WorkerDispatch },
        { "Character::pickupObject",                                         InstallHook_Character_PickupObject, WorkerDispatch },
        { "Character::getPickedUp",                                          InstallHook_Character_GetPickedUp, WorkerDispatch },
        { "Character::_NV_takeMoney",                                        InstallHook_Character_TakeMoney, WorkerDispatch },
        { "Character::eatItem",                                              InstallHook_Character_EatItem, WorkerDispatch },
        { "Character::_NV_hitByMeleeAttack",                                 InstallHook_Character_HitByMeleeAttack, WorkerDispatch },
        { "Character::_NV_gettingEaten",                                     InstallHook_Character_GettingEaten },
        { "Character::_NV_setStandingOrder",                                 InstallHook_Character_SetStandingOrder },
        { "Character::_NV_setFaction",                                       InstallHook_Character_SetFaction },
        { "Character::_NV_equipItem",                                        InstallHook_Character_EquipItem, WorkerDispatch },
        { "Character::_NV_unequipItem",                                      InstallHook_Character_UnequipItem },
        { "Character::_NV_ImStealingDoYouNotice",                            InstallHook_Character_ImStealingDoYouNotice },
        { "Character::_NV_smugglingTradeCheck",                              InstallHook_Character_SmugglingTradeCheck },
        { "Character::_NV_init",                                             InstallHook_Character_NV_init },
        { "Character::_NV_isItOkForMeToLoot",                                InstallHook_Character_NV_isItOkForMeToLoot, WorkerDispatch },
        { "Character::getFencingSuccessChance",                              InstallHook_Character_getFencingSuccessChance },
        { "Character::changeSlaveOwner",                                     InstallHook_Character_changeSlaveOwner, WorkerDispatch },
        { "Character::setChainedMode",                                       InstallHook_Character_setChainedMode },
        { "Character::setPrisonMode",                                             InstallHook_Character_setPrisonMode, WorkerDispatch },
        { "Character::dropCarriedObject",                                         InstallHook_Character_dropCarriedObject },
        { "Character::getDropped",                                                InstallHook_Character_getDropped, WorkerDispatch },
        { "Character::addGoal",                                              InstallHook_Character_addGoal },
        { "Character::addJob",                                               InstallHook_Character_addJob },
        { "Character::addOrder",                                             InstallHook_Character_addOrder, WorkerDispatch },
        { "Character::removeJob",                                            InstallHook_Character_removeJob },
        { "Character::_NV_serialise",                                        InstallHook_Character_NV_serialise },
        { "Character::_NV_loadFromSerialise",                                InstallHook_Character_NV_loadFromSerialise },
        { "Character::_NV_loadFromSerialisePostCreationStage",               InstallHook_Character_NV_loadFromSerialisePostCreationStage },

        // CharStats.h
        { "CharStats::setHoldLocation",                                      InstallHook_CharStats_SetHoldLocation },
        { "CharStats::clearHoldLocation",                                    InstallHook_CharStats_ClearHoldLocation },
        { "CharStats::chooseAttack",                                         InstallHook_CharStats_ChooseAttack, WorkerDispatch },
        { "CharStats::xpRunning",                                            InstallHook_CharStats_XpRunning, WorkerDispatch },
        { "CharStats::xpFirstAid",                                           InstallHook_CharStats_XpFirstAid, WorkerDispatch },
        { "CharStats::xpStealth",                                            InstallHook_CharStats_XpStealth },
        { "CharStats::xpToughness_GetUpEvent",                               InstallHook_CharStats_XpToughness_GetUpEvent },
        { "CharStats::xpToughness_RagdollEvent",                             InstallHook_CharStats_XpToughness_RagdollEvent, WorkerDispatch },
        { "CharStats::xpToughness_PunchSomething",                           InstallHook_CharStats_XpToughness_PunchSomething, WorkerDispatch },
        { "CharStats::xpEngineering",                                        InstallHook_CharStats_XpEngineering, WorkerDispatch },
        { "CharStats::xpLockpicking",                                        InstallHook_CharStats_XpLockpicking, WorkerDispatch },
        { "CharStats::getStat",                                              InstallHook_CharStats_getStat, WorkerDispatch },
        { "CharStats::xpStat_eventBased",                                    InstallHook_CharStats_xpStat_eventBased, WorkerDispatch },
        { "CharStats::xpDodgeEvent",                                         InstallHook_CharStats_xpDodgeEvent, WorkerDispatch },

        // PlayerInterface.h            
        { "PlayerInterface::recruit",                                        InstallHook_PlayerInterface_Recruit },
        { "PlayerInterface::selectObject",                                   InstallHook_PlayerInterface_SelectObject },
        { "PlayerInterface::newPlayerTaskSelectedCharacters",                InstallHook_PlayerInterface_NewPlayerTaskSelectedCharacters },
        { "PlayerInterface::activateCharacterEditMode",                      InstallHook_PlayerInterface_activateCharacterEditMode },
        { "PlayerInterface::createSquad",                                    InstallHook_PlayerInterface_createSquad },
        { "PlayerInterface::addJobSelectedCharacters",                       InstallHook_PlayerInterface_addJobSelectedCharacters },
        { "PlayerInterface::addOrderSelectedCharacters",                     InstallHook_PlayerInterface_addOrderSelectedCharacters },
        { "PlayerInterface::encounterFaction",                               InstallHook_PlayerInterface_encounterFaction, WorkerDispatch },
        { "PlayerInterface::serialise",                                      InstallHook_PlayerInterface_serialise },
        { "PlayerInterface::loadFromSerialise",                              InstallHook_PlayerInterface_loadFromSerialise },
        { "PlayerInterface::triggerAreaArrivalDialogue",                     InstallHook_PlayerInterface_triggerAreaArrivalDialogue, WorkerDispatch },
        { "PlayerInterface::setCurrentPlatoon",                              InstallHook_PlayerInterface_setCurrentPlatoon },
        { "PlayerInterface::objectSelected",                                 InstallHook_PlayerInterface_objectSelected },
        { "PlayerInterface::removeJobSelectedCharacters",                    InstallHook_PlayerInterface_removeJobSelectedCharacters },
        { "PlayerInterface::removePermaJobSelectedCharacters",               InstallHook_PlayerInterface_removePermaJobSelectedCharacters },

        // Platoon.h            
        { "ActivePlatoon::_NV_addActiveObject",                              InstallHook_ActivePlatoon_AddActiveObject },
        { "ActivePlatoon::_NV_removeObject",                                 InstallHook_ActivePlatoon_RemoveObject },
        { "Platoon::taskIsComplete",                                         InstallHook_Platoon_TaskIsComplete },
        { "Platoon::iBuyStolenGoods",                                        InstallHook_Platoon_iBuyStolenGoods },
        { "Platoon::iBuyIllegalGoods",                                       InstallHook_Platoon_iBuyIllegalGoods },
        { "Platoon::_NV_loadFromSerialise",                                  InstallHook_Platoon_NV_loadFromSerialise },
        { "Platoon::_NV_notifyMissionEnded",                                      InstallHook_Platoon_NV_notifyMissionEnded, WorkerDispatch },
        { "Platoon::declareDead",                                                 InstallHook_Platoon_declareDead, WorkerDispatch },
        { "Platoon::undeclareDead",                                               InstallHook_Platoon_undeclareDead },
        { "ActivePlatoon::setSquadLeader",                                        InstallHook_ActivePlatoon_setSquadLeader },
        { "Ownerships::canIUseThisBuilding",                                 InstallHook_Ownerships_canIUseThisBuilding, WorkerDispatch },

        // Item.h           
        { "Item::_NV_notifyTheftFrom",                                       InstallHook_Item_NotifyTheftFrom },
        { "Item::_NV__serialise",                                            InstallHook_Item_NV__serialise },
        { "Item::_NV__loadFromSerialise",                                    InstallHook_Item_NV__loadFromSerialise },

        // Inventory.h / InventoryItemBase.h            
        { "Inventory::getSectionOfType",                                     InstallHook_Inventory_getSectionOfType, WorkerDispatch },
        { "Inventory::getBestFoodItem",                                      InstallHook_Inventory_getBestFoodItem, WorkerDispatch },
        { "InventoryItemBase::getValueSingle",                               InstallHook_InventoryItemBase_getValueSingle },
        { "Inventory::_NV_addItem",                                          InstallHook_Inventory_NV_addItem },
        { "Inventory::_NV_removeItemDontDestroy_returnsItem",                InstallHook_Inventory_NV_removeItemDontDestroy_returnsItem, WorkerDispatch },
        { "Inventory::buyItem",                                              InstallHook_Inventory_buyItem, WorkerDispatch },
        { "Inventory::_NV__sectionAddItemCallback",                          InstallHook_Inventory_NV_sectionAddItemCallback },
        { "Inventory::_NV__sectionRemoveItemCallback",                       InstallHook_Inventory_NV_sectionRemoveItemCallback },
        { "Inventory::_NV__sectionUpdateItemCallback",                       InstallHook_Inventory_NV_sectionUpdateItemCallback, WorkerDispatch },
        { "Inventory::_NV_dropItem",                                         InstallHook_Inventory_NV_dropItem },

        // BountyManager.h          
        { "BountyManager::notifyCrimeWitnessed",                             InstallHook_BountyManager_NotifyCrimeWitnessed, WorkerDispatch },
        { "BountyManager::setCrime",                                              InstallHook_BountyManager_setCrime, WorkerDispatch },
        { "BountyManager::notifyStartPrisonSentence",                             InstallHook_BountyManager_notifyStartPrisonSentence, WorkerDispatch },
        { "BountyManager::notifyPlayerClaimBounty",                               InstallHook_BountyManager_notifyPlayerClaimBounty },
        { "BountyManager::assignBountyForCrimes",                                 InstallHook_BountyManager_assignBountyForCrimes, WorkerDispatch },
        { "BountyManager::clearBounty",                                           InstallHook_BountyManager_clearBounty, WorkerDispatch },
        { "BountyManager::unfairAddToBounty",                                     InstallHook_BountyManager_unfairAddToBounty },

        // FactionRelations.h           
        { "FactionRelations::affectRelations",                               InstallHook_FactionRelations_AffectRelations, WorkerDispatch },
        { "FactionRelations::_NV_setEnemy",                                       InstallHook_FactionRelations_NV_setEnemy },
        { "FactionRelations::setRelation",                                        InstallHook_FactionRelations_setRelation },
        { "FactionRelations::_NV_affectTrust",                                    InstallHook_FactionRelations_NV_affectTrust },
        { "FactionRelations::_NV_setNoLongerEnemies",                             InstallHook_FactionRelations_NV_setNoLongerEnemies },
        { "FactionRelations::_NV_declareWar",                                     InstallHook_FactionRelations_NV_declareWar },
        { "FactionRelations::_NV_affectReputation",                               InstallHook_FactionRelations_NV_affectReputation },

        // Faction.h            
        { "Faction::chooseARace",                                            InstallHook_Faction_chooseARace },
        { "Faction::getBuildingReplacement",                                 InstallHook_Faction_getBuildingReplacement },
        { "Faction::createNewEmptyActivePlatoon",                            InstallHook_Faction_createNewEmptyActivePlatoon },
        { "Faction::createNewEmptyUnloadedPlatoon",                          InstallHook_Faction_createNewEmptyUnloadedPlatoon, WorkerDispatch },
        { "Faction::restorePlatoon",                                         InstallHook_Faction_restorePlatoon },
        { "Faction::destroyPlatoon",                                         InstallHook_Faction_destroyPlatoon },
        { "Faction::removePlatoon",                                          InstallHook_Faction_removePlatoon },
        { "Faction::_NV_addActiveObject",                                    InstallHook_Faction_NV_addActiveObject },
        { "Faction::_NV_removeObject",                                       InstallHook_Faction_NV_removeObject },
        { "Faction::_NV_destroyObject",                                      InstallHook_Faction_NV_destroyObject },
        { "Faction::setName",                                                InstallHook_Faction_setName },
        { "Faction::setup3",                                                 InstallHook_Faction_setup3 },
        { "Faction::loadState",                                              InstallHook_Faction_loadState },

        // FactionWarMgr.h
        { "FactionWarMgr::triggerCampaign",                                  InstallHook_FactionWarMgr_triggerCampaign },
        { "FactionWarMgr::endCampaign",                                      InstallHook_FactionWarMgr_endCampaign },

        // MedicalSystem.h          
        { "MedicalSystem::amputate",                                         InstallHook_MedicalSystem_Amputate, WorkerDispatch },
        { "MedicalSystem::knockout",                                         InstallHook_MedicalSystem_knockout, WorkerDispatch },
        { "MedicalSystem::canGetUpWakeUp",                                   InstallHook_MedicalSystem_canGetUpWakeUp },
        { "MedicalSystem::HealthPartStatus::applyDamage",                         InstallHook_HealthPartStatus_applyDamage, WorkerDispatch },
        { "MedicalSystem::applyFirstAid",                                         InstallHook_MedicalSystem_applyFirstAid, WorkerDispatch },
        { "MedicalSystem::applyDoctoring",                                        InstallHook_MedicalSystem_applyDoctoring, WorkerDispatch },
        { "MedicalSystem::applyRigging",                                          InstallHook_MedicalSystem_applyRigging, WorkerDispatch },

        // gui/DialogueWindow.h         
        { "DialogueWindow::show",                                            InstallHook_DialogueWindow_Show },

        // Dialogue.h           
        { "Dialogue::_doActions",                                            InstallHook_Dialogue_DoActions, WorkerDispatch },
        { "Dialogue::say",                                                   InstallHook_Dialogue_Say, WorkerDispatch },
        { "Dialogue::endDialogue",                                           InstallHook_Dialogue_endDialogue },
        { "Dialogue::_checkCondition",                                       InstallHook_Dialogue__checkCondition, WorkerDispatch },
        { "Dialogue::startConversation",                                     InstallHook_Dialogue_startConversation, WorkerDispatch },
        { "Dialogue::_endPlayerConversation",                                InstallHook_Dialogue__endPlayerConversation },
        { "Dialogue::startPlayerConversation",                               InstallHook_Dialogue_startPlayerConversation, WorkerDispatch },
        { "Dialogue::sendEvent",                                             InstallHook_Dialogue_sendEvent, WorkerDispatch },
        { "Dialogue::stopEvent",                                             InstallHook_Dialogue_stopEvent },

        // RootObjectFactory.h          
        { "RootObjectFactory::chooseMyClothing",                             InstallHook_RootObjectFactory_chooseMyClothing },

        // mygui/common/baselayout/BaseLayout.h         
        { "wraps::BaseLayout::initialise",                                   InstallHook_BaseLayout_initialise },

        // mygui/MyGUI_Gui.h (MyGUI delegate, not an engine hook)
        { "MyGUI::Gui::eventFrameStart",                                     InstallDelegate_MyGUI_Gui_eventFrameStart },

        // Building/Building.h          
        { "Building::_NV_isPublic",                                          InstallHook_Building_NV_isPublic, WorkerDispatch },
        { "Building::_NV_isForSale",                                         InstallHook_Building_NV_isForSale },
        { "Building::calculateSaleValue",                                    InstallHook_Building_calculateSaleValue },
        { "Building::_NV_onBuildingLoaded",                                  InstallHook_Building_NV_onBuildingLoaded },
        { "Building::_NV_setBroken",                                         InstallHook_Building_NV_setBroken },
        { "Building::setResidentSquad",                                      InstallHook_Building_setResidentSquad },
        { "Building::addAnInternalBuilding",                                 InstallHook_Building_addAnInternalBuilding },
        { "Building::_NV_serialise",                                         InstallHook_Building_NV_serialise },
        { "Building::_NV_loadFromSerialise",                                 InstallHook_Building_NV_loadFromSerialise },
        { "Building::_NV_buyMeCallback",                                     InstallHook_Building_NV_buyMeCallback },
        { "Building::_NV_notifyConstructionComplete",                        InstallHook_Building_NV_notifyConstructionComplete },
        { "Building::_NV_addConstructionProgress",                           InstallHook_Building_NV_addConstructionProgress },
        { "Building::_NV_setConstructionProgress",                           InstallHook_Building_NV_setConstructionProgress },
        { "Building::_NV_addDismantleProgress",                              InstallHook_Building_NV_addDismantleProgress },
        { "Building::_NV_notifyConstructionDismantling",                     InstallHook_Building_NV_notifyConstructionDismantling },
        { "Building::_NV_upgrade",                                           InstallHook_Building_NV_upgrade },
        { "Building::_NV_canUpgrade",                                        InstallHook_Building_NV_canUpgrade },
        { "Building::destroyDoors",                                          InstallHook_Building_destroyDoors },
        { "Building::_NV_setFaction",                                        InstallHook_Building_NV_setFaction },
        { "Building::setFloorVisibility",                                    InstallHook_Building_setFloorVisibility },
        { "Building::_NV_switchLights",                                      InstallHook_Building_NV_switchLights },
        { "Building::_NV_switchEffects",                                     InstallHook_Building_NV_switchEffects },
        { "Building::_NV_notifyEffect",                                      InstallHook_Building_NV_notifyEffect },

        // Building/WallBuilding.h
        { "WallBuilding::_NV_hitByMeleeAttack",                              InstallHook_WallBuilding_NV_hitByMeleeAttack },

        // Building/DoorStuff.h
        { "DoorStuff::openDoor",                                             InstallHook_DoorStuff_openDoor, WorkerDispatch },
        { "DoorStuff::closeDoor",                                            InstallHook_DoorStuff_closeDoor, WorkerDispatch },
        { "DoorStuff::lockDoor",                                             InstallHook_DoorStuff_lockDoor },
        { "DoorStuff::unlockDoor",                                           InstallHook_DoorStuff_unlockDoor },
        { "DoorStuff::setDoorState",                                         InstallHook_DoorStuff_setDoorState },
        { "DoorStuff::_NV_hitByMeleeAttack",                                 InstallHook_DoorStuff_NV_hitByMeleeAttack, WorkerDispatch },

        // Building/ProductionBuilding.h
        { "ProductionBuilding::_NV_operate",                                 InstallHook_ProductionBuilding_NV_operate },

        // Building/CraftingBuilding.h
        { "CraftingBuilding::_NV_operate",                                   InstallHook_CraftingBuilding_NV_operate, WorkerDispatch },
        { "CraftingBuilding::_NV_newCraftingButton",                         InstallHook_CraftingBuilding_NV_newCraftingButton },
        { "CraftingBuilding::addFinishedCraftItem",                          InstallHook_CraftingBuilding_addFinishedCraftItem, WorkerDispatch },
        { "CraftingBuilding::notifyCraftFailiure",                           InstallHook_CraftingBuilding_notifyCraftFailiure },
        { "CraftingBuilding::destroyProductionItem",                         InstallHook_CraftingBuilding_destroyProductionItem },
        { "CraftingBuilding::_removeCraft",                                  InstallHook_CraftingBuilding_removeCraft },

        // Building/FurnaceBuilding.h
        { "FurnaceBuilding::_NV_operate",                                    InstallHook_FurnaceBuilding_NV_operate },

        // Building/ResearchBuilding.h
        { "ResearchBuilding::_NV_operate",                                   InstallHook_ResearchBuilding_NV_operate },

        // Building/FarmBuilding.h
        { "FarmBuilding::_NV_operate",                                       InstallHook_FarmBuilding_NV_operate, WorkerDispatch },
        { "FarmBuilding::destroyAPlant",                                     InstallHook_FarmBuilding_destroyAPlant, WorkerDispatch },
        { "FarmBuilding::eat",                                               InstallHook_FarmBuilding_eat },

        // Building/TurretBuilding.h
        { "TurretBuilding::_NV_operate",                                     InstallHook_TurretBuilding_NV_operate, WorkerDispatch },
        { "TurretBuilding::aimAt",                                           InstallHook_TurretBuilding_aimAt },

        // Building/UseableStuff.h
        { "UseableStuff::_NV_hitByMeleeAttack",                              InstallHook_UseableStuff_NV_hitByMeleeAttack },
        { "UseableStuff::_NV_tryOperate",                                    InstallHook_UseableStuff_NV_tryOperate, WorkerDispatch },
        { "UseableStuff::stopOperating",                                     InstallHook_UseableStuff_stopOperating },
        { "UseableStuff::occupantHandleChangedEvent",                        InstallHook_UseableStuff_occupantHandleChangedEvent },
        { "UseableStuff::_NV_switchPowerOn",                                 InstallHook_UseableStuff_NV_switchPowerOn },
        { "UseableStuff::_NV_givePower",                                     InstallHook_UseableStuff_NV_givePower },
        { "UseableStuff::_NV_getCostToUse",                                  InstallHook_UseableStuff_NV_getCostToUse, WorkerDispatch },
        { "UseableStuff::_NV_couldIOperate",                                 InstallHook_UseableStuff_NV_couldIOperate, WorkerDispatch },
        { "UseableStuff::_NV_dontNeedWorkRightNow",                          InstallHook_UseableStuff_NV_dontNeedWorkRightNow, WorkerDispatch },
        { "UseableStuff::takePowerFrom",                                     InstallHook_UseableStuff_takePowerFrom },
        { "UseableStuff::_NV_togglePowerButton",                             InstallHook_UseableStuff_NV_togglePowerButton },
        { "UseableStuff::_NV_toggleBattButton",                              InstallHook_UseableStuff_NV_toggleBattButton },

        // PreviewBuilding
        { "PreviewBuilding::_NV_placeFinalPreviewBuilding",                  InstallHook_PreviewBuilding_NV_placeFinalPreviewBuilding },
        { "PreviewBuilding::_NV_placementVerification",                      InstallHook_PreviewBuilding_NV_placementVerification },
        { "PreviewBuilding::_NV_placePreview",                               InstallHook_PreviewBuilding_NV_placePreview },

        // CharMovement.h           
        { "CharMovement::isRunning",                                         InstallHook_CharMovement_isRunning },
        { "CharMovement::isRunningAway",                                     InstallHook_CharMovement_isRunningAway, WorkerDispatch },

        // InventoryGUI.h
        { "InventoryGUI::addTradePartner",                                   InstallHook_InventoryGUI_addTradePartner },
        { "InventoryGUI::fencingConfirmationCallback",                       InstallHook_InventoryGUI_fencingConfirmationCallback },

        // ContextMenu.h
        { "ContextMenu::showContextMenu",                                    InstallHook_ContextMenu_showContextMenu },
        { "ContextMenuGUI::show",                                            InstallHook_ContextMenuGUI_show },

        // combat/CombatClass.h
        { "CombatClass::_NV_initCombatMode",                                      InstallHook_CombatClass_NV_initCombatMode, WorkerDispatch },
        { "CombatClass::_getHit",                                                 InstallHook_CombatClass_getHit, WorkerDispatch },
        { "CombatClass::_blockHit",                                               InstallHook_CombatClass_blockHit, WorkerDispatch },
        { "CombatClass::addAttackerH",                                            InstallHook_CombatClass_addAttackerH, WorkerDispatch },
        { "CombatClass::removeAttackerH",                                         InstallHook_CombatClass_removeAttackerH, WorkerDispatch },

        // GunClass.h
        { "GunClass::shoot",                                                      InstallHook_GunClass_shoot },

        // Research.h
        { "Research::startResearch",                                              InstallHook_Research_startResearch },
        { "Research::stopResearch",                                               InstallHook_Research_stopResearch },
        { "Research::completeResearch",                                           InstallHook_Research_completeResearch },
        { "Research::progressResearch",                                           InstallHook_Research_progressResearch },

        // Campaign.h
        { "CampaignInstance::changePhase",                                        InstallHook_CampaignInstance_changePhase },
        { "CampaignInstance::_NV_victoryEvent",                                   InstallHook_CampaignInstance_NV_victoryEvent },
        { "CampaignInstance::_NV_lossEvent",                                      InstallHook_CampaignInstance_NV_lossEvent },
        { "CampaignInstance::_NV_addToCampaign",                                  InstallHook_CampaignInstance_NV_addToCampaign },
        { "CampaignInstance::_NV_removeFromCampaign",                             InstallHook_CampaignInstance_NV_removeFromCampaign },

        // Misc
        { "BuildModeWindow::confirm",                                        InstallHook_BuildModeWindow_confirm },
        { "SquadManagementScreen::removeSquad",                              InstallHook_SquadManagementScreen_removeSquad },
        { "Town::_NV_loadFromSerialise",                                     InstallHook_Town_NV_loadFromSerialise },
        { "DataPanelLine_Button::pressCallback",                             InstallHook_DataPanelLine_Button_pressCallback },

        // CharacterAnimal
        { "CharacterAnimal::_NV_isAnimal",                                   InstallHook_CharacterAnimal_NV_isAnimal, WorkerDispatch },
        { "CharacterAnimal::_NV_createAnimationClass",                       InstallHook_CharacterAnimal_NV_createAnimationClass },
        { "CharacterAnimal::_NV_drawWeapon",                                 InstallHook_CharacterAnimal_NV_drawWeapon, WorkerDispatch },
        { "CharacterAnimal::_NV_sheatheWeapon",                              InstallHook_CharacterAnimal_NV_sheatheWeapon, WorkerDispatch },
        { "CharacterAnimal::_NV_getCurrentWeapon",                           InstallHook_CharacterAnimal_NV_getCurrentWeapon, WorkerDispatch },
        { "CharacterAnimal::_NV_getThePreferredWeapon",                      InstallHook_CharacterAnimal_NV_getThePreferredWeapon },
        { "CharacterAnimal::_NV_createInventoryLayout",                      InstallHook_CharacterAnimal_NV_createInventoryLayout },
        { "CharacterAnimal::_NV_giveBirth",                                  InstallHook_CharacterAnimal_NV_giveBirth },
        { "CharacterAnimal::_NV_setupInventorySections",                     InstallHook_CharacterAnimal_NV_setupInventorySections },
        { "CharacterAnimal::_NV_setupAudio",                                 InstallHook_CharacterAnimal_NV_setupAudio },
        { "CharacterAnimal::_NV_periodicUpdate",                             InstallHook_CharacterAnimal_NV_periodicUpdate },
        { "CharacterAnimal::_NV_setAge",                                     InstallHook_CharacterAnimal_NV_setAge },
        { "CharacterAnimal::_NV_getAge",                                     InstallHook_CharacterAnimal_NV_getAge, WorkerDispatch },
        { "CharacterAnimal::_NV_getAgeInverse",                              InstallHook_CharacterAnimal_NV_getAgeInverse },
        { "CharacterAnimal::_NV_getAge0to1",                                 InstallHook_CharacterAnimal_NV_getAge0to1, WorkerDispatch },
        { "CharacterAnimal::_NV_getDefaultTaskRepertoireEnum",               InstallHook_CharacterAnimal_NV_getDefaultTaskRepertoireEnum },
        { "CharacterAnimal::_NV_canGoIndoors",                               InstallHook_CharacterAnimal_NV_canGoIndoors, WorkerDispatch },
        { "CharacterAnimal::_NV_getSmellHuntingThresholdBlood",              InstallHook_CharacterAnimal_NV_getSmellHuntingThresholdBlood, WorkerDispatch },
        { "CharacterAnimal::_NV_getSmellHuntingThresholdEggs",               InstallHook_CharacterAnimal_NV_getSmellHuntingThresholdEggs },
        { "CharacterAnimal::_NV_getHPMultiplier",                            InstallHook_CharacterAnimal_NV_getHPMultiplier, WorkerDispatch },
        { "CharacterAnimal::_NV_foodUpdate",                                 InstallHook_CharacterAnimal_NV_foodUpdate, WorkerDispatch },
        { "CharacterAnimal::_NV_init",                                       InstallHook_CharacterAnimal_NV_init },
        { "CharacterAnimal::_NV_dropItem",                                   InstallHook_CharacterAnimal_NV_dropItem },

        // Constructor Hooks
        { "Character::_CONSTRUCTOR",                                         InstallHook_Character_CONSTRUCTOR },
        { "Item::_CONSTRUCTOR",                                              InstallHook_Item_CONSTRUCTOR },
        { "Gear::_CONSTRUCTOR",                                              InstallHook_Gear_CONSTRUCTOR },
        { "Sword::_CONSTRUCTOR",                                             InstallHook_Sword_CONSTRUCTOR },
        { "Crossbow::_CONSTRUCTOR",                                          InstallHook_Crossbow_CONSTRUCTOR },
        { "Armour::_CONSTRUCTOR",                                            InstallHook_Armour_CONSTRUCTOR },
        { "LockedArmour::_CONSTRUCTOR",                                      InstallHook_LockedArmour_CONSTRUCTOR },
        { "Weapon::_CONSTRUCTOR",                                            InstallHook_Weapon_CONSTRUCTOR },
        { "Building::_CONSTRUCTOR",                                          InstallHook_Building_CONSTRUCTOR },
        { "Platoon::_CONSTRUCTOR",                                           InstallHook_Platoon_CONSTRUCTOR, WorkerDispatch },
        { "ActivePlatoon::_CONSTRUCTOR",                                     InstallHook_ActivePlatoon_CONSTRUCTOR },
        { "Faction::_CONSTRUCTOR",                                           InstallHook_Faction_CONSTRUCTOR },
        { "Bounty::_CONSTRUCTOR",                                            InstallHook_Bounty_CONSTRUCTOR },
        { "Damages::_CONSTRUCTOR",                                           InstallHook_Damages_CONSTRUCTOR, WorkerDispatch },
        { "Inventory::_CONSTRUCTOR",                                         InstallHook_Inventory_CONSTRUCTOR },
        { "DoorStuff::_CONSTRUCTOR",                                         InstallHook_DoorStuff_CONSTRUCTOR },
        { "ProductionBuilding::_CONSTRUCTOR",                                InstallHook_ProductionBuilding_CONSTRUCTOR },
        { "CraftingBuilding::_CONSTRUCTOR",                                  InstallHook_CraftingBuilding_CONSTRUCTOR },
        { "FarmBuilding::_CONSTRUCTOR",                                      InstallHook_FarmBuilding_CONSTRUCTOR },
        { "TurretBuilding::_CONSTRUCTOR",                                    InstallHook_TurretBuilding_CONSTRUCTOR },
        { "FurnaceBuilding::_CONSTRUCTOR",                                   InstallHook_FurnaceBuilding_CONSTRUCTOR },
        { "ResearchBuilding::_CONSTRUCTOR",                                  InstallHook_ResearchBuilding_CONSTRUCTOR },
        { "WallBuilding::_CONSTRUCTOR",                                      InstallHook_WallBuilding_CONSTRUCTOR },
        { "PreviewBuilding::_CONSTRUCTOR",                                   InstallHook_PreviewBuilding_CONSTRUCTOR },
        { "UseableStuff::_CONSTRUCTOR",                                      InstallHook_UseableStuff_CONSTRUCTOR },
        { "StorageBuilding::_CONSTRUCTOR",                                   InstallHook_StorageBuilding_CONSTRUCTOR },
        { "LightBuilding::_CONSTRUCTOR",                                     InstallHook_LightBuilding_CONSTRUCTOR },
        { "GeneratorBuilding::_CONSTRUCTOR",                                 InstallHook_GeneratorBuilding_CONSTRUCTOR },
        { "WindGeneratorBuilding::_CONSTRUCTOR",                             InstallHook_WindGeneratorBuilding_CONSTRUCTOR },
        { "GatewayBuilding::_CONSTRUCTOR",                                   InstallHook_GatewayBuilding_CONSTRUCTOR },
        { "TortureBuilding::_CONSTRUCTOR",                                   InstallHook_TortureBuilding_CONSTRUCTOR },
        { "RainCollectorBuilding::_CONSTRUCTOR",                             InstallHook_RainCollectorBuilding_CONSTRUCTOR },
        { "CharacterHuman::_CONSTRUCTOR",                                    InstallHook_CharacterHuman_CONSTRUCTOR },
        { "CharacterAnimal::_CONSTRUCTOR",                                   InstallHook_CharacterAnimal_CONSTRUCTOR },
        { "CharStats::_CONSTRUCTOR",                                         InstallHook_CharStats_CONSTRUCTOR },
        { "CharBody::_CONSTRUCTOR",                                          InstallHook_CharBody_CONSTRUCTOR },
        { "CharMovement::_CONSTRUCTOR",                                      InstallHook_CharMovement_CONSTRUCTOR },
        { "CombatClass::_CONSTRUCTOR",                                       InstallHook_CombatClass_CONSTRUCTOR },
        { "Town::_CONSTRUCTOR",                                              InstallHook_Town_CONSTRUCTOR },
        { "TownBase::_CONSTRUCTOR",                                          InstallHook_TownBase_CONSTRUCTOR, WorkerDispatch },
        { "FactionLeader::_CONSTRUCTOR",                                     InstallHook_FactionLeader_CONSTRUCTOR },
        { "FactionRelations::_CONSTRUCTOR",                                  InstallHook_FactionRelations_CONSTRUCTOR },
        { "FactionUniqueSquadManager::_CONSTRUCTOR",                         InstallHook_FactionUniqueSquadManager_CONSTRUCTOR },
        { "ProsperityManager::_CONSTRUCTOR",                                 InstallHook_ProsperityManager_CONSTRUCTOR },
        { "InventoryItemBase::_CONSTRUCTOR",                                 InstallHook_InventoryItemBase_CONSTRUCTOR },
        { "MedicalSystem::_CONSTRUCTOR",                                     InstallHook_MedicalSystem_CONSTRUCTOR },
        { "CombatTechniqueData::_CONSTRUCTOR",                               InstallHook_CombatTechniqueData_CONSTRUCTOR },
        { "Dialogue::_CONSTRUCTOR",                                          InstallHook_Dialogue_CONSTRUCTOR },
        { "DialogLineData::_CONSTRUCTOR",                                    InstallHook_DialogLineData_CONSTRUCTOR },
        { "GameData::_CONSTRUCTOR",                                           InstallHook_GameData_CONSTRUCTOR, WorkerDispatch },
        { "Tasker::_CONSTRUCTOR",                                             InstallHook_Tasker_CONSTRUCTOR, WorkerDispatch },
        { "AppearanceManager::_CONSTRUCTOR",                                  InstallHook_AppearanceManager_CONSTRUCTOR },
        { "CombatMovementController::_CONSTRUCTOR",                           InstallHook_CombatMovementController_CONSTRUCTOR },
        { "WorldEventStateQuery::_CONSTRUCTOR",                               InstallHook_WorldEventStateQuery_CONSTRUCTOR },
        { "DialogueWindow::_CONSTRUCTOR",                                     InstallHook_DialogueWindow_CONSTRUCTOR },
        { "InventoryGUI::_CONSTRUCTOR",                                       InstallHook_InventoryGUI_CONSTRUCTOR },
        { "GenericFixedInventoryLayout::_CONSTRUCTOR",                        InstallHook_GenericFixedInventoryLayout_CONSTRUCTOR },
        { "GameWorld::_CONSTRUCTOR",                                          InstallHook_GameWorld_CONSTRUCTOR },
        { "PlayerInterface::_CONSTRUCTOR",                                    InstallHook_PlayerInterface_CONSTRUCTOR },
        { "InputHandler::_CONSTRUCTOR",                                       InstallHook_InputHandler_CONSTRUCTOR },
        { "RootObjectFactory::_CONSTRUCTOR",                                  InstallHook_RootObjectFactory_CONSTRUCTOR },
        { "FactionManager::_CONSTRUCTOR",                                     InstallHook_FactionManager_CONSTRUCTOR },
        { "FactionWarMgr::_CONSTRUCTOR",                                      InstallHook_FactionWarMgr_CONSTRUCTOR },
        { "BountyManager::_CONSTRUCTOR",                                      InstallHook_BountyManager_CONSTRUCTOR },
        { "ZoneMap::_CONSTRUCTOR",                                            InstallHook_ZoneMap_CONSTRUCTOR },
        { "ZoneManager::_CONSTRUCTOR",                                        InstallHook_ZoneManager_CONSTRUCTOR },
        { "Character::AttachedArrowManager::_CONSTRUCTOR",                    InstallHook_AttachedArrowManager_CONSTRUCTOR },
        { "LimbsInventoryLayout::_CONSTRUCTOR",                               InstallHook_LimbsInventoryLayout_CONSTRUCTOR },
        { "RobotLimbs::_CONSTRUCTOR",                                         InstallHook_RobotLimbs_CONSTRUCTOR, WorkerDispatch },
        { "ShopTrader::_CONSTRUCTOR",                                         InstallHook_ShopTrader_CONSTRUCTOR },
        { "RootObjectBase::_CONSTRUCTOR",                                     InstallHook_RootObjectBase_CONSTRUCTOR, WorkerDispatch },
        { "RootObject::_CONSTRUCTOR",                                         InstallHook_RootObject_CONSTRUCTOR, WorkerDispatch },

        // GUIWindow.h
        { "GUIWindow::_NV_setPositionReal",                                    InstallHook_GUIWindow_NV_setPositionReal },
        { "GUIWindow::_NV_setPosition",                                        InstallHook_GUIWindow_NV_setPosition },
        { "GUIWindow::_NV_getWidth",                                           InstallHook_GUIWindow_NV_getWidth },
        { "GUIWindow::_NV_getHeight",                                          InstallHook_GUIWindow_NV_getHeight },
        { "GUIWindow::_NV_getWidthReal",                                       InstallHook_GUIWindow_NV_getWidthReal },
        { "GUIWindow::_NV_getHeightReal",                                      InstallHook_GUIWindow_NV_getHeightReal },
        { "GUIWindow::_NV_isVisible",                                          InstallHook_GUIWindow_NV_isVisible },
        { "GUIWindow::_NV_update",                                             InstallHook_GUIWindow_NV_update },
        { "GUIWindow::_NV_autoChangeSelectedObject",                           InstallHook_GUIWindow_NV_autoChangeSelectedObject },
        { "GUIWindow::getWidget",                                              InstallHook_GUIWindow_getWidget },
        { "GUIWindow::_NV_resize",                                             InstallHook_GUIWindow_NV_resize },

        // CharacterStatsWindow.h
        { "CharacterStatsWindow::Stat::_DESTRUCTOR",                           InstallHook_CharacterStatsWindow_Stat_DESTRUCTOR },
        { "CharacterStatsWindow::Stat::operator=",                             InstallHook_CharacterStatsWindow_Stat_operator_assign },
        { "CharacterStatsWindow::StatGroup::_DESTRUCTOR",                      InstallHook_CharacterStatsWindow_StatGroup_DESTRUCTOR },
        { "CharacterStatsWindow::_CONSTRUCTOR",                                InstallHook_CharacterStatsWindow_CONSTRUCTOR },
        { "CharacterStatsWindow::_DESTRUCTOR",                                 InstallHook_CharacterStatsWindow_DESTRUCTOR },
        { "CharacterStatsWindow::_NV_clear",                                   InstallHook_CharacterStatsWindow_NV_clear },
        { "CharacterStatsWindow::_NV_create",                                  InstallHook_CharacterStatsWindow_NV_create },
        { "CharacterStatsWindow::_NV_update",                                  InstallHook_CharacterStatsWindow_NV_update },
        { "CharacterStatsWindow::_NV_show",                                    InstallHook_CharacterStatsWindow_NV_show },
        { "CharacterStatsWindow::_NV_isVisible",                               InstallHook_CharacterStatsWindow_NV_isVisible },
        { "CharacterStatsWindow::_NV_autoChangeSelectedObject",                InstallHook_CharacterStatsWindow_NV_autoChangeSelectedObject },
        { "CharacterStatsWindow::setAutoUpdateMode",                           InstallHook_CharacterStatsWindow_setAutoUpdateMode },
        { "CharacterStatsWindow::setupStats",                                  InstallHook_CharacterStatsWindow_setupStats },
        { "CharacterStatsWindow::updateStats",                                 InstallHook_CharacterStatsWindow_updateStats },
        { "CharacterStatsWindow::clearDesctiption",                            InstallHook_CharacterStatsWindow_clearDesctiption },
        { "CharacterStatsWindow::sumStats",                                    InstallHook_CharacterStatsWindow_sumStats },
        { "CharacterStatsWindow::closeWindow",                                 InstallHook_CharacterStatsWindow_closeWindow },
        { "CharacterStatsWindow::statMouseOver",                               InstallHook_CharacterStatsWindow_statMouseOver },
        { "CharacterStatsWindow::getStatsPanel",                               InstallHook_CharacterStatsWindow_getStatsPanel },
        { "CharacterStatsWindow::addStat",                                     InstallHook_CharacterStatsWindow_addStat },
        { "CharacterStatsWindow::getStat",                                     InstallHook_CharacterStatsWindow_getStat },
        { "CharacterStatsWindow::getStatById",                                 InstallHook_CharacterStatsWindow_getStatById },
        { "CharacterStatsWindow::BuildStats",                                  InstallHook_CharacterStatsWindow_BuildStats },

        // DatapanelGUI.h
        { "DatapanelGUI::_NV_setPositionReal",                                 InstallHook_DatapanelGUI_NV_setPositionReal },
        { "DatapanelGUI::_NV_setPosition",                                     InstallHook_DatapanelGUI_NV_setPosition },
        { "DatapanelGUI::_NV_resize",                                          InstallHook_DatapanelGUI_NV_resize },
        { "DatapanelGUI::_NV_clear",                                           InstallHook_DatapanelGUI_NV_clear },
        { "DatapanelGUI::_NV_clearPage",                                       InstallHook_DatapanelGUI_NV_clearPage },
        { "DatapanelGUI::_NV_hideAllWidgets",                                  InstallHook_DatapanelGUI_NV_hideAllWidgets },
        { "DatapanelGUI::_NV_create",                                          InstallHook_DatapanelGUI_NV_create },
        { "DatapanelGUI::_NV_show",                                            InstallHook_DatapanelGUI_NV_show },
        { "DatapanelGUI::show_NonSmooth",                                      InstallHook_DatapanelGUI_show_NonSmooth },
        { "DatapanelGUI::_NV_update",                                          InstallHook_DatapanelGUI_NV_update },
        { "DatapanelGUI::setPanelName",                                        InstallHook_DatapanelGUI_setPanelName },
        { "DatapanelGUI::_NV_showTabs",                                        InstallHook_DatapanelGUI_NV_showTabs },
        { "DatapanelGUI::_NV_addTab",                                          InstallHook_DatapanelGUI_NV_addTab },
        { "DatapanelGUI::_NV_setTabEnabled",                                   InstallHook_DatapanelGUI_NV_setTabEnabled },
        { "DatapanelGUI::_NV_setTabName",                                      InstallHook_DatapanelGUI_NV_setTabName },
        { "DatapanelGUI::setCaption",                                          InstallHook_DatapanelGUI_setCaption },
        { "DatapanelGUI::setCloseCallback",                                    InstallHook_DatapanelGUI_setCloseCallback },
        { "DatapanelGUI::_NV_setAutomaticRefresh",                             InstallHook_DatapanelGUI_NV_setAutomaticRefresh },
        { "DatapanelGUI::_NV_setAutomaticTargeting",                           InstallHook_DatapanelGUI_NV_setAutomaticTargeting },
        { "DatapanelGUI::_NV__zeroLines",                                      InstallHook_DatapanelGUI_NV__zeroLines },
        { "DatapanelGUI::setLineStatInfo",                                     InstallHook_DatapanelGUI_setLineStatInfo },
        { "DatapanelGUI::setLineFaction",                                      InstallHook_DatapanelGUI_setLineFaction },
        { "DatapanelGUI::setLineTextButton",                                   InstallHook_DatapanelGUI_setLineTextButton },
        { "DatapanelGUI::setLineButton",                                       InstallHook_DatapanelGUI_setLineButton },
        { "DatapanelGUI::setLineToggleButton",                                 InstallHook_DatapanelGUI_setLineToggleButton },
        { "DatapanelGUI::setLineSliderEditable",                               InstallHook_DatapanelGUI_setLineSliderEditable },
        { "DatapanelGUI::setLineText",                                         InstallHook_DatapanelGUI_setLineText },
        { "DatapanelGUI::setLineTextEditable",                                 InstallHook_DatapanelGUI_setLineTextEditable },
        { "DatapanelGUI::setLineSlider",                                       InstallHook_DatapanelGUI_setLineSlider },
        { "DatapanelGUI::setLineProgress",                                     InstallHook_DatapanelGUI_setLineProgress },
        { "DatapanelGUI::removeLine",                                          InstallHook_DatapanelGUI_removeLine },
        { "DatapanelGUI::setLineCheckbox",                                     InstallHook_DatapanelGUI_setLineCheckbox },
        { "DatapanelGUI::setLineDropBox",                                      InstallHook_DatapanelGUI_setLineDropBox },
        { "DatapanelGUI::addSpace",                                            InstallHook_DatapanelGUI_addSpace },
        { "DatapanelGUI::setLines",                                            InstallHook_DatapanelGUI_setLines },
        { "DatapanelGUI::_NV_setCategoryIcon",                                 InstallHook_DatapanelGUI_NV_setCategoryIcon },
        { "DatapanelGUI::_NV_changeCategory",                                  InstallHook_DatapanelGUI_NV_changeCategory },
        { "DatapanelGUI::addCustomLine",                                       InstallHook_DatapanelGUI_addCustomLine },
        { "DatapanelGUI::_NV_autoChangeSelectedObject",                        InstallHook_DatapanelGUI_NV_autoChangeSelectedObject },
        { "DatapanelGUI::_NV_setObject",                                       InstallHook_DatapanelGUI_NV_setObject },
        { "DatapanelGUI::_NV_setLineSpacing",                                  InstallHook_DatapanelGUI_NV_setLineSpacing },
        { "DatapanelGUI::_NV_getLine",                                         InstallHook_DatapanelGUI_NV_getLine },
        { "DatapanelGUI::lineExists",                                          InstallHook_DatapanelGUI_lineExists },
        { "DatapanelGUI::tabButton",                                           InstallHook_DatapanelGUI_tabButton },
        { "DatapanelGUI::getNumLines",                                         InstallHook_DatapanelGUI_getNumLines },
        { "DatapanelGUI::getLineByNum",                                        InstallHook_DatapanelGUI_getLineByNum },
        { "DatapanelGUI::_DESTRUCTOR",                                         InstallHook_DatapanelGUI_DESTRUCTOR },
        { "DatapanelGUI::createLine",                                          InstallHook_DatapanelGUI_createLine },
        { "DatapanelGUI::getNextVerticalPos",                                  InstallHook_DatapanelGUI_getNextVerticalPos },
        { "DatapanelGUI::closeButtonCallback",                                 InstallHook_DatapanelGUI_closeButtonCallback },
        { "DatapanelGUI::mouseOverCallback",                                   InstallHook_DatapanelGUI_mouseOverCallback },
        { "DatapanelGUI::notifyMouseWheel",                                    InstallHook_DatapanelGUI_notifyMouseWheel },
        { "DatapanelGUI::getCoords",                                           InstallHook_DatapanelGUI_getCoords },
        { "DatapanelGUI::dataExists",                                          InstallHook_DatapanelGUI_dataExists },
        { "DatapanelGUI::clearCategoryTabs",                                   InstallHook_DatapanelGUI_clearCategoryTabs },

        // DataPanelLine.h
        { "DataPanelLine::_DESTRUCTOR",                                        InstallHook_DataPanelLine_DESTRUCTOR },
        { "DataPanelLine::_NV_setVisible",                                     InstallHook_DataPanelLine_NV_setVisible },
        { "DataPanelLine::_NV_setEnabled",                                     InstallHook_DataPanelLine_NV_setEnabled },
        { "DataPanelLine::_NV_refresh",                                        InstallHook_DataPanelLine_NV_refresh },
        { "DataPanelLine::_NV_createMe",                                       InstallHook_DataPanelLine_NV_createMe },
        { "DataPanelLine::_NV_resize",                                         InstallHook_DataPanelLine_NV_resize },
        { "DataPanelLine::_NV_getBottom",                                      InstallHook_DataPanelLine_NV_getBottom },
        { "DataPanelLine_Faction::_CONSTRUCTOR",                               InstallHook_DataPanelLine_Faction_CONSTRUCTOR },
        { "DataPanelLine_Faction::_NV_createMe",                               InstallHook_DataPanelLine_Faction_NV_createMe },
        { "DataPanelLine_Faction::_DESTRUCTOR",                                InstallHook_DataPanelLine_Faction_DESTRUCTOR },
        { "DataPanelLine_Research::_CONSTRUCTOR",                              InstallHook_DataPanelLine_Research_CONSTRUCTOR },
        { "DataPanelLine_Research::_NV_createMe",                              InstallHook_DataPanelLine_Research_NV_createMe },
        { "DataPanelLine_Research::_DESTRUCTOR",                               InstallHook_DataPanelLine_Research_DESTRUCTOR },
        { "DataPanelLine_Button::_CONSTRUCTOR",                                InstallHook_DataPanelLine_Button_CONSTRUCTOR },
        { "DataPanelLine_Button::_NV_getUserData",                             InstallHook_DataPanelLine_Button_NV_getUserData },
        { "DataPanelLine_Button::_NV_createMe",                                InstallHook_DataPanelLine_Button_NV_createMe },
        { "DataPanelLine_Button::_DESTRUCTOR",                                 InstallHook_DataPanelLine_Button_DESTRUCTOR },
        { "DataPanelLine_SliderEditable::setEditableValuePtr",                 InstallHook_DataPanelLine_SliderEditable_setEditableValuePtr },
        { "DataPanelLine_SliderEditable::_NV_updateValuePtr",                  InstallHook_DataPanelLine_SliderEditable_NV_updateValuePtr },
        { "DataPanelLine_SliderEditable::setValue",                            InstallHook_DataPanelLine_SliderEditable_setValue },
        { "DataPanelLine_SliderEditable::_NV_refresh",                         InstallHook_DataPanelLine_SliderEditable_NV_refresh },
        { "DataPanelLine_SliderEditable::setPrecision",                        InstallHook_DataPanelLine_SliderEditable_setPrecision },
        { "DataPanelLine_SliderEditable::_CONSTRUCTOR",                        InstallHook_DataPanelLine_SliderEditable_CONSTRUCTOR },
        { "DataPanelLine_SliderEditable::_NV_createMe",                        InstallHook_DataPanelLine_SliderEditable_NV_createMe },
        { "DataPanelLine_SliderEditable::editCallback",                        InstallHook_DataPanelLine_SliderEditable_editCallback },
        { "DataPanelLine_SliderEditable::sliderCallback",                      InstallHook_DataPanelLine_SliderEditable_sliderCallback },
        { "DataPanelLine_SliderEditable::_DESTRUCTOR",                         InstallHook_DataPanelLine_SliderEditable_DESTRUCTOR },
        { "DataPanelLine_Text::_CONSTRUCTOR",                                  InstallHook_DataPanelLine_Text_CONSTRUCTOR },
        { "DataPanelLine_Text::_NV_createMe",                                  InstallHook_DataPanelLine_Text_NV_createMe },
        { "DataPanelLine_Text::_DESTRUCTOR",                                   InstallHook_DataPanelLine_Text_DESTRUCTOR },
        { "DataPanelLine_TextEditable::_CONSTRUCTOR",                          InstallHook_DataPanelLine_TextEditable_CONSTRUCTOR },
        { "DataPanelLine_TextEditable::_NV_createMe",                          InstallHook_DataPanelLine_TextEditable_NV_createMe },
        { "DataPanelLine_TextEditable::textChanged",                           InstallHook_DataPanelLine_TextEditable_textChanged },
        { "DataPanelLine_TextEditable::_DESTRUCTOR",                           InstallHook_DataPanelLine_TextEditable_DESTRUCTOR },
        { "DataPanelLine_Slider::_CONSTRUCTOR",                                InstallHook_DataPanelLine_Slider_CONSTRUCTOR },
        { "DataPanelLine_Slider::sliderValueChanged",                          InstallHook_DataPanelLine_Slider_sliderValueChanged },
        { "DataPanelLine_Slider::_NV_updateValuePtr",                          InstallHook_DataPanelLine_Slider_NV_updateValuePtr },
        { "DataPanelLine_Slider::setValue",                                    InstallHook_DataPanelLine_Slider_setValue },
        { "DataPanelLine_Slider::getValue",                                    InstallHook_DataPanelLine_Slider_getValue },
        { "DataPanelLine_Slider::_NV_refresh",                                 InstallHook_DataPanelLine_Slider_NV_refresh },
        { "DataPanelLine_Slider::_NV_createMe",                                InstallHook_DataPanelLine_Slider_NV_createMe },
        { "DataPanelLine_Slider::_DESTRUCTOR",                                 InstallHook_DataPanelLine_Slider_DESTRUCTOR },
        { "DataPanelLine_Progress::setProgress",                               InstallHook_DataPanelLine_Progress_setProgress },
        { "DataPanelLine_Progress::_CONSTRUCTOR",                              InstallHook_DataPanelLine_Progress_CONSTRUCTOR },
        { "DataPanelLine_Progress::_NV_createMe",                              InstallHook_DataPanelLine_Progress_NV_createMe },
        { "DataPanelLine_Progress::_DESTRUCTOR",                               InstallHook_DataPanelLine_Progress_DESTRUCTOR },
        { "DataPanelLine_CheckBox::_NV_updateValuePtr",                        InstallHook_DataPanelLine_CheckBox_NV_updateValuePtr },
        { "DataPanelLine_CheckBox::_NV_refresh",                               InstallHook_DataPanelLine_CheckBox_NV_refresh },
        { "DataPanelLine_CheckBox::setValue",                                  InstallHook_DataPanelLine_CheckBox_setValue },
        { "DataPanelLine_CheckBox::setValuePtr",                               InstallHook_DataPanelLine_CheckBox_setValuePtr },
        { "DataPanelLine_CheckBox::_CONSTRUCTOR",                              InstallHook_DataPanelLine_CheckBox_CONSTRUCTOR },
        { "DataPanelLine_CheckBox::notifyToggleCheck",                         InstallHook_DataPanelLine_CheckBox_notifyToggleCheck },
        { "DataPanelLine_CheckBox::_NV_createMe",                              InstallHook_DataPanelLine_CheckBox_NV_createMe },
        { "DataPanelLine_CheckBox::_DESTRUCTOR",                               InstallHook_DataPanelLine_CheckBox_DESTRUCTOR },
        { "DataPanelLine_DropBox::addAValue",                                  InstallHook_DataPanelLine_DropBox_addAValue },
        { "DataPanelLine_DropBox::getSelectedValue",                           InstallHook_DataPanelLine_DropBox_getSelectedValue },
        { "DataPanelLine_DropBox::setSelectedValue",                           InstallHook_DataPanelLine_DropBox_setSelectedValue },
        { "DataPanelLine_DropBox::getSelectedText",                            InstallHook_DataPanelLine_DropBox_getSelectedText },
        { "DataPanelLine_DropBox::clearValues",                                InstallHook_DataPanelLine_DropBox_clearValues },
        { "DataPanelLine_DropBox::_NV_createMe",                               InstallHook_DataPanelLine_DropBox_NV_createMe },
        { "DataPanelLine_DropBox::_NV_updateValuePtr",                         InstallHook_DataPanelLine_DropBox_NV_updateValuePtr },
        { "DataPanelLine_DropBox::_NV_refresh",                                InstallHook_DataPanelLine_DropBox_NV_refresh },
        { "DataPanelLine_DropBox::_CONSTRUCTOR",                               InstallHook_DataPanelLine_DropBox_CONSTRUCTOR },
        { "DataPanelLine_DropBox::selectionChange",                            InstallHook_DataPanelLine_DropBox_selectionChange },
        { "DataPanelLine_DropBox::goPressed",                                  InstallHook_DataPanelLine_DropBox_goPressed },
        { "DataPanelLine_DropBox::_DESTRUCTOR",                                InstallHook_DataPanelLine_DropBox_DESTRUCTOR },
        { "DataPanelLine_KeyConfig::_CONSTRUCTOR",                             InstallHook_DataPanelLine_KeyConfig_CONSTRUCTOR },
        { "DataPanelLine_KeyConfig::getCommand",                               InstallHook_DataPanelLine_KeyConfig_getCommand },
        { "DataPanelLine_KeyConfig::oldKey",                                   InstallHook_DataPanelLine_KeyConfig_oldKey },
        { "DataPanelLine_KeyConfig::setKey",                                   InstallHook_DataPanelLine_KeyConfig_setKey },
        { "DataPanelLine_KeyConfig::eraseKey",                                 InstallHook_DataPanelLine_KeyConfig_eraseKey },
        { "DataPanelLine_KeyConfig::_NV_refresh",                              InstallHook_DataPanelLine_KeyConfig_NV_refresh },
        { "DataPanelLine_KeyConfig::cancel",                                   InstallHook_DataPanelLine_KeyConfig_cancel },
        { "DataPanelLine_KeyConfig::_NV_createMe",                             InstallHook_DataPanelLine_KeyConfig_NV_createMe },
        { "DataPanelLine_KeyConfig::clickButton",                              InstallHook_DataPanelLine_KeyConfig_clickButton },
        { "DataPanelLine_KeyConfig::_DESTRUCTOR",                              InstallHook_DataPanelLine_KeyConfig_DESTRUCTOR },

        // ForgottenGUI.h
        { "ForgottenGUI::_CONSTRUCTOR",                                        InstallHook_ForgottenGUI_CONSTRUCTOR },
        { "ForgottenGUI::_DESTRUCTOR",                                         InstallHook_ForgottenGUI_DESTRUCTOR },
        { "ForgottenGUI::clearGUI",                                            InstallHook_ForgottenGUI_clearGUI },
        { "ForgottenGUI::shutDown",                                            InstallHook_ForgottenGUI_shutDown },
        { "ForgottenGUI::restart",                                             InstallHook_ForgottenGUI_restart },
        { "ForgottenGUI::changeFontSize",                                      InstallHook_ForgottenGUI_changeFontSize },
        { "ForgottenGUI::setupGuiScaling",                                     InstallHook_ForgottenGUI_setupGuiScaling },
        { "ForgottenGUI::init",                                                InstallHook_ForgottenGUI_init },
        { "ForgottenGUI::getTopOfScreenMessagePosition",                       InstallHook_ForgottenGUI_getTopOfScreenMessagePosition },
        { "ForgottenGUI::showLoadingMessage",                                  InstallHook_ForgottenGUI_showLoadingMessage },
        { "ForgottenGUI::isLoadingMessageVisible",                             InstallHook_ForgottenGUI_isLoadingMessageVisible },
        { "ForgottenGUI::showPauseMessage",                                    InstallHook_ForgottenGUI_showPauseMessage },
        { "ForgottenGUI::isLoading",                                           InstallHook_ForgottenGUI_isLoading },
        { "ForgottenGUI::setLoading",                                          InstallHook_ForgottenGUI_setLoading },
        { "ForgottenGUI::isPaused",                                            InstallHook_ForgottenGUI_isPaused },
        { "ForgottenGUI::inDialogue",                                          InstallHook_ForgottenGUI_inDialogue },
        { "ForgottenGUI::messageBox",                                          InstallHook_ForgottenGUI_messageBox },
        { "ForgottenGUI::hideMessageBox",                                      InstallHook_ForgottenGUI_hideMessageBox },
        { "ForgottenGUI::hasModalMessage",                                     InstallHook_ForgottenGUI_hasModalMessage },
        { "ForgottenGUI::showMainbar",                                         InstallHook_ForgottenGUI_showMainbar },
        { "ForgottenGUI::updateBountyPanelVisibility",                         InstallHook_ForgottenGUI_updateBountyPanelVisibility },
        { "ForgottenGUI::getInDialogue",                                       InstallHook_ForgottenGUI_getInDialogue },
        { "ForgottenGUI::getToolTip",                                          InstallHook_ForgottenGUI_getToolTip },
        { "ForgottenGUI::toggle",                                              InstallHook_ForgottenGUI_toggle },
        { "ForgottenGUI::showNames",                                           InstallHook_ForgottenGUI_showNames },
        { "ForgottenGUI::showPrintOutput",                                     InstallHook_ForgottenGUI_showPrintOutput },
        { "ForgottenGUI::showCharacterEditor",                                 InstallHook_ForgottenGUI_showCharacterEditor },
        { "ForgottenGUI::closeCharacterEditor",                                InstallHook_ForgottenGUI_closeCharacterEditor },
        { "ForgottenGUI::showCharacterStatsWindow",                            InstallHook_ForgottenGUI_showCharacterStatsWindow },
        { "ForgottenGUI::closeCharacterStatsWindow",                           InstallHook_ForgottenGUI_closeCharacterStatsWindow },
        { "ForgottenGUI::closeAllCharacterStatsWindows",                       InstallHook_ForgottenGUI_closeAllCharacterStatsWindows },
        { "ForgottenGUI::isStatsWindowOpen",                                   InstallHook_ForgottenGUI_isStatsWindowOpen },
        { "ForgottenGUI::toggleStatsWindow",                                   InstallHook_ForgottenGUI_toggleStatsWindow },
        { "ForgottenGUI::toggleCharacterStatsWindowPermanent",                 InstallHook_ForgottenGUI_toggleCharacterStatsWindowPermanent },
        { "ForgottenGUI::selectedObjectsChanged",                              InstallHook_ForgottenGUI_selectedObjectsChanged },
        { "ForgottenGUI::updateToOrdersPanel",                                 InstallHook_ForgottenGUI_updateToOrdersPanel },
        { "ForgottenGUI::notifyTownDeleted",                                   InstallHook_ForgottenGUI_notifyTownDeleted },
        { "ForgottenGUI::update",                                              InstallHook_ForgottenGUI_update },
        { "ForgottenGUI::showTradeWindow",                                     InstallHook_ForgottenGUI_showTradeWindow },
        { "ForgottenGUI::closeTradeWindow",                                    InstallHook_ForgottenGUI_closeTradeWindow },
        { "ForgottenGUI::showInventory",                                       InstallHook_ForgottenGUI_showInventory },
        { "ForgottenGUI::showTraderInventory",                                 InstallHook_ForgottenGUI_showTraderInventory },
        { "ForgottenGUI::showInventoryBuilding",                               InstallHook_ForgottenGUI_showInventoryBuilding },
        { "ForgottenGUI::showInventoryNPC",                                    InstallHook_ForgottenGUI_showInventoryNPC },
        { "ForgottenGUI::closeInventory",                                      InstallHook_ForgottenGUI_closeInventory },
        { "ForgottenGUI::closeInventoryBuilding",                              InstallHook_ForgottenGUI_closeInventoryBuilding },
        { "ForgottenGUI::closeAllInventories",                                 InstallHook_ForgottenGUI_closeAllInventories },
        { "ForgottenGUI::closeAllWindows",                                     InstallHook_ForgottenGUI_closeAllWindows },
        { "ForgottenGUI::getInventoryWindow",                                  InstallHook_ForgottenGUI_getInventoryWindow },
        { "ForgottenGUI::toggleInventory",                                     InstallHook_ForgottenGUI_toggleInventory },
        { "ForgottenGUI::getNumOpenInventoryWindows",                          InstallHook_ForgottenGUI_getNumOpenInventoryWindows },
        { "ForgottenGUI::getInventoryWindowWithMouse",                         InstallHook_ForgottenGUI_getInventoryWindowWithMouse },
        { "ForgottenGUI::hasInventoryWindowOpen",                              InstallHook_ForgottenGUI_hasInventoryWindowOpen },
        { "ForgottenGUI::isAnyInventoryWindowOpen",                            InstallHook_ForgottenGUI_isAnyInventoryWindowOpen },
        { "ForgottenGUI::toggleInventoryWindowPermanent",                      InstallHook_ForgottenGUI_toggleInventoryWindowPermanent },
        { "ForgottenGUI::toggleHelpWindow",                                    InstallHook_ForgottenGUI_toggleHelpWindow },
        { "ForgottenGUI::addWindowToUpdateList",                               InstallHook_ForgottenGUI_addWindowToUpdateList },
        { "ForgottenGUI::removeWindowFromUpdateList",                          InstallHook_ForgottenGUI_removeWindowFromUpdateList },
        { "ForgottenGUI::addScreenLabel",                                      InstallHook_ForgottenGUI_addScreenLabel },
        { "ForgottenGUI::addDatapanelToUpdateList",                            InstallHook_ForgottenGUI_addDatapanelToUpdateList },
        { "ForgottenGUI::removeDatapanelFromUpdateList",                       InstallHook_ForgottenGUI_removeDatapanelFromUpdateList },
        { "ForgottenGUI::destroyWidget",                                       InstallHook_ForgottenGUI_destroyWidget },
        { "ForgottenGUI::widgetHasMouse",                                      InstallHook_ForgottenGUI_widgetHasMouse },
        { "ForgottenGUI::setup",                                               InstallHook_ForgottenGUI_setup },
        { "ForgottenGUI::setMouseCursorVisible",                               InstallHook_ForgottenGUI_setMouseCursorVisible },
        { "ForgottenGUI::_showTradeWindow",                                    InstallHook_ForgottenGUI__showTradeWindow },
        { "ForgottenGUI::setInventoryPosition",                                InstallHook_ForgottenGUI_setInventoryPosition },
        { "ForgottenGUI::inventoriesSelectedObjectUpdate",                     InstallHook_ForgottenGUI_inventoriesSelectedObjectUpdate },
        { "ForgottenGUI::keepWindownOnScreen",                                 InstallHook_ForgottenGUI_keepWindownOnScreen },
        { "ForgottenGUI::getDataLineColor",                                    InstallHook_ForgottenGUI_getDataLineColor },
        { "ForgottenGUI::createPanel",                                         InstallHook_ForgottenGUI_createPanel },
        { "ForgottenGUI::createPanelAbs",                                      InstallHook_ForgottenGUI_createPanelAbs },
        { "ForgottenGUI::createImage",                                         InstallHook_ForgottenGUI_createImage },
        { "ForgottenGUI::createImageAbs",                                      InstallHook_ForgottenGUI_createImageAbs },
        { "ForgottenGUI::createRotatableImageAbs",                             InstallHook_ForgottenGUI_createRotatableImageAbs },
        { "ForgottenGUI::createTabPanel",                                      InstallHook_ForgottenGUI_createTabPanel },
        { "ForgottenGUI::createButtonAbs",                                     InstallHook_ForgottenGUI_createButtonAbs },
        { "ForgottenGUI::createButton",                                        InstallHook_ForgottenGUI_createButton },
        { "ForgottenGUI::createDropBox",                                       InstallHook_ForgottenGUI_createDropBox },
        { "ForgottenGUI::createDropBoxAbs",                                    InstallHook_ForgottenGUI_createDropBoxAbs },
        { "ForgottenGUI::createProgressBar",                                   InstallHook_ForgottenGUI_createProgressBar },
        { "ForgottenGUI::createProgressBarAbs",                                InstallHook_ForgottenGUI_createProgressBarAbs },
        { "ForgottenGUI::createFloatingLabel",                                 InstallHook_ForgottenGUI_createFloatingLabel },
        { "ForgottenGUI::createValueEdit",                                     InstallHook_ForgottenGUI_createValueEdit },
        { "ForgottenGUI::createScrollBarAbs",                                  InstallHook_ForgottenGUI_createScrollBarAbs },
        { "ForgottenGUI::createCheckbox",                                      InstallHook_ForgottenGUI_createCheckbox },
        { "ForgottenGUI::createValueEditTransparent",                          InstallHook_ForgottenGUI_createValueEditTransparent },
        { "ForgottenGUI::createListbox",                                       InstallHook_ForgottenGUI_createListbox },
        { "ForgottenGUI::createFloatingImage",                                 InstallHook_ForgottenGUI_createFloatingImage },
        { "ForgottenGUI::createFloatingImageAbs",                              InstallHook_ForgottenGUI_createFloatingImageAbs },
        { "ForgottenGUI::createFloatingProgressBar",                           InstallHook_ForgottenGUI_createFloatingProgressBar },
        { "ForgottenGUI::createScreenLabel",                                   InstallHook_ForgottenGUI_createScreenLabel },
        { "ForgottenGUI::createScreenLabelD",                                  InstallHook_ForgottenGUI_createScreenLabelD },

        // InventoryGUI.h, MainBarGUI.h, FactionsScreen.h, DialogueWindow.h
        { "InventoryIcon::_CONSTRUCTOR",                                       InstallHook_InventoryIcon_CONSTRUCTOR },
        { "InventoryIcon::setPosition",                                        InstallHook_InventoryIcon_setPosition },
        { "InventoryIcon::getSize",                                            InstallHook_InventoryIcon_getSize },
        { "InventoryIcon::update",                                             InstallHook_InventoryIcon_update },
        { "InventoryIcon::getWidget",                                          InstallHook_InventoryIcon_getWidget },
        { "InventoryIcon::createIconImage",                                    InstallHook_InventoryIcon_static_createIconImage },
        { "InventoryIcon::getItemSize",                                        InstallHook_InventoryIcon_static_getItemSize },
        { "InventoryIcon::getItemPosition",                                    InstallHook_InventoryIcon_static_getItemPosition },
        { "InventoryIcon::_DESTRUCTOR",                                        InstallHook_InventoryIcon_DESTRUCTOR },
        { "InventorySectionGUI::_CONSTRUCTOR",                                 InstallHook_InventorySectionGUI_CONSTRUCTOR },
        { "InventorySectionGUI::_DESTRUCTOR",                                  InstallHook_InventorySectionGUI_DESTRUCTOR },
        { "InventorySectionGUI::hasMouse",                                     InstallHook_InventorySectionGUI_hasMouse },
        { "InventorySectionGUI::getItemAbsolutePosition",                      InstallHook_InventorySectionGUI_getItemAbsolutePosition },
        { "InventorySectionGUI::getWidget",                                    InstallHook_InventorySectionGUI_getWidget },
        { "InventorySectionGUI::getPositionSlot",                              InstallHook_InventorySectionGUI_getPositionSlot },
        { "InventorySectionGUI::getBestPositionSlot",                          InstallHook_InventorySectionGUI_getBestPositionSlot },
        { "InventorySectionGUI::setEnabled",                                   InstallHook_InventorySectionGUI_setEnabled },
        { "InventorySectionGUI::refreshIcons",                                 InstallHook_InventorySectionGUI_refreshIcons },
        { "InventorySectionGUI::update",                                       InstallHook_InventorySectionGUI_update },
        { "InventoryGUI::TradeResult::_CONSTRUCTOR",                           InstallHook_InventoryGUI_TradeResult_CONSTRUCTOR },
        { "InventoryGUI::TradeResult::operator==",                             InstallHook_InventoryGUI_TradeResult_operator_equals },
        { "InventoryGUI::TradeResult::operator!=",                             InstallHook_InventoryGUI_TradeResult_operator_not_equals },
        { "InventoryGUI::TradeResult::showMessage",                            InstallHook_InventoryGUI_TradeResult_showMessage },
        { "InventoryGUI::TradeResult::ShowMessage",                            InstallHook_InventoryTradeResult_static_ShowMessage },
        { "InventoryGUI::InventoryTradeData::isValid",                         InstallHook_InventoryGUI_InventoryTradeData_isValid },
        { "InventoryGUI::InventoryTradeData::operator=",                       InstallHook_InventoryTradeData_operator_assign },
        { "InventoryGUI::lockedItemCheck",                                     InstallHook_InventoryGUI_static_lockedItemCheck },
        { "InventoryGUI::setTradingTown",                                      InstallHook_InventoryGUI_static_setTradingTown },
        { "InventoryGUI::getTradingTown",                                      InstallHook_InventoryGUI_static_getTradingTown },
        { "InventoryGUI::removeTradePartner",                                  InstallHook_InventoryGUI_static_removeTradePartner },
        { "InventoryGUI::clearTradePartners",                                  InstallHook_InventoryGUI_static_clearTradePartners },
        { "InventoryGUI::canDropMouseItemWithoutPaying",                       InstallHook_InventoryGUI_static_canDropMouseItemWithoutPaying },
        { "InventoryGUI::_NV_autoChangeSelectedObject",                        InstallHook_InventoryGUI__NV_autoChangeSelectedObject },
        { "InventoryGUI::_NV_update",                                          InstallHook_InventoryGUI__NV_update },
        { "InventoryGUI::_NV_show",                                            InstallHook_InventoryGUI__NV_show },
        { "InventoryGUI::_NV_setPositionReal",                                 InstallHook_InventoryGUI__NV_setPositionReal },
        { "InventoryGUI::_NV_isVisible",                                       InstallHook_InventoryGUI__NV_isVisible },
        { "InventoryGUI::_NV_refreshSection",                                  InstallHook_InventoryGUI__NV_refreshSection },
        { "InventoryGUI::refreshSection",                                      InstallHook_InventoryGUI_refreshSection },
        { "InventoryGUI::autoArrangeButton",                                   InstallHook_InventoryGUI_autoArrangeButton },
        { "InventoryGUI::openBackpackButton",                                  InstallHook_InventoryGUI_openBackpackButton },
        { "InventoryGUI::openLimbsInterface",                                  InstallHook_InventoryGUI_openLimbsInterface },
        { "InventoryGUI::showBackpack",                                        InstallHook_InventoryGUI_showBackpack },
        { "InventoryGUI::getBackpack",                                         InstallHook_InventoryGUI_getBackpack },
        { "InventoryGUI::windowButtonPressed",                                 InstallHook_InventoryGUI_windowButtonPressed },
        { "InventoryGUI::_NV_getInventory",                                    InstallHook_InventoryGUI__NV_getInventory },
        { "InventoryGUI::hasSameOwner",                                        InstallHook_InventoryGUI_hasSameOwner },
        { "InventoryGUI::_NV_getCallbackCharacter",                            InstallHook_InventoryGUI__NV_getCallbackCharacter },
        { "InventoryGUI::_NV_getCallbackObject",                               InstallHook_InventoryGUI__NV_getCallbackObject },
        { "InventoryGUI::getSelectedItem",                                     InstallHook_InventoryGUI_getSelectedItem },
        { "InventoryGUI::getWindowCoord",                                      InstallHook_InventoryGUI_getWindowCoord },
        { "InventoryGUI::stealingGUIInfoUpdate",                               InstallHook_InventoryGUI_stealingGUIInfoUpdate },
        { "InventoryGUI::getTrader1Trader2",                                   InstallHook_InventoryGUI_getTrader1Trader2 },
        { "InventoryGUI::getNPCTrader",                                        InstallHook_InventoryGUI_static_getNPCTrader },
        { "InventoryGUI::isTradingForMoney_static",                            InstallHook_InventoryGUI_static_isTradingForMoney_static },
        { "InventoryGUI::isTradingAndStealing_static",                         InstallHook_InventoryGUI_static_isTradingAndStealing_static },
        { "InventoryGUI::getTraderPriceMultiplier",                            InstallHook_InventoryGUI_static_getTraderPriceMultiplier },
        { "InventoryGUI::_DESTRUCTOR",                                         InstallHook_InventoryGUI_DESTRUCTOR },
        { "InventoryGUI::pickupItemToMouse",                                   InstallHook_InventoryGUI_pickupItemToMouse },
        { "InventoryGUI::placeItemFromMouse",                                  InstallHook_InventoryGUI_placeItemFromMouse },
        { "InventoryGUI::getMouseItem",                                        InstallHook_InventoryGUI_getMouseItem },
        { "InventoryGUI::takeCertainAmountFrom",                               InstallHook_InventoryGUI_takeCertainAmountFrom },
        { "InventoryGUI::RClickAutoTrade",                                     InstallHook_InventoryGUI_RClickAutoTrade },
        { "InventoryGUI::RClickAutoTradeAll",                                  InstallHook_InventoryGUI_RClickAutoTradeAll },
        { "InventoryGUI::isTradingForMoney",                                   InstallHook_InventoryGUI_isTradingForMoney },
        { "InventoryGUI::isStealing",                                          InstallHook_InventoryGUI_isStealing },
        { "InventoryGUI::isWithinRangeToTrade",                                InstallHook_InventoryGUI_isWithinRangeToTrade },
        { "InventoryGUI::setItemToPlayerPortrait",                             InstallHook_InventoryGUI_setItemToPlayerPortrait },
        { "InventoryGUI::playSound",                                           InstallHook_InventoryGUI_playSound },
        { "InventoryGUI::FenceCallbackData::_DESTRUCTOR",                      InstallHook_InventoryGUI_FenceCallbackData_DESTRUCTOR },
        { "InventoryGUI::fencingConfirmation",                                 InstallHook_InventoryGUI_fencingConfirmation },
        { "InventoryGUI::getPlayerTradeCharacter",                             InstallHook_InventoryGUI_getPlayerTradeCharacter },
        { "InventoryGUI::refreshAllSections",                                  InstallHook_InventoryGUI_refreshAllSections },
        { "InventoryGUI::updateDatapanel",                                     InstallHook_InventoryGUI_updateDatapanel },
        { "InventoryGUI::rightClickAutoEquipping",                             InstallHook_InventoryGUI_rightClickAutoEquipping },
        { "InventoryGUI::tryToEquip",                                          InstallHook_InventoryGUI_tryToEquip },
        { "InventoryGUI::returnItem",                                          InstallHook_InventoryGUI_returnItem },
        { "InventoryGUI::hasMouse",                                            InstallHook_InventoryGUI_hasMouse },
        { "InventoryGUI::getSectionWithMouseLocal",                            InstallHook_InventoryGUI_getSectionWithMouseLocal },
        { "InventoryGUI::getSlotWithMouse",                                    InstallHook_InventoryGUI_getSlotWithMouse },
        { "InventoryGUI::sectionMouseButtonPressed",                           InstallHook_InventoryGUI_sectionMouseButtonPressed },
        { "InventoryGUI::sectionMouseButtonReleased",                          InstallHook_InventoryGUI_sectionMouseButtonReleased },
        { "InventoryGUI::onWindowFocus",                                       InstallHook_InventoryGUI_onWindowFocus },
        { "InventoryGUI::windowMoved",                                         InstallHook_InventoryGUI_windowMoved },
        { "InventoryGUI::makeIconForItem",                                     InstallHook_InventoryGUI_static_makeIconForItem },
        { "InventoryLayout::_CONSTRUCTOR",                                     InstallHook_InventoryLayout_CONSTRUCTOR },
        { "InventoryLayout::_DESTRUCTOR",                                      InstallHook_InventoryLayout_DESTRUCTOR },
        { "InventoryLayout::getWindow",                                        InstallHook_InventoryLayout_getWindow },
        { "InventoryLayout::getWidget",                                        InstallHook_InventoryLayout_getWidget },
        { "InventoryLayout::_NV_getDatapanel",                                 InstallHook_InventoryLayout__NV_getDatapanel },
        { "InventoryLayout::setupDataPanelInfos",                              InstallHook_InventoryLayout_setupDataPanelInfos },
        { "InventoryLayout::notifyCellSizeChanged",                            InstallHook_InventoryLayout_static_notifyCellSizeChanged },
        { "InventoryLayout::createSectionGUI",                                 InstallHook_InventoryLayout_createSectionGUI },
        { "InventoryLayout::setSectionGUIDisabled",                            InstallHook_InventoryLayout_setSectionGUIDisabled },
        { "InventoryLayout::resizeSection",                                    InstallHook_InventoryLayout_resizeSection },
        { "InventoryLayout::resizeSectionWidget",                              InstallHook_InventoryLayout_resizeSectionWidget },
        { "GenericFixedInventoryLayout::_NV_setSize",                          InstallHook_GenericFixedInventoryLayout__NV_setSize },
        { "GenericFixedInventoryLayout::_DESTRUCTOR",                          InstallHook_GenericFixedInventoryLayout_DESTRUCTOR },
        { "BackpackInventoryLayout::_CONSTRUCTOR",                             InstallHook_BackpackInventoryLayout_CONSTRUCTOR },
        { "BackpackInventoryLayout::_DESTRUCTOR",                              InstallHook_BackpackInventoryLayout_DESTRUCTOR },
        { "MainTabPortraitPlatoon::addTab",                                    InstallHook_MainTabPortraitPlatoon_addTab },
        { "MainTabPortraitPlatoon::detach",                                    InstallHook_MainTabPortraitPlatoon_detach },
        { "MainTabPortraitPlatoon::setFlash",                                  InstallHook_MainTabPortraitPlatoon_setFlash },
        { "MainTabPortraitPlatoon::update",                                    InstallHook_MainTabPortraitPlatoon_update },
        { "MainTabPortraitPlatoon::_DESTRUCTOR",                               InstallHook_MainTabPortraitPlatoon_DESTRUCTOR },
        { "MainBarGUI::_CONSTRUCTOR",                                          InstallHook_MainBarGUI_CONSTRUCTOR },
        { "MainBarGUI::_DESTRUCTOR",                                           InstallHook_MainBarGUI_DESTRUCTOR },
        { "MainBarGUI::_NV_clear",                                             InstallHook_MainBarGUI__NV_clear },
        { "MainBarGUI::_NV_update",                                            InstallHook_MainBarGUI__NV_update },
        { "MainBarGUI::speedChanged",                                          InstallHook_MainBarGUI_speedChanged },
        { "MainBarGUI::_NV_updateBountyPanelVisibility",                       InstallHook_MainBarGUI__NV_updateBountyPanelVisibility },
        { "MainBarGUI::updatePotraitsPlatoon",                                 InstallHook_MainBarGUI_updatePotraitsPlatoon },
        { "MainBarGUI::updatePortraits",                                       InstallHook_MainBarGUI_updatePortraits },
        { "MainBarGUI::refreshPortraitTabs",                                   InstallHook_MainBarGUI_refreshPortraitTabs },
        { "MainBarGUI::ordersPanelClear",                                      InstallHook_MainBarGUI_ordersPanelClear },
        { "MainBarGUI::setMessagePosition",                                    InstallHook_MainBarGUI_setMessagePosition },
        { "MainBarGUI::_NV_show",                                              InstallHook_MainBarGUI__NV_show },
        { "MainBarGUI::setLevelEditMode",                                      InstallHook_MainBarGUI_setLevelEditMode },
        { "MainBarGUI::setLevelEditInteriorMode",                              InstallHook_MainBarGUI_setLevelEditInteriorMode },
        { "MainBarGUI::setExtendInfoPanelEnabled",                             InstallHook_MainBarGUI_setExtendInfoPanelEnabled },
        { "MainBarGUI::_NV_autoChangeSelectedObject",                          InstallHook_MainBarGUI__NV_autoChangeSelectedObject },
        { "MainBarGUI::pressedKey",                                            InstallHook_MainBarGUI_pressedKey },
        { "MainBarGUI::updatePortrait",                                        InstallHook_MainBarGUI_updatePortrait },
        { "MainBarGUI::platoonUpdated",                                        InstallHook_MainBarGUI_platoonUpdated },
        { "MainBarGUI::updatePortraitSize",                                    InstallHook_MainBarGUI_updatePortraitSize },
        { "MainBarGUI::closeMapWindow",                                        InstallHook_MainBarGUI_closeMapWindow },
        { "MainBarGUI::toggleMapWindow",                                       InstallHook_MainBarGUI_toggleMapWindow },
        { "MainBarGUI::toggleFactionWindow",                                   InstallHook_MainBarGUI_toggleFactionWindow },
        { "MainBarGUI::toggleTechWindow",                                      InstallHook_MainBarGUI_toggleTechWindow },
        { "MainBarGUI::toggleCraftWindow",                                     InstallHook_MainBarGUI_toggleCraftWindow },
        { "MainBarGUI::toggleSquadWindow",                                     InstallHook_MainBarGUI_toggleSquadWindow },
        { "MainBarGUI::changeFloorButtonUp",                                   InstallHook_MainBarGUI_changeFloorButtonUp },
        { "MainBarGUI::changeFloorButtonDown",                                 InstallHook_MainBarGUI_changeFloorButtonDown },
        { "MainBarGUI::toggleInventory",                                       InstallHook_MainBarGUI_toggleInventory },
        { "MainBarGUI::toggleStatsWindow",                                     InstallHook_MainBarGUI_toggleStatsWindow },
        { "MainBarGUI::toggleHelpWindow",                                      InstallHook_MainBarGUI_toggleHelpWindow },
        { "MainBarGUI::changeSpeed",                                           InstallHook_MainBarGUI_changeSpeed },
        { "MainBarGUI::buildButton",                                           InstallHook_MainBarGUI_buildButton },
        { "MainBarGUI::ordersPanelFill",                                       InstallHook_MainBarGUI_ordersPanelFill },
        { "MainBarGUI::serialise",                                             InstallHook_MainBarGUI_serialise },
        { "MainBarGUI::loadFromSerialise",                                     InstallHook_MainBarGUI_loadFromSerialise },
        { "MainBarGUI::portraitChangeSelection",                               InstallHook_MainBarGUI_portraitChangeSelection },
        { "MainBarGUI::portraitSelectItemAccept",                              InstallHook_MainBarGUI_portraitSelectItemAccept },
        { "MainBarGUI::portraitNotifyItem",                                    InstallHook_MainBarGUI_portraitNotifyItem },
        { "MainBarGUI::tabPlatoonChange",                                      InstallHook_MainBarGUI_tabPlatoonChange },
        { "MainBarGUI::extendInfoPanel",                                       InstallHook_MainBarGUI_extendInfoPanel },
        { "MainBarGUI::getPausePanel",                                         InstallHook_MainBarGUI_getPausePanel },
        { "MainBarGUI::getLoadingPanel",                                       InstallHook_MainBarGUI_getLoadingPanel },
        { "MainBarGUI::getMedicalPanel",                                       InstallHook_MainBarGUI_getMedicalPanel },
        { "MainBarGUI::_NV_getToolTip",                                        InstallHook_MainBarGUI__NV_getToolTip },
        { "MainBarGUI::getDatapanel",                                          InstallHook_MainBarGUI_getDatapanel },
        { "MainBarGUI::getBuildingInventoryPosition",                          InstallHook_MainBarGUI_getBuildingInventoryPosition },
        { "MainBarGUI::_getWidget",                                            InstallHook_MainBarGUI__getWidget },
        { "FactionsScreen::FactionRelationsLine::_CONSTRUCTOR",                InstallHook_FactionRelationsLine_CONSTRUCTOR },
        { "FactionsScreen::FactionRelationsLine::attachToWidget",              InstallHook_FactionRelationsLine_attachToWidget },
        { "FactionsScreen::FactionRelationsLine::update",                      InstallHook_FactionRelationsLine_update },
        { "FactionsScreen::FactionRelationsLine::_DESTRUCTOR",                 InstallHook_FactionRelationsLine_DESTRUCTOR },
        { "FactionsScreen::FactionRelationsLine::LessSort::operator()",        InstallHook_FactionRelationsLine_LessSort_call },
        { "FactionsScreen::_CONSTRUCTOR",                                      InstallHook_FactionsScreen_CONSTRUCTOR },
        { "FactionsScreen::_DESTRUCTOR",                                       InstallHook_FactionsScreen_DESTRUCTOR },
        { "FactionsScreen::getVisible",                                        InstallHook_FactionsScreen_getVisible },
        { "FactionsScreen::notifyEditTextChange",                              InstallHook_FactionsScreen_notifyEditTextChange },
        { "FactionsScreen::factionLineSelected",                               InstallHook_FactionsScreen_factionLineSelected },
        { "FactionsScreen::notifyMouseWheel",                                  InstallHook_FactionsScreen_notifyMouseWheel },
        { "DialogueWindow::getVisible",                                        InstallHook_DialogueWindow_getVisible },
        { "DialogueWindow::setVisible",                                        InstallHook_DialogueWindow_setVisible },
        { "DialogueWindow::_NV_show",                                          InstallHook_DialogueWindow_NV_show },
        { "DialogueWindow::hide",                                              InstallHook_DialogueWindow_hide },
        { "DialogueWindow::_NV_isVisible",                                     InstallHook_DialogueWindow_NV_isVisible },
        { "DialogueWindow::_NV_update",                                        InstallHook_DialogueWindow_NV_update },
        { "DialogueWindow::getTop",                                            InstallHook_DialogueWindow_getTop },
        { "DialogueWindow::activateResponse",                                  InstallHook_DialogueWindow_activateResponse },
        { "DialogueWindow::setNPCText",                                        InstallHook_DialogueWindow_setNPCText },
        { "DialogueWindow::setResponses",                                      InstallHook_DialogueWindow_setResponses },
        { "DialogueWindow::clearResponses",                                    InstallHook_DialogueWindow_clearResponses },
        { "DialogueWindow::changePortrait",                                    InstallHook_DialogueWindow_changePortrait },
        { "DialogueWindow::_DESTRUCTOR",                                       InstallHook_DialogueWindow_DESTRUCTOR },
        { "DialogueWindow::updatePanelsPosition",                              InstallHook_DialogueWindow_updatePanelsPosition },
        { "FactionsScreen::clear",                                             InstallHook_FactionsScreen_clear },
        { "FactionsScreen::update",                                            InstallHook_FactionsScreen_update },
        { "FactionsScreen::refresh",                                           InstallHook_FactionsScreen_refresh },
        { "FactionsScreen::updateInfo",                                        InstallHook_FactionsScreen_updateInfo },
        { "FactionsScreen::setFocus",                                          InstallHook_FactionsScreen_setFocus },
        { "FactionsScreen::loseFocus",                                         InstallHook_FactionsScreen_loseFocus },

        // OrdersPanel.h, OptionsWindow.h, MapScreen.h, ManagementScreen.h, TitleScreen.h
        { "OrderCellView::_CONSTRUCTOR",                                          InstallHook_OrderCellView_CONSTRUCTOR },
        { "OrderCellView::_DESTRUCTOR",                                           InstallHook_OrderCellView_DESTRUCTOR },
        { "OrderCellView::update",                                                InstallHook_OrderCellView_update },
        { "OrderCellView::getCellDimension",                                      InstallHook_OrderCellView_static_getCellDimension },
        { "OrderCellView::getWidget",                                             InstallHook_OrderCellView_getWidget },
        { "OrderCellView::onRemove",                                              InstallHook_OrderCellView_onRemove },
        { "OrderCellView::resize",                                                InstallHook_OrderCellView_resize },
        { "OrderData::_CONSTRUCTOR",                                              InstallHook_OrderData_CONSTRUCTOR },
        { "OrderData::set",                                                       InstallHook_OrderData_set },
        { "OrderData::updateText",                                                InstallHook_OrderData_updateText },
        { "OrderData::_DESTRUCTOR",                                               InstallHook_OrderData_DESTRUCTOR },
        { "OrderData::operator=",                                                 InstallHook_OrderData_operator_assign },
        { "OrdersItemBox::_CONSTRUCTOR",                                          InstallHook_OrdersItemBox_CONSTRUCTOR },
        { "OrdersItemBox::_DESTRUCTOR",                                           InstallHook_OrdersItemBox_DESTRUCTOR },
        { "OrdersPanel::_CONSTRUCTOR",                                            InstallHook_OrdersPanel_CONSTRUCTOR },
        { "OrdersPanel::_DESTRUCTOR",                                             InstallHook_OrdersPanel_DESTRUCTOR },
        { "OrdersPanel::update",                                                  InstallHook_OrdersPanel_update },
        { "OrdersPanel::clear",                                                   InstallHook_OrdersPanel_clear },
        { "OrdersPanel::command",                                                 InstallHook_OrdersPanel_command },
        { "OrdersPanel::refreshOrders",                                           InstallHook_OrdersPanel_refreshOrders },
        { "OrdersPanel::moveJob",                                                 InstallHook_OrdersPanel_moveJob },
        { "OrdersPanel::removeJob",                                               InstallHook_OrdersPanel_removeJob },
        { "OrdersPanel::notifyStartDropOrder",                                    InstallHook_OrdersPanel_notifyStartDropOrder },
        { "OrdersPanel::notifyRequestDropOrder",                                  InstallHook_OrdersPanel_notifyRequestDropOrder },
        { "OrdersPanel::notifyEndDropOrder",                                      InstallHook_OrdersPanel_notifyEndDropOrder },
        { "OrdersPanel::toggleStealth",                                           InstallHook_OrdersPanel_toggleStealth },
        { "OrdersPanel::toggleRanged",                                            InstallHook_OrdersPanel_toggleRanged },
        { "OrdersPanel::setSpeed",                                                InstallHook_OrdersPanel_setSpeed },
        { "OrdersPanel::setSpeedImage",                                           InstallHook_OrdersPanel_setSpeedImage },
        { "OrdersPanel::speedPrevious",                                           InstallHook_OrdersPanel_speedPrevious },
        { "OrdersPanel::speedNext",                                               InstallHook_OrdersPanel_speedNext },
        { "OptionsWindow::getSingleton",                                          InstallHook_OptionsWindow_static_getSingleton },
        { "OptionsWindow::_NV_show",                                              InstallHook_OptionsWindow__NV_show },
        { "OptionsWindow::show",                                                  InstallHook_OptionsWindow_show },
        { "OptionsWindow::hide",                                                  InstallHook_OptionsWindow_hide },
        { "OptionsWindow::toggle",                                                InstallHook_OptionsWindow_toggle },
        { "OptionsWindow::isVisible",                                             InstallHook_OptionsWindow_isVisible },
        { "OptionsWindow::waitingForKey",                                         InstallHook_OptionsWindow_waitingForKey },
        { "OptionsWindow::setKey",                                                InstallHook_OptionsWindow_setKey },
        { "OptionsWindow::_NV_update",                                            InstallHook_OptionsWindow__NV_update },
        { "OptionsWindow::_CONSTRUCTOR",                                          InstallHook_OptionsWindow_CONSTRUCTOR },
        { "OptionsWindow::_DESTRUCTOR",                                           InstallHook_OptionsWindow_DESTRUCTOR },
        { "OptionsWindow::saveLocationChanged",                                   InstallHook_OptionsWindow_saveLocationChanged },
        { "OptionsWindow::changeFontSize",                                        InstallHook_OptionsWindow_changeFontSize },
        { "OptionsWindow::changeVolume",                                          InstallHook_OptionsWindow_changeVolume },
        { "OptionsWindow::toggleNames",                                           InstallHook_OptionsWindow_toggleNames },
        { "OptionsWindow::resetTutorials",                                        InstallHook_OptionsWindow_resetTutorials },
        { "OptionsWindow::toggleTutorials",                                       InstallHook_OptionsWindow_toggleTutorials },
        { "OptionsWindow::changeDistances",                                       InstallHook_OptionsWindow_changeDistances },
        { "OptionsWindow::toggleCompositor",                                      InstallHook_OptionsWindow_toggleCompositor },
        { "OptionsWindow::resetAllKeys",                                          InstallHook_OptionsWindow_resetAllKeys },
        { "OptionsWindow::saveOptions",                                           InstallHook_OptionsWindow_saveOptions },
        { "OptionsWindow::create",                                                InstallHook_OptionsWindow_create },
        { "OptionsWindow::updateResolutions",                                     InstallHook_OptionsWindow_updateResolutions },
        { "OptionsWindow::closeButton",                                           InstallHook_OptionsWindow_closeButton },
        { "MapScreen::MapMarkerTown::_CONSTRUCTOR",                               InstallHook_MapMarkerTown_CONSTRUCTOR },
        { "MapScreen::MapMarkerTown::_DESTRUCTOR",                                InstallHook_MapMarkerTown_DESTRUCTOR },
        { "MapScreen::MapMarkerTown::update",                                     InstallHook_MapMarkerTown_update },
        { "MapScreen::MapMarkerTown::setVisible",                                 InstallHook_MapMarkerTown_setVisible },
        { "MapScreen::MapMarkerTown::getVisible",                                 InstallHook_MapMarkerTown_getVisible },
        { "MapScreen::MapMarkerCharacter::_CONSTRUCTOR",                          InstallHook_MapMarkerCharacter_CONSTRUCTOR },
        { "MapScreen::MapMarkerCharacter::_DESTRUCTOR",                           InstallHook_MapMarkerCharacter_DESTRUCTOR },
        { "MapScreen::MapMarkerCharacter::update",                                InstallHook_MapMarkerCharacter_update },
        { "MapScreen::MapMarkerCharacter::setVisible",                            InstallHook_MapMarkerCharacter_setVisible },
        { "MapScreen::MapMarkerCharacter::getVisible",                            InstallHook_MapMarkerCharacter_getVisible },
        { "MapScreen::_CONSTRUCTOR",                                              InstallHook_MapScreen_CONSTRUCTOR },
        { "MapScreen::_DESTRUCTOR",                                               InstallHook_MapScreen_DESTRUCTOR },
        { "MapScreen::clear",                                                     InstallHook_MapScreen_clear },
        { "MapScreen::getVisible",                                                InstallHook_MapScreen_getVisible },
        { "MapScreen::centerCamera",                                              InstallHook_MapScreen_centerCamera },
        { "MapScreen::clearTempMarkers",                                          InstallHook_MapScreen_clearTempMarkers },
        { "MapScreen::refresh",                                                   InstallHook_MapScreen_refresh },
        { "MapScreen::update",                                                    InstallHook_MapScreen_update },
        { "MapScreen::addSquad",                                                  InstallHook_MapScreen_addSquad },
        { "MapScreen::removeSquad",                                               InstallHook_MapScreen_removeSquad },
        { "MapScreen::hide",                                                      InstallHook_MapScreen_hide },
        { "MapScreen::setMovementMarker",                                         InstallHook_MapScreen_setMovementMarker },
        { "MapScreen::showRoads",                                                 InstallHook_MapScreen_showRoads },
        { "MapScreen::updatePlayerTownMapMarker",                                 InstallHook_MapScreen_updatePlayerTownMapMarker },
        { "MapScreen::updateZoom",                                                InstallHook_MapScreen_updateZoom },
        { "MapScreen::updateCameraMarker",                                        InstallHook_MapScreen_updateCameraMarker },
        { "MapScreen::refreshTowns",                                              InstallHook_MapScreen_refreshTowns },
        { "MapScreen::refreshSquads",                                             InstallHook_MapScreen_refreshSquads },
        { "MapScreen::updateCharacterMarker",                                     InstallHook_MapScreen_updateCharacterMarker },
        { "MapScreen::getMouseWorldPosition",                                     InstallHook_MapScreen_getMouseWorldPosition },
        { "MapScreen::worldToMapCoords",                                          InstallHook_MapScreen_worldToMapCoords },
        { "MapScreen::mapCoordsToWorld",                                          InstallHook_MapScreen_mapCoordsToWorld },
        { "MapScreen::mapMouseWheel",                                             InstallHook_MapScreen_mapMouseWheel },
        { "MapScreen::mapMousePressed",                                           InstallHook_MapScreen_mapMousePressed },
        { "MapScreen::mapMouseReleased",                                          InstallHook_MapScreen_mapMouseReleased },
        { "MapScreen::setupRoads",                                                InstallHook_MapScreen_setupRoads },
        { "MapScreen::updateRoads",                                               InstallHook_MapScreen_updateRoads },
        { "MapScreen::centerButton",                                              InstallHook_MapScreen_centerButton },
        { "MapScreen::zoomInButton",                                              InstallHook_MapScreen_zoomInButton },
        { "MapScreen::zoomOutButton",                                             InstallHook_MapScreen_zoomOutButton },
        { "MapScreen::getMarkerColor",                                            InstallHook_MapScreen_static_getMarkerColor },
        { "ManagementScreen::getSingleton",                                       InstallHook_ManagementScreen_static_getSingleton },
        { "ManagementScreen::_DESTRUCTOR",                                        InstallHook_ManagementScreen_DESTRUCTOR },
        { "ManagementScreen::update",                                             InstallHook_ManagementScreen_update },
        { "ManagementScreen::clear",                                              InstallHook_ManagementScreen_clear },
        { "ManagementScreen::getVisible",                                         InstallHook_ManagementScreen_getVisible },
        { "ManagementScreen::setVisible",                                         InstallHook_ManagementScreen_setVisible },
        { "ManagementScreen::closeEverythingButton",                              InstallHook_ManagementScreen_closeEverythingButton },
        { "ManagementScreen::tabCallback",                                        InstallHook_ManagementScreen_tabCallback },
        { "ManagementScreen::getCurrentTab",                                      InstallHook_ManagementScreen_getCurrentTab },
        { "ManagementScreen::getTab",                                             InstallHook_ManagementScreen_getTab },
        { "ManagementScreen::getWidget",                                          InstallHook_ManagementScreen_getWidget },
        { "ManagementScreen::refresh",                                            InstallHook_ManagementScreen_refresh },
        { "ManagementScreen::refreshResearchList",                                InstallHook_ManagementScreen_refreshResearchList },
        { "ManagementScreen::refreshResearchRate",                                InstallHook_ManagementScreen_refreshResearchRate },
        { "ManagementScreen::refreshDiplomacy",                                   InstallHook_ManagementScreen_refreshDiplomacy },
        { "ManagementScreen::refreshSquads",                                      InstallHook_ManagementScreen_refreshSquads },
        { "ManagementScreen::refreshMap",                                         InstallHook_ManagementScreen_refreshMap },
        { "ManagementScreen::showRoads",                                          InstallHook_ManagementScreen_showRoads },
        { "ManagementScreen::addSquadToMap",                                      InstallHook_ManagementScreen_addSquadToMap },
        { "ManagementScreen::removeSquadFromMap",                                 InstallHook_ManagementScreen_removeSquadFromMap },
        { "ManagementScreen::resetSquads",                                        InstallHook_ManagementScreen_resetSquads },
        { "ManagementScreen::refreshMessages",                                    InstallHook_ManagementScreen_refreshMessages },
        { "ManagementScreen::refreshAI",                                          InstallHook_ManagementScreen_refreshAI },
        { "ManagementScreen::setCraftingBench",                                   InstallHook_ManagementScreen_setCraftingBench },
        { "ManagementScreen::printResearch",                                      InstallHook_ManagementScreen_static_printResearch },
        { "ManagementScreen::showDebugMarker",                                    InstallHook_ManagementScreen_showDebugMarker },
        { "ManagementScreen::_CONSTRUCTOR",                                       InstallHook_ManagementScreen_CONSTRUCTOR },
        { "ManagementScreen::updateResearchListRate",                             InstallHook_ManagementScreen_updateResearchListRate },
        { "ManagementScreen::refreshResearchListDescription",                     InstallHook_ManagementScreen_refreshResearchListDescription },
        { "ManagementScreen::researchTypeSelect",                                 InstallHook_ManagementScreen_researchTypeSelect },
        { "ManagementScreen::addButtonPress",                                     InstallHook_ManagementScreen_addButtonPress },
        { "ManagementScreen::removeButtonPress",                                  InstallHook_ManagementScreen_removeButtonPress },
        { "ManagementScreen::mouseOverCallback",                                  InstallHook_ManagementScreen_mouseOverCallback },
        { "ManagementScreen::TechItemViewData::getName",                          InstallHook_TechItemViewData_getName },
        { "ManagementScreen::TechItemViewData::getValue",                         InstallHook_TechItemViewData_getValue },
        { "ManagementScreen::TechItemViewData::getProgress",                      InstallHook_TechItemViewData_getProgress },
        { "ManagementScreen::TechItemViewData::setItem",                          InstallHook_TechItemViewData_setItem },
        { "ManagementScreen::TechItemViewData::_DESTRUCTOR",                      InstallHook_TechItemViewData_DESTRUCTOR },
        { "ManagementScreen::researchQueueTooltip",                               InstallHook_ManagementScreen_researchQueueTooltip },
        { "ManagementScreen::researchRemoved",                                    InstallHook_ManagementScreen_researchRemoved },
        { "ManagementScreen::researchValidateOrder",                              InstallHook_ManagementScreen_researchValidateOrder },
        { "TitleScreen::getSingleton",                                            InstallHook_TitleScreen_static_getSingleton },
        { "TitleScreen::_CONSTRUCTOR",                                            InstallHook_TitleScreen_CONSTRUCTOR },
        { "TitleScreen::_DESTRUCTOR",                                             InstallHook_TitleScreen_DESTRUCTOR },
        { "TitleScreen::_NV_clear",                                               InstallHook_TitleScreen__NV_clear },
        { "TitleScreen::_NV_show",                                                InstallHook_TitleScreen__NV_show },
        { "TitleScreen::_NV_update",                                              InstallHook_TitleScreen__NV_update },
        { "TitleScreen::closeTheOtherBits",                                       InstallHook_TitleScreen_closeTheOtherBits },
        { "TitleScreen::importGame",                                              InstallHook_TitleScreen_importGame },
        { "TitleScreen::showOptions",                                             InstallHook_TitleScreen_showOptions },
        { "TitleScreen::credits",                                                 InstallHook_TitleScreen_credits },
        { "TitleScreen::exitGame",                                                InstallHook_TitleScreen_exitGame },
        { "TitleScreen::continueGame",                                            InstallHook_TitleScreen_continueGame },
        { "TitleScreen::hover",                                                   InstallHook_TitleScreen_hover },
        { "TitleScreen::setCreditsVisible",                                       InstallHook_TitleScreen_setCreditsVisible },
        { "OrdersPanel::blockmodeButton",                                         InstallHook_OrdersPanel_blockmodeButton },
        { "OrdersPanel::holdButtonCallback",                                      InstallHook_OrdersPanel_holdButtonCallback },
        { "OrdersPanel::passiveButtonCallback",                                   InstallHook_OrdersPanel_passiveButtonCallback },
        { "OrdersPanel::chaseButtonCallback",                                     InstallHook_OrdersPanel_chaseButtonCallback },
        { "OrdersPanel::tauntButtonCallback",                                     InstallHook_OrdersPanel_tauntButtonCallback },
        { "OrdersPanel::medicButton",                                             InstallHook_OrdersPanel_medicButton },
        { "OrdersPanel::liftButton",                                              InstallHook_OrdersPanel_liftButton },
        { "OrdersPanel::prospectingButton",                                       InstallHook_OrdersPanel_prospectingButton },
        { "ManagementScreen::addMessage",                                         InstallHook_ManagementScreen_addMessage },
        { "TitleScreen::loadGame",                                                InstallHook_TitleScreen_loadGame },

        // Inventory layouts' _NV_setupSections (Hooks_InventoryLayouts.cpp)
        { "AnimalInventoryLayout::_NV_setupSections",                            InstallHook_AnimalInventoryLayout_NV_setupSections },
        { "BackpackInventoryLayout::_NV_setupSections",                          InstallHook_BackpackInventoryLayout_NV_setupSections },
        { "BuildingContainerInventoryLayout::_NV_setupSections",                 InstallHook_BuildingContainerInventoryLayout_NV_setupSections },
        { "BuildInventoryLayout::_NV_setupSections",                             InstallHook_BuildInventoryLayout_NV_setupSections },
        { "CharacterInventoryLayout::_NV_setupSections",                         InstallHook_CharacterInventoryLayout_NV_setupSections },
        { "CraftingInventoryLayout::_NV_setupSections",                          InstallHook_CraftingInventoryLayout_NV_setupSections },
        { "FurnaceInventoryLayout::_NV_setupSections",                           InstallHook_FurnaceInventoryLayout_NV_setupSections },
        { "LimbsInventoryLayout::_NV_setupSections",                             InstallHook_LimbsInventoryLayout_NV_setupSections },
        { "ResearchBuildingInventoryLayout::_NV_setupSections",                  InstallHook_ResearchBuildingInventoryLayout_NV_setupSections },
        { "TraderInventoryLayout::_NV_setupSections",                            InstallHook_TraderInventoryLayout_NV_setupSections },

        // NewGameOptionsWindow.h
        { "NewGameOptionsWindow::_CONSTRUCTOR",                                InstallHook_NewGameOptionsWindow_CONSTRUCTOR },
        { "NewGameOptionsWindow::_DESTRUCTOR",                                 InstallHook_NewGameOptionsWindow_DESTRUCTOR },
        { "NewGameOptionsWindow::setVisible",                                  InstallHook_NewGameOptionsWindow_setVisible },
        { "NewGameOptionsWindow::getVisible",                                  InstallHook_NewGameOptionsWindow_getVisible },
        { "NewGameOptionsWindow::setPosition",                                 InstallHook_NewGameOptionsWindow_setPosition },
        { "NewGameOptionsWindow::update",                                      InstallHook_NewGameOptionsWindow_update },
        { "NewGameOptionsWindow::setOptions",                                  InstallHook_NewGameOptionsWindow_setOptions },

        // SplashScreen.h
        // _CONSTRUCTOR, skip and addLogo are commented out, with their hooks and dispatchers,
        // because KenshiLua loads after the splash screen starts and they never fire.
        // { "SplashScreen::_CONSTRUCTOR",                                        InstallHook_SplashScreen_CONSTRUCTOR },
        { "SplashScreen::_DESTRUCTOR",                                         InstallHook_SplashScreen_DESTRUCTOR },
        { "SplashScreen::update",                                              InstallHook_SplashScreen_update },
        { "SplashScreen::getState",                                            InstallHook_SplashScreen_getState },
        { "SplashScreen::getEnded",                                            InstallHook_SplashScreen_getEnded },
        // { "SplashScreen::skip",                                                InstallHook_SplashScreen_skip },
        // { "SplashScreen::addLogo",                                             InstallHook_SplashScreen_addLogo },
    };

    static const size_t g_eventHookRegistryCount = sizeof(g_eventHookRegistry) / sizeof(g_eventHookRegistry[0]);

    namespace
    {
        // Built once during DLL static initialization, before any hook can run,
        // and never changed afterwards, so worker threads may read it freely.
        class EventDispatchTable
        {
        public:
            EventDispatchTable()
            {
                m_sorted.reserve(g_eventHookRegistryCount);
                for (size_t i = 0; i < g_eventHookRegistryCount; ++i)
                {
                    m_state[i].workerDispatch = g_eventHookRegistry[i].threading == WorkerDispatch;
                    m_state[i].handlerCount = 0;
                    m_state[i].workerHandlerCount = 0;
                    m_state[i].workerSkipLogged = 0;
                    m_sorted.push_back(i);
                }
                std::sort(m_sorted.begin(), m_sorted.end(), NameLess());
            }

            EventDispatchState* find(const char* eventName)
            {
                size_t low = 0;
                size_t high = m_sorted.size();
                while (low < high)
                {
                    size_t mid = low + (high - low) / 2;
                    int order = strcmp(g_eventHookRegistry[m_sorted[mid]].eventName, eventName);
                    if (order == 0)
                        return &m_state[m_sorted[mid]];
                    if (order < 0)
                        low = mid + 1;
                    else
                        high = mid;
                }
                return NULL;
            }

        private:
            struct NameLess
            {
                bool operator()(size_t a, size_t b) const
                {
                    return strcmp(g_eventHookRegistry[a].eventName, g_eventHookRegistry[b].eventName) < 0;
                }
            };

            EventDispatchState m_state[g_eventHookRegistryCount];
            std::vector<size_t> m_sorted;
        };

        EventDispatchTable g_eventDispatchTable;
    }

    EventDispatchState* FindEventDispatchState(const char* eventName)
    {
        if (!eventName || !eventName[0])
            return NULL;
        return g_eventDispatchTable.find(eventName);
    }

    bool IsKnownEvent(const char* eventName)
    {
        if (!eventName || !eventName[0])
            return false;

        for (size_t i = 0; i < g_eventHookRegistryCount; ++i)
        {
            if (strcmp(eventName, g_eventHookRegistry[i].eventName) == 0)
            {
                return true;
            }
        }
        return false;
    }

    bool InstallHookForEvent(const std::string& rawEventName)
    {
        // Fast path: try the event name directly as a canonical hook name
        for (size_t i = 0; i < g_eventHookRegistryCount; ++i)
        {
            if (rawEventName == g_eventHookRegistry[i].eventName)
            {
                return g_eventHookRegistry[i].install();
            }
        }

        // Fallback: If not recognized canonically, resolve legacy alias
        const char* canonical = EventSystem::resolveCanonicalEventName(rawEventName.c_str());
        if (canonical && canonical[0] && rawEventName != canonical)
        {
            for (size_t i = 0; i < g_eventHookRegistryCount; ++i)
            {
                if (strcmp(canonical, g_eventHookRegistry[i].eventName) == 0)
                {
                    return g_eventHookRegistry[i].install();
                }
            }
        }
        return false;
    }

} // namespace KenshiLua
