// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ResizingPolicy
// Source: MyGUI_ResizingPolicy.h struct MyGUI::ResizingPolicy
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_ResizingPolicy.h>
#include "Bindings/MyGUI/ResizingPolicyBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (enum struct; the receiver is the integer value at index 1)
// structure: no metatable (enum struct; its functions sit on the constant table MyGUI.ResizingPolicy)

// Methods

// MyGUI::ResizingPolicy::print() const -> std::string  [MyGUI_ResizingPolicy.h:69, inline]
int ResizingPolicyBinding::print(lua_State* L)
{
    MyGUI::ResizingPolicy self((MyGUI::ResizingPolicy::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::ResizingPolicy::print: %s", error.c_str());
}

// MyGUI::ResizingPolicy::getValue() const -> int  [MyGUI_ResizingPolicy.h:74, inline]
int ResizingPolicyBinding::getValue(lua_State* L)
{
    MyGUI::ResizingPolicy self((MyGUI::ResizingPolicy::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::ResizingPolicy::getValue: %s", error.c_str());
}

// Statics and constructors

// MyGUI::ResizingPolicy::parse(const std::string & _value) -> MyGUI::ResizingPolicy  [MyGUI_ResizingPolicy.h:30, inline]
int ResizingPolicyBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        const char* _value = luaL_checkstring(L, 1);
        MyGUI::ResizingPolicy result = MyGUI::ResizingPolicy::parse(_value);
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ResizingPolicy::parse: %s", error.c_str());
}

// Registration

void ResizingPolicyBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg methods[] = {
        { "print", ResizingPolicyBinding::print },
        { "getValue", ResizingPolicyBinding::getValue },
        { 0, 0 }
    };

    pushGlobalTablePath(L, "MyGUI.ResizingPolicy");
    luaL_register(L, NULL, methods);
    registerStaticMethod(L, "parse", ResizingPolicyBinding::parse);
    lua_pop(L, 1);
}

} // namespace KenshiLua
