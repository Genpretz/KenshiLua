// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class TabControl
// Source: MyGUI_TabControl.h class MyGUI::TabControl
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_TabControl.h>
#include "Bindings/MyGUI/TabControlBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/TabItemBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::TabControl* TabControlBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::TabControl>(L, idx);
}

// Methods

// MyGUI::TabControl::getTypeName() const -> const std::string &  [MyGUI_TabControl.h:35, inline]
int TabControlBinding::getTypeName(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabControl::getTypeName: %s", error.c_str());
}

// MyGUI::TabControl::setPosition(const MyGUI::IntPoint & _value) -> void  [MyGUI_TabControl.h:59, exported]
static int TabControl_setPosition_0(lua_State* L, MyGUI::TabControl* self, int argc)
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
    return luaL_error(L, "MyGUI::TabControl::setPosition: %s", error.c_str());
}

// MyGUI::TabControl::setPosition(int _left, int _top) -> void  [MyGUI_TabControl.h:66, exported]
static int TabControl_setPosition_1(lua_State* L, MyGUI::TabControl* self, int argc)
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
    return luaL_error(L, "MyGUI::TabControl::setPosition: %s", error.c_str());
}

// Overloads: setPosition(IntPoint _value) and setPosition(integer _left, integer _top).
int TabControlBinding::setPosition(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr) return TabControl_setPosition_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return TabControl_setPosition_1(L, self, argc);
    return luaL_error(L, "MyGUI::TabControl::setPosition: no matching overload; expected setPosition(IntPoint _value) or setPosition(integer _left, integer _top)");
}

// MyGUI::TabControl::setSize(const MyGUI::IntSize & _value) -> void  [MyGUI_TabControl.h:61, exported]
static int TabControl_setSize_0(lua_State* L, MyGUI::TabControl* self, int argc)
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
    return luaL_error(L, "MyGUI::TabControl::setSize: %s", error.c_str());
}

// MyGUI::TabControl::setSize(int _width, int _height) -> void  [MyGUI_TabControl.h:68, exported]
static int TabControl_setSize_1(lua_State* L, MyGUI::TabControl* self, int argc)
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
    return luaL_error(L, "MyGUI::TabControl::setSize: %s", error.c_str());
}

// Overloads: setSize(IntSize _value) and setSize(integer _width, integer _height).
int TabControlBinding::setSize(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return TabControl_setSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return TabControl_setSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::TabControl::setSize: no matching overload; expected setSize(IntSize _value) or setSize(integer _width, integer _height)");
}

// MyGUI::TabControl::setCoord(const MyGUI::IntCoord & _value) -> void  [MyGUI_TabControl.h:63, exported]
static int TabControl_setCoord_0(lua_State* L, MyGUI::TabControl* self, int argc)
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
    return luaL_error(L, "MyGUI::TabControl::setCoord: %s", error.c_str());
}

// MyGUI::TabControl::setCoord(int _left, int _top, int _width, int _height) -> void  [MyGUI_TabControl.h:70, exported]
static int TabControl_setCoord_1(lua_State* L, MyGUI::TabControl* self, int argc)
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
    return luaL_error(L, "MyGUI::TabControl::setCoord: %s", error.c_str());
}

// Overloads: setCoord(IntCoord _value) and setCoord(integer _left, integer _top, integer _width, integer _height).
int TabControlBinding::setCoord(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName()) != nullptr) return TabControl_setCoord_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return TabControl_setCoord_1(L, self, argc);
    return luaL_error(L, "MyGUI::TabControl::setCoord: no matching overload; expected setCoord(IntCoord _value) or setCoord(integer _left, integer _top, integer _width, integer _height)");
}

// MyGUI::TabControl::getItemCount() const -> size_t  [MyGUI_TabControl.h:76, exported]
int TabControlBinding::getItemCount(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabControl::getItemCount: %s", error.c_str());
}

// MyGUI::TabControl::insertItemAt(size_t _index, const MyGUI::UString & _name, MyGUI::Any _data = Any::Null) -> MyGUI::TabItem *  [MyGUI_TabControl.h:79, exported, args 2]
int TabControlBinding::insertItemAt(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::UString _name = luaL_checkstring(L, 3);
        MyGUI::TabItem* result = self->insertItemAt(_index, _name);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::insertItemAt: %s", error.c_str());
}

