#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class TextBox
// Source: MyGUI_TextBox.h class MyGUI::TextBox
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_TextBox.h>

struct lua_State;

namespace KenshiLua
{
class TextBoxBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.TextBox"; }
    static void registerBinding(lua_State* L);
    static MyGUI::TextBox* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int getTextRegion(lua_State* L);
    static int getTextSize(lua_State* L);
    static int setCaption(lua_State* L);
    static int getCaption(lua_State* L);
    static int setFontName(lua_State* L);
    static int getFontName(lua_State* L);
    static int setFontHeight(lua_State* L);
    static int getFontHeight(lua_State* L);
    static int setTextAlign(lua_State* L);
    static int getTextAlign(lua_State* L);
    static int setTextColour(lua_State* L);
    static int getTextColour(lua_State* L);
    static int setCaptionWithReplacing(lua_State* L);
    static int setTextShadowColour(lua_State* L);
    static int getTextShadowColour(lua_State* L);
    static int setTextShadow(lua_State* L);
    static int getTextShadow(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
