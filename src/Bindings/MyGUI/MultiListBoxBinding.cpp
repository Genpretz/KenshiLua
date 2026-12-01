// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class MultiListBox
// Source: MyGUI_MultiListBox.h class MyGUI::MultiListBox
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_MultiListBox.h>
#include "Bindings/MyGUI/MultiListBoxBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::MultiListBox* MultiListBoxBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::MultiListBox>(L, idx);
}

// Methods

// MyGUI::MultiListBox::getTypeName() const -> const std::string &  [MyGUI_MultiListBox.h:38, inline]
int MultiListBoxBinding::getTypeName(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MultiListBox::getTypeName: %s", error.c_str());
}

// MyGUI::MultiListBox::setPosition(const MyGUI::IntPoint & _value) -> void  [MyGUI_MultiListBox.h:44, exported]
static int MultiListBox_setPosition_0(lua_State* L, MyGUI::MultiListBox* self, int argc)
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
    return luaL_error(L, "MyGUI::MultiListBox::setPosition: %s", error.c_str());
}

// MyGUI::MultiListBox::setPosition(int _left, int _top) -> void  [MyGUI_MultiListBox.h:51, exported]
static int MultiListBox_setPosition_1(lua_State* L, MyGUI::MultiListBox* self, int argc)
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
    return luaL_error(L, "MyGUI::MultiListBox::setPosition: %s", error.c_str());
}

// Overloads: setPosition(IntPoint _value) and setPosition(integer _left, integer _top).
int MultiListBoxBinding::setPosition(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr) return MultiListBox_setPosition_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return MultiListBox_setPosition_1(L, self, argc);
    return luaL_error(L, "MyGUI::MultiListBox::setPosition: no matching overload; expected setPosition(IntPoint _value) or setPosition(integer _left, integer _top)");
}

// MyGUI::MultiListBox::setSize(const MyGUI::IntSize & _value) -> void  [MyGUI_MultiListBox.h:46, exported]
static int MultiListBox_setSize_0(lua_State* L, MyGUI::MultiListBox* self, int argc)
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
    return luaL_error(L, "MyGUI::MultiListBox::setSize: %s", error.c_str());
}

// MyGUI::MultiListBox::setSize(int _width, int _height) -> void  [MyGUI_MultiListBox.h:53, exported]
static int MultiListBox_setSize_1(lua_State* L, MyGUI::MultiListBox* self, int argc)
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
    return luaL_error(L, "MyGUI::MultiListBox::setSize: %s", error.c_str());
}

// Overloads: setSize(IntSize _value) and setSize(integer _width, integer _height).
int MultiListBoxBinding::setSize(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return MultiListBox_setSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return MultiListBox_setSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::MultiListBox::setSize: no matching overload; expected setSize(IntSize _value) or setSize(integer _width, integer _height)");
}

// MyGUI::MultiListBox::setCoord(const MyGUI::IntCoord & _value) -> void  [MyGUI_MultiListBox.h:48, exported]
static int MultiListBox_setCoord_0(lua_State* L, MyGUI::MultiListBox* self, int argc)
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
    return luaL_error(L, "MyGUI::MultiListBox::setCoord: %s", error.c_str());
}

// MyGUI::MultiListBox::setCoord(int _left, int _top, int _width, int _height) -> void  [MyGUI_MultiListBox.h:55, exported]
static int MultiListBox_setCoord_1(lua_State* L, MyGUI::MultiListBox* self, int argc)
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
    return luaL_error(L, "MyGUI::MultiListBox::setCoord: %s", error.c_str());
}

// Overloads: setCoord(IntCoord _value) and setCoord(integer _left, integer _top, integer _width, integer _height).
int MultiListBoxBinding::setCoord(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName()) != nullptr) return MultiListBox_setCoord_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return MultiListBox_setCoord_1(L, self, argc);
    return luaL_error(L, "MyGUI::MultiListBox::setCoord: no matching overload; expected setCoord(IntCoord _value) or setCoord(integer _left, integer _top, integer _width, integer _height)");
}

// MyGUI::MultiListBox::getColumnCount() const -> size_t  [MyGUI_MultiListBox.h:63, exported]
int MultiListBoxBinding::getColumnCount(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getColumnCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::getColumnCount: %s", error.c_str());
}

