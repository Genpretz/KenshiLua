#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class Align
// Source: MyGUI_Align.h struct MyGUI::Align
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_Align.h>

struct lua_State;

namespace KenshiLua
{
class AlignBinding
{
public:
    static void registerBinding(lua_State* L);

    static int isHCenter(lua_State* L);
    static int isVCenter(lua_State* L);
    static int isCenter(lua_State* L);
    static int isLeft(lua_State* L);
    static int isRight(lua_State* L);
    static int isHStretch(lua_State* L);
    static int isTop(lua_State* L);
    static int isBottom(lua_State* L);
    static int isVStretch(lua_State* L);
    static int isStretch(lua_State* L);
    static int isDefault(lua_State* L);
    static int print(lua_State* L);
    static int getValue(lua_State* L);
    static int parse(lua_State* L);
};
} // namespace KenshiLua
