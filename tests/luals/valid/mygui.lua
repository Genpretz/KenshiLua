-- LuaLS regression fixture: MyGUI widget creation, inherited widget members, and managers.

local gui = MyGUI.Gui.getInstance()
local align = MyGUI.Align.Default

local button = gui:createWidgetT("Button", "Button", 0, 0, 120, 24, align, "Window") --[[@as MyGUI.Button?]]
if button then
    button:setCaption("LuaLS fixture")
    button:setPosition(MyGUI.IntPoint(0, 0))
    button:setSize(MyGUI.IntSize(120, 24))
    button:setCoord(MyGUI.IntCoord(0, 0, 120, 24))
    button:setRealPosition(0.0, 0.0)
    button:setRealSize(0.1, 0.1)
    button:setRealCoord(0.0, 0.0, 0.1, 0.1)
    button:setAlign(MyGUI.Align.Default)
    button:setAlpha(1.0)
    button:setInheritsAlpha(true)
    button:setColour(MyGUI.Colour(1, 1, 1, 1))
    button:setDepth(0)
    button:setEnabled(true)
    button:setWidgetStyle(MyGUI.WidgetStyle.Child)
    button:setNeedKeyFocus(true)
    button:setNeedMouseFocus(true)
    button:setInheritsPick(true)
    button:setMaskPick("LuaLS fixture")
    button:setPointer("arrow")
    button:setUserString("fixture", "value")
    assert(button:getUserString("fixture") == "value" and button:isUserString("fixture"))
    button:clearUserString("fixture")
    local position = button:getPosition()
    local size = button:getSize()
    local coord = button:getCoord()
    local parentSize = button:getParentSize()
    assert(position.left + position.top + size.width + size.height + coord.left + coord.width >= 0)
    assert(button:getLeft() + button:getTop() + button:getRight() + button:getBottom() >= 0)
    assert(button:getWidth() + button:getHeight() + parentSize.width >= 0)
    assert(button:getInheritedVisible() and button:getInheritedEnabled())
    assert(button:getAlign() == MyGUI.Align.Default and button:getAlpha() == 1.0)
    assert(button:getInheritsAlpha() and button:getDepth() == 0)
    assert(button:getWidgetStyle() == MyGUI.WidgetStyle.Child)
    assert(button:getNeedKeyFocus() and button:getNeedMouseFocus() and button:getInheritsPick())
    assert(type(button:getPointer()) == "string")
    local client = button:getClientWidget()
    if client then
        client:setVisible(true)
    end
    local clientCoord = button:getClientCoord()
    local absoluteCoord = button:getAbsoluteCoord()
    local absolutePosition = button:getAbsolutePosition()
    local rect = button:getAbsoluteRect()
    assert(clientCoord.width + absoluteCoord.width + absolutePosition.left + rect.right >= 0)
    assert(button:getAbsoluteLeft() + button:getAbsoluteTop() >= 0)
    local layer = button:getLayer()
    assert((layer == nil or type(layer:getName()) == "string") and type(button:isRootWidget()) == "boolean")
    assert(button:getTypeName() == "Button" and MyGUI.Button.getClassTypeName() == "Button")
    local child = button:createWidgetT("Widget", "PanelEmpty", MyGUI.IntCoord(0, 0, 10, 10), align, "child")
    if child then
        child:upLayerItem()
        gui:destroyWidget(child)
    end
    local callbackId = button:on("eventMouseButtonClick", function(sender)
        sender:setVisible(true)
    end)
    button:off(callbackId)
    local compatibilityCallbackId = button:registerCallback("eventMouseButtonClick", function(sender)
        sender:setVisible(true)
    end)
    button:off(compatibilityCallbackId)
    button:setCaption(button:getCaption())
    assert(type(button:getName()) == "string")
    button:setStateSelected(true)
    button:setModeImage(true)
    button:setImageResource("LuaLS fixture")
    assert(button:getStateSelected())
end

local progress = gui:createWidgetT("ProgressBar", "ProgressBar", 0, 30, 120, 24, align, "Window") --[[@as MyGUI.ProgressBar?]]
if progress then
    progress:setProgressRange(100)
    progress:setProgressPosition(25)
    progress:setProgressAutoTrack(true)
    progress:setFlowDirection(MyGUI.FlowDirection.LeftToRight)
    assert(progress:getProgressRange() == 100 and progress:getProgressPosition() == 25)