// MyGUI::MultiListBox::insertColumnAt(size_t _column, const MyGUI::UString & _name, int _width = 0, MyGUI::Any _data = Any::Null) -> void  [MyGUI_MultiListBox.h:71, exported, args 3]
int MultiListBoxBinding::insertColumnAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        size_t _column = (size_t)luaL_checkinteger(L, 2);
        MyGUI::UString _name = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            int _width = (int)luaL_checkinteger(L, 4);
            self->insertColumnAt(_column, _name, _width);
            return 0;
        }
        self->insertColumnAt(_column, _name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::insertColumnAt: %s", error.c_str());
}

// MyGUI::MultiListBox::addColumn(const MyGUI::UString & _name, int _width = 0, MyGUI::Any _data = Any::Null) -> void  [MyGUI_MultiListBox.h:78, exported, args 2]
int MultiListBoxBinding::addColumn(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        MyGUI::UString _name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            int _width = (int)luaL_checkinteger(L, 3);
            self->addColumn(_name, _width);
            return 0;
        }
        self->addColumn(_name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::addColumn: %s", error.c_str());
}

// MyGUI::MultiListBox::removeColumnAt(size_t _column) -> void  [MyGUI_MultiListBox.h:81, exported]
int MultiListBoxBinding::removeColumnAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _column = (size_t)luaL_checkinteger(L, 2);
        self->removeColumnAt(_column);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::removeColumnAt: %s", error.c_str());
}

// MyGUI::MultiListBox::removeAllColumns() -> void  [MyGUI_MultiListBox.h:84, exported]
int MultiListBoxBinding::removeAllColumns(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeAllColumns();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::removeAllColumns: %s", error.c_str());
}

// MyGUI::MultiListBox::swapColumnsAt(size_t _index1, size_t _index2) -> void  [MyGUI_MultiListBox.h:87, exported]
int MultiListBoxBinding::swapColumnsAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index1 = (size_t)luaL_checkinteger(L, 2);
        size_t _index2 = (size_t)luaL_checkinteger(L, 3);
        self->swapColumnsAt(_index1, _index2);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::swapColumnsAt: %s", error.c_str());
}

// MyGUI::MultiListBox::setColumnNameAt(size_t _column, const MyGUI::UString & _name) -> void  [MyGUI_MultiListBox.h:96, exported]
int MultiListBoxBinding::setColumnNameAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _column = (size_t)luaL_checkinteger(L, 2);
        MyGUI::UString _name = luaL_checkstring(L, 3);
        self->setColumnNameAt(_column, _name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::setColumnNameAt: %s", error.c_str());
}

// MyGUI::MultiListBox::setColumnWidthAt(size_t _column, int _width) -> void  [MyGUI_MultiListBox.h:108, exported]
int MultiListBoxBinding::setColumnWidthAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _column = (size_t)luaL_checkinteger(L, 2);
        int _width = (int)luaL_checkinteger(L, 3);
        self->setColumnWidthAt(_column, _width);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::setColumnWidthAt: %s", error.c_str());
}

// MyGUI::MultiListBox::getColumnNameAt(size_t _column) -> const MyGUI::UString &  [MyGUI_MultiListBox.h:117, exported]
int MultiListBoxBinding::getColumnNameAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _column = (size_t)luaL_checkinteger(L, 2);
        const MyGUI::UString& result = self->getColumnNameAt(_column);
        lua_pushstring(L, result.asUTF8_c_str());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::getColumnNameAt: %s", error.c_str());
}

// MyGUI::MultiListBox::getColumnWidthAt(size_t _column) -> int  [MyGUI_MultiListBox.h:123, exported]
int MultiListBoxBinding::getColumnWidthAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _column = (size_t)luaL_checkinteger(L, 2);
        int result = self->getColumnWidthAt(_column);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::getColumnWidthAt: %s", error.c_str());
}

