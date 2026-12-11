-- ui.lua
-- Lua-style helpers over the MyGUI bindings, which follow MyGUI's C++ (see the MyGUI
-- Reference). Everything here is plain Lua on those bindings, so a script can mix it
-- freely with direct MyGUI calls.
--
-- Usage:
--   local ui = require("mygui.ui")
--   local window = ui.createWindow("Example", "Kenshi_WindowCX", 100, 100, 300, 200)
--   local button = ui.createButton("Close", "Kenshi_Button1", 10, 10, 120, 26, window)
--   button:on("eventMouseButtonClick", function(sender) ui.destroyWidget(window) end)
--
-- The same with a table of options:
--   local window = ui.create(nil, {
--       type = "Window", skin = "Kenshi_WindowCX", layer = "Window",
--       coord = { 100, 100, 300, 200 }, caption = "Example",
--   })
--
-- Conventions these helpers add:
--   - short calls with defaults in place of MyGUI's full argument lists
--   - nil or an empty result instead of an error for "not found" and "not available yet"
--   - child positions numbered from 1, negative positions counting from the end
--   - several numbers returned where the bindings return one MyGUI value

---@class mygui.ui
---@field createButton fun(...): MyGUI.Button?
---@field createButtonReal fun(...): MyGUI.Button?
---@field createWindow fun(...): MyGUI.Window?
---@field createWindowReal fun(...): MyGUI.Window?
---@field createTextBox fun(...): MyGUI.TextBox?
---@field createTextBoxReal fun(...): MyGUI.TextBox?
---@field createEditBox fun(...): MyGUI.EditBox?
---@field createEditBoxReal fun(...): MyGUI.EditBox?
---@field createListBox fun(...): MyGUI.ListBox?
---@field createListBoxReal fun(...): MyGUI.ListBox?
---@field createComboBox fun(...): MyGUI.ComboBox?
---@field createComboBoxReal fun(...): MyGUI.ComboBox?
---@field createTabControl fun(...): MyGUI.TabControl?
---@field createTabControlReal fun(...): MyGUI.TabControl?
---@field createMultiListBox fun(...): MyGUI.MultiListBox?
---@field createMultiListBoxReal fun(...): MyGUI.MultiListBox?
---@field createScrollBar fun(...): MyGUI.ScrollBar?
---@field createScrollBarReal fun(...): MyGUI.ScrollBar?
---@field createScrollView fun(...): MyGUI.ScrollView?
---@field createScrollViewReal fun(...): MyGUI.ScrollView?
---@field createProgressBar fun(...): MyGUI.ProgressBar?
---@field createProgressBarReal fun(...): MyGUI.ProgressBar?
---@field createImageBox fun(...): MyGUI.ImageBox?
---@field createImageBoxReal fun(...): MyGUI.ImageBox?
---@field createItemBox fun(...): MyGUI.ItemBox?
---@field createItemBoxReal fun(...): MyGUI.ItemBox?
---@field createDDContainer fun(...): MyGUI.DDContainer?
---@field createDDContainerReal fun(...): MyGUI.DDContainer?
---@field createCanvas fun(...): MyGUI.Canvas?
---@field createCanvasReal fun(...): MyGUI.Canvas?
---@field createMenuBar fun(...): MyGUI.MenuBar?
---@field createMenuBarReal fun(...): MyGUI.MenuBar?
---@field createPopupMenu fun(...): MyGUI.PopupMenu?
---@field createPopupMenuReal fun(...): MyGUI.PopupMenu?
local ui = {}

---@class mygui.ui.WidgetSpec
---@field type string Widget class name, such as "Button" or "TextBox"
---@field skin string
---@field coord? integer[] { left, top, width, height } in pixels; { 0, 0, 0, 0 } when left out
---@field real? number[] { left, top, width, height } as fractions of the parent or the screen
---@field align? integer A MyGUI.Align value; MyGUI.Align.Default when left out
---@field layer? string The layer of a root widget, such as "Window"; needed when parent is nil
---@field name? string
---@field caption? string For widgets with a caption, such as TextBox, Button and Window
---@field properties? table<string, string> Passed to setProperty, as the Property entries of a layout file
---@field events? table<string, fun(sender: MyGUI.Widget, ...)> Attached with widget:on, keyed by event name

