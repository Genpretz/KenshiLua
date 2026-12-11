local runner = require("kltest.runner")
local ui = require("mygui.ui")

-- Cases for lib/mygui/ui.lua. The helpers that came from the MyGUI table are compared with the
-- deprecated originals, which stay until KenshiLua 1.0: the same arguments must give the same
-- widget. Every widget a case creates is destroyed in the same case.
local BUTTON_SKIN = "Kenshi_Button1"
local LAYOUT = "Kenshi_ItemDropLabel.layout"
local TEXT_TYPES = { Button = true, TextBox = true, EditBox = true, Window = true }

local TYPED = {
    "Button", "Window", "TextBox", "EditBox", "ListBox", "ComboBox", "TabControl", "MultiListBox", "ScrollBar",
    "ScrollView", "ProgressBar", "ImageBox", "ItemBox", "DDContainer", "Canvas", "MenuBar", "PopupMenu",
}

-- Skins Kenshi ships, for the typed helpers the cases create a widget with.
local TYPED_SKINS = {
    Button = BUTTON_SKIN,
    Window = "Kenshi_WindowCX",
    TextBox = "Kenshi_TextboxPaintedText",
    EditBox = "Kenshi_EditBox",
    ImageBox = "ImageBox",
    DDContainer = "PanelEmpty",
}

local function describe(widget)
    if widget == nil then
        return "nil"
    end
    local typeName = widget:getTypeName()
    local coord, parent, layer = widget:getCoord(), widget:getParent(), widget:getLayer()
    return table.concat({
        typeName,
        widget:getName(),
        coord.left, coord.top, coord.width, coord.height,
        widget:getAlign(),
        parent and parent:getName() or "<root>",
        layer and layer:getName() or "<no layer>",
        TEXT_TYPES[typeName] and widget:getCaption() or "",
    }, "|")
end

-- Calls the deprecated MyGUI helper and the ui helper of the same name through `call` and
-- checks that both made the same widget.
local function assert_same_widget(t, name, label, call)
    ---@diagnostic disable-next-line: undefined-field -- deprecated names are left out of the definitions
    local old = call(MyGUI[name])
    local new = call(ui[name])
    local oldText, newText = describe(old), describe(new)
    ui.destroyWidget(old)
    ui.destroyWidget(new)
    t.assert_not_nil(old, name .. " with " .. label .. ": the deprecated helper made a widget")
    t.assert_equal(newText, oldText, name .. " with " .. label)
end

local function with_parent(t, body)
    local gui = MyGUI.Gui.getInstance()
    local parent = assert(gui:createWidgetT("Window", "Kenshi_WindowCX", 0, 0, 400, 300, MyGUI.Align.Default, "Window",
        "kltest_ui_parent"))
    local ok, err = pcall(body, parent)
    gui:destroyWidget(parent)
    t.assert_true(ok, tostring(err))
end

-- A layer other than "Window", the default the helpers give a root widget.
local function other_layer()
    local layers = MyGUI.LayerManager.getInstance()
    for i = 0, layers:getLayerCount() - 1 do
        local name = layers:getLayer(i):getName()
        if name ~= "Window" then
            return name
        end
    end
    return "Window"
end