// MyGUI::TabControl::insertItem(MyGUI::TabItem * _to, const MyGUI::UString & _name, MyGUI::Any _data = Any::Null) -> MyGUI::TabItem *  [MyGUI_TabControl.h:81, exported, args 2]
int TabControlBinding::insertItem(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::TabItem* _to = MyGUIBindings::checkWidget<MyGUI::TabItem>(L, 2);
        MyGUI::UString _name = luaL_checkstring(L, 3);
        MyGUI::TabItem* result = self->insertItem(_to, _name);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::insertItem: %s", error.c_str());
}

// MyGUI::TabControl::addItem(const MyGUI::UString & _name, MyGUI::Any _data = Any::Null) -> MyGUI::TabItem *  [MyGUI_TabControl.h:84, exported, args 1]
int TabControlBinding::addItem(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString _name = luaL_checkstring(L, 2);
        MyGUI::TabItem* result = self->addItem(_name);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::addItem: %s", error.c_str());
}

// MyGUI::TabControl::removeItemAt(size_t _index) -> void  [MyGUI_TabControl.h:87, exported]
int TabControlBinding::removeItemAt(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabControl::removeItemAt: %s", error.c_str());
}

// MyGUI::TabControl::removeItem(MyGUI::TabItem * _item) -> void  [MyGUI_TabControl.h:89, exported]
int TabControlBinding::removeItem(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::TabItem* _item = MyGUIBindings::checkWidget<MyGUI::TabItem>(L, 2);
        self->removeItem(_item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::removeItem: %s", error.c_str());
}

// MyGUI::TabControl::removeAllItems() -> void  [MyGUI_TabControl.h:92, exported]
int TabControlBinding::removeAllItems(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabControl::removeAllItems: %s", error.c_str());
}

// MyGUI::TabControl::getItemAt(size_t _index) -> MyGUI::TabItem *  [MyGUI_TabControl.h:96, exported]
int TabControlBinding::getItemAt(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::TabItem* result = self->getItemAt(_index);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::getItemAt: %s", error.c_str());
}

// MyGUI::TabControl::getItemIndex(MyGUI::TabItem * _item) -> size_t  [MyGUI_TabControl.h:99, exported]
int TabControlBinding::getItemIndex(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::TabItem* _item = MyGUIBindings::checkWidget<MyGUI::TabItem>(L, 2);
        size_t result = self->getItemIndex(_item);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::getItemIndex: %s", error.c_str());
}

// MyGUI::TabControl::findItemIndex(MyGUI::TabItem * _item) -> size_t  [MyGUI_TabControl.h:102, exported]
int TabControlBinding::findItemIndex(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::TabItem* _item = MyGUIBindings::checkWidget<MyGUI::TabItem>(L, 2);
        size_t result = self->findItemIndex(_item);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::findItemIndex: %s", error.c_str());
}

// MyGUI::TabControl::findItemIndexWith(const MyGUI::UString & _name) -> size_t  [MyGUI_TabControl.h:105, exported]
int TabControlBinding::findItemIndexWith(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabControl::findItemIndexWith: %s", error.c_str());
}

// MyGUI::TabControl::findItemWith(const MyGUI::UString & _name) -> MyGUI::TabItem *  [MyGUI_TabControl.h:108, exported]
int TabControlBinding::findItemWith(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString _name = luaL_checkstring(L, 2);
        MyGUI::TabItem* result = self->findItemWith(_name);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::findItemWith: %s", error.c_str());
}

// MyGUI::TabControl::swapItems(size_t _index1, size_t _index2) -> void  [MyGUI_TabControl.h:110, exported]
int TabControlBinding::swapItems(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index1 = (size_t)luaL_checkinteger(L, 2);
        size_t _index2 = (size_t)luaL_checkinteger(L, 3);
        self->swapItems(_index1, _index2);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::swapItems: %s", error.c_str());
}

// MyGUI::TabControl::getIndexSelected() const -> size_t  [MyGUI_TabControl.h:116, exported]
int TabControlBinding::getIndexSelected(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabControl::getIndexSelected: %s", error.c_str());
}

// MyGUI::TabControl::getItemSelected() -> MyGUI::TabItem *  [MyGUI_TabControl.h:119, exported]
int TabControlBinding::getItemSelected(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::TabItem* result = self->getItemSelected();
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::getItemSelected: %s", error.c_str());
}

// MyGUI::TabControl::setIndexSelected(size_t _index) -> void  [MyGUI_TabControl.h:122, exported]
int TabControlBinding::setIndexSelected(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabControl::setIndexSelected: %s", error.c_str());
}

// MyGUI::TabControl::setItemSelected(MyGUI::TabItem * _item) -> void  [MyGUI_TabControl.h:125, exported]
int TabControlBinding::setItemSelected(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::TabItem* _item = MyGUIBindings::checkWidget<MyGUI::TabItem>(L, 2);
        self->setItemSelected(_item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::setItemSelected: %s", error.c_str());
}

// MyGUI::TabControl::clearItemDataAt(size_t _index) -> void  [MyGUI_TabControl.h:137, exported]
int TabControlBinding::clearItemDataAt(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabControl::clearItemDataAt: %s", error.c_str());
}

// MyGUI::TabControl::clearItemData(MyGUI::TabItem * _item) -> void  [MyGUI_TabControl.h:139, exported]
int TabControlBinding::clearItemData(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::TabItem* _item = MyGUIBindings::checkWidget<MyGUI::TabItem>(L, 2);
        self->clearItemData(_item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::clearItemData: %s", error.c_str());
}

// MyGUI::TabControl::setItemNameAt(size_t _index, const MyGUI::UString & _name) -> void  [MyGUI_TabControl.h:160, exported]
int TabControlBinding::setItemNameAt(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabControl::setItemNameAt: %s", error.c_str());
}

// MyGUI::TabControl::setItemName(MyGUI::TabItem * _item, const MyGUI::UString & _name) -> void  [MyGUI_TabControl.h:163, exported]
int TabControlBinding::setItemName(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::TabItem* _item = MyGUIBindings::checkWidget<MyGUI::TabItem>(L, 2);
        MyGUI::UString _name = luaL_checkstring(L, 3);
        self->setItemName(_item, _name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::setItemName: %s", error.c_str());
}

// MyGUI::TabControl::getItemNameAt(size_t _index) -> const MyGUI::UString &  [MyGUI_TabControl.h:166, exported]
int TabControlBinding::getItemNameAt(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabControl::getItemNameAt: %s", error.c_str());
}

// MyGUI::TabControl::getItemName(MyGUI::TabItem * _item) -> const MyGUI::UString &  [MyGUI_TabControl.h:169, exported]
int TabControlBinding::getItemName(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::TabItem* _item = MyGUIBindings::checkWidget<MyGUI::TabItem>(L, 2);
        const MyGUI::UString& result = self->getItemName(_item);
        lua_pushstring(L, result.asUTF8_c_str());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::getItemName: %s", error.c_str());
}

// MyGUI::TabControl::beginToItemAt(size_t _index) -> void  [MyGUI_TabControl.h:176, exported]
int TabControlBinding::beginToItemAt(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabControl::beginToItemAt: %s", error.c_str());
}

// MyGUI::TabControl::beginToItem(MyGUI::TabItem * _item) -> void  [MyGUI_TabControl.h:179, exported]
int TabControlBinding::beginToItem(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::TabItem* _item = MyGUIBindings::checkWidget<MyGUI::TabItem>(L, 2);
        self->beginToItem(_item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::beginToItem: %s", error.c_str());
}

// MyGUI::TabControl::beginToItemFirst() -> void  [MyGUI_TabControl.h:181, exported]
int TabControlBinding::beginToItemFirst(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabControl::beginToItemFirst: %s", error.c_str());
}

// MyGUI::TabControl::beginToItemLast() -> void  [MyGUI_TabControl.h:183, exported]
int TabControlBinding::beginToItemLast(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabControl::beginToItemLast: %s", error.c_str());
}

// MyGUI::TabControl::beginToItemSelected() -> void  [MyGUI_TabControl.h:185, exported]
int TabControlBinding::beginToItemSelected(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabControl::beginToItemSelected: %s", error.c_str());
}

// MyGUI::TabControl::setButtonWidthAt(size_t _index, int _width = DEFAULT) -> void  [MyGUI_TabControl.h:192, exported]
int TabControlBinding::setButtonWidthAt(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            int _width = (int)luaL_checkinteger(L, 3);
            self->setButtonWidthAt(_index, _width);
            return 0;
        }
        self->setButtonWidthAt(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::setButtonWidthAt: %s", error.c_str());
}

// MyGUI::TabControl::setButtonWidth(MyGUI::TabItem * _item, int _width = DEFAULT) -> void  [MyGUI_TabControl.h:194, exported]
int TabControlBinding::setButtonWidth(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        MyGUI::TabItem* _item = MyGUIBindings::checkWidget<MyGUI::TabItem>(L, 2);
        if (argc >= 2)
        {
            int _width = (int)luaL_checkinteger(L, 3);
            self->setButtonWidth(_item, _width);
            return 0;
        }
        self->setButtonWidth(_item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::setButtonWidth: %s", error.c_str());
}

// MyGUI::TabControl::getButtonWidthAt(size_t _index) -> int  [MyGUI_TabControl.h:197, exported]
int TabControlBinding::getButtonWidthAt(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        int result = self->getButtonWidthAt(_index);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::getButtonWidthAt: %s", error.c_str());
}

// MyGUI::TabControl::getButtonWidth(MyGUI::TabItem * _item) -> int  [MyGUI_TabControl.h:199, exported]
int TabControlBinding::getButtonWidth(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::TabItem* _item = MyGUIBindings::checkWidget<MyGUI::TabItem>(L, 2);
        int result = self->getButtonWidth(_item);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::getButtonWidth: %s", error.c_str());
}

// MyGUI::TabControl::setButtonDefaultWidth(int _value) -> void  [MyGUI_TabControl.h:204, exported]
int TabControlBinding::setButtonDefaultWidth(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _value = (int)luaL_checkinteger(L, 2);
        self->setButtonDefaultWidth(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::setButtonDefaultWidth: %s", error.c_str());
}

// MyGUI::TabControl::getButtonDefaultWidth() const -> int  [MyGUI_TabControl.h:206, exported]
int TabControlBinding::getButtonDefaultWidth(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getButtonDefaultWidth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::getButtonDefaultWidth: %s", error.c_str());
}

// MyGUI::TabControl::setButtonAutoWidth(bool _value) -> void  [MyGUI_TabControl.h:209, exported]
int TabControlBinding::setButtonAutoWidth(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setButtonAutoWidth(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::setButtonAutoWidth: %s", error.c_str());
}

// MyGUI::TabControl::getButtonAutoWidth() const -> bool  [MyGUI_TabControl.h:211, exported]
int TabControlBinding::getButtonAutoWidth(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getButtonAutoWidth();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::getButtonAutoWidth: %s", error.c_str());
}

// MyGUI::TabControl::setSmoothShow(bool _value) -> void  [MyGUI_TabControl.h:214, exported]
int TabControlBinding::setSmoothShow(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setSmoothShow(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::setSmoothShow: %s", error.c_str());
}

// MyGUI::TabControl::getSmoothShow() const -> bool  [MyGUI_TabControl.h:216, exported]
int TabControlBinding::getSmoothShow(lua_State* L)
{
    MyGUI::TabControl* self = TabControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getSmoothShow();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::getSmoothShow: %s", error.c_str());
}

// Statics and constructors

// MyGUI::TabControl::getClassTypeName() -> const std::string &  [MyGUI_TabControl.h:35, inline]
int TabControlBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::TabControl::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabControl::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 24: size_t _getItemCount(...) - internal API (underscore prefix)
  line 29: void _addItem(...) - internal API (underscore prefix)
  line 31: void _removeItemAt(...) - internal API (underscore prefix)
  line 33: MyGUI::Widget * _getItemAt(...) - internal API (underscore prefix)
  line 35: bool isType(...) - unsupported arg type (std::type_info)
  line 35: bool isType(...) - template method
  line 38: void _setItemNameAt(...) - internal API (underscore prefix)
  line 39: const MyGUI::UString & _getItemNameAt(...) - internal API (underscore prefix)
  line 44: void _setItemSelected(...) - internal API (underscore prefix)
  line 132: void setItemDataAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 134: void setItemData(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 143: ValueType * getItemDataAt(...) - template method
  line 150: ValueType * getItemData(...) - template method
  line 228: size_t _getItemCount(...) - internal API (underscore prefix)
  line 229: void _addItem(...) - internal API (underscore prefix)
  line 230: void _removeItemAt(...) - internal API (underscore prefix)
  line 231: MyGUI::Widget * _getItemAt(...) - internal API (underscore prefix)
  line 232: void _setItemNameAt(...) - internal API (underscore prefix)
  line 233: const MyGUI::UString & _getItemNameAt(...) - internal API (underscore prefix)
  line 79: MyGUI::TabItem * insertItemAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 81: MyGUI::TabItem * insertItem(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 84: MyGUI::TabItem * addItem(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
*/

/*
Skipped properties needing manual binding:
  line 224: eventTabChangeSelect (MyGUI::EventPair<MyGUI::EventHandle_WidgetSizeT, MyGUI::EventHandle_TabPtrSizeT>) - event (manual on/off)
*/

// Registration

int TabControlBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.TabControl", (void*)getInstance(L, 1));
}

void TabControlBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", TabControlBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", TabControlBinding::getTypeName },
        { "setPosition", TabControlBinding::setPosition },
        { "setSize", TabControlBinding::setSize },
        { "setCoord", TabControlBinding::setCoord },
        { "getItemCount", TabControlBinding::getItemCount },
        { "insertItemAt", TabControlBinding::insertItemAt },
        { "insertItem", TabControlBinding::insertItem },
        { "addItem", TabControlBinding::addItem },
        { "removeItemAt", TabControlBinding::removeItemAt },
        { "removeItem", TabControlBinding::removeItem },
        { "removeAllItems", TabControlBinding::removeAllItems },
        { "getItemAt", TabControlBinding::getItemAt },
        { "getItemIndex", TabControlBinding::getItemIndex },
        { "findItemIndex", TabControlBinding::findItemIndex },
        { "findItemIndexWith", TabControlBinding::findItemIndexWith },
        { "findItemWith", TabControlBinding::findItemWith },
        { "swapItems", TabControlBinding::swapItems },
        { "getIndexSelected", TabControlBinding::getIndexSelected },
        { "getItemSelected", TabControlBinding::getItemSelected },
        { "setIndexSelected", TabControlBinding::setIndexSelected },
        { "setItemSelected", TabControlBinding::setItemSelected },
        { "clearItemDataAt", TabControlBinding::clearItemDataAt },
        { "clearItemData", TabControlBinding::clearItemData },
        { "setItemNameAt", TabControlBinding::setItemNameAt },
        { "setItemName", TabControlBinding::setItemName },
        { "getItemNameAt", TabControlBinding::getItemNameAt },
        { "getItemName", TabControlBinding::getItemName },
        { "beginToItemAt", TabControlBinding::beginToItemAt },
        { "beginToItem", TabControlBinding::beginToItem },
        { "beginToItemFirst", TabControlBinding::beginToItemFirst },
        { "beginToItemLast", TabControlBinding::beginToItemLast },
        { "beginToItemSelected", TabControlBinding::beginToItemSelected },
        { "setButtonWidthAt", TabControlBinding::setButtonWidthAt },
        { "setButtonWidth", TabControlBinding::setButtonWidth },
        { "getButtonWidthAt", TabControlBinding::getButtonWidthAt },
        { "getButtonWidth", TabControlBinding::getButtonWidth },
        { "setButtonDefaultWidth", TabControlBinding::setButtonDefaultWidth },
        { "getButtonDefaultWidth", TabControlBinding::getButtonDefaultWidth },
        { "setButtonAutoWidth", TabControlBinding::setButtonAutoWidth },
        { "getButtonAutoWidth", TabControlBinding::getButtonAutoWidth },
        { "setSmoothShow", TabControlBinding::setSmoothShow },
        { "getSmoothShow", TabControlBinding::getSmoothShow },
        { 0, 0 }
    };

    registerClass(
        L,
        TabControlBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, TabControlBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.TabControl -> MyGUI.Widget) is wired in Register.cpp
    // setMetatableParent(L, TabControlBinding::getMetatableName(), WidgetBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.TabControl");
    registerStaticMethod(L, "getClassTypeName", TabControlBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