// MyGUI::MultiListBox::sortByColumn(size_t _column, bool _backward = false) -> void  [MyGUI_MultiListBox.h:126, exported]
int MultiListBoxBinding::sortByColumn(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        size_t _column = (size_t)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            bool _backward = lua_toboolean(L, 3) != 0;
            self->sortByColumn(_column, _backward);
            return 0;
        }
        self->sortByColumn(_column);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::sortByColumn: %s", error.c_str());
}

// MyGUI::MultiListBox::setColumnResizingPolicyAt(size_t _index, MyGUI::ResizingPolicy _value) -> void  [MyGUI_MultiListBox.h:140, exported]
int MultiListBoxBinding::setColumnResizingPolicyAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::ResizingPolicy _value = MyGUI::ResizingPolicy((MyGUI::ResizingPolicy::Enum)luaL_checkinteger(L, 3));
        self->setColumnResizingPolicyAt(_index, _value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::setColumnResizingPolicyAt: %s", error.c_str());
}

// MyGUI::MultiListBox::clearColumnDataAt(size_t _index) -> void  [MyGUI_MultiListBox.h:149, exported]
int MultiListBoxBinding::clearColumnDataAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->clearColumnDataAt(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::clearColumnDataAt: %s", error.c_str());
}

// MyGUI::MultiListBox::getItemCount() const -> size_t  [MyGUI_MultiListBox.h:170, exported]
int MultiListBoxBinding::getItemCount(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MultiListBox::getItemCount: %s", error.c_str());
}

// MyGUI::MultiListBox::insertItemAt(size_t _index, const MyGUI::UString & _name, MyGUI::Any _data = Any::Null) -> void  [MyGUI_MultiListBox.h:173, exported, args 2]
int MultiListBoxBinding::insertItemAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MultiListBox::insertItemAt: %s", error.c_str());
}

// MyGUI::MultiListBox::addItem(const MyGUI::UString & _name, MyGUI::Any _data = Any::Null) -> void  [MyGUI_MultiListBox.h:176, exported, args 1]
int MultiListBoxBinding::addItem(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MultiListBox::addItem: %s", error.c_str());
}

// MyGUI::MultiListBox::removeItemAt(size_t _index) -> void  [MyGUI_MultiListBox.h:179, exported]
int MultiListBoxBinding::removeItemAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MultiListBox::removeItemAt: %s", error.c_str());
}

// MyGUI::MultiListBox::removeAllItems() -> void  [MyGUI_MultiListBox.h:182, exported]
int MultiListBoxBinding::removeAllItems(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MultiListBox::removeAllItems: %s", error.c_str());
}

// MyGUI::MultiListBox::swapItemsAt(size_t _index1, size_t _index2) -> void  [MyGUI_MultiListBox.h:185, exported]
int MultiListBoxBinding::swapItemsAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MultiListBox::swapItemsAt: %s", error.c_str());
}

// MyGUI::MultiListBox::setItemNameAt(size_t _index, const MyGUI::UString & _name) -> void  [MyGUI_MultiListBox.h:192, exported]
int MultiListBoxBinding::setItemNameAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MultiListBox::setItemNameAt: %s", error.c_str());
}

// MyGUI::MultiListBox::getItemNameAt(size_t _index) -> const MyGUI::UString &  [MyGUI_MultiListBox.h:195, exported]
int MultiListBoxBinding::getItemNameAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MultiListBox::getItemNameAt: %s", error.c_str());
}

// MyGUI::MultiListBox::getIndexSelected() const -> size_t  [MyGUI_MultiListBox.h:202, exported]
int MultiListBoxBinding::getIndexSelected(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MultiListBox::getIndexSelected: %s", error.c_str());
}

// MyGUI::MultiListBox::setIndexSelected(size_t _index) -> void  [MyGUI_MultiListBox.h:205, exported]
int MultiListBoxBinding::setIndexSelected(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MultiListBox::setIndexSelected: %s", error.c_str());
}

// MyGUI::MultiListBox::clearIndexSelected() -> void  [MyGUI_MultiListBox.h:208, exported]
int MultiListBoxBinding::clearIndexSelected(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MultiListBox::clearIndexSelected: %s", error.c_str());
}

// MyGUI::MultiListBox::clearItemDataAt(size_t _index) -> void  [MyGUI_MultiListBox.h:218, exported]
int MultiListBoxBinding::clearItemDataAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MultiListBox::clearItemDataAt: %s", error.c_str());
}

