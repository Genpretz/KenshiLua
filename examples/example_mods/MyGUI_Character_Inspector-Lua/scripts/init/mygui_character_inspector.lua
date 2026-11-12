-- mygui_character_inspector.lua
-- Demonstrates custom MyGUI window creation, widget event handling, and live character stat inspection.
-- Automatically displays selected character stats and provides interactive buttons to heal or modify stats.

-- Clean up any existing window from a previous run to avoid overlaying zombie windows
if CharInspectorWindow then
    MyGUI.Gui.getInstance():destroyWidget(CharInspectorWindow)
    CharInspectorWindow = nil
end

local log = KenshiLua.log

local inspectingChar = nil
local labelName = nil
local labelStr = nil
local labelDex = nil
local labelTough = nil

-- Update stats labels on the window
local function updateStatsLabels()
    if not inspectingChar or not inspectingChar.handle:isValid() then return end
    
    if labelName then
        labelName:setCaption("Name: " .. inspectingChar:getName())
    end
    
    local stats = inspectingChar:getStats()
    if stats then
        if labelStr then labelStr:setCaption("Strength: " .. string.format("%.1f", stats:strengthBase())) end
        if labelDex then labelDex:setCaption("Dexterity: " .. string.format("%.1f", stats:dexterityBase())) end
        if labelTough then labelTough:setCaption("Toughness: " .. string.format("%.1f", stats:toughness())) end
    else
        if labelStr then labelStr:setCaption("Strength: N/A") end
        if labelDex then labelDex:setCaption("Dexterity: N/A") end
        if labelTough then labelTough:setCaption("Toughness: N/A") end
    end
end

-- Lazily create or retrieve the Inspector Window
local function getOrCreateWindow()
    if CharInspectorWindow then return CharInspectorWindow end

    -- Create the main inspector Window using standard MyGUI parameters:
    -- (type, skin, x, y, width, height, align, layer, name)
    CharInspectorWindow = MyGUI.Gui.getInstance():createWidgetT("Window", "Kenshi_WindowCX", 150, 150, 450, 320,
        MyGUI.Align.Center, "Window", "CharInspectorWindow") --[[@as MyGUI.Window?]]
    if not CharInspectorWindow then
        log("[CharInspector] Failed to create inspector window")
        return nil
    end

    CharInspectorWindow:setCaption("Character Inspector")
    CharInspectorWindow:setVisible(false)

    CharInspectorWindow:on("eventWindowButtonPressed", function(window, buttonName)
        if buttonName == "close" then
            window:setVisible(false)
            local im = MyGUI.InputManager.getInstance()
            if im then
                im:resetKeyFocusWidget()
            end
        end
    end)

    -- Get the actual client area widget of the window
    local client = CharInspectorWindow:getClientWidget() or CharInspectorWindow

    -- Helper to create labels using Kenshi_TextboxPaintedText template from kenshi_templates.xml
    local function createLabel(x, y, w, h, name, parent)
        local p = parent or client
        local lbl = p:createWidgetT("TextBox", "Kenshi_TextboxPaintedText", x, y, w, h, 0, name)
        if lbl then
            lbl:setProperty("TextAlign", "Left VCenter")
        end
        return lbl
    end

    -- 1. Character Name Label (positioned with generous spacing and width)
    labelName = createLabel(20, 20, 410, 30, "LabelName", client)

    -- 2. Stats Labels
    labelStr = createLabel(20, 60, 410, 30, "LabelStr", client)
    labelDex = createLabel(20, 100, 410, 30, "LabelDex", client)
    labelTough = createLabel(20, 140, 410, 30, "LabelTough", client)

    -- 3. Action Buttons (height 40 to fit skin proportion, widths 190 to avoid text clipping)
    -- Heal Button
    local btnHeal = client:createWidgetT("Button", "Kenshi_Button1", 20, 200, 190, 40, 0, "BtnHeal") --[[@as MyGUI.Button?]]
    if btnHeal then
        btnHeal:setCaption("Heal Completely")
        btnHeal:on("eventMouseButtonClick", function(widget)
            if inspectingChar and inspectingChar.handle:isValid() then
                inspectingChar:healCompletely()
                log("[CharInspector] Healed character: " .. inspectingChar:getName())
            end
        end)
    end

    -- Buff Button (Sets Strength to 100)
    local btnBuff = client:createWidgetT("Button", "Kenshi_Button1", 230, 200, 190, 40, 0, "BtnBuff") --[[@as MyGUI.Button?]]
    if btnBuff then
        btnBuff:setCaption("Set Strength 100")
        btnBuff:on("eventMouseButtonClick", function(widget)
            if inspectingChar and inspectingChar.handle:isValid() then
                local stats = inspectingChar:getStats()
                if stats then
                    stats._strength = 100.0
                    updateStatsLabels()
                    log("[CharInspector] Set strength of " .. inspectingChar:getName() .. " to 100")
                end
            end
        end)
    end

    return CharInspectorWindow
end

-- Handles Character selection
local function onSelect(character)
    if not character or not character.handle:isValid() then
        return
    end

    inspectingChar = character
    
    local w = getOrCreateWindow()
    if w then
        updateStatsLabels()
        w:setVisible(true)
        w:upLayerItem()
    end
end

-- Handles Character unselection
local function onUnselect(character)
    inspectingChar = nil
    if CharInspectorWindow then
        CharInspectorWindow:setVisible(false)
    end
end

-- Periodic update to keep stats current
local function onUpdate()
    if inspectingChar and inspectingChar.handle:isValid() then
        updateStatsLabels()
    end
end

log("[CharInspector] Registering character select/unselect/update event handlers")
Events.on("Character::_NV_select", onSelect)
Events.on("Character::_NV_unselect", onUnselect)
Events.on("GameWorld::charsUpdate", onUpdate)
log("[CharInspector] Initialization complete")
