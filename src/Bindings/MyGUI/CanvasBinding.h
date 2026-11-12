#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class Canvas
// Source: MyGUI_Canvas.h class MyGUI::Canvas
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_Canvas.h>

struct lua_State;

namespace KenshiLua
{
class CanvasBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.Canvas"; }
    static void registerBinding(lua_State* L);
    static MyGUI::Canvas* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int createTexture(lua_State* L);
    static int destroyTexture(lua_State* L);
    static int updateTexture(lua_State* L);
    static int unlock(lua_State* L);
    static int isLocked(lua_State* L);
    static int getTextureRealWidth(lua_State* L);
    static int getTextureRealHeight(lua_State* L);
    static int getTextureRealSize(lua_State* L);
    static int getTextureSrcWidth(lua_State* L);
    static int getTextureSrcHeight(lua_State* L);
    static int getTextureSrcSize(lua_State* L);
    static int getTextureFormat(lua_State* L);
    static int getTextureName(lua_State* L);
    static int setSize(lua_State* L);
    static int setCoord(lua_State* L);
    static int getResizeMode(lua_State* L);
    static int setResizeMode(lua_State* L);
    static int isTextureSrcSize(lua_State* L);
    static int isTextureCreated(lua_State* L);
    static int isTextureManaged(lua_State* L);
    static int setTextureManaged(lua_State* L);
    static int getClassTypeName(lua_State* L);
    static int getDefaultTextureUsage(lua_State* L);
    static int getDefaultTextureFormat(lua_State* L);
};
} // namespace KenshiLua
