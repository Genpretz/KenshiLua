#include "pch.h"
#include "Hooks_Common.h"

// ---------------------------------------------------------------------------
// Hooks for Item.h
// ---------------------------------------------------------------------------

static void (*Item_notifyTheftFrom_orig)(Item*, RootObject*) = NULL;
static void Item_notifyTheftFrom_hook(Item* thisptr, RootObject* obj)
{
    Item_notifyTheftFrom_orig(thisptr, obj);
    CallItemStolenCallbacks(thisptr, obj);
}
DEFINE_HOOK_INSTALLER(InstallHook_Item_NotifyTheftFrom,
    "Item::_NV_notifyTheftFrom",
    KenshiLib::GetRealAddress(static_cast<void (Item::*)(RootObject*)>(&Item::_NV_notifyTheftFrom)),
    Item_notifyTheftFrom_hook, Item_notifyTheftFrom_orig)

static Item* (*Item_CONSTRUCTOR_orig)(Item*, GameData*, GameData*, GameData*, hand) = NULL;
static Item* Item_CONSTRUCTOR_hook(Item* thisptr, GameData* baseData, GameData* companyData, GameData* _materialData, hand _handle)
{
    Item* res = Item_CONSTRUCTOR_orig(thisptr, baseData, companyData, _materialData, _handle);
    Item* overrideRes = CallItemConstructedCallbacks(thisptr, baseData, companyData, _materialData, _handle, res);
    return overrideRes ? overrideRes : res;
}
DEFINE_HOOK_INSTALLER(InstallHook_Item_CONSTRUCTOR,
    "Item::_CONSTRUCTOR",
    KenshiLib::GetRealAddress(&Item::_CONSTRUCTOR),
    Item_CONSTRUCTOR_hook, Item_CONSTRUCTOR_orig)

// The overrides in Gear, LockedArmour, RobotLimbItem, ContainerItem, SeveredLimbItem and MapItem
// all call the Item versions, so these two hooks fire for every item type.
static GameData* (*Item_NV__serialise_orig)(Item*, GameDataContainer*, itemType) = NULL;
static GameData* Item_NV__serialise_hook(Item* thisptr, GameDataContainer* container, itemType type)
{
    GameData* res = Item_NV__serialise_orig(thisptr, container, type);
    CallItemSerialiseCallbacks(thisptr, container, static_cast<int>(type), res);
    return res;
}
DEFINE_HOOK_INSTALLER(InstallHook_Item_NV__serialise,
    "Item::_NV__serialise",
    KenshiLib::GetRealAddress(&Item::_NV__serialise),
    Item_NV__serialise_hook, Item_NV__serialise_orig)

static void (*Item_NV__loadFromSerialise_orig)(Item*, GameDataContainer*, GameData*) = NULL;
static void Item_NV__loadFromSerialise_hook(Item* thisptr, GameDataContainer* container, GameData* state)
{
    Item_NV__loadFromSerialise_orig(thisptr, container, state);
    CallItemLoadFromSerialiseCallbacks(thisptr, container, state);
}
DEFINE_HOOK_INSTALLER(InstallHook_Item_NV__loadFromSerialise,
    "Item::_NV__loadFromSerialise",
    KenshiLib::GetRealAddress(&Item::_NV__loadFromSerialise),
    Item_NV__loadFromSerialise_hook, Item_NV__loadFromSerialise_orig)