end

local window = gui:createWidgetT("Window", "Window", 0, 60, 320, 200, align, "Window") --[[@as MyGUI.Window?]]
if window then
    window:setAutoAlpha(true)
    window:setSnap(true)
    window:setMovable(true)
    window:setMinSize(MyGUI.IntSize(100, 80))
    window:setMaxSize(800, 600)
    local minSize = window:getMinSize()
    local maxSize = window:getMaxSize()
    assert(minSize.width <= maxSize.width and minSize.height <= maxSize.height)
    local actionScale = window:getActionScale()
    local caption = window:getCaptionWidget()
    assert(actionScale ~= nil and caption ~= nil)
    assert(window:getAutoAlpha() and window:getSnap() and window:getMovable())
end

local dragContainer = gui:createWidgetT("DDContainer", "DDContainer", 0, 270, 120, 80, align, "Window") --[[@as MyGUI.DDContainer?]]
if dragContainer then
    dragContainer:setNeedDragDrop(true)
    assert(dragContainer:getNeedDragDrop())
    dragContainer:resetDrag()
end

local image = gui:createWidgetT("ImageBox", "ImageBox", 130, 270, 120, 80, align, "Window") --[[@as MyGUI.ImageBox?]]
if image then
    image:setImageTexture("LuaLS fixture")
    image:setImageCoord(MyGUI.IntCoord(0, 0, 32, 32))
    image:setImageTile(MyGUI.IntSize(16, 16))
    image:setImageIndex(0)
    image:setItemSelect(image:getImageIndex())
    local itemCount = image:getItemCount()
    local selectedItem = image:getItemSelect()
    assert(itemCount >= 0 and selectedItem >= 0)
    image:resetItemSelect()
    image:setItemResource("LuaLS fixture")
end

local scrollView = gui:createWidgetT("ScrollView", "ScrollView", 260, 270, 180, 120, align, "Window") --[[@as MyGUI.ScrollView?]]
if scrollView then
    scrollView:setVisibleHScroll(true)
    scrollView:setVisibleVScroll(true)
    assert(scrollView:isVisibleHScroll() and scrollView:isVisibleVScroll())
    scrollView:setCanvasAlign(MyGUI.Align.Default)
    scrollView:setCanvasSize(MyGUI.IntSize(320, 240))
    scrollView:setViewOffset(MyGUI.IntPoint(10, 20))
    local canvasSize = scrollView:getCanvasSize()
    local offset = scrollView:getViewOffset()
    local viewCoord = scrollView:getViewCoord()
    assert(canvasSize.width + canvasSize.height + offset.left + offset.top >= 0)
    assert(viewCoord.left + viewCoord.top + viewCoord.width + viewCoord.height >= 0)
end

local textBox = gui:createWidgetT("TextBox", "TextBox", 0, 400, 180, 40, align, "Window") --[[@as MyGUI.TextBox?]]
if textBox then
    textBox:setFontName("Default")
    textBox:setFontHeight(16)
    textBox:setTextAlign(MyGUI.Align.Left)
    textBox:setTextColour(MyGUI.Colour(1, 1, 1, 1))
    textBox:setCaptionWithReplacing("LuaLS fixture")
    assert(textBox:getFontName() == "Default" and textBox:getFontHeight() == 16)
    local textRegion = textBox:getTextRegion()
    local measured = textBox:getTextSize()
    local textColour = textBox:getTextColour()
    assert(textRegion.left + textRegion.top + textRegion.width + textRegion.height >= 0)
    assert(measured.width + measured.height >= 0 and textColour ~= nil)
end

local itemBox = gui:createWidgetT("ItemBox", "ItemBox", 190, 400, 180, 100, align, "Window") --[[@as MyGUI.ItemBox?]]
if itemBox then
    itemBox:addItem()
    itemBox:insertItemAt(0)
    itemBox:setIndexSelected(0)
    local selectedIndex = itemBox:getIndexSelected()
    local itemWidget = itemBox:getWidgetByIndex(0)
    if itemWidget then
        assert(itemBox:getIndexByWidget(itemWidget) >= 0)
    end
    local dragWidget = itemBox:getWidgetDrag()
    if dragWidget then
        dragWidget:setVisible(true)
    end
    itemBox:redrawItemAt(0)
    itemBox:redrawAllItems()
    itemBox:clearIndexSelected()
    itemBox:removeItemAt(0)
    assert(selectedIndex >= -1 and itemBox:getItemCount() >= 0)
    itemBox:removeAllItems()
