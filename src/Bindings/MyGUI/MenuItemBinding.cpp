// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class MenuItem
// Source: MyGUI_MenuItem.h class MyGUI::MenuItem
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_MenuItem.h>
#include "Bindings/MyGUI/MenuItemBinding.h"
#include "Bindings/MyGUI/ButtonBinding.h"
#include "Bindings/MyGUI/MenuControlBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::MenuItem* MenuItemBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::MenuItem>(L, idx);
}

// Methods

// MyGUI::MenuItem::getTypeName() const -> const std::string &  [MyGUI_MenuItem.h:26, inline]
int MenuItemBinding::getTypeName(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MenuItem::getTypeName: %s", error.c_str());
}

// MyGUI::MenuItem::setCaption(const MyGUI::UString & _value) -> void  [MyGUI_MenuItem.h:32, exported]
int MenuItemBinding::setCaption(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString _value = luaL_checkstring(L, 2);
        self->setCaption(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::setCaption: %s", error.c_str());
}

// MyGUI::MenuItem::setFontName(const std::string & _value) -> void  [MyGUI_MenuItem.h:35, exported]
int MenuItemBinding::setFontName(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 2);
        self->setFontName(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::setFontName: %s", error.c_str());
}

// MyGUI::MenuItem::setFontHeight(int _value) -> void  [MyGUI_MenuItem.h:38, exported]
int MenuItemBinding::setFontHeight(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _value = (int)luaL_checkinteger(L, 2);
        self->setFontHeight(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::setFontHeight: %s", error.c_str());
}

// MyGUI::MenuItem::setItemName(const MyGUI::UString & _value) -> void  [MyGUI_MenuItem.h:41, exported]
int MenuItemBinding::setItemName(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString _value = luaL_checkstring(L, 2);
        self->setItemName(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::setItemName: %s", error.c_str());
}

// MyGUI::MenuItem::getItemName() -> const MyGUI::UString &  [MyGUI_MenuItem.h:43, exported]
int MenuItemBinding::getItemName(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const MyGUI::UString& result = self->getItemName();
        lua_pushstring(L, result.asUTF8_c_str());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::getItemName: %s", error.c_str());
}

// MyGUI::MenuItem::removeItem() -> void  [MyGUI_MenuItem.h:56, exported]
int MenuItemBinding::removeItem(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeItem();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::removeItem: %s", error.c_str());
}

// MyGUI::MenuItem::setItemId(const std::string & _value) -> void  [MyGUI_MenuItem.h:59, exported]
int MenuItemBinding::setItemId(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 2);
        self->setItemId(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::setItemId: %s", error.c_str());
}

// MyGUI::MenuItem::getItemId() -> const std::string &  [MyGUI_MenuItem.h:61, exported]
int MenuItemBinding::getItemId(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const std::string& result = self->getItemId();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::getItemId: %s", error.c_str());
}

// MyGUI::MenuItem::getItemIndex() -> size_t  [MyGUI_MenuItem.h:64, exported]
int MenuItemBinding::getItemIndex(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getItemIndex();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::getItemIndex: %s", error.c_str());
}

// MyGUI::MenuItem::createItemChild() -> MyGUI::MenuControl *  [MyGUI_MenuItem.h:67, exported]
int MenuItemBinding::createItemChild(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuControl* result = self->createItemChild();
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::createItemChild: %s", error.c_str());
}

// MyGUI::MenuItem::setItemType(MyGUI::MenuItemType _value) -> void  [MyGUI_MenuItem.h:77, exported]
int MenuItemBinding::setItemType(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItemType _value = MyGUI::MenuItemType((MyGUI::MenuItemType::Enum)luaL_checkinteger(L, 2));
        self->setItemType(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::setItemType: %s", error.c_str());
}

// MyGUI::MenuItem::getItemType() -> MyGUI::MenuItemType  [MyGUI_MenuItem.h:79, exported]
int MenuItemBinding::getItemType(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuItemType result = self->getItemType();
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::getItemType: %s", error.c_str());
}

// MyGUI::MenuItem::setItemChildVisible(bool _value) -> void  [MyGUI_MenuItem.h:82, exported]
int MenuItemBinding::setItemChildVisible(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setItemChildVisible(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::setItemChildVisible: %s", error.c_str());
}

// MyGUI::MenuItem::getMenuCtrlParent() -> MyGUI::MenuControl *  [MyGUI_MenuItem.h:85, exported]
int MenuItemBinding::getMenuCtrlParent(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuControl* result = self->getMenuCtrlParent();
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::getMenuCtrlParent: %s", error.c_str());
}

// MyGUI::MenuItem::getItemChild() -> MyGUI::MenuControl *  [MyGUI_MenuItem.h:88, exported]
int MenuItemBinding::getItemChild(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MenuControl* result = self->getItemChild();
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::getItemChild: %s", error.c_str());
}

// MyGUI::MenuItem::getItemChecked() const -> bool  [MyGUI_MenuItem.h:90, exported]
int MenuItemBinding::getItemChecked(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getItemChecked();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::getItemChecked: %s", error.c_str());
}

// MyGUI::MenuItem::setItemChecked(bool _value) -> void  [MyGUI_MenuItem.h:91, exported]
int MenuItemBinding::setItemChecked(lua_State* L)
{
    MyGUI::MenuItem* self = MenuItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setItemChecked(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::setItemChecked: %s", error.c_str());
}

// Statics and constructors

// MyGUI::MenuItem::getClassTypeName() -> const std::string &  [MyGUI_MenuItem.h:26, inline]
int MenuItemBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::MenuItem::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItem::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 23: MyGUI::IItemContainer * _getItemContainer(...) - internal API (underscore prefix)
  line 26: bool isType(...) - unsupported arg type (std::type_info)
  line 26: bool isType(...) - template method
  line 46: void setItemData(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 50: ValueType * getItemData(...) - template method
  line 71: Type * createItemChildT(...) - template method
  line 94: MyGUI::IItemContainer * _getItemContainer(...) - internal API (underscore prefix)
  line 95: MyGUI::IntSize _getContentSize(...) - internal API (underscore prefix)
*/

// Registration

int MenuItemBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.MenuItem", (void*)getInstance(L, 1));
}

void MenuItemBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", MenuItemBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", MenuItemBinding::getTypeName },
        { "setCaption", MenuItemBinding::setCaption },
        { "setFontName", MenuItemBinding::setFontName },
        { "setFontHeight", MenuItemBinding::setFontHeight },
        { "setItemName", MenuItemBinding::setItemName },
        { "getItemName", MenuItemBinding::getItemName },
        { "removeItem", MenuItemBinding::removeItem },
        { "setItemId", MenuItemBinding::setItemId },
        { "getItemId", MenuItemBinding::getItemId },
        { "getItemIndex", MenuItemBinding::getItemIndex },
        { "createItemChild", MenuItemBinding::createItemChild },
        { "setItemType", MenuItemBinding::setItemType },
        { "getItemType", MenuItemBinding::getItemType },
        { "setItemChildVisible", MenuItemBinding::setItemChildVisible },
        { "getMenuCtrlParent", MenuItemBinding::getMenuCtrlParent },
        { "getItemChild", MenuItemBinding::getItemChild },
        { "getItemChecked", MenuItemBinding::getItemChecked },
        { "setItemChecked", MenuItemBinding::setItemChecked },
        { 0, 0 }
    };

    registerClass(
        L,
        MenuItemBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, MenuItemBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.MenuItem -> MyGUI.Button) is wired in Register.cpp
    // setMetatableParent(L, MenuItemBinding::getMetatableName(), ButtonBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.MenuItem");
    registerStaticMethod(L, "getClassTypeName", MenuItemBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