// MyGUI::MultiListBox::setSubItemNameAt(size_t _column, size_t _index, const MyGUI::UString & _name) -> void  [MyGUI_MultiListBox.h:238, exported]
int MultiListBoxBinding::setSubItemNameAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _column = (size_t)luaL_checkinteger(L, 2);
        size_t _index = (size_t)luaL_checkinteger(L, 3);
        MyGUI::UString _name = luaL_checkstring(L, 4);
        self->setSubItemNameAt(_column, _index, _name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::setSubItemNameAt: %s", error.c_str());
}

// MyGUI::MultiListBox::getSubItemNameAt(size_t _column, size_t _index) -> const MyGUI::UString &  [MyGUI_MultiListBox.h:241, exported]
int MultiListBoxBinding::getSubItemNameAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _column = (size_t)luaL_checkinteger(L, 2);
        size_t _index = (size_t)luaL_checkinteger(L, 3);
        const MyGUI::UString& result = self->getSubItemNameAt(_column, _index);
        lua_pushstring(L, result.asUTF8_c_str());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::getSubItemNameAt: %s", error.c_str());
}

// MyGUI::MultiListBox::findSubItemWith(size_t _column, const MyGUI::UString & _name) -> size_t  [MyGUI_MultiListBox.h:244, exported]
int MultiListBoxBinding::findSubItemWith(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _column = (size_t)luaL_checkinteger(L, 2);
        MyGUI::UString _name = luaL_checkstring(L, 3);
        size_t result = self->findSubItemWith(_column, _name);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::findSubItemWith: %s", error.c_str());
}