--- The top-level widgets of a loaded layout, as an array.
---@class mygui.ui.Layout
---@field [integer] MyGUI.Widget
---@field root MyGUI.Widget? The first top-level widget; nil when the layout has none
---@field find fun(name: string): MyGUI.Widget? Finds a widget by its name without the prefix

local WIDGET = "KenshiLua.MyGUI.Widget"
local INT_COORD = "KenshiLua.MyGUI.IntCoord"

-- True when value is a bound object of the class with this metatable name, or of a class
-- derived from it. A class metatable has a metatable whose __index is its parent's.
local function isA(value, metatableName)
    if type(value) ~= "userdata" then
        return false
    end
    local mt = getmetatable(value)
    for _ = 1, 16 do
        if type(mt) ~= "table" then
            return false
        end
        if rawget(mt, "__name") == metatableName then
            return true
        end
        local link = getmetatable(mt)
        mt = type(link) == "table" and rawget(link, "__index") or nil
    end
    return false
end

local function asWidget(value)
    if isA(value, WIDGET) then
        return value
    end
    return nil
end

local function isStringOrNumber(value)
    local kind = type(value)
    return kind == "string" or kind == "number"
end

local function wholePart(number)
    if number < 0 then
        return math.ceil(number)
    end
    return math.floor(number)
end

local function argumentError(helper, position, expected, value)
    error(("%s: argument %d: %s expected, got %s"):format(helper, position, expected, type(value)), 0)
end

local function checkString(helper, position, value)
    if not isStringOrNumber(value) then
        argumentError(helper, position, "string", value)
    end
    return tostring(value)
end

local function optNumber(helper, position, value, default)
    if value == nil then
        return default
    end
    local number = tonumber(value)
    if not number then
        argumentError(helper, position, "number", value)
    end
    return number
end

local function optInteger(helper, position, value, default)
    return wholePart(optNumber(helper, position, value, default))
end

local function coordField(value)
    local number = tonumber(value)
    return number and wholePart(number) or 0
end

-- Reads the arguments the create helpers take after the widget type (and after the caption,
-- for the helpers that take one):
--   [skin,] left, top, width, height     or     [skin,] coord
-- followed by one of
--   align [, parent]     align [, layer]     align, layer, name
--   parent [, name]      name [, parent]     name [, layer]
-- coord is a MyGUI.IntCoord or a table with left, top, width and height. The layer is
-- "Window" and the align MyGUI.Align.Default when left out.
local function readCreateArguments(helper, args, count, start, defaultSkin, real)
    local p = { align = MyGUI.Align.Default, layer = "Window", name = "" }

    local first = args[start]
    local coordStart = start + 1
    if type(first) == "number" then
        p.skin, coordStart = defaultSkin, start
    elseif first == nil then
        p.skin = defaultSkin
    elseif type(first) == "string" then
        p.skin = first
    else
        argumentError(helper, start, "string", first)
    end

    local trail = coordStart + 4
    local coord = args[coordStart]
    if isA(coord, INT_COORD) or type(coord) == "table" then
        if type(coord) == "table" then
            p.left, p.top = coordField(coord.left), coordField(coord.top)
            p.width, p.height = coordField(coord.width), coordField(coord.height)
        else
            p.left, p.top, p.width, p.height = coord.left, coord.top, coord.width, coord.height
        end
        p.realLeft, p.realTop, p.realWidth, p.realHeight = p.left, p.top, p.width, p.height
        p.real = real
        trail = coordStart + 1
    else
        p.left = optInteger(helper, coordStart, args[coordStart], 0)
        p.top = optInteger(helper, coordStart + 1, args[coordStart + 1], 0)
        p.width = optInteger(helper, coordStart + 2, args[coordStart + 2], 100)
        p.height = optInteger(helper, coordStart + 3, args[coordStart + 3], 30)
        p.realLeft = optNumber(helper, coordStart, args[coordStart], 0)
        p.realTop = optNumber(helper, coordStart + 1, args[coordStart + 1], 0)
        p.realWidth = optNumber(helper, coordStart + 2, args[coordStart + 2], 0.1)
        p.realHeight = optNumber(helper, coordStart + 3, args[coordStart + 3], 0.05)
        -- Four numbers that all fit in 0..1 are fractions, whichever helper was called.
        p.real = real or (p.realLeft <= 1 and p.realTop <= 1 and p.realWidth <= 1 and p.realHeight <= 1
            and (p.realWidth > 0 or p.realHeight > 0))
    end

    local value, following = args[trail], args[trail + 1]
    if type(value) == "number" then
        p.align = wholePart(value)
        if count >= trail + 2 then
            if isStringOrNumber(following) then
                p.layer = tostring(following)
            end
            if isStringOrNumber(args[trail + 2]) then
                p.name = tostring(args[trail + 2])
            end
        elseif type(following) == "userdata" then
            p.parent = asWidget(following)
        elseif isStringOrNumber(following) then
            p.layer = tostring(following)
        end
    elseif type(value) == "userdata" then
        p.parent = asWidget(value)
        if isStringOrNumber(following) then
            p.name = tostring(following)
        end
    elseif type(value) == "string" then
        p.name = value
        if type(following) == "userdata" then
            p.parent = asWidget(following)
        elseif isStringOrNumber(following) then
            p.layer = tostring(following)
        end
    end
    return p
