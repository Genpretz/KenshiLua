#pragma once

// KenshiLib exports these game functions only under short placeholder names: their mangled C++
// names are longer than its assembler accepts, so the members the SDK headers declare for them do
// not link. Each placeholder is an ordinary KenshiLib stub that sits in the member's slot of the
// function table, so KenshiLib::GetRealAddress resolves it to the member's address in the game.
//
// Call or hook such a member through PlaceholderFunction<Fn>(stub). Fn is a free function type
// with the SDK's parameters and `this` first, which matches the x64 member call for every member
// used here. A non-static member that returns a class by value would need a member-function
// pointer instead, because MSVC passes its hidden result pointer after `this`.

#include <core/Functions.h>

extern "C"
{
    KLIB_EXPORT void AnimalInventoryLayout_setupSections_PLACEHOLDER();
    KLIB_EXPORT void AnimationClass_processActionAnims_PLACEHOLDER();
    KLIB_EXPORT void BackpackInventoryLayout_setupSections_PLACEHOLDER();
    KLIB_EXPORT void BuildingContainerInventoryLayout_setupSections_PLACEHOLDER();
    KLIB_EXPORT void BuildInventoryLayout_setupSections_PLACEHOLDER();
    KLIB_EXPORT void CharacterInventoryLayout_setupSections_PLACEHOLDER();
    KLIB_EXPORT void CraftingInventoryLayout_setupSections_PLACEHOLDER();
    KLIB_EXPORT void FurnaceInventoryLayout_setupSections_PLACEHOLDER();
    KLIB_EXPORT void GameData_getHandleList_PLACEHOLDER();
    KLIB_EXPORT void GameData_ObjectInstance_updateInstancedObjectAttachedDatas_PLACEHOLDER();
    KLIB_EXPORT void GameData_storeHandleList_PLACEHOLDER();
    KLIB_EXPORT void GameSaveState_getAllStates_PLACEHOLDER();
    KLIB_EXPORT void LimbsInventoryLayout_setupSections_PLACEHOLDER();
    KLIB_EXPORT void OpenSaveFileDialog_setRecentFolders_PLACEHOLDER();
    KLIB_EXPORT void ResearchBuildingInventoryLayout_setupSections_PLACEHOLDER();
    KLIB_EXPORT void TraderInventoryLayout_resize_PLACEHOLDER();
    KLIB_EXPORT void TraderInventoryLayout_setupSections_PLACEHOLDER();
}

namespace KenshiLua
{
    template <typename Fn>
    inline Fn PlaceholderFunction(void (*stub)())
    {
        return reinterpret_cast<Fn>(KenshiLib::GetRealAddress(reinterpret_cast<void*>(stub)));
    }
}
