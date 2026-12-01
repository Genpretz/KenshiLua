// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class TabItem
// Source: MyGUI_TabItem.h class MyGUI::TabItem
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_TabItem.h>
#include "Bindings/MyGUI/TabItemBinding.h"
#include "Bindings/MyGUI/TextBoxBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::TabItem* TabItemBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::TabItem>(L, idx);
}

// Methods

// MyGUI::TabItem::getTypeName() const -> const std::string &  [MyGUI_TabItem.h:23, inline]
int TabItemBinding::getTypeName(lua_State* L)
{
    MyGUI::TabItem* self = TabItemBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabItem::getTypeName: %s", error.c_str());
}

// MyGUI::TabItem::setCaption(const MyGUI::UString & _value) -> void  [MyGUI_TabItem.h:29, exported]
int TabItemBinding::setCaption(lua_State* L)
{
    MyGUI::TabItem* self = TabItemBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TabItem::setCaption: %s", error.c_str());
}

// MyGUI::TabItem::getCaption() -> const MyGUI::UString &  [MyGUI_TabItem.h:31, exported]
int TabItemBinding::getCaption(lua_State* L)
{
    MyGUI::TabItem* self = TabItemBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const MyGUI::UString& result = self->getCaption();
        lua_pushstring(L, result.asUTF8_c_str());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabItem::getCaption: %s", error.c_str());
}

// MyGUI::TabItem::setButtonWidth(int _value = DEFAULT) -> void  [MyGUI_TabItem.h:34, exported]
int TabItemBinding::setButtonWidth(lua_State* L)
{
    MyGUI::TabItem* self = TabItemBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            int _value = (int)luaL_checkinteger(L, 2);
            self->setButtonWidth(_value);
            return 0;
        }
        self->setButtonWidth();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabItem::setButtonWidth: %s", error.c_str());
}

// Statics and constructors

// MyGUI::TabItem::getClassTypeName() -> const std::string &  [MyGUI_TabItem.h:23, inline]
int TabItemBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::TabItem::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TabItem::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 23: bool isType(...) - unsupported arg type (std::type_info)
  line 23: bool isType(...) - template method
*/

// Registration

int TabItemBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.TabItem", (void*)getInstance(L, 1));
}

void TabItemBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", TabItemBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", TabItemBinding::getTypeName },
        { "setCaption", TabItemBinding::setCaption },
        { "getCaption", TabItemBinding::getCaption },
        { "setButtonWidth", TabItemBinding::setButtonWidth },
        { 0, 0 }
    };

    registerClass(
        L,
        TabItemBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, TabItemBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.TabItem -> MyGUI.TextBox) is wired in Register.cpp
    // setMetatableParent(L, TabItemBinding::getMetatableName(), TextBoxBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.TabItem");
    registerStaticMethod(L, "getClassTypeName", TabItemBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