runner.register_menu_suite("lib/mygui/ui", function(ctx)
    ctx.test("ui.createButton: every argument form gives the widget MyGUI.createButton gave", function(t)
        local layer = other_layer()
        with_parent(t, function(parent)
            local forms = {
                { "a caption, a skin and four numbers", function(f) return f("Caption", BUTTON_SKIN, 10, 20, 120, 26) end },
                { "a skin and four numbers", function(f) return f(BUTTON_SKIN, 10, 20, 120, 26) end },
                { "four numbers", function(f) return f(10, 20, 120, 26) end },
                { "an IntCoord", function(f) return f(BUTTON_SKIN, MyGUI.IntCoord(1, 2, 30, 40)) end },
                { "a table", function(f) return f(BUTTON_SKIN, { left = 1, top = 2, width = 30, height = 40 }) end },
                { "a parent", function(f) return f(BUTTON_SKIN, 10, 20, 120, 26, parent) end },
                { "a parent and a name", function(f) return f(BUTTON_SKIN, 10, 20, 120, 26, parent, "kltest_ui_named") end },
                { "a name and a parent", function(f) return f(BUTTON_SKIN, 10, 20, 120, 26, "kltest_ui_named", parent) end },
                { "a name and a layer", function(f) return f(BUTTON_SKIN, 10, 20, 120, 26, "kltest_ui_named", layer) end },
                { "an align and a parent", function(f) return f(BUTTON_SKIN, 10, 20, 120, 26, MyGUI.Align.Stretch, parent) end },
                { "an align and a layer", function(f) return f(BUTTON_SKIN, 10, 20, 120, 26, MyGUI.Align.Stretch, layer) end },
                { "an align, a layer and a name", function(f)
                    return f(BUTTON_SKIN, 10, 20, 120, 26, MyGUI.Align.Stretch, layer, "kltest_ui_named")
                end },
                { "four numbers up to 1", function(f) return f(BUTTON_SKIN, 0.1, 0.2, 0.3, 0.4) end },
                { "a skin only", function(f) return f(BUTTON_SKIN) end },
                { "a caption and a parent", function(f) return f("Caption", BUTTON_SKIN, 10, 20, 120, 26, parent) end },
            }
            for _, form in ipairs(forms) do
                assert_same_widget(t, "createButton", form[1], form[2])
            end
        end)
    end)

    ctx.test("ui.createButtonReal: fractions of the screen or the parent", function(t)
        with_parent(t, function(parent)
            assert_same_widget(t, "createButtonReal", "four fractions", function(f)
                return f(BUTTON_SKIN, 0.1, 0.2, 0.3, 0.4)
            end)
            assert_same_widget(t, "createButtonReal", "a parent", function(f)
                return f(BUTTON_SKIN, 0.1, 0.2, 0.3, 0.4, parent)
            end)
            assert_same_widget(t, "createButtonReal", "a caption", function(f)
                return f("Caption", BUTTON_SKIN, 0, 0, 1, 1)
            end)
        end)
    end)

    ctx.test("ui.createWidget: every argument form gives the widget MyGUI.createWidget gave", function(t)
        local layer = other_layer()
        with_parent(t, function(parent)
            local forms = {
                { "a type, a skin and four numbers", function(f) return f("Button", BUTTON_SKIN, 1, 2, 30, 40) end },
                { "a name and a layer", function(f) return f("Button", BUTTON_SKIN, 1, 2, 30, 40, "kltest_ui_named", layer) end },
                { "an align, a layer and a name", function(f)
                    return f("Button", BUTTON_SKIN, 1, 2, 30, 40, MyGUI.Align.Stretch, layer, "kltest_ui_named")
                end },
                { "a parent", function(f) return f("Button", BUTTON_SKIN, 1, 2, 30, 40, parent) end },
                { "four numbers up to 1, which stay pixels", function(f) return f("Button", BUTTON_SKIN, 0.5, 0.5, 0.5, 0.5) end },
            }
            for _, form in ipairs(forms) do
                assert_same_widget(t, "createWidget", form[1], form[2])
            end
            assert_same_widget(t, "createWidgetReal", "four fractions", function(f)
                return f("Button", BUTTON_SKIN, 0.1, 0.2, 0.3, 0.4)
            end)
            assert_same_widget(t, "createWidgetReal", "a parent", function(f)
                return f("Button", BUTTON_SKIN, 0.1, 0.2, 0.3, 0.4, parent)
            end)

            -- MyGUI.createWidget raises for a name followed by a parent, so there is no older
            -- result to match: ui.createWidget reads the two as the typed helpers do.
            local child = assert(ui.createWidget("Button", BUTTON_SKIN, 1, 2, 30, 40, "kltest_ui_named", parent))
            t.assert_equal(child:getName(), "kltest_ui_named", "a name and a parent: the name")
            t.assert_equal(child:getAlign(), MyGUI.Align.Default, "a name and a parent: the default align")
            t.assert_not_nil(parent:findWidget("kltest_ui_named"), "a name and a parent: a child of the parent")
            -- A number in the name's place is an align, which MyGUI.createWidget read as a name.
            local aligned = assert(ui.createWidget("Button", BUTTON_SKIN, 1, 2, 30, 40, MyGUI.Align.Stretch, layer))
            local align, alignedLayer = aligned:getAlign(), assert(aligned:getLayer()):getName()
            ui.destroyWidget(aligned)
            t.assert_equal(align, MyGUI.Align.Stretch, "an align and a layer: the align")
            t.assert_equal(alignedLayer, layer, "an align and a layer: the layer")
        end)
    end)

    ctx.test("ui.createWindow: every typed helper exists and makes its widget type", function(t)
        for _, widgetType in ipairs(TYPED) do
            t.assert_equal(type(ui["create" .. widgetType]), "function", "ui.create" .. widgetType)
            t.assert_equal(type(ui["create" .. widgetType .. "Real"]), "function", "ui.create" .. widgetType .. "Real")
            local skin = TYPED_SKINS[widgetType]
            if skin then
                assert_same_widget(t, "create" .. widgetType, "a skin and four numbers", function(f)
                    return f(skin, 0, 0, 64, 64)
                end)
                local widget = ui["create" .. widgetType](skin, 0, 0, 64, 64)
                local typeName = widget and widget:getTypeName()
                ui.destroyWidget(widget)
                t.assert_equal(typeName, widgetType, "ui.create" .. widgetType .. " makes a " .. widgetType)
            end
        end
    end)

    ctx.test("ui.create: a table of options, with the child and geometry helpers", function(t)
        local clicked = {}
        local window = ui.create(nil, {
            type = "Window", skin = "Kenshi_WindowCX", layer = "Window",
            coord = { 10, 20, 300, 200 }, name = "kltest_ui_options", caption = "Options",
        })
        local ok, err = pcall(function()
            local first = ui.create(window, {
                type = "Button", skin = BUTTON_SKIN, coord = { 5, 6, 70, 20 }, caption = "First",
                events = { eventMouseButtonClick = function(sender) clicked[#clicked + 1] = sender end },
            })
            local second = ui.create(window, { type = "Button", skin = BUTTON_SKIN, real = { 0.5, 0.5, 0.25, 0.25 } })
            t.assert_equal((window --[[@as MyGUI.Window]]):getCaption(), "Options", "spec.caption")
            t.assert_equal(first:getTypeName(), "Button", "spec.type")
            t.assert_equal(second:getTypeName(), "Button", "spec.real")

            local left, top = ui.position(first)
            local width, height = ui.size(first)
            t.assert_equal(table.concat({ left, top, width, height }, ","), "5,6,70,20", "ui.position and ui.size")
            t.assert_equal(table.concat({ ui.coord(first) }, ","), "5,6,70,20", "ui.coord")
            local parent = assert(first:getParent())
            local parentSize = parent:getSize()
            local realLeft, realTop, realWidth, realHeight = ui.realCoord(first)
            t.assert_near(realLeft, 5 / parentSize.width, 1e-6, "ui.realCoord left")
            t.assert_near(realTop, 6 / parentSize.height, 1e-6, "ui.realCoord top")
            t.assert_near(realWidth, 70 / parentSize.width, 1e-6, "ui.realCoord width")
            t.assert_near(realHeight, 20 / parentSize.height, 1e-6, "ui.realCoord height")

            local count = parent:getChildCount()
            t.assert_true(count >= 2, "both buttons are children of the window's client")
            t.assert_equal(tostring(ui.child(parent, -1)), tostring(parent:getChildAt(count - 1)), "ui.child(-1) is the last child")
            t.assert_equal(tostring(ui.child(parent, 1)), tostring(parent:getChildAt(0)), "ui.child(1) is the first child")
            t.assert_nil(ui.child(parent, count + 1), "ui.child past the end")
            t.assert_nil(ui.child(parent, 0), "ui.child(0)")
            local seen = 0
            for i, child in ui.children(parent) do
                seen = seen + 1
                t.assert_equal(tostring(child), tostring(parent:getChildAt(i - 1)), "ui.children position " .. i)
            end
            t.assert_equal(seen, count, "ui.children visits every child")
            ui.clear(parent)
            t.assert_equal(parent:getChildCount(), 0, "ui.clear destroyed the children")
        end)
        ui.destroyWidget(window)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("ui.findWidget: finds by name, nil for a missing widget", function(t)
        local widget = assert(ui.createWidget("Widget", "PanelEmpty", 0, 0, 16, 16, "kltest_ui_find", "Window"))
        local found, foundT = ui.findWidget("kltest_ui_find"), ui.findWidgetT("kltest_ui_find")
        local missing = ui.findWidget("kltest_ui_missing")
        ui.destroyWidget(widget)
        t.assert_equal(tostring(found), tostring(widget), "ui.findWidget")
        t.assert_equal(tostring(foundT), tostring(widget), "ui.findWidgetT")
        t.assert_nil(missing, "nil for a missing widget")
        t.assert_nil(ui.findWidget("kltest_ui_find"), "ui.destroyWidget destroyed it")
    end)

    ctx.test("ui.destroyWidget: ignores nil and values that are not widgets", function(t)
        ---@diagnostic disable: param-type-mismatch, assign-type-mismatch -- the helpers ignore values that are not widgets
        ui.destroyWidget(nil)
        ui.destroyWidget("not a widget")
        ui.destroyWidget(MyGUI.IntPoint(1, 2))
        ui.destroyWidgets("not a table")
        local first = assert(ui.createWidget("Widget", "PanelEmpty", 0, 0, 16, 16, "kltest_ui_destroy_1", "Window"))
        local second = assert(ui.createWidget("Widget", "PanelEmpty", 0, 0, 16, 16, "kltest_ui_destroy_2", "Window"))
        ui.destroyWidgets({ first, "not a widget", second })
        ---@diagnostic enable: param-type-mismatch, assign-type-mismatch
        t.assert_nil(ui.findWidget("kltest_ui_destroy_1"), "the first widget of the array")
        t.assert_nil(ui.findWidget("kltest_ui_destroy_2"), "the widget after an entry that is not one")
    end)

    ctx.test("ui.upLayerItem: accepts a root widget and a child", function(t)
        with_parent(t, function(parent)
            local child = assert(ui.createButton(BUTTON_SKIN, 0, 0, 40, 20, parent))
            ui.upLayerItem(parent)
            ui.upLayerItem(child)
            ui.bringToFront(child)
            t.assert_equal(ui.bringToFront, ui.upLayerItem, "ui.bringToFront is ui.upLayerItem")
        end)
    end)

    ctx.test("ui.getViewSize: the screen size as two numbers", function(t)
        ---@diagnostic disable: undefined-field -- deprecated names are left out of the definitions
        local size = MyGUI.RenderManager.getInstance():getViewSize()
        local width, height = ui.getViewSize()
        t.assert_equal(width, size.width, "width")
        t.assert_equal(height, size.height, "height")
        t.assert_equal(ui.getViewWidth(), size.width, "ui.getViewWidth")
        t.assert_equal(ui.getViewHeight(), size.height, "ui.getViewHeight")
        local oldWidth, oldHeight = MyGUI.getViewSize()
        t.assert_equal(width .. "x" .. height, oldWidth .. "x" .. oldHeight, "as MyGUI.getViewSize gave")
        ---@diagnostic enable: undefined-field
    end)

    ctx.test("ui.getMousePosition: the mouse position as two numbers", function(t)
        local position = MyGUI.InputManager.getInstance():getMousePosition()
        local left, top = ui.getMousePosition()
        t.assert_equal(left .. "," .. top, position.left .. "," .. position.top, "left, top")
        t.assert_equal(tostring(ui.input()), tostring(MyGUI.InputManager.getInstance()), "ui.input")
        ui.resetKeyFocus()
        t.assert_nil(MyGUI.InputManager.getInstance():getKeyFocusWidget(), "ui.resetKeyFocus")
    end)

    ctx.test("ui.setClipboardText: round trip through the clipboard", function(t)
        local before = ui.getClipboardText()
        ui.setClipboardText("kltest mygui.ui")
        local read = ui.getClipboardText()
        local direct = MyGUI.ClipboardManager.getInstance():getClipboardData("Text")
        ui.setClipboardText(before)
        t.assert_equal(read, "kltest mygui.ui", "ui.getClipboardText")
        t.assert_equal(direct, "kltest mygui.ui", "the clipboard manager holds the text")
    end)

    ctx.test("ui.isPointerVisible: the pointer helpers follow the pointer manager", function(t)
        local pointers = MyGUI.PointerManager.getInstance()
        local visible = pointers:isVisible()
        t.assert_equal(ui.isPointerVisible(), visible, "ui.isPointerVisible")
        ui.setPointerVisible(visible)
        if visible then ui.showPointer() else ui.hidePointer() end
        t.assert_equal(pointers:isVisible(), visible, "showing or hiding as it was changes nothing")
        ui.setPointer(pointers:getDefaultPointer())
        ui.clearPointer()
    end)

    ctx.test("ui.isSkinExist: skins and layout templates by name", function(t)
        local skins = MyGUI.SkinManager.getInstance()
        local default = skins:getDefaultSkin()
        t.assert_true(ui.isSkinExist(BUTTON_SKIN), "a layout template Kenshi ships")
        t.assert_true(not ui.isSkinExist("kltest_no_such_skin"), "a missing skin")
        t.assert_equal(ui.isResourceExist(BUTTON_SKIN), skins:isExist(BUTTON_SKIN), "ui.isResourceExist looks at skins only")
        t.assert_equal(ui.isResourceExist(default), skins:isExist(default), "ui.isResourceExist for the default skin")
        t.assert_true(not ui.isResourceExist(""), "ui.isResourceExist with an empty name")
        t.assert_true(not ui.isResourceExist(), "ui.isResourceExist with no name")
        t.assert_equal(ui.getDefaultSkin(), default, "ui.getDefaultSkin")
        ui.setDefaultSkin(default)
        t.assert_equal(skins:getDefaultSkin(), default, "ui.setDefaultSkin")
    end)

    ctx.test("ui.loadLayout: an array of the top-level widgets with root and find", function(t)
        ---@diagnostic disable: undefined-field -- deprecated names are left out of the definitions
        local old = MyGUI.loadLayout(LAYOUT, "kltest_ui_old_")
        local oldCount = #old
        MyGUI.unloadLayout(old)
        ---@diagnostic enable: undefined-field

        local layout = ui.loadLayout(LAYOUT, "kltest_ui_layout_")
        local ok, err = pcall(function()
            t.assert_equal(#layout, oldCount, "as many top-level widgets as MyGUI.loadLayout gave")
            t.assert_equal(layout[1]:getName(), "kltest_ui_layout_Root", "the array holds the widgets")
            t.assert_equal(tostring(layout.root), tostring(layout[1]), "layout.root")
            t.assert_equal(tostring(layout.find("Root")), tostring(layout[1]), "layout.find takes the name without the prefix")
            t.assert_nil(layout.find("kltest_no_such_widget"), "layout.find for a missing widget")
            local keys = 0
            for key in pairs(layout) do
                keys = keys + 1
                t.assert_equal(type(key), "number", "pairs visits the widgets only")
            end
            t.assert_equal(keys, #layout, "pairs visits every widget")
        end)
        ui.unloadLayout(layout)
        t.assert_true(ok, tostring(err))
        t.assert_nil(ui.findWidget("kltest_ui_layout_Root"), "ui.unloadLayout destroyed the widgets")

        local resource = assert(ui.loadResource(LAYOUT, "kltest_ui_resource_"))
        local name = resource[1] and resource[1]:getName()
        ui.unloadLayout(resource)
        t.assert_equal(name, "kltest_ui_resource_Root", "ui.loadResource")
        ---@diagnostic disable-next-line: param-type-mismatch -- nil for a file that is not a string
        t.assert_nil(ui.loadResource(nil), "ui.loadResource without a file")
        ---@diagnostic disable-next-line: param-type-mismatch -- the helper ignores a value that is not a table
        ui.unloadLayout("not a table")
    end)

    ctx.test("ui.createWidget: a widget made through the module belongs to the calling script", function(t)
        -- init/10_ui_owner_probe.lua creates a root widget through mygui.ui and loads a layout
        -- while the request widget exists. Reloading that script must destroy both.
        local gui = MyGUI.Gui.getInstance()
        local source = debug.getinfo(1, "S").source:gsub("^@", "")
        local probe = source:gsub("kltest[/\\]suites[/\\]lib_mygui_ui%.lua$", "init/10_ui_owner_probe.lua")
        t.assert_true(probe ~= source, "the probe path derives from " .. source)

        local request = assert(gui:createWidgetT("Widget", "PanelEmpty", 0, 0, 1, 1, MyGUI.Align.Default, "Window",
            "kltest_ui_owner_request"))
        local requested = true
        local ok, err = pcall(function()
            t.assert_true(KenshiLua.reloadScript(probe), "the probe script ran")
            t.assert_not_nil(ui.findWidget("kltest_ui_owner"), "the probe created a widget through mygui.ui")
            t.assert_not_nil(ui.findWidget("kltest_ui_owner_layout_Root"), "the probe loaded a layout")
            gui:destroyWidget(request)
            requested = false
            t.assert_true(KenshiLua.reloadScript(probe), "the probe script ran again")
            t.assert_nil(ui.findWidget("kltest_ui_owner"), "reloading the script destroyed its widget")
            t.assert_nil(ui.findWidget("kltest_ui_owner_layout_Root"), "reloading the script destroyed its layout")
        end)
        if requested then
            gui:destroyWidget(request)
        end
        ui.destroyWidget(ui.findWidget("kltest_ui_owner"))
        ui.destroyWidget(ui.findWidget("kltest_ui_owner_layout_Root"))
        t.assert_true(ok, tostring(err))
    end)
end, { exclude_from = { "smoke" } })
