// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class MenuItemType
// Source: MyGUI_MenuItemType.h struct MyGUI::MenuItemType
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_MenuItemType.h>
#include "Bindings/MyGUI/MenuItemTypeBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (enum struct; the receiver is the integer value at index 1)
// structure: no metatable (enum struct; its functions sit on the constant table MyGUI.MenuItemType)

// Methods

// MyGUI::MenuItemType::print() const -> std::string  [MyGUI_MenuItemType.h:69, inline]
int MenuItemTypeBinding::print(lua_State* L)
{
    MyGUI::MenuItemType self((MyGUI::MenuItemType::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        std::string result = self.print();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItemType::print: %s", error.c_str());
}

// MyGUI::MenuItemType::getValue() const -> int  [MyGUI_MenuItemType.h:74, inline]
int MenuItemTypeBinding::getValue(lua_State* L)
{
    MyGUI::MenuItemType self((MyGUI::MenuItemType::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        int result = self.getValue();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItemType::getValue: %s", error.c_str());
}

// Statics and constructors

// MyGUI::MenuItemType::parse(const std::string & _value) -> MyGUI::MenuItemType  [MyGUI_MenuItemType.h:30, inline]
int MenuItemTypeBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 1);
        MyGUI::MenuItemType result = MyGUI::MenuItemType::parse(_value);
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuItemType::parse: %s", error.c_str());
}

// Registration

void MenuItemTypeBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg methods[] = {
        { "print", MenuItemTypeBinding::print },
        { "getValue", MenuItemTypeBinding::getValue },
        { 0, 0 }
    };

    pushGlobalTablePath(L, "MyGUI.MenuItemType");
    luaL_register(L, NULL, methods);
    registerStaticMethod(L, "parse", MenuItemTypeBinding::parse);
    lua_pop(L, 1);
}

} // namespace KenshiLua
