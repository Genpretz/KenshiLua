#include "pch.h"
#include "Hooks_Common.h"
#include "../Util/KenshiLibPlaceholders.h"
#include <kenshi/CharacterAnimal.h>
#include <kenshi/MedicalSystem.h>
#include <kenshi/gui/InventoryTraderGUI.h>
#include <kenshi/Building/ProductionBuilding.h>
#include <kenshi/Building/CraftingBuilding.h>
#include <kenshi/Building/FurnaceBuilding.h>
#include <kenshi/Building/ResearchBuilding.h>
#include <kenshi/Building/StorageBuilding.h>

// ---------------------------------------------------------------------------
// Hooks for the inventory layouts' _NV_setupSections
//
// InventoryGUI's constructor calls its layout's setupSections, then wires the
// mouse delegates and user data of every section in the map. Each event fires
// after the layout's own body, so a handler can still add sections for the
// constructor to wire. KenshiLib exports these members only as placeholder
// stubs (see Util/KenshiLibPlaceholders.h).
// ---------------------------------------------------------------------------

typedef std::map<std::string, InventorySectionGUI*, std::less<std::string >, Ogre::STLAllocator<std::pair<std::string const, InventorySectionGUI*>, Ogre::GeneralAllocPolicy > > InventorySectionGUIMap;

static void (*AnimalInventoryLayout_NV_setupSections_orig)(AnimalInventoryLayout*, InventoryGUI*, InventorySectionGUIMap&, Inventory*) = NULL;
static void AnimalInventoryLayout_NV_setupSections_hook(AnimalInventoryLayout* thisptr, InventoryGUI* inventoryGUI, InventorySectionGUIMap& sections, Inventory* inventory)
{
    AnimalInventoryLayout_NV_setupSections_orig(thisptr, inventoryGUI, sections, inventory);
    CallAnimalInventoryLayoutSetupSectionsCallbacks(thisptr, inventoryGUI, sections, inventory);
}
DEFINE_HOOK_INSTALLER(InstallHook_AnimalInventoryLayout_NV_setupSections,
    "AnimalInventoryLayout::_NV_setupSections",
    KenshiLib::GetRealAddress((void*)&AnimalInventoryLayout_setupSections_PLACEHOLDER),
    AnimalInventoryLayout_NV_setupSections_hook, AnimalInventoryLayout_NV_setupSections_orig)

static void (*BackpackInventoryLayout_NV_setupSections_orig)(BackpackInventoryLayout*, InventoryGUI*, InventorySectionGUIMap&, Inventory*) = NULL;
static void BackpackInventoryLayout_NV_setupSections_hook(BackpackInventoryLayout* thisptr, InventoryGUI* inventoryGUI, InventorySectionGUIMap& sections, Inventory* inventory)
{
    BackpackInventoryLayout_NV_setupSections_orig(thisptr, inventoryGUI, sections, inventory);
    CallBackpackInventoryLayoutSetupSectionsCallbacks(thisptr, inventoryGUI, sections, inventory);
}
DEFINE_HOOK_INSTALLER(InstallHook_BackpackInventoryLayout_NV_setupSections,
    "BackpackInventoryLayout::_NV_setupSections",
    KenshiLib::GetRealAddress((void*)&BackpackInventoryLayout_setupSections_PLACEHOLDER),
    BackpackInventoryLayout_NV_setupSections_hook, BackpackInventoryLayout_NV_setupSections_orig)

static void (*BuildingContainerInventoryLayout_NV_setupSections_orig)(BuildingContainerInventoryLayout*, InventoryGUI*, InventorySectionGUIMap&, Inventory*) = NULL;
static void BuildingContainerInventoryLayout_NV_setupSections_hook(BuildingContainerInventoryLayout* thisptr, InventoryGUI* inventoryGUI, InventorySectionGUIMap& sections, Inventory* inventory)
{
    BuildingContainerInventoryLayout_NV_setupSections_orig(thisptr, inventoryGUI, sections, inventory);
    CallBuildingContainerInventoryLayoutSetupSectionsCallbacks(thisptr, inventoryGUI, sections, inventory);
}
DEFINE_HOOK_INSTALLER(InstallHook_BuildingContainerInventoryLayout_NV_setupSections,
    "BuildingContainerInventoryLayout::_NV_setupSections",
    KenshiLib::GetRealAddress((void*)&BuildingContainerInventoryLayout_setupSections_PLACEHOLDER),
    BuildingContainerInventoryLayout_NV_setupSections_hook, BuildingContainerInventoryLayout_NV_setupSections_orig)