end

local canvas = gui:createWidgetT("Canvas", "Canvas", 380, 400, 180, 100, align, "Window") --[[@as MyGUI.Canvas?]]
if canvas then
    canvas:createTexture(MyGUI.IntSize(128, 128), MyGUI.Canvas.TextureResizeMode.TRM_PT_CONST_SIZE)
    canvas:setTextureManaged(true)
    canvas:updateTexture()
    assert(canvas:isTextureCreated() and canvas:isTextureManaged())
    local realSize = canvas:getTextureRealSize()
    local sourceSize = canvas:getTextureSrcSize()
    local sourceSized = canvas:isTextureSrcSize()
    assert(realSize.width == canvas:getTextureRealWidth())
    assert(realSize.height == canvas:getTextureRealHeight())
    assert(sourceSize.width == canvas:getTextureSrcWidth())
    assert(sourceSize.height == canvas:getTextureSrcHeight())
    local textureName = canvas:getTextureName()
    local textureFormat = canvas:getTextureFormat()
    canvas:setResizeMode(canvas:getResizeMode())
    assert(type(textureName) == "string" and textureFormat >= 0 and type(sourceSized) == "boolean")
    canvas:destroyTexture()
end

local listBox = gui:createWidgetT("ListBox", "ListBox", 0, 510, 180, 120, align, "Window") --[[@as MyGUI.ListBox?]]
if listBox then
    listBox:addItem("first")
    listBox:insertItemAt(0, "inserted")
    listBox:setItemNameAt(0, "renamed")
    listBox:swapItemsAt(0, 1)
    listBox:setIndexSelected(0)
    assert(listBox:getIndexSelected() == 0)
    listBox:beginToItemAt(0)
    listBox:beginToItemFirst()
    listBox:beginToItemLast()
    listBox:beginToItemSelected()
    listBox:setScrollVisible(true)
    listBox:setScrollPosition(0)
    local listWidget = listBox:getWidgetByIndex(0)
    local visible = listBox:isItemVisibleAt(0, true)
    local selectedVisible = listBox:isItemSelectedVisible()
    assert(listBox:getItemNameAt(0) == "renamed")
    assert(listBox:findItemIndexWith("renamed") >= -1)
    assert(listBox:getItemCount() >= 0)
    assert(listBox:getOptimalHeight() >= 0 and type(visible) == "boolean")
    assert(type(selectedVisible) == "boolean" and (listWidget == nil or listWidget:getVisible()))
    listBox:clearIndexSelected()
    listBox:removeItemAt(0)
    listBox:removeAllItems()
end

local comboBox = gui:createWidgetT("ComboBox", "ComboBox", 190, 510, 180, 30, align, "Window") --[[@as MyGUI.ComboBox?]]
if comboBox then
    comboBox:addItem("first")
    comboBox:insertItemAt(0, "inserted")
    comboBox:setItemNameAt(0, "renamed")
    comboBox:setIndexSelected(0)
    assert(comboBox:getIndexSelected() == 0)
    comboBox:setComboModeDrop(true)
    assert(comboBox:getComboModeDrop())
    comboBox:setSmoothShow(true)
    comboBox:setMaxListLength(10)
    comboBox:setFlowDirection(MyGUI.FlowDirection.TopToBottom)
    comboBox:beginToItemAt(0)
    comboBox:beginToItemFirst()
    comboBox:beginToItemLast()
    comboBox:beginToItemSelected()
    assert(comboBox:getItemNameAt(0) == "renamed")
    assert(comboBox:findItemIndexWith("renamed") >= -1)
    assert(comboBox:getItemCount() >= 0)
    assert(comboBox:getSmoothShow() and comboBox:getMaxListLength() == 10)
    assert(comboBox:getFlowDirection() == MyGUI.FlowDirection.TopToBottom)
    comboBox:clearIndexSelected()
    comboBox:removeItemAt(0)
    comboBox:removeAllItems()
end

