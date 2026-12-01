// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ListBox
// Source: MyGUI_ListBox.h class MyGUI::ListBox
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_ListBox.h>
#include "Bindings/MyGUI/ListBoxBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::ListBox* ListBoxBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::ListBox>(L, idx);
}

// Methods

// MyGUI::ListBox::getTypeName() const -> const std::string &  [MyGUI_ListBox.h:32, inline]
int ListBoxBinding::getTypeName(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ListBox::getTypeName: %s", error.c_str());
}

// MyGUI::ListBox::getItemCount() const -> size_t  [MyGUI_ListBox.h:45, exported]
int ListBoxBinding::getItemCount(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ListBox::getItemCount: %s", error.c_str());
}

// MyGUI::ListBox::insertItemAt(size_t _index, const MyGUI::UString & _name, MyGUI::Any _data = Any::Null) -> void  [MyGUI_ListBox.h:48, exported, args 2]
int ListBoxBinding::insertItemAt(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::UString _name = luaL_checkstring(L, 3);
        self->insertItemAt(_index, _name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::insertItemAt: %s", error.c_str());
}

// MyGUI::ListBox::addItem(const MyGUI::UString & _name, MyGUI::Any _data = Any::Null) -> void  [MyGUI_ListBox.h:51, exported, args 1]
int ListBoxBinding::addItem(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString _name = luaL_checkstring(L, 2);
        self->addItem(_name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::addItem: %s", error.c_str());
}

// MyGUI::ListBox::removeItemAt(size_t _index) -> void  [MyGUI_ListBox.h:54, exported]
int ListBoxBinding::removeItemAt(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->removeItemAt(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::removeItemAt: %s", error.c_str());
}

// MyGUI::ListBox::removeAllItems() -> void  [MyGUI_ListBox.h:57, exported]
int ListBoxBinding::removeAllItems(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeAllItems();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::removeAllItems: %s", error.c_str());
}

// MyGUI::ListBox::swapItemsAt(size_t _index1, size_t _index2) -> void  [MyGUI_ListBox.h:60, exported]
int ListBoxBinding::swapItemsAt(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index1 = (size_t)luaL_checkinteger(L, 2);
        size_t _index2 = (size_t)luaL_checkinteger(L, 3);
        self->swapItemsAt(_index1, _index2);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::swapItemsAt: %s", error.c_str());
}

// MyGUI::ListBox::findItemIndexWith(const MyGUI::UString & _name) -> size_t  [MyGUI_ListBox.h:64, exported]
int ListBoxBinding::findItemIndexWith(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString _name = luaL_checkstring(L, 2);
        size_t result = self->findItemIndexWith(_name);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::findItemIndexWith: %s", error.c_str());
}

// MyGUI::ListBox::getIndexSelected() const -> size_t  [MyGUI_ListBox.h:75, exported]
int ListBoxBinding::getIndexSelected(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getIndexSelected();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::getIndexSelected: %s", error.c_str());
}

// MyGUI::ListBox::setIndexSelected(size_t _index) -> void  [MyGUI_ListBox.h:78, exported]
int ListBoxBinding::setIndexSelected(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->setIndexSelected(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::setIndexSelected: %s", error.c_str());
}

// MyGUI::ListBox::clearIndexSelected() -> void  [MyGUI_ListBox.h:81, exported]
int ListBoxBinding::clearIndexSelected(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->clearIndexSelected();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::clearIndexSelected: %s", error.c_str());
}

// MyGUI::ListBox::clearItemDataAt(size_t _index) -> void  [MyGUI_ListBox.h:95, exported]
int ListBoxBinding::clearItemDataAt(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->clearItemDataAt(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::clearItemDataAt: %s", error.c_str());
}

// MyGUI::ListBox::setItemNameAt(size_t _index, const MyGUI::UString & _name) -> void  [MyGUI_ListBox.h:110, exported]
int ListBoxBinding::setItemNameAt(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::UString _name = luaL_checkstring(L, 3);
        self->setItemNameAt(_index, _name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::setItemNameAt: %s", error.c_str());
}

// MyGUI::ListBox::getItemNameAt(size_t _index) -> const MyGUI::UString &  [MyGUI_ListBox.h:113, exported]
int ListBoxBinding::getItemNameAt(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        const MyGUI::UString& result = self->getItemNameAt(_index);
        lua_pushstring(L, result.asUTF8_c_str());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::getItemNameAt: %s", error.c_str());
}

// MyGUI::ListBox::beginToItemAt(size_t _index) -> void  [MyGUI_ListBox.h:124, exported]
int ListBoxBinding::beginToItemAt(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->beginToItemAt(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::beginToItemAt: %s", error.c_str());
}

// MyGUI::ListBox::beginToItemFirst() -> void  [MyGUI_ListBox.h:127, exported]
int ListBoxBinding::beginToItemFirst(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->beginToItemFirst();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::beginToItemFirst: %s", error.c_str());
}

// MyGUI::ListBox::beginToItemLast() -> void  [MyGUI_ListBox.h:130, exported]
int ListBoxBinding::beginToItemLast(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->beginToItemLast();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::beginToItemLast: %s", error.c_str());
}

// MyGUI::ListBox::beginToItemSelected() -> void  [MyGUI_ListBox.h:133, exported]
int ListBoxBinding::beginToItemSelected(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->beginToItemSelected();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::beginToItemSelected: %s", error.c_str());
}

// MyGUI::ListBox::isItemVisibleAt(size_t _index, bool _fill = true) -> bool  [MyGUI_ListBox.h:146, exported]
int ListBoxBinding::isItemVisibleAt(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            bool _fill = lua_toboolean(L, 3) != 0;
            bool result = self->isItemVisibleAt(_index, _fill);
            lua_pushboolean(L, result ? 1 : 0);
            return 1;
        }
        bool result = self->isItemVisibleAt(_index);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::isItemVisibleAt: %s", error.c_str());
}

// MyGUI::ListBox::isItemSelectedVisible(bool _fill = true) -> bool  [MyGUI_ListBox.h:148, exported]
int ListBoxBinding::isItemSelectedVisible(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool _fill = lua_toboolean(L, 2) != 0;
            bool result = self->isItemSelectedVisible(_fill);
            lua_pushboolean(L, result ? 1 : 0);
            return 1;
        }
        bool result = self->isItemSelectedVisible();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::isItemSelectedVisible: %s", error.c_str());
}

// MyGUI::ListBox::setScrollVisible(bool _visible) -> void  [MyGUI_ListBox.h:152, exported]
int ListBoxBinding::setScrollVisible(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _visible = lua_toboolean(L, 2) != 0;
        self->setScrollVisible(_visible);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::setScrollVisible: %s", error.c_str());
}

// MyGUI::ListBox::setScrollPosition(size_t _position) -> void  [MyGUI_ListBox.h:154, exported]
int ListBoxBinding::setScrollPosition(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _position = (size_t)luaL_checkinteger(L, 2);
        self->setScrollPosition(_position);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::setScrollPosition: %s", error.c_str());
}

// MyGUI::ListBox::setPosition(const MyGUI::IntPoint & _value) -> void  [MyGUI_ListBox.h:164, exported]
static int ListBox_setPosition_0(lua_State* L, MyGUI::ListBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _value = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
        self->setPosition(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::setPosition: %s", error.c_str());
}

// MyGUI::ListBox::setPosition(int _left, int _top) -> void  [MyGUI_ListBox.h:171, exported]
static int ListBox_setPosition_1(lua_State* L, MyGUI::ListBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _left = (int)luaL_checkinteger(L, 2);
        int _top = (int)luaL_checkinteger(L, 3);
        self->setPosition(_left, _top);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::setPosition: %s", error.c_str());
}

// Overloads: setPosition(IntPoint _value) and setPosition(integer _left, integer _top).
int ListBoxBinding::setPosition(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr) return ListBox_setPosition_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return ListBox_setPosition_1(L, self, argc);
    return luaL_error(L, "MyGUI::ListBox::setPosition: no matching overload; expected setPosition(IntPoint _value) or setPosition(integer _left, integer _top)");
}

// MyGUI::ListBox::setSize(const MyGUI::IntSize & _value) -> void  [MyGUI_ListBox.h:166, exported]
static int ListBox_setSize_0(lua_State* L, MyGUI::ListBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _value = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        self->setSize(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::setSize: %s", error.c_str());
}

// MyGUI::ListBox::setSize(int _width, int _height) -> void  [MyGUI_ListBox.h:173, exported]
static int ListBox_setSize_1(lua_State* L, MyGUI::ListBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _width = (int)luaL_checkinteger(L, 2);
        int _height = (int)luaL_checkinteger(L, 3);
        self->setSize(_width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::setSize: %s", error.c_str());
}

// Overloads: setSize(IntSize _value) and setSize(integer _width, integer _height).
int ListBoxBinding::setSize(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return ListBox_setSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return ListBox_setSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::ListBox::setSize: no matching overload; expected setSize(IntSize _value) or setSize(integer _width, integer _height)");
}

// MyGUI::ListBox::setCoord(const MyGUI::IntCoord & _value) -> void  [MyGUI_ListBox.h:168, exported]
static int ListBox_setCoord_0(lua_State* L, MyGUI::ListBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> _value = *checkObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName());
        self->setCoord(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::setCoord: %s", error.c_str());
}

// MyGUI::ListBox::setCoord(int _left, int _top, int _width, int _height) -> void  [MyGUI_ListBox.h:175, exported]
static int ListBox_setCoord_1(lua_State* L, MyGUI::ListBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _left = (int)luaL_checkinteger(L, 2);
        int _top = (int)luaL_checkinteger(L, 3);
        int _width = (int)luaL_checkinteger(L, 4);
        int _height = (int)luaL_checkinteger(L, 5);
        self->setCoord(_left, _top, _width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::setCoord: %s", error.c_str());
}

// Overloads: setCoord(IntCoord _value) and setCoord(integer _left, integer _top, integer _width, integer _height).
int ListBoxBinding::setCoord(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName()) != nullptr) return ListBox_setCoord_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return ListBox_setCoord_1(L, self, argc);
    return luaL_error(L, "MyGUI::ListBox::setCoord: no matching overload; expected setCoord(IntCoord _value) or setCoord(integer _left, integer _top, integer _width, integer _height)");
}

// MyGUI::ListBox::getOptimalHeight() -> int  [MyGUI_ListBox.h:180, exported]
int ListBoxBinding::getOptimalHeight(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getOptimalHeight();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::getOptimalHeight: %s", error.c_str());
}

// MyGUI::ListBox::setActivateOnClick(bool activateOnClick) -> void  [MyGUI_ListBox.h:185, exported]
int ListBoxBinding::setActivateOnClick(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool activateOnClick = lua_toboolean(L, 2) != 0;
        self->setActivateOnClick(activateOnClick);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::setActivateOnClick: %s", error.c_str());
}

// MyGUI::ListBox::getWidgetByIndex(size_t _index) -> MyGUI::Widget *  [MyGUI_ListBox.h:192, exported]
int ListBoxBinding::getWidgetByIndex(lua_State* L)
{
    MyGUI::ListBox* self = ListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::Widget* result = self->getWidgetByIndex(_index);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::getWidgetByIndex: %s", error.c_str());
}

// Statics and constructors

// MyGUI::ListBox::getClassTypeName() -> const std::string &  [MyGUI_ListBox.h:32, inline]
int ListBoxBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::ListBox::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ListBox::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 24: size_t _getItemCount(...) - internal API (underscore prefix)
  line 29: void _addItem(...) - internal API (underscore prefix)
  line 31: void _removeItemAt(...) - internal API (underscore prefix)
  line 32: bool isType(...) - unsupported arg type (std::type_info)
  line 32: bool isType(...) - template method
  line 33: MyGUI::Widget * _getItemAt(...) - internal API (underscore prefix)
  line 38: void _setItemNameAt(...) - internal API (underscore prefix)
  line 39: const MyGUI::UString & _getItemNameAt(...) - internal API (underscore prefix)
  line 44: void _setItemSelected(...) - internal API (underscore prefix)
  line 92: void setItemDataAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 99: ValueType * getItemDataAt(...) - template method
  line 243: void _checkAlign(...) - internal API (underscore prefix)
  line 246: void _setItemFocus(...) - internal API (underscore prefix)
  line 247: void _sendEventChangeScroll(...) - internal API (underscore prefix)
  line 250: size_t _getItemCount(...) - internal API (underscore prefix)
  line 251: void _addItem(...) - internal API (underscore prefix)
  line 252: void _removeItemAt(...) - internal API (underscore prefix)
  line 253: void _setItemNameAt(...) - internal API (underscore prefix)
  line 254: const MyGUI::UString & _getItemNameAt(...) - internal API (underscore prefix)
  line 256: void _resetContainer(...) - internal API (underscore prefix)
  line 48: void insertItemAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 51: void addItem(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
*/

/*
Skipped properties needing manual binding:
  line 200: eventListSelectAccept (MyGUI::EventPair<MyGUI::EventHandle_WidgetSizeT, MyGUI::EventHandle_ListPtrSizeT>) - event (manual on/off)
  line 207: eventListChangePosition (MyGUI::EventPair<MyGUI::EventHandle_WidgetSizeT, MyGUI::EventHandle_ListPtrSizeT>) - event (manual on/off)
  line 214: eventListMouseItemActivate (MyGUI::EventPair<MyGUI::EventHandle_WidgetSizeT, MyGUI::EventHandle_ListPtrSizeT>) - event (manual on/off)
  line 221: eventListMouseItemFocus (MyGUI::EventPair<MyGUI::EventHandle_WidgetSizeT, MyGUI::EventHandle_ListPtrSizeT>) - event (manual on/off)
  line 228: eventListChangeScroll (MyGUI::EventPair<MyGUI::EventHandle_WidgetSizeT, MyGUI::EventHandle_ListPtrSizeT>) - event (manual on/off)
  line 235: eventNotifyItem (MyGUI::EventHandle_ListBoxPtrCIBNotifyCellDataRef) - event (manual on/off)
*/

// Registration

int ListBoxBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.ListBox", (void*)getInstance(L, 1));
}

void ListBoxBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ListBoxBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", ListBoxBinding::getTypeName },
        { "getItemCount", ListBoxBinding::getItemCount },
        { "insertItemAt", ListBoxBinding::insertItemAt },
        { "addItem", ListBoxBinding::addItem },
        { "removeItemAt", ListBoxBinding::removeItemAt },
        { "removeAllItems", ListBoxBinding::removeAllItems },
        { "swapItemsAt", ListBoxBinding::swapItemsAt },
        { "findItemIndexWith", ListBoxBinding::findItemIndexWith },
        { "getIndexSelected", ListBoxBinding::getIndexSelected },
        { "setIndexSelected", ListBoxBinding::setIndexSelected },
        { "clearIndexSelected", ListBoxBinding::clearIndexSelected },
        { "clearItemDataAt", ListBoxBinding::clearItemDataAt },
        { "setItemNameAt", ListBoxBinding::setItemNameAt },
        { "getItemNameAt", ListBoxBinding::getItemNameAt },
        { "beginToItemAt", ListBoxBinding::beginToItemAt },
        { "beginToItemFirst", ListBoxBinding::beginToItemFirst },
        { "beginToItemLast", ListBoxBinding::beginToItemLast },
        { "beginToItemSelected", ListBoxBinding::beginToItemSelected },
        { "isItemVisibleAt", ListBoxBinding::isItemVisibleAt },
        { "isItemSelectedVisible", ListBoxBinding::isItemSelectedVisible },
        { "setScrollVisible", ListBoxBinding::setScrollVisible },
        { "setScrollPosition", ListBoxBinding::setScrollPosition },
        { "setPosition", ListBoxBinding::setPosition },
        { "setSize", ListBoxBinding::setSize },
        { "setCoord", ListBoxBinding::setCoord },
        { "getOptimalHeight", ListBoxBinding::getOptimalHeight },
        { "setActivateOnClick", ListBoxBinding::setActivateOnClick },
        { "getWidgetByIndex", ListBoxBinding::getWidgetByIndex },
        { 0, 0 }
    };

    registerClass(
        L,
        ListBoxBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ListBoxBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.ListBox -> MyGUI.Widget) is wired in Register.cpp
    // setMetatableParent(L, ListBoxBinding::getMetatableName(), WidgetBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.ListBox");
    registerStaticMethod(L, "getClassTypeName", ListBoxBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
