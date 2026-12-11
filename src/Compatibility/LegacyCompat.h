#pragma once

struct lua_State;

namespace KenshiLua
{
    namespace LegacyCompat
    {
        // Resolves a legacy event name (e.g. "onCharacterDeath", "chooseAttack", "onActivePlatoonConstructed")
        // to its canonical C++ scoped symbol ("Character::declareDead", "CharStats::chooseAttack", "ActivePlatoon::_CONSTRUCTOR").
        // If the event is already canonical or unrecognized, returns rawEventName unchanged.
        // Logs an advisory deprecation warning when a legacy name is resolved.
        const char* ResolveEventName(const char* rawEventName, const char* source = "");

        // Resolves a legacy/alias MyGUI widget event name (e.g. "OnClick", "click", "MouseButtonClick")
        // to its canonical C++ member delegate ("eventMouseButtonClick").
        // If the event is already canonical or unrecognized, returns rawEventName unchanged.
        // Logs an advisory deprecation warning when a legacy name is resolved.
        const char* ResolveWidgetEventName(const char* rawEventName, const char* source = "");

        // Installs enum compatibility for legacy aliases and table paths. Legacy lookups
        // resolve to their canonical value and emit a one-time advisory warning naming
        // the replacement syntax.
        void InstallEnumCompatibility(lua_State* L);

        // Installs MyGUI backward compatibility:
        // - Global MyGUI convenience helpers (resetKeyFocus, setPointerVisible, isResourceExist, loadResource, createWidget adapter)
        // - Widget relative sizing/positioning methods (setPositionReal, setCoordReal, getImageSize, setImageInfo, setImageRect)
        // - Monolithic widget property fallbacks on KenshiLua.MyGUI.Widget (setFontName, setEditReadOnly, setMinSize, setImageTexture, etc.)
        void InstallMyGUICompatibility(lua_State* L);

        // Lets the manager methods the hand-written bindings took without a receiver (input.injectKeyPress(key))
        // be called that way again, with a warning.
        void InstallMyGUIReceiverAliases(lua_State* L);

        // Installs the deprecated KenshiLua.on / KenshiLua.off, which forward to Events.on /
        // Events.off and emit a one-time advisory warning per script naming the replacement.
        void InstallEventCompatibility(lua_State* L);

        // Installs old Kenshi binding names that differ from the SDK: the class table's
        // chooseClothingItemFromList, now RootObjectFactory._chooseClothingItemFromList, and eleven
        // CharStats names such as getStrength (now strengthActual), getPerception (now the field
        // perception) and convertWeaponWeightToBluntMultiplier (now _convertWeaponWeightToBluntMultiplier).
        // Each forwards to the SDK-named binding with a one-time advisory warning per script and
        // stays until KenshiLua 1.0.
        void InstallKenshiAliases(lua_State* L);

        // Initializes all compatibility subsystems on a newly created Lua state.
        void Initialize(lua_State* L);

        // Clears per-script deprecation warning deduplication tables on script reload.
        void ResetWarnings(lua_State* L);
    }
}