// MyGUI::MultiListBox::clearSubItemDataAt(size_t _column, size_t _index) -> void  [MyGUI_MultiListBox.h:253, exported]
int MultiListBoxBinding::clearSubItemDataAt(lua_State* L)
{
    MyGUI::MultiListBox* self = MultiListBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _column = (size_t)luaL_checkinteger(L, 2);
        size_t _index = (size_t)luaL_checkinteger(L, 3);
        self->clearSubItemDataAt(_column, _index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::clearSubItemDataAt: %s", error.c_str());
}

// Statics and constructors

// MyGUI::MultiListBox::getClassTypeName() -> const std::string &  [MyGUI_MultiListBox.h:38, inline]
int MultiListBoxBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::MultiListBox::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MultiListBox::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 24: size_t _getItemCount(...) - internal API (underscore prefix)
  line 29: void _addItem(...) - internal API (underscore prefix)
  line 31: void _removeItemAt(...) - internal API (underscore prefix)
  line 33: MyGUI::Widget * _getItemAt(...) - internal API (underscore prefix)
  line 38: void _setItemNameAt(...) - internal API (underscore prefix)
  line 38: bool isType(...) - unsupported arg type (std::type_info)
  line 38: bool isType(...) - template method
  line 39: const MyGUI::UString & _getItemNameAt(...) - internal API (underscore prefix)
  line 44: void _setItemSelected(...) - internal API (underscore prefix)
  line 102: void setColumnName(...) - returns unbound MyGUI type MyGUI::MultiListItem (tier 3)
  line 114: void setColumnWidth(...) - returns unbound MyGUI type MyGUI::MultiListItem (tier 3)
  line 120: const MyGUI::UString & getColumnName(...) - returns unbound MyGUI type MyGUI::MultiListItem (tier 3)
  line 129: size_t getColumnIndex(...) - returns unbound MyGUI type MyGUI::MultiListItem (tier 3)
  line 135: void setColumnResizingPolicy(...) - returns unbound MyGUI type MyGUI::MultiListItem (tier 3)
  line 146: void setColumnDataAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 153: ValueType * getColumnDataAt(...) - template method
  line 215: void setItemDataAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 222: ValueType * getItemDataAt(...) - template method
  line 250: void setSubItemDataAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 257: ValueType * getSubItemDataAt(...) - template method
  line 292: size_t _getItemCount(...) - internal API (underscore prefix)
  line 293: void _addItem(...) - internal API (underscore prefix)
  line 294: void _removeItemAt(...) - internal API (underscore prefix)
  line 295: MyGUI::Widget * _getItemAt(...) - internal API (underscore prefix)
  line 296: void _setItemNameAt(...) - internal API (underscore prefix)
  line 297: const MyGUI::UString & _getItemNameAt(...) - internal API (underscore prefix)
  line 71: void insertColumnAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 78: void addColumn(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 173: void insertItemAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 176: void addItem(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
*/

/*
Skipped properties needing manual binding:
  line 271: eventListSelectAccept (MyGUI::EventPair<MyGUI::EventHandle_WidgetSizeT, MyGUI::EventHandle_MultiListPtrSizeT>) - event (manual on/off)
  line 278: eventListChangePosition (MyGUI::EventPair<MyGUI::EventHandle_WidgetSizeT, MyGUI::EventHandle_MultiListPtrSizeT>) - event (manual on/off)
  line 288: requestOperatorLess (MyGUI::EventHandle_MultiListPtrSizeTCUTFStringRefCUTFStringRefBoolRef) - event (manual on/off)
*/

// Registration

int MultiListBoxBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.MultiListBox", (void*)getInstance(L, 1));
}

void MultiListBoxBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", MultiListBoxBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", MultiListBoxBinding::getTypeName },
        { "setPosition", MultiListBoxBinding::setPosition },
        { "setSize", MultiListBoxBinding::setSize },
        { "setCoord", MultiListBoxBinding::setCoord },
        { "getColumnCount", MultiListBoxBinding::getColumnCount },
        { "insertColumnAt", MultiListBoxBinding::insertColumnAt },
        { "addColumn", MultiListBoxBinding::addColumn },
        { "removeColumnAt", MultiListBoxBinding::removeColumnAt },
        { "removeAllColumns", MultiListBoxBinding::removeAllColumns },
        { "swapColumnsAt", MultiListBoxBinding::swapColumnsAt },
        { "setColumnNameAt", MultiListBoxBinding::setColumnNameAt },
        { "setColumnWidthAt", MultiListBoxBinding::setColumnWidthAt },
        { "getColumnNameAt", MultiListBoxBinding::getColumnNameAt },
        { "getColumnWidthAt", MultiListBoxBinding::getColumnWidthAt },
        { "sortByColumn", MultiListBoxBinding::sortByColumn },
        { "setColumnResizingPolicyAt", MultiListBoxBinding::setColumnResizingPolicyAt },
        { "clearColumnDataAt", MultiListBoxBinding::clearColumnDataAt },
        { "getItemCount", MultiListBoxBinding::getItemCount },
        { "insertItemAt", MultiListBoxBinding::insertItemAt },
        { "addItem", MultiListBoxBinding::addItem },
        { "removeItemAt", MultiListBoxBinding::removeItemAt },
        { "removeAllItems", MultiListBoxBinding::removeAllItems },
        { "swapItemsAt", MultiListBoxBinding::swapItemsAt },
        { "setItemNameAt", MultiListBoxBinding::setItemNameAt },
        { "getItemNameAt", MultiListBoxBinding::getItemNameAt },
        { "getIndexSelected", MultiListBoxBinding::getIndexSelected },
        { "setIndexSelected", MultiListBoxBinding::setIndexSelected },
        { "clearIndexSelected", MultiListBoxBinding::clearIndexSelected },
        { "clearItemDataAt", MultiListBoxBinding::clearItemDataAt },
        { "setSubItemNameAt", MultiListBoxBinding::setSubItemNameAt },
        { "getSubItemNameAt", MultiListBoxBinding::getSubItemNameAt },
        { "findSubItemWith", MultiListBoxBinding::findSubItemWith },
        { "clearSubItemDataAt", MultiListBoxBinding::clearSubItemDataAt },
        { 0, 0 }
    };

    registerClass(
        L,
        MultiListBoxBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, MultiListBoxBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.MultiListBox -> MyGUI.Widget) is wired in Register.cpp
    // setMetatableParent(L, MultiListBoxBinding::getMetatableName(), WidgetBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.MultiListBox");
    registerStaticMethod(L, "getClassTypeName", MultiListBoxBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
