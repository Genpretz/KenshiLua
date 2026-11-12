#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ImageBox
// Source: MyGUI_ImageBox.h class MyGUI::ImageBox
// Model: tools/bindings/models/MyGUI.json
#include <MyGUI_ImageBox.h>

struct lua_State;

namespace KenshiLua
{
class ImageBoxBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.MyGUI.ImageBox"; }
    static void registerBinding(lua_State* L);
    static MyGUI::ImageBox* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getTypeName(lua_State* L);
    static int setImageInfo(lua_State* L);
    static int setImageTexture(lua_State* L);
    static int setImageRect(lua_State* L);
    static int setImageCoord(lua_State* L);
    static int setImageTile(lua_State* L);
    static int setImageIndex(lua_State* L);
    static int getImageIndex(lua_State* L);
    static int getImageSize(lua_State* L);
    static int getItemCount(lua_State* L);
    static int setItemSelect(lua_State* L);
    static int getItemSelect(lua_State* L);
    static int resetItemSelect(lua_State* L);
    static int insertItem(lua_State* L);
    static int addItem(lua_State* L);
    static int setItem(lua_State* L);
    static int deleteItem(lua_State* L);
    static int deleteAllItems(lua_State* L);
    static int addItemFrame(lua_State* L);
    static int insertItemFrame(lua_State* L);
    static int addItemFrameDuplicate(lua_State* L);
    static int insertItemFrameDuplicate(lua_State* L);
    static int deleteItemFrame(lua_State* L);
    static int deleteAllItemFrames(lua_State* L);
    static int setItemFrameRate(lua_State* L);
    static int getItemFrameRate(lua_State* L);
    static int setItemResource(lua_State* L);
    static int setItemGroup(lua_State* L);
    static int setItemName(lua_State* L);
    static int getClassTypeName(lua_State* L);
};
} // namespace KenshiLua