local tabControl = gui:createWidgetT("TabControl", "TabControl", 380, 510, 240, 140, align, "Window") --[[@as MyGUI.TabControl?]]
if tabControl then
    local firstTab = tabControl:addItem("first")
    local insertedTab = tabControl:insertItemAt(0, "inserted")
    if firstTab then
        firstTab:setButtonWidth(80)
    end
    if insertedTab then
        insertedTab:setButtonWidth(90)
    end
    tabControl:setItemNameAt(0, "renamed")
    tabControl:setIndexSelected(0)
    assert(tabControl:getIndexSelected() == 0)
    tabControl:setButtonWidthAt(0, 90)
    tabControl:setButtonDefaultWidth(80)
    tabControl:setButtonAutoWidth(true)
    tabControl:setSmoothShow(true)
    local tabAt = tabControl:getItemAt(0)
    local selectedTab = tabControl:getItemSelected()
    assert(tabControl:getItemNameAt(0) == "renamed")
    assert(tabControl:getButtonWidthAt(0) >= 0)
    assert(tabControl:getButtonDefaultWidth() >= 0 and tabControl:getButtonAutoWidth())
    assert(tabControl:getSmoothShow() and tabControl:getItemCount() >= 0)
    assert(tabAt ~= nil and selectedTab ~= nil)
    tabControl:setItemSelected(tabAt)
    tabControl:removeItemAt(0)
    tabControl:removeAllItems()
end

local scrollBar = gui:createWidgetT("ScrollBar", "ScrollBar", 630, 510, 20, 140, align, "Window") --[[@as MyGUI.ScrollBar?]]
if scrollBar then
    scrollBar:setScrollRange(100)
    scrollBar:setScrollPosition(25)
    assert(scrollBar:getScrollPosition() == 25 and scrollBar:getScrollRange() == 100)
    scrollBar:setScrollPage(10)
    scrollBar:setScrollViewPage(20)
    scrollBar:setScrollWheelPage(5)
    scrollBar:setVerticalAlignment(true)
    scrollBar:setTrackSize(16)
    scrollBar:setMinTrackSize(8)
    scrollBar:setMoveToClick(true)
    scrollBar:setRepeatEnabled(true)
    assert(scrollBar:getScrollPage() == 10)
    assert(scrollBar:getScrollViewPage() == 20 and scrollBar:getScrollWheelPage() == 5)
    assert(scrollBar:getVerticalAlignment() and scrollBar:getLineSize() >= 0)
    assert(scrollBar:getTrackSize() == 16 and scrollBar:getMinTrackSize() == 8)
    assert(scrollBar:getMoveToClick() and scrollBar:getRepeatEnabled())
end

local menu = gui:createWidgetT("MenuBar", "MenuBar", 0, 660, 300, 30, align, "Window") --[[@as MyGUI.MenuBar?]]
if menu then
    local fileItem = menu:addItem("File", MyGUI.MenuItemType.Popup, "file")
    local editItem = menu:insertItemAt(0, "Edit", MyGUI.MenuItemType.Normal, "edit")
    menu:setItemNameAt(0, "Edit menu")
    menu:setItemIdAt(0, "edit-menu")
    menu:setItemTypeAt(0, MyGUI.MenuItemType.Normal)
    menu:setItemChildVisibleAt(0, true)
    menu:setPopupAccept(true)
    menu:setVerticalAlignment(false)
    local childMenu = menu:createItemChildAt(0)
    local itemAt = menu:getItemAt(0)
    local itemById = menu:getItemById("edit-menu")
    if fileItem then
        fileItem:setItemName("File menu")
        assert(fileItem:getItemName() == "File menu")
        fileItem:setItemId("file-menu")
        assert(fileItem:getItemId() == "file-menu")
        fileItem:setItemType(MyGUI.MenuItemType.Popup)
        fileItem:setItemChecked(true)
        assert(fileItem:getItemChecked())
        fileItem:setItemChildVisible(true)
        local fileChild = fileItem:createItemChild()
        local existingChild = fileItem:getItemChild()
        assert(fileItem:getItemIndex() >= -1 and fileItem:getItemType() == MyGUI.MenuItemType.Popup)
        assert(fileChild ~= nil or existingChild ~= nil)
        menu:clearItemData(fileItem)
        menu:removeItemChild(fileItem)
    end
    assert(editItem ~= nil and childMenu ~= nil and itemAt ~= nil and itemById ~= nil)
    assert(menu:getItemNameAt(0) == "Edit menu" and menu:getItemIdAt(0) == "edit-menu")
    assert(menu:getItemIndex(itemAt) >= 0 and menu:getItemIndexById("edit-menu") >= 0)
    assert(menu:findItemIndexWith("Edit menu") >= 0)
    assert(menu:getItemTypeAt(0) == MyGUI.MenuItemType.Normal)
    assert(menu:getPopupAccept() and not menu:getVerticalAlignment())
    menu:clearItemDataAt(0)
    menu:removeItemAt(0)
    menu:removeAllItems()
