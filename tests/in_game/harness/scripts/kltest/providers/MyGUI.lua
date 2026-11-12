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
            return MyGUI.Gui.getInstance():createWidgetT("Button", "Kenshi_Button1", 0, 0, 100, 24, MyGUI.Align.Default, "Window", "kltest_baseline_button")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
        end,
    },
    ["MyGUI.Canvas"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("Canvas", "Canvas", 0, 0, 64, 64, MyGUI.Align.Default, "Window", "kltest_baseline_canvas")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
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
    ["MyGUI.ComboBox"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("ComboBox", "Kenshi_ComboBox", 0, 0, 120, 24, MyGUI.Align.Default, "Window", "kltest_baseline_combobox")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
        end,
    },
    ["MyGUI.DDContainer"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("DDContainer", "PanelEmpty", 0, 0, 64, 64, MyGUI.Align.Default, "Window", "kltest_baseline_ddcontainer")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
        end,
    },
    ["MyGUI.EditBox"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("EditBox", "Kenshi_EditBox", 0, 0, 100, 24, MyGUI.Align.Default, "Window", "kltest_baseline_editbox")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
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
    ["MyGUI.ImageBox"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("ImageBox", "ImageBox", 0, 0, 64, 64, MyGUI.Align.Default, "Window", "kltest_baseline_imagebox")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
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
    ["MyGUI.ItemBox"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("ItemBox", "Kenshi_ItemBoxEmpty", 0, 0, 120, 120, MyGUI.Align.Default, "Window", "kltest_baseline_itembox")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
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
            return MyGUI.Gui.getInstance():createWidgetT("ListBox", "Kenshi_ListBox", 0, 0, 100, 60, MyGUI.Align.Default, "Window", "kltest_baseline_listbox")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
        end,
    },
    ["MyGUI.MenuBar"] = {
        kind = "unreachable",
        reason = "Kenshi ships no MenuBar or PopupMenu skin, and MyGUI's menus need one to create their items",
    },
    ["MyGUI.MenuControl"] = {
        kind = "unreachable",
        reason = "Kenshi ships no MenuBar or PopupMenu skin, and MyGUI's menus need one to create their items",
    },
    ["MyGUI.MenuItem"] = {
        kind = "unreachable",
        reason = "Kenshi ships no MenuBar or PopupMenu skin, and MyGUI's menus need one to create their items",
    },
    ["MyGUI.MultiListBox"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("MultiListBox", "Kenshi_MultiListBox", 0, 0, 200, 120, MyGUI.Align.Default, "Window", "kltest_baseline_multilistbox")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
        end,
    },
    ["MyGUI.PointerManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.PointerManager.getInstance()
        end,
    },
    ["MyGUI.PopupMenu"] = {
        kind = "unreachable",
        reason = "Kenshi ships no MenuBar or PopupMenu skin, and MyGUI's menus need one to create their items",
    },
    ["MyGUI.ProgressBar"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("ProgressBar", "Kenshi_ProgressBarSkin", 0, 0, 120, 16, MyGUI.Align.Default, "Window", "kltest_baseline_progressbar")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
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
    ["MyGUI.ScrollBar"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("ScrollBar", "Kenshi_ScrollBarH", 0, 0, 120, 16, MyGUI.Align.Default, "Window", "kltest_baseline_scrollbar")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
        end,
    },
    ["MyGUI.ScrollView"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("ScrollView", "Kenshi_ScrollView", 0, 0, 120, 120, MyGUI.Align.Default, "Window", "kltest_baseline_scrollview")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
        end,
    },
    ["MyGUI.SkinManager"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.SkinManager.getInstance()
        end,
    },
    ["MyGUI.TabControl"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("TabControl", "Kenshi_TabControl", 0, 0, 200, 120, MyGUI.Align.Default, "Window", "kltest_baseline_tabcontrol")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
        end,
    },
    ["MyGUI.TabItem"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            local tabs = MyGUI.Gui.getInstance():createWidgetT("TabControl", "Kenshi_TabControl", 0, 0, 200, 120, MyGUI.Align.Default, "Window", "kltest_baseline_tabitem_owner") --[[@as MyGUI.TabControl]]
            return tabs:addItem("kltest")
        end,
        cleanup = function(_ctx, _providers, _instance)
            local gui = MyGUI.Gui.getInstance()
            gui:destroyWidget(assert(gui:findWidgetT("kltest_baseline_tabitem_owner", false)))
        end,
    },
    ["MyGUI.TextBox"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("TextBox", "Kenshi_TextboxPaintedText", 0, 0, 100, 24, MyGUI.Align.Default, "Window", "kltest_baseline_textbox")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
        end,
    },
    ["MyGUI.Widget"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("Widget", "PanelEmpty", 0, 0, 16, 16, MyGUI.Align.Default, "Window", "kltest_baseline_widget")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
        end,
    },
    ["MyGUI.Window"] = {
        kind = "lua",
        phase = "menu",
        get = function(_ctx, _providers)
            return MyGUI.Gui.getInstance():createWidgetT("Window", "Kenshi_WindowCX", 0, 0, 200, 150, MyGUI.Align.Default, "Window", "kltest_baseline_window")
        end,
        cleanup = function(_ctx, _providers, instance)
            MyGUI.Gui.getInstance():destroyWidget(instance)
        end,
    },
}

return M
