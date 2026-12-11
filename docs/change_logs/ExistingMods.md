# What Changes for Existing Mods

This change log covers 0.4.0-alpha: what it changes for a mod written for 0.3.14-alpha or earlier, and what to do about it. The release changes three areas:

- **MyGUI**, the in-game interface library. Its bindings now follow MyGUI's own C++ functions.
- **Ogre objects**, the game's 3D scene: scene nodes, entities, the camera, materials and so on. Kenshi functions now return them as real objects with functions, instead of opaque handles.
- **Positions, rotations and colours** (`Ogre.Vector3`, `Ogre.Quaternion`, `Ogre.ColourValue` and the others). They are still plain Lua tables, but they now have Ogre's functions and operators.

Two change logs cover the details: [MyGUI Bindings: What Changed](MyGUIBindings.md) and [Ogre Bindings: What Changed](OgreBindings.md). This document summarises both.

## Summary

Old names and old ways of passing arguments keep working until KenshiLua 1.0. When a script uses one, the KenshiLua log names it along with the replacement.

Functions that kept their name but now return something different change in every mod. The log cannot warn about these, because the call looks the same as before. A mod that uses one needs an update to work with this release.

| Area | Does an existing mod keep working? | What to do |
| --- | --- | --- |
| MyGUI functions that kept their name but changed their result, such as `widget:getPosition()` | No | Update the calls ([MyGUI](#mygui)) |
| MyGUI names and argument forms that were replaced | Yes, with a warning | Use the replacement the warning names |
| Helper functions on the `MyGUI` table, such as `MyGUI.createButton` | Yes, with a warning | Replace `MyGUI.` with `ui.` after `local ui = require("mygui.ui")` ([Helper functions](MyGUIBindings.md#helper-functions)) |
| A few MyGUI calls that were bugs | No | See [Changes for every mod](MyGUIBindings.md#changes-for-every-mod) |
| Ogre objects returned by Kenshi functions | Mostly | Check the [cases that change](OgreBindings.md#ogre-objects-from-kenshi-functions) |
| Positions, rotations and colours | Mostly | Check the cases in [Positions, rotations and colours](OgreBindings.md#positions-rotations-and-colours) |
| `RootObjectFactory.chooseClothingItemFromList` | Yes, with a warning | Use `RootObjectFactory._chooseClothingItemFromList` |
| Eleven `CharStats` names that KenshiLib does not have, such as `stats:getStrength()` | Yes, with a warning | Use the replacement the warning names ([Kenshi functions](#kenshi-functions)) |
| Three `Building` calls that were bugs | No | See [Kenshi functions](#kenshi-functions) |
| `require("mygui.layout")` and `require("mygui.theme")` | Yes | Nothing |

KenshiLua 1.0 removes the old names and argument forms. A mod that has moved to the new forms needs no change at that point.

## Is my mod affected?

A mod is affected only if it does one of these:

- calls `MyGUI` functions
- uses a value that a Kenshi function returns from the 3D scene, such as `renderer:getCamera()`, `item:getEntity()`, `character:getAABB()` or `building:getRootNode()`. The [full list](OgreBindings.md#which-kenshi-functions-changed) is in the Ogre change log.
- compares positions or rotations with `==`, reads them with `[1]`, `[2]`, `[3]`, or prints them with `tostring`
- passes a plain number as the angle of `KingOfRenderThread:addTerrainBloodSplat`
- calls `RootObjectFactory.chooseClothingItemFromList`, `Building.getBuildingPartMaterial`, `Building.setBuildingPartMaterial` or `Building.getEntityMaterialName`
- calls one of the [`CharStats` functions that were renamed](#kenshi-functions), such as `stats:getStrength()` or `stats:getPerception()`

A mod that only works with characters, items, factions, dialogue and the other game objects, never touches the 3D scene or MyGUI, and calls none of the functions above, is not affected.

## MyGUI

The MyGUI bindings were written by hand and had names, results and shortcuts of their own. They now follow MyGUI's C++, so MyGUI's documentation applies to Lua. How this reaches existing mods:

- **Same name, different result.** For example, `widget:getPosition()` returned two numbers and now returns one `MyGUI.IntPoint`, so `local x, y = w:getPosition()` becomes `local p = w:getPosition()`, then `p.left` and `p.top`. This applies to every mod, and the log does not warn about it. The MyGUI change log lists each of these functions: the getters in [Positions, sizes and colours](MyGUIBindings.md#positions-sizes-and-colours), and the others under "Same name, new behaviour" in [Widgets](MyGUIBindings.md#widgets), [Lists, menus and tabs](MyGUIBindings.md#lists-menus-and-tabs) and [Managers](MyGUIBindings.md#managers).
- **Old names and argument forms.** For example, `MyGUI.createButton(...)`, `widget:destroy()`, `widget.caption`, or `w:setPosition({x = 10, y = 20})`. These still work in every mod and log a warning that names the replacement.
- **The helper functions on the `MyGUI` table.** `MyGUI.createButton`, `MyGUI.findWidget`, `MyGUI.getViewSize` and the rest have a lasting home in `require("mygui.ui")`, with the same names, arguments and results: `MyGUI.getViewSize()` and `ui.getViewSize()` still return two numbers. A script moves by loading the module and replacing `MyGUI.` with `ui.` in those calls ([Helper functions](MyGUIBindings.md#helper-functions)).
- **A few bug fixes.** For example, calling a widget function with a dot instead of a colon now raises an error, and `widget:getLayerName()` now returns the layer's name instead of `""`.

The [MyGUI change log](MyGUIBindings.md) lists every function, old form and replacement.

**New and optional:** besides those helper functions, `require("mygui.ui")` gives other Lua-style forms on top of the new bindings: widgets created from a table of options, child positions counted from 1, and `nil` instead of an error when something is not found. See [Lua Helpers](../MyGUIReference.md#lua-helpers). A mod does not need it.

## Ogre

KenshiLua now has bindings for 68 Ogre classes, which follow Ogre's C++ so Ogre's documentation applies to Lua. How this reaches existing mods:

- **Kenshi functions that returned a handle.** Before, `Building.rootNode`, `Item:getEntity()`, `Renderer:getCamera()` and 77 other members returned an opaque handle: the object's address in memory. They now return Ogre objects with Ogre's functions, in every mod. Most uses of the handle still work, such as a `nil` test or passing it back to a Kenshi function. Check the [cases that change](OgreBindings.md#ogre-objects-from-kenshi-functions): the handle in FFI calls, objects used as table keys, bounding boxes and the farm `nil` tests.
- **Old argument forms.** `KingOfRenderThread:addTerrainBloodSplat` still takes its angle as a plain number, in every mod, with a warning.
- **Positions, rotations and colours.** These change in every mod: `==` compares the numbers, `[1]` reads a component, an index outside the components raises an error, and `tostring` shows the numbers.

The [Ogre change log](OgreBindings.md) lists every member, case and old form.

## Kenshi functions

The `RootObjectFactory` and `CharStats` renames came in 0.3.14-alpha, so a mod already updated for 0.3.14-alpha has nothing to change for them. The `Building` changes are new in 0.4.0-alpha.

- **`RootObjectFactory.chooseClothingItemFromList`** is now `RootObjectFactory._chooseClothingItemFromList`, KenshiLib's name for it, which the factory itself already had. The old name still works until 1.0 and logs a warning that names the replacement.
- **Eleven `CharStats` functions** had names that KenshiLib does not have. Three were KenshiLib functions without their leading underscore, and eight were extra getters for a value KenshiLib already offers. Each replacement returns the same value as the old name. The old names still work until 1.0 and log a warning that names the replacement.

  | Old | Replacement |
  | --- | --- |
  | `stats:getStrength()` | `stats:strengthActual()` |
  | `stats:getStrengthRaw()` | `stats:strengthBase()` |
  | `stats:getDexterity()` | `stats:dexterityActual()` |
  | `stats:getDexterityRaw()` | `stats:dexterityBase()` |
  | `stats:getToughness()` | `stats:toughness()` |
  | `stats:getPerception()` | `stats.perception` |
  | `stats:getAthletics()` | `stats._athletics` |
  | `stats:getThieving()` | `stats.thieving` |
  | `stats:chooseAttacks(...)` | `stats:_chooseAttacks(...)` |
  | `CharStats.convertWeaponWeightToBluntMultiplier(weight)` | `CharStats._convertWeaponWeightToBluntMultiplier(weight)` |
  | `CharStats.convertBluntMultiplierToWeaponWeight(blunt)` | `CharStats._convertBluntMultiplierToWeaponWeight(blunt)` |
- **`Building.getBuildingPartMaterial` and `Building.setBuildingPartMaterial`** now raise an error when `pos` is missing or is not a position. Before, they passed an unset position to the game. An empty table `{}` also raises now; pass `{x = 0, y = 0, z = 0}` instead.
- **`Building.getEntityMaterialName`** now raises an error for an Ogre object that is not an `Entity` or an `InstancedEntity`, such as a light. Before, the game read any other object as an instanced entity, which could crash it.

## KenshiLua's own modules

`require("mygui.layout")` and `require("mygui.theme")` keep the same functions. They use the new MyGUI forms internally, so they work as before.

## Code editors

Mods that use KenshiLua's [LuaLS definitions](../LuaLS.md) for autocomplete and type checking get the new Ogre and MyGUI types. The definitions describe only the new forms, so the editor flags many of the calls a mod needs to update, such as `local x, y = w:getPosition()`.

A mod that runs fine may also show new warnings in the editor. The most common case is `setCaption` on a widget from `findWidget`: MyGUI declares `setCaption` on text widgets, so the editor wants to know the widget's kind:

```lua
local label = root:findWidget("Title") --[[@as MyGUI.TextBox]]
label:setCaption("Hello")
```

These warnings come from the editor only and do not affect how the mod runs.

Class tables such as `Building` and `Ogre.LogManager` now show only the functions on them, such as `Building.getEntityMaterialName`. An object no longer shows functions that exist only on its class table, such as `Ogre.LogManager.getSingleton`, because calling them through the object never worked.

## Checking a mod

1. Update the calls whose result changed under the same name. The log cannot point these out, so search the mod for them:
   - the MyGUI getters in [Positions, sizes and colours](MyGUIBindings.md#positions-sizes-and-colours), such as `getPosition`, `getSize`, `getCoord` and `getAbsoluteCoord`, and the other functions under "Same name, new behaviour" in the [MyGUI change log](MyGUIBindings.md)
   - the [Ogre cases](OgreBindings.md#ogre-objects-from-kenshi-functions): Ogre handles handed to FFI or used as table keys, and `nil` tests on `farm.material` and `batch.geometry`
   - `==`, `[1]` or `tostring` on positions and rotations
2. Run the mod with this release and open the KenshiLua log. Search for `[MyGUI]`, `[Ogre]`, `deprecated` and `lightuserdata`. Each warning names the script, the old form and its replacement.
3. Update the calls the warnings name.
4. Run the mod again and check that the log has no warnings or errors left.
