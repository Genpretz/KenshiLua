// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ImageBox
// Source: MyGUI_ImageBox.h class MyGUI::ImageBox
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_ImageBox.h>
#include "Bindings/MyGUI/ImageBoxBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntRectBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::ImageBox* ImageBoxBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::ImageBox>(L, idx);
}

// Methods

// MyGUI::ImageBox::getTypeName() const -> const std::string &  [MyGUI_ImageBox.h:25, inline]
int ImageBoxBinding::getTypeName(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const std::string& result = self->getTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::getTypeName: %s", error.c_str());
}

// MyGUI::ImageBox::setImageInfo(const std::string & _texture, const MyGUI::IntCoord & _coord, const MyGUI::IntSize & _tile) -> void  [MyGUI_ImageBox.h:39, exported]
int ImageBoxBinding::setImageInfo(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _texture = luaL_checkstring(L, 2);
        MyGUI::types::TCoord<int> _coord = *checkObject<MyGUI::types::TCoord<int> >(L, 3, IntCoordBinding::getMetatableName());
        MyGUI::types::TSize<int> _tile = *checkObject<MyGUI::types::TSize<int> >(L, 4, IntSizeBinding::getMetatableName());
        self->setImageInfo(_texture, _coord, _tile);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::setImageInfo: %s", error.c_str());
}

// MyGUI::ImageBox::setImageTexture(const std::string & _value) -> void  [MyGUI_ImageBox.h:44, exported]
int ImageBoxBinding::setImageTexture(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 2);
        self->setImageTexture(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::setImageTexture: %s", error.c_str());
}

