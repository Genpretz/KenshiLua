// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class MenuControl
// Source: MyGUI_MenuControl.h class MyGUI::MenuControl
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_MenuControl.h>
#include "Bindings/MyGUI/MenuControlBinding.h"
#include "Bindings/MyGUI/MenuItemBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::MenuControl* MenuControlBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::MenuControl>(L, idx);
}

// Methods

// MyGUI::MenuControl::getTypeName() const -> const std::string &  [MyGUI_MenuControl.h:35, inline]
int MenuControlBinding::getTypeName(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MenuControl::getTypeName: %s", error.c_str());
}

// MyGUI::MenuControl::setVisible(bool _value) -> void  [MyGUI_MenuControl.h:73, exported]
int MenuControlBinding::setVisible(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setVisible(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::setVisible: %s", error.c_str());
}

// MyGUI::MenuControl::setVisibleSmooth(bool _value) -> void  [MyGUI_MenuControl.h:76, exported]
int MenuControlBinding::setVisibleSmooth(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setVisibleSmooth(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::setVisibleSmooth: %s", error.c_str());
}

// MyGUI::MenuControl::getItemCount() const -> size_t  [MyGUI_MenuControl.h:82, exported]
int MenuControlBinding::getItemCount(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MenuControl::getItemCount: %s", error.c_str());
}

// MyGUI::MenuControl::insertItemAt(size_t _index, const MyGUI::UString & _name, MyGUI::MenuItemType _type = MenuItemType::Normal, const std::string & _id = "", MyGUI::Any _data = Any::Null) -> MyGUI::MenuItem *  [MyGUI_MenuControl.h:85, exported, args 4]
int MenuControlBinding::insertItemAt(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::UString _name = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            MyGUI::MenuItemType _type = MyGUI::MenuItemType((MyGUI::MenuItemType::Enum)luaL_checkinteger(L, 4));
            if (argc >= 4)
            {
                std::string _id = luaL_checkstring(L, 5);
                MyGUI::MenuItem* result = self->insertItemAt(_index, _name, _type, _id);
                MyGUIBindings::pushWidget(L, result);
                return 1;
            }
            MyGUI::MenuItem* result = self->insertItemAt(_index, _name, _type);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::MenuItem* result = self->insertItemAt(_index, _name);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::insertItemAt: %s", error.c_str());
}

// MyGUI::MenuControl::insertItem(MyGUI::MenuItem * _to, const MyGUI::UString & _name, MyGUI::MenuItemType _type = MenuItemType::Normal, const std::string & _id = "", MyGUI::Any _data = Any::Null) -> MyGUI::MenuItem *  [MyGUI_MenuControl.h:87, exported, args 4]
int MenuControlBinding::insertItem(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        MyGUI::MenuItem* _to = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        MyGUI::UString _name = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            MyGUI::MenuItemType _type = MyGUI::MenuItemType((MyGUI::MenuItemType::Enum)luaL_checkinteger(L, 4));
            if (argc >= 4)
            {
                std::string _id = luaL_checkstring(L, 5);
                MyGUI::MenuItem* result = self->insertItem(_to, _name, _type, _id);
                MyGUIBindings::pushWidget(L, result);
                return 1;
            }
            MyGUI::MenuItem* result = self->insertItem(_to, _name, _type);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::MenuItem* result = self->insertItem(_to, _name);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::insertItem: %s", error.c_str());
}

// MyGUI::MenuControl::addItem(const MyGUI::UString & _name, MyGUI::MenuItemType _type = MenuItemType::Normal, const std::string & _id = "", MyGUI::Any _data = Any::Null) -> MyGUI::MenuItem *  [MyGUI_MenuControl.h:90, exported, args 3]
int MenuControlBinding::addItem(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        MyGUI::UString _name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            MyGUI::MenuItemType _type = MyGUI::MenuItemType((MyGUI::MenuItemType::Enum)luaL_checkinteger(L, 3));
            if (argc >= 3)
            {
                std::string _id = luaL_checkstring(L, 4);
                MyGUI::MenuItem* result = self->addItem(_name, _type, _id);
                MyGUIBindings::pushWidget(L, result);
                return 1;
            }
            MyGUI::MenuItem* result = self->addItem(_name, _type);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::MenuItem* result = self->addItem(_name);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::addItem: %s", error.c_str());
}

// MyGUI::MenuControl::removeItemAt(size_t _index) -> void  [MyGUI_MenuControl.h:93, exported]
int MenuControlBinding::removeItemAt(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MenuControl::removeItemAt: %s", error.c_str());
}

// MyGUI::MenuControl::removeItem(MyGUI::MenuItem * _item) -> void  [MyGUI_MenuControl.h:95, exported]
int MenuControlBinding::removeItem(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* _item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        self->removeItem(_item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::removeItem: %s", error.c_str());
}

// MyGUI::MenuControl::removeAllItems() -> void  [MyGUI_MenuControl.h:98, exported]
int MenuControlBinding::removeAllItems(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MenuControl::removeAllItems: %s", error.c_str());
}

// MyGUI::MenuControl::getItemAt(size_t _index) -> MyGUI::MenuItem *  [MyGUI_MenuControl.h:102, exported]
int MenuControlBinding::getItemAt(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::MenuItem* result = self->getItemAt(_index);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getItemAt: %s", error.c_str());
}

// MyGUI::MenuControl::getItemIndex(MyGUI::MenuItem * _item) -> size_t  [MyGUI_MenuControl.h:105, exported]
int MenuControlBinding::getItemIndex(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* _item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        size_t result = self->getItemIndex(_item);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getItemIndex: %s", error.c_str());
}

// MyGUI::MenuControl::findItemIndex(MyGUI::MenuItem * _item) -> size_t  [MyGUI_MenuControl.h:108, exported]
int MenuControlBinding::findItemIndex(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* _item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        size_t result = self->findItemIndex(_item);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::findItemIndex: %s", error.c_str());
}

// MyGUI::MenuControl::findItemWith(const MyGUI::UString & _name) -> MyGUI::MenuItem *  [MyGUI_MenuControl.h:111, exported]
int MenuControlBinding::findItemWith(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString _name = luaL_checkstring(L, 2);
        MyGUI::MenuItem* result = self->findItemWith(_name);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::findItemWith: %s", error.c_str());
}

// MyGUI::MenuControl::clearItemDataAt(size_t _index) -> void  [MyGUI_MenuControl.h:122, exported]
int MenuControlBinding::clearItemDataAt(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MenuControl::clearItemDataAt: %s", error.c_str());
}

// MyGUI::MenuControl::clearItemData(MyGUI::MenuItem * _item) -> void  [MyGUI_MenuControl.h:124, exported]
int MenuControlBinding::clearItemData(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* _item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        self->clearItemData(_item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::clearItemData: %s", error.c_str());
}

// MyGUI::MenuControl::setItemIdAt(size_t _index, const std::string & _id) -> void  [MyGUI_MenuControl.h:141, exported]
int MenuControlBinding::setItemIdAt(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        std::string _id = luaL_checkstring(L, 3);
        self->setItemIdAt(_index, _id);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::setItemIdAt: %s", error.c_str());
}

// MyGUI::MenuControl::setItemId(MyGUI::MenuItem * _item, const std::string & _id) -> void  [MyGUI_MenuControl.h:143, exported]
int MenuControlBinding::setItemId(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* _item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        std::string _id = luaL_checkstring(L, 3);
        self->setItemId(_item, _id);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::setItemId: %s", error.c_str());
}

// MyGUI::MenuControl::getItemIdAt(size_t _index) -> const std::string &  [MyGUI_MenuControl.h:146, exported]
int MenuControlBinding::getItemIdAt(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        const std::string& result = self->getItemIdAt(_index);
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getItemIdAt: %s", error.c_str());
}

// MyGUI::MenuControl::getItemId(MyGUI::MenuItem * _item) -> const std::string &  [MyGUI_MenuControl.h:148, exported]
int MenuControlBinding::getItemId(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* _item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        const std::string& result = self->getItemId(_item);
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getItemId: %s", error.c_str());
}

// MyGUI::MenuControl::getItemById(const std::string & _id) -> MyGUI::MenuItem *  [MyGUI_MenuControl.h:151, exported]
int MenuControlBinding::getItemById(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _id = luaL_checkstring(L, 2);
        MyGUI::MenuItem* result = self->getItemById(_id);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getItemById: %s", error.c_str());
}

// MyGUI::MenuControl::findItemById(const std::string & _id, bool _recursive = false) -> MyGUI::MenuItem *  [MyGUI_MenuControl.h:154, exported]
int MenuControlBinding::findItemById(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        std::string _id = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            bool _recursive = lua_toboolean(L, 3) != 0;
            MyGUI::MenuItem* result = self->findItemById(_id, _recursive);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::MenuItem* result = self->findItemById(_id);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::findItemById: %s", error.c_str());
}

// MyGUI::MenuControl::getItemIndexById(const std::string & _id) -> size_t  [MyGUI_MenuControl.h:157, exported]
int MenuControlBinding::getItemIndexById(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _id = luaL_checkstring(L, 2);
        size_t result = self->getItemIndexById(_id);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getItemIndexById: %s", error.c_str());
}

// MyGUI::MenuControl::setItemNameAt(size_t _index, const MyGUI::UString & _name) -> void  [MyGUI_MenuControl.h:162, exported]
int MenuControlBinding::setItemNameAt(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MenuControl::setItemNameAt: %s", error.c_str());
}

// MyGUI::MenuControl::setItemName(MyGUI::MenuItem * _item, const MyGUI::UString & _name) -> void  [MyGUI_MenuControl.h:164, exported]
int MenuControlBinding::setItemName(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* _item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        MyGUI::UString _name = luaL_checkstring(L, 3);
        self->setItemName(_item, _name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::setItemName: %s", error.c_str());
}

// MyGUI::MenuControl::getItemNameAt(size_t _index) -> const MyGUI::UString &  [MyGUI_MenuControl.h:167, exported]
int MenuControlBinding::getItemNameAt(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MenuControl::getItemNameAt: %s", error.c_str());
}

// MyGUI::MenuControl::getItemName(MyGUI::MenuItem * _item) -> const MyGUI::UString &  [MyGUI_MenuControl.h:169, exported]
int MenuControlBinding::getItemName(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* _item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        const MyGUI::UString& result = self->getItemName(_item);
        lua_pushstring(L, result.asUTF8_c_str());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getItemName: %s", error.c_str());
}

// MyGUI::MenuControl::findItemIndexWith(const MyGUI::UString & _name) -> size_t  [MyGUI_MenuControl.h:172, exported]
int MenuControlBinding::findItemIndexWith(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MenuControl::findItemIndexWith: %s", error.c_str());
}

// MyGUI::MenuControl::setItemChildVisibleAt(size_t _index, bool _visible) -> void  [MyGUI_MenuControl.h:175, exported]
int MenuControlBinding::setItemChildVisibleAt(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        bool _visible = lua_toboolean(L, 3) != 0;
        self->setItemChildVisibleAt(_index, _visible);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::setItemChildVisibleAt: %s", error.c_str());
}

// MyGUI::MenuControl::setItemChildVisible(MyGUI::MenuItem * _item, bool _visible) -> void  [MyGUI_MenuControl.h:177, exported]
int MenuControlBinding::setItemChildVisible(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* _item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        bool _visible = lua_toboolean(L, 3) != 0;
        self->setItemChildVisible(_item, _visible);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::setItemChildVisible: %s", error.c_str());
}

// MyGUI::MenuControl::getItemChildAt(size_t _index) -> MyGUI::MenuControl *  [MyGUI_MenuControl.h:197, exported]
int MenuControlBinding::getItemChildAt(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::MenuControl* result = self->getItemChildAt(_index);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getItemChildAt: %s", error.c_str());
}

// MyGUI::MenuControl::getItemChild(MyGUI::MenuItem * _item) -> MyGUI::MenuControl *  [MyGUI_MenuControl.h:200, exported]
int MenuControlBinding::getItemChild(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* _item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        MyGUI::MenuControl* result = self->getItemChild(_item);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getItemChild: %s", error.c_str());
}

// MyGUI::MenuControl::createItemChildAt(size_t _index) -> MyGUI::MenuControl *  [MyGUI_MenuControl.h:203, exported]
int MenuControlBinding::createItemChildAt(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::MenuControl* result = self->createItemChildAt(_index);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::createItemChildAt: %s", error.c_str());
}

// MyGUI::MenuControl::createItemChild(MyGUI::MenuItem * _item) -> MyGUI::MenuControl *  [MyGUI_MenuControl.h:206, exported]
int MenuControlBinding::createItemChild(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* _item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        MyGUI::MenuControl* result = self->createItemChild(_item);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::createItemChild: %s", error.c_str());
}

// MyGUI::MenuControl::removeItemChildAt(size_t _index) -> void  [MyGUI_MenuControl.h:209, exported]
int MenuControlBinding::removeItemChildAt(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->removeItemChildAt(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::removeItemChildAt: %s", error.c_str());
}

// MyGUI::MenuControl::removeItemChild(MyGUI::MenuItem * _item) -> void  [MyGUI_MenuControl.h:212, exported]
int MenuControlBinding::removeItemChild(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* _item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        self->removeItemChild(_item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::removeItemChild: %s", error.c_str());
}

// MyGUI::MenuControl::getItemTypeAt(size_t _index) -> MyGUI::MenuItemType  [MyGUI_MenuControl.h:216, exported]
int MenuControlBinding::getItemTypeAt(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::MenuItemType result = self->getItemTypeAt(_index);
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getItemTypeAt: %s", error.c_str());
}

// MyGUI::MenuControl::getItemType(MyGUI::MenuItem * _item) -> MyGUI::MenuItemType  [MyGUI_MenuControl.h:219, exported]
int MenuControlBinding::getItemType(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* _item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        MyGUI::MenuItemType result = self->getItemType(_item);
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getItemType: %s", error.c_str());
}

// MyGUI::MenuControl::setItemTypeAt(size_t _index, MyGUI::MenuItemType _type) -> void  [MyGUI_MenuControl.h:222, exported]
int MenuControlBinding::setItemTypeAt(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::MenuItemType _type = MyGUI::MenuItemType((MyGUI::MenuItemType::Enum)luaL_checkinteger(L, 3));
        self->setItemTypeAt(_index, _type);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::setItemTypeAt: %s", error.c_str());
}

// MyGUI::MenuControl::setItemType(MyGUI::MenuItem * _item, MyGUI::MenuItemType _type) -> void  [MyGUI_MenuControl.h:224, exported]
int MenuControlBinding::setItemType(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* _item = MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, 2);
        MyGUI::MenuItemType _type = MyGUI::MenuItemType((MyGUI::MenuItemType::Enum)luaL_checkinteger(L, 3));
        self->setItemType(_item, _type);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::setItemType: %s", error.c_str());
}

// MyGUI::MenuControl::setPopupAccept(bool _value) -> void  [MyGUI_MenuControl.h:227, exported]
int MenuControlBinding::setPopupAccept(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setPopupAccept(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::setPopupAccept: %s", error.c_str());
}

// MyGUI::MenuControl::getPopupAccept() const -> bool  [MyGUI_MenuControl.h:229, exported]
int MenuControlBinding::getPopupAccept(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getPopupAccept();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getPopupAccept: %s", error.c_str());
}

// MyGUI::MenuControl::getMenuItemParent() -> MyGUI::MenuItem *  [MyGUI_MenuControl.h:232, exported]
int MenuControlBinding::getMenuItemParent(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItem* result = self->getMenuItemParent();
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getMenuItemParent: %s", error.c_str());
}

// MyGUI::MenuControl::setVerticalAlignment(bool _value) -> void  [MyGUI_MenuControl.h:235, exported]
int MenuControlBinding::setVerticalAlignment(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setVerticalAlignment(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::setVerticalAlignment: %s", error.c_str());
}

// MyGUI::MenuControl::getVerticalAlignment() const -> bool  [MyGUI_MenuControl.h:237, exported]
int MenuControlBinding::getVerticalAlignment(lua_State* L)
{
    MyGUI::MenuControl* self = MenuControlBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getVerticalAlignment();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getVerticalAlignment: %s", error.c_str());
}

// Statics and constructors

// MyGUI::MenuControl::getClassTypeName() -> const std::string &  [MyGUI_MenuControl.h:35, inline]
int MenuControlBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::MenuControl::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuControl::getClassTypeName: %s", error.c_str());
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
  line 117: void setItemDataAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 119: void setItemData(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 128: ValueType * getItemDataAt(...) - template method
  line 135: ValueType * getItemData(...) - template method
  line 184: Type * createItemChildTAt(...) - template method
  line 191: Type * createItemChildT(...) - template method
  line 256: void _notifyDeleteItem(...) - internal API (underscore prefix)
  line 257: void _notifyDeletePopup(...) - internal API (underscore prefix)
  line 258: void _notifyUpdateName(...) - internal API (underscore prefix)
  line 259: void _wrapItemChild(...) - internal API (underscore prefix)
  line 262: size_t _getItemCount(...) - internal API (underscore prefix)
  line 263: void _addItem(...) - internal API (underscore prefix)
  line 264: void _removeItemAt(...) - internal API (underscore prefix)
  line 265: MyGUI::Widget * _getItemAt(...) - internal API (underscore prefix)
  line 266: void _setItemNameAt(...) - internal API (underscore prefix)
  line 267: const MyGUI::UString & _getItemNameAt(...) - internal API (underscore prefix)
  line 268: void _setItemSelected(...) - internal API (underscore prefix)
  line 270: void _updateItems(...) - internal API (underscore prefix)
  line 271: void _updateSizeForEmpty(...) - internal API (underscore prefix)
  line 85: MyGUI::MenuItem * insertItemAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 87: MyGUI::MenuItem * insertItem(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 90: MyGUI::MenuItem * addItem(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
*/

/*
Skipped properties needing manual binding:
  line 246: eventMenuCtrlAccept (MyGUI::EventHandle_MenuCtrlPtrMenuItemPtr) - event (manual on/off)
  line 252: eventMenuCtrlClose (MyGUI::EventHandle_MenuCtrlPtr) - event (manual on/off)
*/

// Registration

int MenuControlBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.MenuControl", (void*)getInstance(L, 1));
}

void MenuControlBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", MenuControlBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", MenuControlBinding::getTypeName },
        { "setVisible", MenuControlBinding::setVisible },
        { "setVisibleSmooth", MenuControlBinding::setVisibleSmooth },
        { "getItemCount", MenuControlBinding::getItemCount },
        { "insertItemAt", MenuControlBinding::insertItemAt },
        { "insertItem", MenuControlBinding::insertItem },
        { "addItem", MenuControlBinding::addItem },
        { "removeItemAt", MenuControlBinding::removeItemAt },
        { "removeItem", MenuControlBinding::removeItem },
        { "removeAllItems", MenuControlBinding::removeAllItems },
        { "getItemAt", MenuControlBinding::getItemAt },
        { "getItemIndex", MenuControlBinding::getItemIndex },
        { "findItemIndex", MenuControlBinding::findItemIndex },
        { "findItemWith", MenuControlBinding::findItemWith },
        { "clearItemDataAt", MenuControlBinding::clearItemDataAt },
        { "clearItemData", MenuControlBinding::clearItemData },
        { "setItemIdAt", MenuControlBinding::setItemIdAt },
        { "setItemId", MenuControlBinding::setItemId },
        { "getItemIdAt", MenuControlBinding::getItemIdAt },
        { "getItemId", MenuControlBinding::getItemId },
        { "getItemById", MenuControlBinding::getItemById },
        { "findItemById", MenuControlBinding::findItemById },
        { "getItemIndexById", MenuControlBinding::getItemIndexById },
        { "setItemNameAt", MenuControlBinding::setItemNameAt },
        { "setItemName", MenuControlBinding::setItemName },
        { "getItemNameAt", MenuControlBinding::getItemNameAt },
        { "getItemName", MenuControlBinding::getItemName },
        { "findItemIndexWith", MenuControlBinding::findItemIndexWith },
        { "setItemChildVisibleAt", MenuControlBinding::setItemChildVisibleAt },
        { "setItemChildVisible", MenuControlBinding::setItemChildVisible },
        { "getItemChildAt", MenuControlBinding::getItemChildAt },
        { "getItemChild", MenuControlBinding::getItemChild },
        { "createItemChildAt", MenuControlBinding::createItemChildAt },
        { "createItemChild", MenuControlBinding::createItemChild },
        { "removeItemChildAt", MenuControlBinding::removeItemChildAt },
        { "removeItemChild", MenuControlBinding::removeItemChild },
        { "getItemTypeAt", MenuControlBinding::getItemTypeAt },
        { "getItemType", MenuControlBinding::getItemType },
        { "setItemTypeAt", MenuControlBinding::setItemTypeAt },
        { "setItemType", MenuControlBinding::setItemType },
        { "setPopupAccept", MenuControlBinding::setPopupAccept },
        { "getPopupAccept", MenuControlBinding::getPopupAccept },
        { "getMenuItemParent", MenuControlBinding::getMenuItemParent },
        { "setVerticalAlignment", MenuControlBinding::setVerticalAlignment },
        { "getVerticalAlignment", MenuControlBinding::getVerticalAlignment },
        { 0, 0 }
    };

    registerClass(
        L,
        MenuControlBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, MenuControlBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.MenuControl -> MyGUI.Widget) is wired in Register.cpp
    // setMetatableParent(L, MenuControlBinding::getMetatableName(), WidgetBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.MenuControl");
    registerStaticMethod(L, "getClassTypeName", MenuControlBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
