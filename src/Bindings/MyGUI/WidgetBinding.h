#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class Widget
// Source: MyGUI_Widget.h class MyGUI::Widget
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_Widget.h>

struct lua_State;

namespace KenshiLua
{
class WidgetBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.Widget"; }
    static void registerBinding(lua_State* L);
    static MyGUI::Widget* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int createWidgetT(lua_State* L);
    static int createWidgetRealT(lua_State* L);
    static int setPosition(lua_State* L);
    static int setSize(lua_State* L);
    static int setCoord(lua_State* L);
    static int setRealPosition(lua_State* L);
    static int setRealSize(lua_State* L);
    static int setRealCoord(lua_State* L);
    static int getName(lua_State* L);
    static int setVisible(lua_State* L);
    static int getVisible(lua_State* L);
    static int setDepth(lua_State* L);
    static int getDepth(lua_State* L);
    static int getInheritedVisible(lua_State* L);
    static int setAlign(lua_State* L);
    static int getAlign(lua_State* L);
    static int setAlpha(lua_State* L);
    static int getAlpha(lua_State* L);
    static int setInheritsAlpha(lua_State* L);
    static int getInheritsAlpha(lua_State* L);
    static int setColour(lua_State* L);
    static int isRootWidget(lua_State* L);
    static int getParent(lua_State* L);
    static int getParentSize(lua_State* L);
    static int getChildCount(lua_State* L);
    static int getChildAt(lua_State* L);
    static int findWidget(lua_State* L);
    static int setEnabled(lua_State* L);
    static int setEnabledSilent(lua_State* L);
    static int getEnabled(lua_State* L);
    static int getInheritedEnabled(lua_State* L);
    static int getClientCoord(lua_State* L);
    static int getClientWidget(lua_State* L);
    static int detachFromWidget(lua_State* L);
    static int attachToWidget(lua_State* L);
    static int changeWidgetSkin(lua_State* L);
    static int setWidgetStyle(lua_State* L);
    static int getWidgetStyle(lua_State* L);
    static int setProperty(lua_State* L);
    static int getPosition(lua_State* L);
    static int getSize(lua_State* L);
    static int getCoord(lua_State* L);
    static int getAbsolutePosition(lua_State* L);
    static int getAbsoluteRect(lua_State* L);
    static int getAbsoluteCoord(lua_State* L);
    static int getAbsoluteLeft(lua_State* L);
    static int getAbsoluteTop(lua_State* L);
    static int getLeft(lua_State* L);
    static int getRight(lua_State* L);
    static int getTop(lua_State* L);
    static int getBottom(lua_State* L);
    static int getWidth(lua_State* L);
    static int getHeight(lua_State* L);
    static int setUserString(lua_State* L);
    static int getUserString(lua_State* L);
    static int clearUserString(lua_State* L);
    static int isUserString(lua_State* L);
    static int clearUserStrings(lua_State* L);
    static int setNeedToolTip(lua_State* L);
    static int getNeedToolTip(lua_State* L);
    static int setPointer(lua_State* L);
    static int getPointer(lua_State* L);
    static int setNeedKeyFocus(lua_State* L);
    static int getNeedKeyFocus(lua_State* L);
    static int setNeedMouseFocus(lua_State* L);
    static int getNeedMouseFocus(lua_State* L);
    static int setInheritsPick(lua_State* L);
    static int getInheritsPick(lua_State* L);
    static int setMaskPick(lua_State* L);
    static int isMaskPickInside(lua_State* L);
    static int getRootMouseFocus(lua_State* L);
    static int getRootKeyFocus(lua_State* L);
    static int getLayer(lua_State* L);
    static int detachFromLayer(lua_State* L);
    static int upLayerItem(lua_State* L);
    static int removeAllRenderItems(lua_State* L);
    static int saveLayerItem(lua_State* L);
    static int restoreLayerItem(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