// MyGUI::ImageBox::setImageRect(const MyGUI::IntRect & _value) -> void  [MyGUI_ImageBox.h:47, exported]
int ImageBoxBinding::setImageRect(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<int> _value = *checkObject<MyGUI::types::TRect<int> >(L, 2, IntRectBinding::getMetatableName());
        self->setImageRect(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::setImageRect: %s", error.c_str());
}

// MyGUI::ImageBox::setImageCoord(const MyGUI::IntCoord & _value) -> void  [MyGUI_ImageBox.h:50, exported]
int ImageBoxBinding::setImageCoord(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> _value = *checkObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName());
        self->setImageCoord(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::setImageCoord: %s", error.c_str());
}

// MyGUI::ImageBox::setImageTile(const MyGUI::IntSize & _value) -> void  [MyGUI_ImageBox.h:53, exported]
int ImageBoxBinding::setImageTile(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _value = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        self->setImageTile(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::setImageTile: %s", error.c_str());
}

// MyGUI::ImageBox::setImageIndex(size_t _index) -> void  [MyGUI_ImageBox.h:67, exported]
int ImageBoxBinding::setImageIndex(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->setImageIndex(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::setImageIndex: %s", error.c_str());
}

// MyGUI::ImageBox::getImageIndex() const -> size_t  [MyGUI_ImageBox.h:69, exported]
int ImageBoxBinding::getImageIndex(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getImageIndex();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::getImageIndex: %s", error.c_str());
}

// MyGUI::ImageBox::getImageSize() const -> MyGUI::IntSize  [MyGUI_ImageBox.h:72, exported]
int ImageBoxBinding::getImageSize(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> result = self->getImageSize();
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::getImageSize: %s", error.c_str());
}

// MyGUI::ImageBox::getItemCount() const -> size_t  [MyGUI_ImageBox.h:79, exported]
int ImageBoxBinding::getItemCount(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getItemCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::getItemCount: %s", error.c_str());
}

// MyGUI::ImageBox::setItemSelect(size_t _index) -> void  [MyGUI_ImageBox.h:82, exported]
int ImageBoxBinding::setItemSelect(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->setItemSelect(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::setItemSelect: %s", error.c_str());
}

// MyGUI::ImageBox::getItemSelect() const -> size_t  [MyGUI_ImageBox.h:84, exported]
int ImageBoxBinding::getItemSelect(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getItemSelect();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::getItemSelect: %s", error.c_str());
}

// MyGUI::ImageBox::resetItemSelect() -> void  [MyGUI_ImageBox.h:86, exported]
int ImageBoxBinding::resetItemSelect(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->resetItemSelect();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::resetItemSelect: %s", error.c_str());
}

// MyGUI::ImageBox::insertItem(size_t _index, const MyGUI::IntCoord & _item) -> void  [MyGUI_ImageBox.h:89, exported]
int ImageBoxBinding::insertItem(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::types::TCoord<int> _item = *checkObject<MyGUI::types::TCoord<int> >(L, 3, IntCoordBinding::getMetatableName());
        self->insertItem(_index, _item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::insertItem: %s", error.c_str());
}

// MyGUI::ImageBox::addItem(const MyGUI::IntCoord & _item) -> void  [MyGUI_ImageBox.h:91, exported]
int ImageBoxBinding::addItem(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> _item = *checkObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName());
        self->addItem(_item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::addItem: %s", error.c_str());
}

// MyGUI::ImageBox::setItem(size_t _index, const MyGUI::IntCoord & _item) -> void  [MyGUI_ImageBox.h:93, exported]
int ImageBoxBinding::setItem(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::types::TCoord<int> _item = *checkObject<MyGUI::types::TCoord<int> >(L, 3, IntCoordBinding::getMetatableName());
        self->setItem(_index, _item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::setItem: %s", error.c_str());
}

// MyGUI::ImageBox::deleteItem(size_t _index) -> void  [MyGUI_ImageBox.h:96, exported]
int ImageBoxBinding::deleteItem(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->deleteItem(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::deleteItem: %s", error.c_str());
}

// MyGUI::ImageBox::deleteAllItems() -> void  [MyGUI_ImageBox.h:98, exported]
int ImageBoxBinding::deleteAllItems(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->deleteAllItems();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::deleteAllItems: %s", error.c_str());
}

// MyGUI::ImageBox::addItemFrame(size_t _index, const MyGUI::IntCoord & _item) -> void  [MyGUI_ImageBox.h:105, exported]
int ImageBoxBinding::addItemFrame(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::types::TCoord<int> _item = *checkObject<MyGUI::types::TCoord<int> >(L, 3, IntCoordBinding::getMetatableName());
        self->addItemFrame(_index, _item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::addItemFrame: %s", error.c_str());
}

// MyGUI::ImageBox::insertItemFrame(size_t _index, size_t _indexFrame, const MyGUI::IntCoord & _item) -> void  [MyGUI_ImageBox.h:112, exported]
int ImageBoxBinding::insertItemFrame(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        size_t _indexFrame = (size_t)luaL_checkinteger(L, 3);
        MyGUI::types::TCoord<int> _item = *checkObject<MyGUI::types::TCoord<int> >(L, 4, IntCoordBinding::getMetatableName());
        self->insertItemFrame(_index, _indexFrame, _item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::insertItemFrame: %s", error.c_str());
}

// MyGUI::ImageBox::addItemFrameDuplicate(size_t _index, size_t _indexSourceFrame) -> void  [MyGUI_ImageBox.h:118, exported]
int ImageBoxBinding::addItemFrameDuplicate(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        size_t _indexSourceFrame = (size_t)luaL_checkinteger(L, 3);
        self->addItemFrameDuplicate(_index, _indexSourceFrame);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::addItemFrameDuplicate: %s", error.c_str());
}

// MyGUI::ImageBox::insertItemFrameDuplicate(size_t _index, size_t _indexFrame, size_t _indexSourceFrame) -> void  [MyGUI_ImageBox.h:125, exported]
int ImageBoxBinding::insertItemFrameDuplicate(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        size_t _indexFrame = (size_t)luaL_checkinteger(L, 3);
        size_t _indexSourceFrame = (size_t)luaL_checkinteger(L, 4);
        self->insertItemFrameDuplicate(_index, _indexFrame, _indexSourceFrame);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::insertItemFrameDuplicate: %s", error.c_str());
}

// MyGUI::ImageBox::deleteItemFrame(size_t _index, size_t _indexFrame) -> void  [MyGUI_ImageBox.h:138, exported]
int ImageBoxBinding::deleteItemFrame(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        size_t _indexFrame = (size_t)luaL_checkinteger(L, 3);
        self->deleteItemFrame(_index, _indexFrame);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::deleteItemFrame: %s", error.c_str());
}

// MyGUI::ImageBox::deleteAllItemFrames(size_t _index) -> void  [MyGUI_ImageBox.h:143, exported]
int ImageBoxBinding::deleteAllItemFrames(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->deleteAllItemFrames(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::deleteAllItemFrames: %s", error.c_str());
}

// MyGUI::ImageBox::setItemFrameRate(size_t _index, float _rate) -> void  [MyGUI_ImageBox.h:149, exported]
int ImageBoxBinding::setItemFrameRate(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        float _rate = (float)luaL_checknumber(L, 3);
        self->setItemFrameRate(_index, _rate);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::setItemFrameRate: %s", error.c_str());
}

// MyGUI::ImageBox::getItemFrameRate(size_t _index) -> float  [MyGUI_ImageBox.h:154, exported]
int ImageBoxBinding::getItemFrameRate(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        float result = self->getItemFrameRate(_index);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::getItemFrameRate: %s", error.c_str());
}

// MyGUI::ImageBox::setItemResource(const std::string & _name) -> bool  [MyGUI_ImageBox.h:164, exported]
int ImageBoxBinding::setItemResource(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _name = luaL_checkstring(L, 2);
        bool result = self->setItemResource(_name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::setItemResource: %s", error.c_str());
}

// MyGUI::ImageBox::setItemGroup(const std::string & _value) -> void  [MyGUI_ImageBox.h:167, exported]
int ImageBoxBinding::setItemGroup(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 2);
        self->setItemGroup(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::setItemGroup: %s", error.c_str());
}

// MyGUI::ImageBox::setItemName(const std::string & _value) -> void  [MyGUI_ImageBox.h:169, exported]
int ImageBoxBinding::setItemName(lua_State* L)
{
    MyGUI::ImageBox* self = ImageBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 2);
        self->setItemName(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::setItemName: %s", error.c_str());
}

// Statics and constructors

// MyGUI::ImageBox::getClassTypeName() -> const std::string &  [MyGUI_ImageBox.h:25, inline]
int ImageBoxBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::ImageBox::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ImageBox::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 25: bool isType(...) - unsupported arg type (std::type_info)
  line 25: bool isType(...) - template method
  line 132: void setItemFrame(...) - not exported from MyGUIEngine_x64
  line 174: void setItemResourcePtr(...) - returns unbound MyGUI type MyGUI::ResourceImageSetPtr (tier 3)
  line 176: void setItemResourceInfo(...) - returns unbound MyGUI type MyGUI::ImageIndexInfo (tier 3)
  line 179: MyGUI::ResourceImageSetPtr getItemResource(...) - returns unbound MyGUI type MyGUI::ResourceImageSetPtr (tier 3)
  line 181: void setItemResourceInfo(...) - returns unbound MyGUI type MyGUI::ResourceImageSetPtr (tier 3)
*/

// Registration

int ImageBoxBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.ImageBox", (void*)getInstance(L, 1));
}

void ImageBoxBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ImageBoxBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", ImageBoxBinding::getTypeName },
        { "setImageInfo", ImageBoxBinding::setImageInfo },
        { "setImageTexture", ImageBoxBinding::setImageTexture },
        { "setImageRect", ImageBoxBinding::setImageRect },
        { "setImageCoord", ImageBoxBinding::setImageCoord },
        { "setImageTile", ImageBoxBinding::setImageTile },
        { "setImageIndex", ImageBoxBinding::setImageIndex },
        { "getImageIndex", ImageBoxBinding::getImageIndex },
        { "getImageSize", ImageBoxBinding::getImageSize },
        { "getItemCount", ImageBoxBinding::getItemCount },
        { "setItemSelect", ImageBoxBinding::setItemSelect },
        { "getItemSelect", ImageBoxBinding::getItemSelect },
        { "resetItemSelect", ImageBoxBinding::resetItemSelect },
        { "insertItem", ImageBoxBinding::insertItem },
        { "addItem", ImageBoxBinding::addItem },
        { "setItem", ImageBoxBinding::setItem },
        { "deleteItem", ImageBoxBinding::deleteItem },
        { "deleteAllItems", ImageBoxBinding::deleteAllItems },
        { "addItemFrame", ImageBoxBinding::addItemFrame },
        { "insertItemFrame", ImageBoxBinding::insertItemFrame },
        { "addItemFrameDuplicate", ImageBoxBinding::addItemFrameDuplicate },
        { "insertItemFrameDuplicate", ImageBoxBinding::insertItemFrameDuplicate },
        { "deleteItemFrame", ImageBoxBinding::deleteItemFrame },
        { "deleteAllItemFrames", ImageBoxBinding::deleteAllItemFrames },
        { "setItemFrameRate", ImageBoxBinding::setItemFrameRate },
        { "getItemFrameRate", ImageBoxBinding::getItemFrameRate },
        { "setItemResource", ImageBoxBinding::setItemResource },
        { "setItemGroup", ImageBoxBinding::setItemGroup },
        { "setItemName", ImageBoxBinding::setItemName },
        { 0, 0 }
    };

    registerClass(
        L,
        ImageBoxBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ImageBoxBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.ImageBox -> MyGUI.Widget) is wired in Register.cpp
    // setMetatableParent(L, ImageBoxBinding::getMetatableName(), WidgetBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.ImageBox");
    registerStaticMethod(L, "getClassTypeName", ImageBoxBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