end

local function createFromArguments(widgetType, p, real)
    local gui = MyGUI.Gui.getInstancePtr()
    if not gui then
        error("MyGUI is not initialized", 0)
    end
    if p.parent then
        if real then
            return p.parent:createWidgetRealT(widgetType, p.skin, p.realLeft, p.realTop, p.realWidth, p.realHeight,
                p.align, p.name)
        end
        return p.parent:createWidgetT(widgetType, p.skin, p.left, p.top, p.width, p.height, p.align, p.name)
    end
    if real then
        return gui:createWidgetRealT(widgetType, p.skin, p.realLeft, p.realTop, p.realWidth, p.realHeight,
            p.align, p.layer, p.name)
    end
    return gui:createWidgetT(widgetType, p.skin, p.left, p.top, p.width, p.height, p.align, p.layer, p.name)
end

local function createByType(helper, real, ...)
    local args, count = { ... }, select("#", ...)
    local widgetType = checkString(helper, 1, args[1])
    return createFromArguments(widgetType, readCreateArguments(helper, args, count, 2, "Default", real), real)
end

--- Creates a widget of any type, in pixels, with the arguments the typed helpers take after
--- the type (see the MyGUI Reference). Returns nil when MyGUI does not create the widget.
---@param widgetType string
---@return MyGUI.Widget?
function ui.createWidget(widgetType, ...)
    local helper = "ui.createWidget"
    local skin, left, top, width, height, name, layer = ...
    -- (type, skin, left, top, width, height, name, layer) has always given a root widget
    -- aligned to the centre; scripts written for the older helper rely on it.
    if type(name) == "string" and type(layer) == "string" and select(8, ...) == nil then
        if layer == "" then
            layer = "Window"
        end
        return createByType(helper, false, widgetType, skin, left, top, width, height, MyGUI.Align.Center, layer, name)
    end
    return createByType(helper, false, widgetType, ...)
end

--- Creates a widget of any type, its coordinates fractions of the parent or the screen.
--- Takes the arguments the typed helpers take after the type.
---@param widgetType string
---@return MyGUI.Widget?
function ui.createWidgetReal(widgetType, ...)
    return createByType("ui.createWidgetReal", true, widgetType, ...)
end

-- The typed helpers, ui.createButton, ui.createButtonReal and the rest:
--     ui.createButton([caption,] [skin,] left, top, width, height [, parent])
-- with every trailing form readCreateArguments lists. The caption is read when the first two
-- arguments are both strings. The Real forms take fractions of the parent or the screen.
local function typedHelper(widgetType, defaultSkin, takesCaption, real)
    local helper = "ui.create" .. widgetType .. (real and "Real" or "")
    return function(...)
        local args, count = { ... }, select("#", ...)
        local start, caption = 1, nil
        if takesCaption and type(args[1]) == "string" and type(args[2]) == "string" then
            caption, start = args[1], 2
        end
        local p = readCreateArguments(helper, args, count, start, defaultSkin, real)
        local widget = createFromArguments(widgetType, p, p.real)
        if widget and caption then
            widget:setProperty("Caption", caption)
        end
        return widget
    end