end

local multiList = gui:createWidgetT("MultiListBox", "MultiListBox", 310, 660, 320, 160, align, "Window") --[[@as MyGUI.MultiListBox?]]
if multiList then
    multiList:addColumn("Name", 160)
    multiList:insertColumnAt(0, "ID", 80)
    multiList:setColumnNameAt(0, "Identifier")
    multiList:setColumnWidthAt(0, 100)
    multiList:addItem("first")
    multiList:insertItemAt(0, "inserted")
    multiList:setItemNameAt(0, "renamed")
    multiList:swapItemsAt(0, 1)
    multiList:setSubItemNameAt(1, 0, "detail")
    multiList:setIndexSelected(0)
    assert(multiList:getIndexSelected() == 0)
    assert(multiList:getColumnNameAt(0) == "Identifier")
    assert(multiList:getColumnWidthAt(0) == 100 and multiList:getColumnCount() >= 0)
    assert(multiList:getItemNameAt(0) == "renamed" and multiList:getItemCount() >= 0)
    assert(multiList:getSubItemNameAt(1, 0) == "detail")
    assert(multiList:findSubItemWith(1, "detail") >= -1)
    multiList:clearIndexSelected()
    multiList:removeItemAt(0)
    multiList:removeAllItems()
    multiList:removeColumnAt(0)
    multiList:removeAllColumns()
end

local editBox = gui:createWidgetT("EditBox", "EditBox", 0, 830, 300, 80, align, "Window") --[[@as MyGUI.EditBox?]]
if editBox then
    editBox:setOnlyText("LuaLS fixture text")
    editBox:addText(" appended")
    editBox:insertText("prefix ", 0)
    editBox:eraseText(0, 1)
    editBox:setTextCursor(2)
    editBox:setTextSelection(0, 5)
    editBox:setTextIntervalColour(0, 5, MyGUI.Colour(1, 1, 0, 1))
    editBox:setTextSelectionColour(MyGUI.Colour(0, 1, 1, 1))
    editBox:setOverflowToTheLeft(false)
    editBox:setMaxTextLength(200)
    editBox:setEditWordWrap(true)
    editBox:setEditReadOnly(false)
    editBox:setEditMultiLine(true)
    editBox:setEditPassword(false)
    editBox:setEditStatic(false)
    editBox:setPasswordChar("*")
    assert(not editBox:getEditReadOnly() and editBox:getEditMultiLine() and editBox:getEditWordWrap())
    local selection = editBox:getTextSelection()
    local selectionStart = editBox:getTextSelectionStart()
    local selectionEnd = editBox:getTextSelectionEnd()
    local selectionLength = editBox:getTextSelectionLength()
    local interval = editBox:getTextInterval(0, 5)
    assert(type(selection) == "string" and type(interval) == "string")
    assert(selectionStart + selectionEnd + selectionLength >= 0)
    assert(editBox:getTextCursor() >= 0 and editBox:getTextLength() >= 0)
    assert(not editBox:getOverflowToTheLeft() and editBox:getMaxTextLength() == 200)
    assert(editBox:getEditWordWrap() and editBox:getEditMultiLine())
    assert(not editBox:getEditPassword() and not editBox:getEditStatic())
    assert(editBox:getPasswordChar() == "*" and type(editBox:getOnlyText()) == "string")
    assert(type(editBox:isTextSelection()) == "boolean")
    editBox:deleteTextSelection()
end

local input = MyGUI.InputManager.getInstance()
if input then
    local position = input:getMousePosition()
    input:injectMouseMove(position.left, position.top, 0)
end

local point = MyGUI.IntPoint(10, 20)
assert(point.left == 10 and point.top == 20)

-- Enum structs are integers; their functions take the value first.
local leftTop = bit.bor(MyGUI.Align.Left, MyGUI.Align.Top)
assert(MyGUI.Align.isLeft(MyGUI.Align.parse(MyGUI.Align.print(leftTop))))
if input then
    input:injectMousePress(0, 0, MyGUI.MouseButton.Left)
    input:injectKeyRelease(MyGUI.KeyCode.Escape)
end
