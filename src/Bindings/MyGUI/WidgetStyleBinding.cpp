// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class WidgetStyle
// Source: MyGUI_WidgetStyle.h struct MyGUI::WidgetStyle
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_WidgetStyle.h>
#include "Bindings/MyGUI/WidgetStyleBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (enum struct; the receiver is the integer value at index 1)
// structure: no metatable (enum struct; its functions sit on the constant table MyGUI.WidgetStyle)

// Methods

// MyGUI::WidgetStyle::print() const -> std::string  [MyGUI_WidgetStyle.h:77, inline]
int WidgetStyleBinding::print(lua_State* L)
{
    MyGUI::WidgetStyle self((MyGUI::WidgetStyle::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::WidgetStyle::print: %s", error.c_str());
}

// MyGUI::WidgetStyle::getValue() const -> int  [MyGUI_WidgetStyle.h:82, inline]
int WidgetStyleBinding::getValue(lua_State* L)
{
    MyGUI::WidgetStyle self((MyGUI::WidgetStyle::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::WidgetStyle::getValue: %s", error.c_str());
}

// Statics and constructors

// MyGUI::WidgetStyle::parse(const std::string & _value) -> MyGUI::WidgetStyle  [MyGUI_WidgetStyle.h:38, inline]
int WidgetStyleBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 1);
        MyGUI::WidgetStyle result = MyGUI::WidgetStyle::parse(_value);
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetStyle::parse: %s", error.c_str());
}

// Registration

void WidgetStyleBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg methods[] = {
        { "print", WidgetStyleBinding::print },
        { "getValue", WidgetStyleBinding::getValue },
        { 0, 0 }
    };

    pushGlobalTablePath(L, "MyGUI.WidgetStyle");
    luaL_register(L, NULL, methods);
    registerStaticMethod(L, "parse", WidgetStyleBinding::parse);
    lua_pop(L, 1);
}

} // namespace KenshiLua