end

local TYPED_HELPERS = {
    { "Button", "Button", true },
    { "Window", "WindowCS", true },
    { "TextBox", "TextBox", true },
    { "EditBox", "EditBox", true },
    { "ListBox", "ListBox" },
    { "ComboBox", "ComboBox" },
    { "TabControl", "TabControl" },
    { "MultiListBox", "MultiListBox" },
    { "ScrollBar", "ScrollBarH" },
    { "ScrollView", "ScrollView" },
    { "ProgressBar", "ProgressBar" },
    { "ImageBox", "ImageBox" },
    { "ItemBox", "ItemBox" },
    { "DDContainer", "DDContainer" },
    { "Canvas", "Canvas" },
    { "MenuBar", "MenuBar" },
    { "PopupMenu", "PopupMenu" },
}
for _, entry in ipairs(TYPED_HELPERS) do
    local widgetType, defaultSkin, takesCaption = entry[1], entry[2], entry[3] == true
    ui["create" .. widgetType] = typedHelper(widgetType, defaultSkin, takesCaption, false)
    ui["create" .. widgetType .. "Real"] = typedHelper(widgetType, defaultSkin, takesCaption, true)
end

--- Creates a widget from a table of options: a child of parent, or a root widget on
--- spec.layer when parent is nil. Raises an error when MyGUI does not create it.
---@param parent MyGUI.Widget?
---@param spec mygui.ui.WidgetSpec
---@return MyGUI.Widget
function ui.create(parent, spec)
    local align = spec.align or MyGUI.Align.Default
    local name = spec.name or ""
    local r = spec.real
    local c = spec.coord or { 0, 0, 0, 0 }
    local widget
    if parent then
        if r then
            widget = parent:createWidgetRealT(spec.type, spec.skin, r[1], r[2], r[3], r[4], align, name)
        else
            widget = parent:createWidgetT(spec.type, spec.skin, c[1], c[2], c[3], c[4], align, name)
        end
    else
        local layer = assert(spec.layer, "ui.create: a root widget needs spec.layer")
        local gui = MyGUI.Gui.getInstance()
        if r then
            widget = gui:createWidgetRealT(spec.type, spec.skin, r[1], r[2], r[3], r[4], align, layer, name)
        else
            widget = gui:createWidgetT(spec.type, spec.skin, c[1], c[2], c[3], c[4], align, layer, name)
        end
    end
    assert(widget, "ui.create: MyGUI could not create a " .. spec.type)
    if spec.properties then
        for key, value in pairs(spec.properties) do
            widget:setProperty(key, value)
        end
    end
    if spec.caption then
        local text = widget --[[@as MyGUI.TextBox]]
        text:setCaption(spec.caption)
    end
    if spec.events then
        for event, handler in pairs(spec.events) do
            widget:on(event, handler)
        end
    end
    return widget
end

--- Finds a widget anywhere by its full name; nil when there is none.
---@param name string
---@return MyGUI.Widget?
function ui.findWidget(name)
    local gui = MyGUI.Gui.getInstancePtr()
    if not gui then
        return nil
    end
    return gui:findWidgetT(name, false)
end

ui.findWidgetT = ui.findWidget

--- Destroys a widget and its children. Does nothing for nil, for a value that is not a
--- widget and for a widget MyGUI no longer has.
---@param widget MyGUI.Widget?
function ui.destroyWidget(widget)
    local gui = MyGUI.Gui.getInstancePtr()
    if gui and asWidget(widget) then
        pcall(gui.destroyWidget, gui, widget)
    end
end

--- Destroys every widget in an array, skipping the entries that are not widgets.
---@param widgets MyGUI.Widget[]
function ui.destroyWidgets(widgets)
    if type(widgets) ~= "table" then
        return
    end
    for i = 1, #widgets do
        ui.destroyWidget(widgets[i])
    end
end

--- Destroys every child of a widget.
---@param widget MyGUI.Widget
function ui.clear(widget)
    local gui = MyGUI.Gui.getInstance()
    while widget:getChildCount() > 0 do
        gui:destroyWidget(widget:getChildAt(0) --[[@as MyGUI.Widget]])
    end
end

