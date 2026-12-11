# MyGUI Bindings: What Changed

This change log covers the release after 0.3.13-alpha. The current API is documented in the [MyGUI Reference](../MyGUIReference.md).

## Summary

KenshiLua's MyGUI bindings now work the way MyGUI itself works in C++, so MyGUI's own documentation applies to Lua scripts. Before, they were written by hand. Many functions had names, results or shortcuts that only KenshiLua used.

How this reaches existing scripts:

- **Same name, different result** (for example `getPosition` now returns one point instead of two numbers): every mod gets the new result. The log cannot warn about these, because the call looks the same as before. They are listed in [Positions, sizes and colours](#positions-sizes-and-colours) and under "Same name, new behaviour" in [Widgets](#widgets), [Lists, menus and tabs](#lists-menus-and-tabs) and [Managers](#managers).
- **Old names and shortcuts** (for example `MyGUI.createButton`, `widget.caption`): they still work in every mod and log a warning that names the replacement. KenshiLua 1.0 removes them.
- **The helper functions on the `MyGUI` table** (`MyGUI.createButton`, `MyGUI.findWidget`, `MyGUI.getViewSize` and the rest) have a lasting home in `require("mygui.ui")`, under the same names and with the same arguments. See [Helper functions](#helper-functions).

What to do: update the calls whose result changed, then the calls the warnings name.

About 330 MyGUI functions that had no Lua binding before are now available.

A new optional module, `require("mygui.ui")`, offers shorter Lua-style forms on top of the bindings: the helper functions that were on the `MyGUI` table, widgets created from a table of options, child positions counted from 1, `nil` instead of an error when something is not found, and positions and sizes as plain numbers. See [Lua Helpers](../MyGUIReference.md#lua-helpers).

## Helper functions

The functions that sat directly on the `MyGUI` table were KenshiLua's own shortcuts, not part of MyGUI. They are now plain Lua in `lib/mygui/ui.lua`, with the same names, arguments and results. To move a script, load the module once and replace `MyGUI.` with `ui.` in the helper calls:

```lua
local ui = require("mygui.ui")

-- Before
local window = MyGUI.createWindow("Title", "Kenshi_WindowCX", 100, 100, 300, 200)
local button = MyGUI.createButton("Close", "Kenshi_Button1", 10, 10, 120, 26, window)
local width, height = MyGUI.getViewSize()

-- Now
local window = ui.createWindow("Title", "Kenshi_WindowCX", 100, 100, 300, 200)
local button = ui.createButton("Close", "Kenshi_Button1", 10, 10, 120, 26, window)
local width, height = ui.getViewSize()
```

Only the helper functions move. `MyGUI.Gui`, `MyGUI.IntCoord`, `MyGUI.Align` and the other classes and enums stay on the `MyGUI` table.

| On the `MyGUI` table until 1.0 | In `mygui.ui` |
| --- | --- |
| `createButton`, `createWindow`, `createTextBox`, `createEditBox`, `createListBox`, `createComboBox`, `createTabControl`, `createMultiListBox`, `createScrollBar`, `createScrollView`, `createProgressBar`, `createImageBox`, `createItemBox`, `createDDContainer`, `createCanvas`, `createMenuBar`, `createPopupMenu`, and each with `Real` | The same names |
| `createWidget`, `createWidgetReal` | The same names |
| `findWidget`, `findWidgetT`, `destroyWidget`, `destroyWidgets` | The same names |
| `loadLayout`, `loadResource`, `unloadLayout` | The same names |
| `upLayerItem`, `bringToFront` | The same names |
| `getViewSize`, `getViewWidth`, `getViewHeight`, `getMousePosition` | The same names |
| `setPointer`, `clearPointer`, `showPointer`, `hidePointer`, `setPointerVisible`, `isPointerVisible` | The same names |
| `setClipboardText`, `getClipboardText` | The same names |
| `isSkinExist`, `isResourceExist`, `getDefaultSkin`, `setDefaultSkin`, `resetKeyFocus` | The same names |

The helpers in `mygui.ui` give the same results as the old ones: `ui.getViewSize()` still returns two numbers. Three calls behave differently from the `MyGUI` table's:

- `ui.createWidget(type, skin, left, top, width, height, name, parent)` creates the child. `MyGUI.createWidget` has always raised an error for these arguments.
- `ui.createWidget(type, skin, left, top, width, height, align, layer)` reads the align. `MyGUI.createWidget` read the number as the widget's name and aligned the widget to the centre.
- `ui.loadLayout` returns the same array of widgets, which also answers `layout.root` and `layout.find(name)`.

`MyGUI.resetKeyFocus`, `MyGUI.setPointerVisible`, `MyGUI.isResourceExist` and `MyGUI.loadResource` now log the same warning as the other helpers.

A script can use MyGUI's own functions instead of the helpers; the tables below give those for each old name.

## Positions, sizes and colours

Positions, sizes, rectangles and colours are now MyGUI value objects (`MyGUI.IntPoint`, `MyGUI.IntSize`, `MyGUI.IntCoord`, `MyGUI.IntRect`, their float forms, and `MyGUI.Colour`), returned as one object instead of several numbers.

| What | Before | Now | Old form |
| --- | --- | --- | --- |
| Getters such as `widget:getPosition()` | Two or four numbers: `local x, y = w:getPosition()` | One value: `local p = w:getPosition()`, then `p.left`, `p.top` | Changed in every mod |
| Setters such as `widget:setPosition(...)` | Numbers, a table, or numbers as text | A value or the numbers MyGUI takes: `w:setPosition(10, 20)` or `w:setPosition(MyGUI.IntPoint(10, 20))` | Works, with a warning |
| Colour setters | Also a table or a text colour | A `MyGUI.Colour`, as in MyGUI | Works, with a warning |
| Creating a value | `MyGUI.IntCoord.new(...)` | `MyGUI.IntCoord(0, 0, 100, 20)` | Works, with a warning |
| Field names | Short names `x`, `y`, `w`, `h` and `r`, `g`, `b`, `a` | MyGUI's names: `left`, `top`, `width`, `height` (`right`, `bottom` on rects) and `red`, `green`, `blue`, `alpha` | Works, with a warning |
| `coord.point`, `coord.size`, `rect.width`, `rect.height` | Fields | Methods: `coord:point()`, `rect:width()` | Changed in every mod |
| `a == b` on two values | True only for the same object | True when the numbers match | Changed in every mod |
| `tostring(value)` | The numbers | `MyGUI.IntPoint:<address>`; use `value:print()` for the numbers | Changed in every mod |
| `MyGUI.Colour.parse(text)` | Also took 8-digit and bare hex | MyGUI's own parser | Changed in every mod |

The getters concerned, which return one value in every mod:

- `Widget`: `getPosition`, `getSize`, `getCoord`, `getClientCoord`, `getAbsoluteCoord`, `getAbsolutePosition`, `getAbsoluteRect`
- `TextBox`: `getTextRegion`, `getTextSize`
- `Window`: `getMinSize`, `getMaxSize`
- `ScrollView`: `getCanvasSize`, `getViewOffset`, `getViewCoord`
- `Canvas`: `getTextureRealSize`, `getTextureSrcSize`
- `ImageBox`: `getImageSize`
- `RenderManager`: `getViewSize`
- `InputManager`: `getMousePosition`

## Widgets

Widgets are created, found and destroyed through MyGUI's own functions. The old shortcuts still work in every mod, with a warning. The ones on the `MyGUI` table are also in [`mygui.ui`](#helper-functions) under the same names.

| Before | Now |
| --- | --- |
| `MyGUI.createButton(...)` and the other 33 typed shortcuts | `MyGUI.Gui.getInstance():createWidgetT("Button", skin, ...)` |
| `MyGUI.createWidget(...)`, `Gui:createWidget(...)` | `Gui:createWidgetT(...)` |
| `widget:createWidget(...)` | `widget:createWidgetT(...)` |
| `MyGUI.findWidget(name)`, `Gui:findWidget(name)` | `Gui:findWidgetT(name, false)` |
| `widget:destroy()`, `MyGUI.destroyWidget(widget)` | `MyGUI.Gui.getInstance():destroyWidget(widget)` |
| `widget:bringToFront()`, `MyGUI.upLayerItem(widget)` | `widget:upLayerItem()` |
| `widget:getCaption()` / `setCaption()` on any widget | The same calls, on text widgets (`TextBox` and its kinds, such as `Button` and `EditBox`) |
| `widget:getType()` | `widget:getTypeName()` |
| `widget:getLayerName()` | `widget:getLayer():getName()` |
| `widget:getRootWidget()` | `widget:getParent()` until `widget:isRootWidget()` |
| `widget:setCoordReal(...)` | `widget:setRealCoord(...)` |
| `MyGUI.loadLayout(...)`, `MyGUI.unloadLayout(...)` | `MyGUI.LayoutManager.getInstance():loadLayout(...)` and `:unloadLayout(...)` |
| Properties such as `widget.caption`, `widget.visible`, `list.indexSelected`, `edit.readOnly` | The getter and setter: `widget:getVisible()`, `widget:setVisible(true)` |

**Same name, new behaviour.** These changed in every mod, and the log does not warn about them:

- `Gui:findWidgetT(name)` raises an error when no widget has that name. Pass `false` as the second argument to get `nil` instead.
- `widget:attachToWidget(parent)` moves the widget under the new parent. Before, it only shifted the widget's position.
- `widget:getClientWidget()` works on every widget, not only windows.
- `widget:detachFromWidget()` detaches the widget from its parent. Before, it did nothing.
- `widget:upLayerItem()` brings a widget to the front only when it is a top-level widget. Before, calling it on a child brought the child's top-level widget to the front.
- `widget:getChildAt(index)` raises an error for an index that does not exist.
- `Canvas:createTexture(width, height)` is read as MyGUI's `(mode, usage)` form. Pass `MyGUI.IntSize(width, height)` for a size.
- `EditBox:getPasswordChar()` returns the character's code as a number, not a one-letter string. `setPasswordChar(42)` reads 42 as a character code; before, it took the first digit, `"4"`.
- `tostring(widget)` gives `MyGUI.Button:<address>`.

**Events** keep KenshiLua's own form, because Lua has no equivalent of MyGUI's event members: `widget:on(eventName, handler)`, `widget:off(idOrEventName)` and `registerCallback`. Use MyGUI's event names, such as `eventMouseButtonClick`. Older names such as `OnClick` or `click` still work, with a warning.

**Widget kinds** now match MyGUI. A widget a function returns always has its real kind: a tab item is a `TabItem`, not a `TextBox`. Each kind has its parent's functions too: a `Button` has every `TextBox` function, and a `ComboBox` every `EditBox` function.

## Lists, menus and tabs

Functions that take a position in a list now reject positions that do not exist, as MyGUI does. **Same name, new behaviour:** the first three rows changed in every mod, and the log does not warn about them.

| What | Before | Now |
| --- | --- | --- |
| The `...At` functions of `ComboBox`, `ListBox`, `MultiListBox`, `TabControl` and `MenuControl` (such as `getItemNameAt(index)`) with a position past the end | Returned `nil`, `""` or `0`, or did nothing | Raise an error |
| `setIndexSelected(index)` with an index below -1 | Cleared the selection | Raises an error. Use `-1` or `clearIndexSelected()` to clear it |
| `MultiListBox:addColumn(name)` and `insertColumnAt(index, name)` without a width | The column was 100 wide | The column is 0 wide, MyGUI's default. Pass the width |
| Properties such as `list.count`, `list.itemCount`, `list.indexSelected`, `list.selectedIndex` | Worked | Work with a warning. Use `getItemCount()`, `getIndexSelected()` and `setIndexSelected(index)` |
| `TabControl:clearIndexSelected()` | Always failed, with an engine error | Still fails, now as an ordinary Lua error with a warning: a tab control always has a selected tab |

Positions start at 0, as in MyGUI.

**Item data.** MyGUI lets C++ attach any value to a list item. Lua has no way to hold that value, so `getItemDataAt` and `setItemDataAt` are not available, and `listBox:addItem(name)` is called without it. The old `MenuControl:setItemDataAt` and `MenuItem:setItemData` still accept a call, with a warning, but store nothing.

## Managers

MyGUI's managers are reached through their class: `MyGUI.InputManager.getInstance()`, then called with a colon. The helper functions that sat directly on the `MyGUI` table still work in every mod, with a warning, and are also in [`mygui.ui`](#helper-functions) under the same names.

| Before | Now |
| --- | --- |
| `MyGUI.getMousePosition()` | `MyGUI.InputManager.getInstance():getMousePosition()` |
| `MyGUI.setClipboardText(text)` | `MyGUI.ClipboardManager.getInstance():setClipboardData("Text", text)` |
| `MyGUI.getClipboardText()` | `MyGUI.ClipboardManager.getInstance():getClipboardData("Text")` |
| `MyGUI.setPointer(name)` | `MyGUI.PointerManager.getInstance():setPointer(name)` |
| `MyGUI.clearPointer()`, `PointerManager:clearPointer()` | `PointerManager:resetToDefaultPointer()` |
| `PointerManager:getVisible()` | `PointerManager:isVisible()` |
| `MyGUI.getViewSize()` | `MyGUI.RenderManager.getInstance():getViewSize()` |
| `MyGUI.getViewWidth()`, `RenderManager:getViewWidth()` | `RenderManager:getViewSize().width` (`.height` for the height) |
| `MyGUI.getDefaultSkin()`, `MyGUI.setDefaultSkin(name)` | The same functions on `MyGUI.SkinManager.getInstance()` |
| `MyGUI.isSkinExist(name)` | `MyGUI.ResourceManager.getInstance():isExist(name)` |
| `ClipboardManager:setText(text)`, `getText()` | `setClipboardData("Text", text)`, `getClipboardData("Text")` |
| `InputManager:setKeyFocusWidget(nil)` | `InputManager:resetKeyFocusWidget()` |
| `InputManager:injectMouseMove(x, y)` | `injectMouseMove(x, y, z)`: pass the wheel position too |
| `input.injectKeyPress(key)`: a dot, no colon | `input:injectKeyPress(key)` |
| `manager:getInstance()` called on a manager | `MyGUI.InputManager.getInstance()` on the class |

The same applies to the other global helpers: `findWidget`, `destroyWidget`, `loadLayout`, `hidePointer`, `showPointer` and the rest.

**Same name, new behaviour.** These changed in every mod, and the log does not warn about them:

- `MyGUI.Gui.getInstance()` and the other managers' `getInstance()` raise an error while the manager does not exist yet. Before, they returned `nil`. `getInstancePtr()` returns `nil` in that case.
- `SkinManager:isExist(name)` finds skins only. Before, it found any resource; `ResourceManager:isExist(name)` does that now.

**New:** `MyGUI.ResourceManager` is available, and `MyGUI.KeyCode` lists all 146 keys instead of 17.

## Old forms that still work

Every old name and old way of passing arguments that KenshiLua can still recognise keeps working in every mod until KenshiLua 1.0. The first use in each script logs a warning naming the replacement.

The tables above list the old names. These old ways of passing arguments are also still accepted:

- **Positions, sizes and colours as tables, text or loose numbers**, for example `w:setPosition({x = 10, y = 20})`, `w:setColour("#FF0000")` or `w:setSize("100", "20")`. This covers `setPosition`, `setSize`, `setCoord`, `setColour`, the `setReal...` setters, `setTextColour`, `setTextSelectionColour`, `setTextIntervalColour`, `Window:setMinSize`/`setMaxSize`, `ScrollView:setCanvasSize`/`setViewOffset` and `ImageBox:setImageCoord`/`setImageTile`.
- **`nil` for an optional argument**, for example `edit:insertText(text, nil)`.
- **Alignment as text**: `text:setTextAlign("Center")`. The new form is `text:setTextAlign(MyGUI.Align.Center)`.
- **`LayoutManager:loadLayout(file, prefix, parent)`** with a parent that is not a widget.
- **`destroyWidgets` and `unloadLayout`** with a single widget or a list containing other values.
- **The old forms of `ImageBox:setImageInfo` and `setImageRect`**.
- **`Canvas:createTexture()`** with no arguments, or with `(width, height, mode)`.
- **Creating a value from another value**: `point.new(1, 2)` on an existing point, `colour.parse(text)` on an existing colour.
- **Short field names** on values: `x`, `y`, `w`, `h` and `r`, `g`, `b`, `a`.

To find what a mod still uses, run it and search the KenshiLua log for `[MyGUI]`. Each warning names the script, the old form and its replacement.

## Changes for every mod

Besides the functions whose result changed under the same name, these apply to every mod:

- **Wrong widget, wrong call**: calling a widget function on a widget of the wrong kind, or with a dot where a colon belongs (`btn.setCaption("x")`), raises an error. Before, some of these quietly returned a default value. The managers are the exception: their dot calls still work with a warning.
- **`widget:getLayerName()`** returns the name of the widget's layer. Before, it always returned `""`.
- **Widget kinds**: a tab item now comes back as a `TabItem`. Before, it came back as a `TextBox` and lacked the tab functions.
- **New functions**: about 330 MyGUI functions that had no binding are now available, such as `ResourceManager`, `getInstancePtr()` and `RenderManager:isFormatSupported()`.
- **Enum helpers**: alignment, mouse buttons, key codes and similar values stay plain numbers (`MyGUI.Align.Center`). MyGUI's helper functions for them are new, taking the value first: `MyGUI.Align.isLeft(align)`, `MyGUI.Align.parse("Left Top")`.

**What comes next.** KenshiLua 1.0 removes the old names and argument forms. A mod that uses only the new forms needs no change at that point.
