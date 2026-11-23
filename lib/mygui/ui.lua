-- ui.lua
-- Lua-style helpers over the MyGUI bindings, which follow MyGUI's C++ (see the MyGUI
-- Reference). Everything here is plain Lua on those bindings, so a script can mix it
-- freely with direct MyGUI calls.
--
-- Usage:
--   local ui = require("mygui.ui")
--   local window = ui.create(nil, {
--       type = "Window", skin = "Kenshi_WindowCX", layer = "Window",
--       coord = { 100, 100, 300, 200 }, caption = "Example",
--   })
--   ui.create(window, {
--       type = "Button", skin = "Kenshi_Button1",
--       coord = { 10, 10, 120, 26 }, caption = "Close",
--       events = { eventMouseButtonClick = function(sender) ui.destroy(window) end },
--   })
--
-- Conventions these helpers add:
--   - options tables instead of long positional argument lists
--   - nil instead of an error for "not found" and "not available yet"
--   - child positions numbered from 1, negative positions counting from the end
--   - several numbers returned where the bindings return one MyGUI value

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

---@class mygui.ui.Layout
---@field root MyGUI.Widget The first top-level widget of the layout
---@field widgets MyGUI.Widget[] Every top-level widget, for ui.unloadLayout
---@field find fun(name: string): MyGUI.Widget? Finds a widget by its name without the prefix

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

--- Destroys a widget and its children.
---@param widget MyGUI.Widget
function ui.destroy(widget)
    MyGUI.Gui.getInstance():destroyWidget(widget)
end

--- Destroys every child of a widget.
---@param widget MyGUI.Widget
function ui.clear(widget)
    while widget:getChildCount() > 0 do
        ui.destroy(widget:getChildAt(0) --[[@as MyGUI.Widget]])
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

--- Finds a widget anywhere by its full name; nil when there is none.
---@param name string
---@return MyGUI.Widget?
function ui.find(name)
    return MyGUI.Gui.getInstance():findWidgetT(name, false)
end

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

--- The screen size in pixels, or nil while MyGUI has no render manager.
---@return integer? width, integer? height
function ui.viewSize()
    local manager = MyGUI.RenderManager.getInstancePtr()
    if not manager then
        return nil, nil
    end
    local size = manager:getViewSize()
    return size.width, size.height
end

--- The input manager, or nil while MyGUI has none.
---@return MyGUI.InputManager?
function ui.input()
    return MyGUI.InputManager.getInstancePtr()
end

--- Takes keyboard focus away from every widget.
function ui.releaseKeyFocus()
    local input = ui.input()
    if input then
        input:resetKeyFocusWidget()
    end
end

--- Loads a layout file, every widget name prefixed with prefix. Returns nil when the
--- file does not load or has no widgets.
---@param file string
---@param prefix? string Added to every widget name; "" when left out
---@param parent? MyGUI.Widget
---@return mygui.ui.Layout?
function ui.loadLayout(file, prefix, parent)
    prefix = prefix or ""
    local widgets = MyGUI.LayoutManager.getInstance():loadLayout(file, prefix, parent)
    local root = widgets and widgets[1]
    if not root then
        return nil
    end
    return {
        root = root,
        widgets = widgets,
        find = function(name)
            return root:findWidget(prefix .. name)
        end,
    }
end

--- Destroys a layout loaded with ui.loadLayout.
---@param layout mygui.ui.Layout
function ui.unloadLayout(layout)
    MyGUI.LayoutManager.getInstance():unloadLayout(layout.widgets)
end

return ui
