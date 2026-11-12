#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class EditBox
// Source: MyGUI_EditBox.h class MyGUI::EditBox
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_EditBox.h>

struct lua_State;

namespace KenshiLua
{
class EditBoxBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.EditBox"; }
    static void registerBinding(lua_State* L);
    static MyGUI::EditBox* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int setTextIntervalColour(lua_State* L);
    static int getTextSelectionStart(lua_State* L);
    static int getTextSelectionEnd(lua_State* L);
    static int getTextSelectionLength(lua_State* L);
    static int getTextInterval(lua_State* L);
    static int setTextSelection(lua_State* L);
    static int deleteTextSelection(lua_State* L);
    static int getTextSelection(lua_State* L);
    static int isTextSelection(lua_State* L);
    static int setTextSelectionColour(lua_State* L);
    static int setTextCursor(lua_State* L);
    static int getTextCursor(lua_State* L);
    static int setCaption(lua_State* L);
    static int getCaption(lua_State* L);
    static int setOnlyText(lua_State* L);
    static int getOnlyText(lua_State* L);
    static int getTextLength(lua_State* L);
    static int setOverflowToTheLeft(lua_State* L);
    static int getOverflowToTheLeft(lua_State* L);
    static int setMaxTextLength(lua_State* L);
    static int getMaxTextLength(lua_State* L);
    static int insertText(lua_State* L);
    static int addText(lua_State* L);
    static int eraseText(lua_State* L);
    static int setEditReadOnly(lua_State* L);
    static int getEditReadOnly(lua_State* L);
    static int setEditPassword(lua_State* L);
    static int getEditPassword(lua_State* L);
    static int setEditMultiLine(lua_State* L);
    static int getEditMultiLine(lua_State* L);
    static int setEditStatic(lua_State* L);
    static int getEditStatic(lua_State* L);
    static int setPasswordChar(lua_State* L);
    static int getPasswordChar(lua_State* L);
    static int setEditWordWrap(lua_State* L);
    static int getEditWordWrap(lua_State* L);
    static int setTabPrinting(lua_State* L);
    static int getTabPrinting(lua_State* L);
    static int getInvertSelected(lua_State* L);
    static int setInvertSelected(lua_State* L);
    static int setPosition(lua_State* L);
    static int setSize(lua_State* L);
    static int setCoord(lua_State* L);
    static int setVisibleVScroll(lua_State* L);
    static int isVisibleVScroll(lua_State* L);
    static int getVScrollRange(lua_State* L);
    static int getVScrollPosition(lua_State* L);
    static int setVScrollPosition(lua_State* L);
    static int setVisibleHScroll(lua_State* L);
    static int isVisibleHScroll(lua_State* L);
    static int getHScrollRange(lua_State* L);
    static int getHScrollPosition(lua_State* L);
    static int setHScrollPosition(lua_State* L);
    static int setFontName(lua_State* L);
    static int setFontHeight(lua_State* L);
    static int setTextAlign(lua_State* L);
    static int setTextColour(lua_State* L);
    static int getTextRegion(lua_State* L);
    static int getTextSize(lua_State* L);
    static int setTextShadowColour(lua_State* L);
    static int setTextShadow(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
