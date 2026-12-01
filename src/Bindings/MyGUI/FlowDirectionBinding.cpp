// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class FlowDirection
// Source: MyGUI_FlowDirection.h struct MyGUI::FlowDirection
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_FlowDirection.h>
#include "Bindings/MyGUI/FlowDirectionBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (enum struct; the receiver is the integer value at index 1)
// structure: no metatable (enum struct; its functions sit on the constant table MyGUI.FlowDirection)

// Methods

// MyGUI::FlowDirection::isHorizontal() const -> bool  [MyGUI_FlowDirection.h:48, inline]
int FlowDirectionBinding::isHorizontal(lua_State* L)
{
    MyGUI::FlowDirection self((MyGUI::FlowDirection::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        bool result = self.isHorizontal();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::FlowDirection::isHorizontal: %s", error.c_str());
}

// MyGUI::FlowDirection::isVertical() const -> bool  [MyGUI_FlowDirection.h:53, inline]
int FlowDirectionBinding::isVertical(lua_State* L)
{
    MyGUI::FlowDirection self((MyGUI::FlowDirection::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        bool result = self.isVertical();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::FlowDirection::isVertical: %s", error.c_str());
}

// MyGUI::FlowDirection::print() const -> std::string  [MyGUI_FlowDirection.h:82, inline]
int FlowDirectionBinding::print(lua_State* L)
{
    MyGUI::FlowDirection self((MyGUI::FlowDirection::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::FlowDirection::print: %s", error.c_str());
}

// MyGUI::FlowDirection::getValue() const -> int  [MyGUI_FlowDirection.h:87, inline]
int FlowDirectionBinding::getValue(lua_State* L)
{
    MyGUI::FlowDirection self((MyGUI::FlowDirection::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::FlowDirection::getValue: %s", error.c_str());
}

// Statics and constructors

// MyGUI::FlowDirection::parse(const std::string & _value) -> MyGUI::FlowDirection  [MyGUI_FlowDirection.h:34, inline]
int FlowDirectionBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 1);
        MyGUI::FlowDirection result = MyGUI::FlowDirection::parse(_value);
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::FlowDirection::parse: %s", error.c_str());
}

// Registration

void FlowDirectionBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg methods[] = {
        { "isHorizontal", FlowDirectionBinding::isHorizontal },
        { "isVertical", FlowDirectionBinding::isVertical },
        { "print", FlowDirectionBinding::print },
        { "getValue", FlowDirectionBinding::getValue },
        { 0, 0 }
    };

    pushGlobalTablePath(L, "MyGUI.FlowDirection");
    luaL_register(L, NULL, methods);
    registerStaticMethod(L, "parse", FlowDirectionBinding::parse);
    lua_pop(L, 1);
}

} // namespace KenshiLua