static void (*BuildInventoryLayout_NV_setupSections_orig)(BuildInventoryLayout*, InventoryGUI*, InventorySectionGUIMap&, Inventory*) = NULL;
static void BuildInventoryLayout_NV_setupSections_hook(BuildInventoryLayout* thisptr, InventoryGUI* inventoryGUI, InventorySectionGUIMap& sections, Inventory* inventory)
{
    BuildInventoryLayout_NV_setupSections_orig(thisptr, inventoryGUI, sections, inventory);
    CallBuildInventoryLayoutSetupSectionsCallbacks(thisptr, inventoryGUI, sections, inventory);
}
DEFINE_HOOK_INSTALLER(InstallHook_BuildInventoryLayout_NV_setupSections,
    "BuildInventoryLayout::_NV_setupSections",
    KenshiLib::GetRealAddress((void*)&BuildInventoryLayout_setupSections_PLACEHOLDER),
    BuildInventoryLayout_NV_setupSections_hook, BuildInventoryLayout_NV_setupSections_orig)

static void (*CharacterInventoryLayout_NV_setupSections_orig)(CharacterInventoryLayout*, InventoryGUI*, InventorySectionGUIMap&, Inventory*) = NULL;
static void CharacterInventoryLayout_NV_setupSections_hook(CharacterInventoryLayout* thisptr, InventoryGUI* inventoryGUI, InventorySectionGUIMap& sections, Inventory* inventory)
{
    CharacterInventoryLayout_NV_setupSections_orig(thisptr, inventoryGUI, sections, inventory);
    CallCharacterInventoryLayoutSetupSectionsCallbacks(thisptr, inventoryGUI, sections, inventory);
}
DEFINE_HOOK_INSTALLER(InstallHook_CharacterInventoryLayout_NV_setupSections,
    "CharacterInventoryLayout::_NV_setupSections",
    KenshiLib::GetRealAddress((void*)&CharacterInventoryLayout_setupSections_PLACEHOLDER),
    CharacterInventoryLayout_NV_setupSections_hook, CharacterInventoryLayout_NV_setupSections_orig)

static void (*CraftingInventoryLayout_NV_setupSections_orig)(CraftingInventoryLayout*, InventoryGUI*, InventorySectionGUIMap&, Inventory*) = NULL;
static void CraftingInventoryLayout_NV_setupSections_hook(CraftingInventoryLayout* thisptr, InventoryGUI* inventoryGUI, InventorySectionGUIMap& sections, Inventory* inventory)
{
    CraftingInventoryLayout_NV_setupSections_orig(thisptr, inventoryGUI, sections, inventory);
    CallCraftingInventoryLayoutSetupSectionsCallbacks(thisptr, inventoryGUI, sections, inventory);
}
DEFINE_HOOK_INSTALLER(InstallHook_CraftingInventoryLayout_NV_setupSections,
    "CraftingInventoryLayout::_NV_setupSections",
    KenshiLib::GetRealAddress((void*)&CraftingInventoryLayout_setupSections_PLACEHOLDER),
    CraftingInventoryLayout_NV_setupSections_hook, CraftingInventoryLayout_NV_setupSections_orig)