--- The child at a position from 1, or counted from the end when negative (-1 is the
--- last child); nil when there is no such child.
---@param widget MyGUI.Widget
---@param position integer
---@return MyGUI.Widget?
function ui.child(widget, position)
    local count = widget:getChildCount()
    if position < 0 then
        position = count + 1 + position
    end
    if position < 1 or position > count then
        return nil
    end
    return widget:getChildAt(position - 1)
end

--- Iterates over a widget's children, numbered from 1:
---     for i, child in ui.children(widget) do ... end
--- Use ui.clear rather than destroying children inside the loop.
---@param widget MyGUI.Widget
---@return fun(): integer?, MyGUI.Widget?
function ui.children(widget)
    local count, i = widget:getChildCount(), 0
    return function()
        i = i + 1
        if i <= count then
            return i, widget:getChildAt(i - 1)
        end
    end
end

--- Brings a widget to the front of its layer; for a child widget, the top-level widget it
--- belongs to.
---@param widget MyGUI.Widget
function ui.upLayerItem(widget)
    local layers = MyGUI.LayerManager.getInstancePtr()
    if layers then
        layers:upLayerItem(widget)
    end
end

ui.bringToFront = ui.upLayerItem

--- A widget's position in its parent, in pixels.
---@param widget MyGUI.Widget
---@return integer left, integer top
function ui.position(widget)
    local p = widget:getPosition()
    return p.left, p.top
end

--- A widget's size in pixels.
---@param widget MyGUI.Widget
---@return integer width, integer height
function ui.size(widget)
    local s = widget:getSize()
    return s.width, s.height
end

--- A widget's position in its parent and its size, in pixels.
---@param widget MyGUI.Widget
---@return integer left, integer top, integer width, integer height
function ui.coord(widget)
    local c = widget:getCoord()
    return c.left, c.top, c.width, c.height
end

--- A widget's coordinate as fractions of its parent's size, the values setRealCoord takes.
---@param widget MyGUI.Widget
---@return number left, number top, number width, number height
function ui.realCoord(widget)
    local coord, parentSize = widget:getCoord(), widget:getParentSize()
    if parentSize.width <= 0 or parentSize.height <= 0 then
        return 0, 0, 0, 0
    end
    return coord.left / parentSize.width, coord.top / parentSize.height,
        coord.width / parentSize.width, coord.height / parentSize.height
end

--- The screen size in pixels; 0, 0 while MyGUI has no render manager.
---@return integer width, integer height
function ui.getViewSize()
    local manager = MyGUI.RenderManager.getInstancePtr()
    if not manager then
        return 0, 0
    end
    local size = manager:getViewSize()
    return size.width, size.height
end

---@return integer
function ui.getViewWidth()
    return (ui.getViewSize())
end

---@return integer
function ui.getViewHeight()
    return (select(2, ui.getViewSize()))
end

--- The input manager, or nil while MyGUI has none.
---@return MyGUI.InputManager?
function ui.input()
    return MyGUI.InputManager.getInstancePtr()
end

--- The mouse position in pixels; 0, 0 while MyGUI has no input manager.
---@return integer left, integer top
function ui.getMousePosition()
    local input = ui.input()
    if not input then
        return 0, 0
    end
    local position = input:getMousePosition()
    return position.left, position.top
end

--- Takes keyboard focus away from the widget that has it.
function ui.resetKeyFocus()
    local input = ui.input()
    if input and input:getKeyFocusWidget() then
        input:resetKeyFocusWidget()
    end
end

---@param name string A pointer name from the game's pointer resources
function ui.setPointer(name)
    name = checkString("ui.setPointer", 1, name)
    local pointer = MyGUI.PointerManager.getInstancePtr()
    if pointer then
        pointer:setPointer(name)
    end
end

--- Sets the default pointer again.
function ui.clearPointer()
    local pointer = MyGUI.PointerManager.getInstancePtr()
    if pointer then
        pointer:resetToDefaultPointer()
    end
end

--- Shows or hides the mouse pointer; shows it when visible is not a boolean.
---@param visible? boolean
function ui.setPointerVisible(visible)
    local pointer = MyGUI.PointerManager.getInstancePtr()
    if pointer then
        pointer:setVisible(type(visible) ~= "boolean" or visible)
    end
end

function ui.showPointer()
    ui.setPointerVisible(true)
