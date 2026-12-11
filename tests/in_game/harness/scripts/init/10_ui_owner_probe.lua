-- The lib/mygui/ui suite runs this script again with KenshiLua.reloadScript. While the suite's
-- request widget exists, the script creates a root widget through mygui.ui and loads a layout;
-- reloading the script must destroy both, which shows they belong to this script and not to
-- the lib module or the wrapper that made the call.
local gui = MyGUI.Gui.getInstancePtr()
if gui and gui:findWidgetT("kltest_ui_owner_request", false) then
    require("mygui.ui").createWidget("Widget", "PanelEmpty", 0, 0, 16, 16, "kltest_ui_owner", "Window")
    MyGUI.LayoutManager.getInstance():loadLayout("Kenshi_ItemDropLabel.layout", "kltest_ui_owner_layout_")
end