static void (*FurnaceInventoryLayout_NV_setupSections_orig)(FurnaceInventoryLayout*, InventoryGUI*, InventorySectionGUIMap&, Inventory*) = NULL;
static void FurnaceInventoryLayout_NV_setupSections_hook(FurnaceInventoryLayout* thisptr, InventoryGUI* inventoryGUI, InventorySectionGUIMap& sections, Inventory* inventory)
{
    FurnaceInventoryLayout_NV_setupSections_orig(thisptr, inventoryGUI, sections, inventory);
    CallFurnaceInventoryLayoutSetupSectionsCallbacks(thisptr, inventoryGUI, sections, inventory);
}
DEFINE_HOOK_INSTALLER(InstallHook_FurnaceInventoryLayout_NV_setupSections,
    "FurnaceInventoryLayout::_NV_setupSections",
    KenshiLib::GetRealAddress((void*)&FurnaceInventoryLayout_setupSections_PLACEHOLDER),
    FurnaceInventoryLayout_NV_setupSections_hook, FurnaceInventoryLayout_NV_setupSections_orig)

static void (*LimbsInventoryLayout_NV_setupSections_orig)(LimbsInventoryLayout*, InventoryGUI*, InventorySectionGUIMap&, Inventory*) = NULL;
static void LimbsInventoryLayout_NV_setupSections_hook(LimbsInventoryLayout* thisptr, InventoryGUI* inventoryGUI, InventorySectionGUIMap& sections, Inventory* inventory)
{
    LimbsInventoryLayout_NV_setupSections_orig(thisptr, inventoryGUI, sections, inventory);
    CallLimbsInventoryLayoutSetupSectionsCallbacks(thisptr, inventoryGUI, sections, inventory);
}
DEFINE_HOOK_INSTALLER(InstallHook_LimbsInventoryLayout_NV_setupSections,
    "LimbsInventoryLayout::_NV_setupSections",
    KenshiLib::GetRealAddress((void*)&LimbsInventoryLayout_setupSections_PLACEHOLDER),
    LimbsInventoryLayout_NV_setupSections_hook, LimbsInventoryLayout_NV_setupSections_orig)

static void (*ResearchBuildingInventoryLayout_NV_setupSections_orig)(ResearchBuildingInventoryLayout*, InventoryGUI*, InventorySectionGUIMap&, Inventory*) = NULL;
static void ResearchBuildingInventoryLayout_NV_setupSections_hook(ResearchBuildingInventoryLayout* thisptr, InventoryGUI* inventoryGUI, InventorySectionGUIMap& sections, Inventory* inventory)
{
    ResearchBuildingInventoryLayout_NV_setupSections_orig(thisptr, inventoryGUI, sections, inventory);
    CallResearchBuildingInventoryLayoutSetupSectionsCallbacks(thisptr, inventoryGUI, sections, inventory);
}
DEFINE_HOOK_INSTALLER(InstallHook_ResearchBuildingInventoryLayout_NV_setupSections,
    "ResearchBuildingInventoryLayout::_NV_setupSections",
    KenshiLib::GetRealAddress((void*)&ResearchBuildingInventoryLayout_setupSections_PLACEHOLDER),
    ResearchBuildingInventoryLayout_NV_setupSections_hook, ResearchBuildingInventoryLayout_NV_setupSections_orig)

static void (*TraderInventoryLayout_NV_setupSections_orig)(TraderInventoryLayout*, InventoryGUI*, InventorySectionGUIMap&, Inventory*) = NULL;
static void TraderInventoryLayout_NV_setupSections_hook(TraderInventoryLayout* thisptr, InventoryGUI* inventoryGUI, InventorySectionGUIMap& sections, Inventory* inventory)
{
    TraderInventoryLayout_NV_setupSections_orig(thisptr, inventoryGUI, sections, inventory);
    CallTraderInventoryLayoutSetupSectionsCallbacks(thisptr, inventoryGUI, sections, inventory);
}
DEFINE_HOOK_INSTALLER(InstallHook_TraderInventoryLayout_NV_setupSections,
    "TraderInventoryLayout::_NV_setupSections",
    KenshiLib::GetRealAddress((void*)&TraderInventoryLayout_setupSections_PLACEHOLDER),
    TraderInventoryLayout_NV_setupSections_hook, TraderInventoryLayout_NV_setupSections_orig)