end

function ui.hidePointer()
    ui.setPointerVisible(false)
end

---@return boolean
function ui.isPointerVisible()
    local pointer = MyGUI.PointerManager.getInstancePtr()
    return pointer ~= nil and pointer:isVisible()
end

---@param text string
function ui.setClipboardText(text)
    text = checkString("ui.setClipboardText", 1, text)
    local clipboard = MyGUI.ClipboardManager.getInstancePtr()
    if clipboard then
        clipboard:setClipboardData("Text", text)
    end
end

--- The clipboard's text; "" while MyGUI has no clipboard manager.
---@return string
function ui.getClipboardText()
    local clipboard = MyGUI.ClipboardManager.getInstancePtr()
    if not clipboard then
        return ""
    end
    return clipboard:getClipboardData("Text")
end

--- True when a skin or a layout template has this name.
---@param name string
---@return boolean
function ui.isSkinExist(name)
    name = checkString("ui.isSkinExist", 1, name)
    local skins = MyGUI.SkinManager.getInstancePtr()
    if skins and skins:isExist(name) then
        return true
    end
    local resources = MyGUI.ResourceManager.getInstancePtr()
    return resources ~= nil and resources:isExist(name)
end

--- True when a skin has this name; false for no name.
---@param name? string
---@return boolean
function ui.isResourceExist(name)
    local skins = MyGUI.SkinManager.getInstancePtr()
    if not skins or name == nil or name == "" then
        return false
    end
    return skins:isExist(checkString("ui.isResourceExist", 1, name))
end

--- The skin MyGUI gives a widget whose skin does not exist; "" while MyGUI has no skin manager.
---@return string
function ui.getDefaultSkin()
    local skins = MyGUI.SkinManager.getInstancePtr()
    if not skins then
        return ""
    end
    return skins:getDefaultSkin()
end

---@param name string
function ui.setDefaultSkin(name)
    name = checkString("ui.setDefaultSkin", 1, name)
    local skins = MyGUI.SkinManager.getInstancePtr()
    if skins then
        skins:setDefaultSkin(name)
    end
end

--- Loads a layout file, every widget name prefixed with prefix, and returns its top-level
--- widgets as an array; an empty one when the file does not load or has no widgets. The
--- array also answers layout.root, its first widget, and layout.find(name), which looks a
--- widget up by its name without the prefix.
---@param file string
---@param prefix? string Added to every widget name; "" when left out
---@param parent? MyGUI.Widget
---@return mygui.ui.Layout
function ui.loadLayout(file, prefix, parent)
    file = checkString("ui.loadLayout", 1, file)
    prefix = prefix == nil and "" or checkString("ui.loadLayout", 2, prefix)
    local manager = MyGUI.LayoutManager.getInstancePtr()
    if not manager then
        error("LayoutManager is not initialized", 0)
    end
    local widgets
    if asWidget(parent) then
        widgets = manager:loadLayout(file, prefix, parent)
    else
        widgets = manager:loadLayout(file, prefix)
    end
    local extras = {
        root = widgets[1],
        find = function(name)
            for i = 1, #widgets do
                local found = widgets[i]:findWidget(prefix .. name)
                if found then
                    return found
                end
            end
            return nil
        end,
    }
    return setmetatable(widgets, { __index = extras })
end

--- ui.loadLayout, returning nil when file is not a string or MyGUI has no layout manager.
---@param file string
---@param prefix? string
---@param parent? MyGUI.Widget
---@return mygui.ui.Layout?
function ui.loadResource(file, prefix, parent)
    if not isStringOrNumber(file) or not MyGUI.LayoutManager.getInstancePtr() then
        return nil
    end
    return ui.loadLayout(file, prefix, parent)
end

--- Destroys the widgets of a layout loaded with ui.loadLayout, or any array of widgets.
---@param widgets MyGUI.Widget[]
function ui.unloadLayout(widgets)
    local manager = MyGUI.LayoutManager.getInstancePtr()
    if type(widgets) ~= "table" or not manager then
        return
    end
    local kept = {}
    for i = 1, #widgets do
        if asWidget(widgets[i]) then
            kept[#kept + 1] = widgets[i]
        end
    end
    manager:unloadLayout(kept)
end

return ui
