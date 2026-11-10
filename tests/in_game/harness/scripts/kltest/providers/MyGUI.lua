-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py --library MyGUI
-- Runtime form of tests/in_game/harness/providers/MyGUI.json.
-- Provider chains run in game, where a nil engine object fails the case.
---@diagnostic disable: need-check-nil

local M = {}
M.library = "MyGUI"

M.roots = {
    gui = {
        phase = "menu",
        type = "MyGUI.Gui",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance()
        end,
    },
}

M.types = {
    ["MyGUI.Button"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.createButton("Kenshi_Button1", 0, 0, 100, 24, "kltest_baseline_button")
        end,
        cleanup = function(_ctx, _providers, instance)
            instance:destroy()
        end,
    },
    ["MyGUI.ClipboardManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.ClipboardManager.getInstance()
        end,
    },
    ["MyGUI.Colour"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return MyGUI.Colour(0.25, 0.5, 0.75, 1.0)
        end,
    },
    ["MyGUI.EditBox"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.createEditBox("Kenshi_EditBox", 0, 0, 100, 24, "kltest_baseline_editbox")
        end,
        cleanup = function(_ctx, _providers, instance)
            instance:destroy()
        end,
    },
    ["MyGUI.EnumeratorLayerSnapshot"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            local manager = MyGUI.LayerManager.getInstance()
            return manager and manager:getEnumerator() or nil
        end,
    },
    ["MyGUI.EnumeratorWidgetPtrSnapshot"] = {
        kind = "steps",
        phase = "menu",
        root = "gui",
        steps = {
            { name = "getEnumerator", call = true },
        },
    },
    ["MyGUI.FloatCoord"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return MyGUI.FloatCoord(0.1, 0.2, 0.3, 0.4)
        end,
    },
    ["MyGUI.FloatPoint"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return MyGUI.FloatPoint(0.1, 0.2)
        end,
    },
    ["MyGUI.FloatRect"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return MyGUI.FloatRect(0.1, 0.2, 0.3, 0.4)
        end,
    },
    ["MyGUI.FloatSize"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return MyGUI.FloatSize(0.3, 0.4)
        end,
    },
    ["MyGUI.Gui"] = {
        kind = "steps",
        phase = "menu",
        root = "gui",
        steps = {},
    },
    ["MyGUI.ILayer"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            local manager = MyGUI.LayerManager.getInstance()
            return manager and manager:getLayer(0) or nil
        end,
    },
    ["MyGUI.InputManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.InputManager.getInstance()
        end,
    },
    ["MyGUI.IntCoord"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return MyGUI.IntCoord(1, 2, 3, 4)
        end,
    },
    ["MyGUI.IntPoint"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return MyGUI.IntPoint(1, 2)
        end,
    },
    ["MyGUI.IntRect"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return MyGUI.IntRect(1, 2, 3, 4)
        end,
    },
    ["MyGUI.IntSize"] = {
        kind = "construct",
        phase = "menu",
        get = function()
            return MyGUI.IntSize(3, 4)
        end,
    },
    ["MyGUI.LayerManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.LayerManager.getInstance()
        end,
    },
    ["MyGUI.LayoutManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.LayoutManager.getInstance()
        end,
    },
    ["MyGUI.ListBox"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.createListBox("Kenshi_ListBox", 0, 0, 100, 60, "kltest_baseline_listbox")
        end,
        cleanup = function(_ctx, _providers, instance)
            instance:destroy()
        end,
    },
    ["MyGUI.PointerManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.PointerManager.getInstance()
        end,
    },
    ["MyGUI.RenderManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.RenderManager.getInstance()
        end,
    },
    ["MyGUI.ResourceManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.ResourceManager.getInstance()
        end,
    },
    ["MyGUI.SkinManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.SkinManager.getInstance()
        end,
    },
    ["MyGUI.TextBox"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.createTextBox("Kenshi_TextboxPaintedText", 0, 0, 100, 24, "kltest_baseline_textbox")
        end,
        cleanup = function(_ctx, _providers, instance)
            instance:destroy()
        end,
    },
    ["MyGUI.Widget"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("Widget", "PanelEmpty", 0, 0, 16, 16, MyGUI.Align.Default, "Window", "kltest_baseline_widget")
        end,
        cleanup = function(_ctx, _providers, instance)
            instance:destroy()
        end,
    },
    ["MyGUI.Window"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.createWindow("Kenshi_WindowCX", 0, 0, 200, 150, "kltest_baseline_window")
        end,
        cleanup = function(_ctx, _providers, instance)
            instance:destroy()
        end,
    },
}

return M
