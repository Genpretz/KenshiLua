// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class LogLevel
// Source: MyGUI_LogLevel.h struct MyGUI::LogLevel
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_LogLevel.h>
#include "Bindings/MyGUI/LogLevelBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (enum struct; the receiver is the integer value at index 1)
// structure: no metatable (enum struct; its functions sit on the constant table MyGUI.LogLevel)

// Methods

// MyGUI::LogLevel::print() const -> std::string  [MyGUI_LogLevel.h:98, inline]
int LogLevelBinding::print(lua_State* L)
{
    MyGUI::LogLevel self((MyGUI::LogLevel::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::LogLevel::print: %s", error.c_str());
}

// MyGUI::LogLevel::getValue() const -> int  [MyGUI_LogLevel.h:103, inline]
int LogLevelBinding::getValue(lua_State* L)
{
    MyGUI::LogLevel self((MyGUI::LogLevel::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::LogLevel::getValue: %s", error.c_str());
}

// Statics and constructors

// MyGUI::LogLevel::parse(const std::string & _value) -> MyGUI::LogLevel  [MyGUI_LogLevel.h:39, inline]
int LogLevelBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        const char* _value = luaL_checkstring(L, 1);
        MyGUI::LogLevel result = MyGUI::LogLevel::parse(_value);
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LogLevel::parse: %s", error.c_str());
}

// Registration

void LogLevelBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg methods[] = {
        { "print", LogLevelBinding::print },
        { "getValue", LogLevelBinding::getValue },
        { 0, 0 }
    };

    pushGlobalTablePath(L, "MyGUI.LogLevel");
    luaL_register(L, NULL, methods);
    registerStaticMethod(L, "parse", LogLevelBinding::parse);
    lua_pop(L, 1);
}

} // namespace KenshiLua
