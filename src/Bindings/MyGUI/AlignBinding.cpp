// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class Align
// Source: MyGUI_Align.h struct MyGUI::Align
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_Align.h>
#include "Bindings/MyGUI/AlignBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (enum struct; the receiver is the integer value at index 1)
// structure: no metatable (enum struct; its functions sit on the constant table MyGUI.Align)

// Methods

// MyGUI::Align::isHCenter() const -> bool  [MyGUI_Align.h:44, inline]
int AlignBinding::isHCenter(lua_State* L)
{
    MyGUI::Align self((MyGUI::Align::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        bool result = self.isHCenter();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Align::isHCenter: %s", error.c_str());
}

// MyGUI::Align::isVCenter() const -> bool  [MyGUI_Align.h:49, inline]
int AlignBinding::isVCenter(lua_State* L)
{
    MyGUI::Align self((MyGUI::Align::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        bool result = self.isVCenter();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Align::isVCenter: %s", error.c_str());
}

// MyGUI::Align::isCenter() const -> bool  [MyGUI_Align.h:54, inline]
int AlignBinding::isCenter(lua_State* L)
{
    MyGUI::Align self((MyGUI::Align::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        bool result = self.isCenter();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Align::isCenter: %s", error.c_str());
}

// MyGUI::Align::isLeft() const -> bool  [MyGUI_Align.h:59, inline]
int AlignBinding::isLeft(lua_State* L)
{
    MyGUI::Align self((MyGUI::Align::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        bool result = self.isLeft();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Align::isLeft: %s", error.c_str());
}

// MyGUI::Align::isRight() const -> bool  [MyGUI_Align.h:64, inline]
int AlignBinding::isRight(lua_State* L)
{
    MyGUI::Align self((MyGUI::Align::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        bool result = self.isRight();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Align::isRight: %s", error.c_str());
}

// MyGUI::Align::isHStretch() const -> bool  [MyGUI_Align.h:69, inline]
int AlignBinding::isHStretch(lua_State* L)
{
    MyGUI::Align self((MyGUI::Align::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        bool result = self.isHStretch();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Align::isHStretch: %s", error.c_str());
}

// MyGUI::Align::isTop() const -> bool  [MyGUI_Align.h:74, inline]
int AlignBinding::isTop(lua_State* L)
{
    MyGUI::Align self((MyGUI::Align::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        bool result = self.isTop();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Align::isTop: %s", error.c_str());
}

// MyGUI::Align::isBottom() const -> bool  [MyGUI_Align.h:79, inline]
int AlignBinding::isBottom(lua_State* L)
{
    MyGUI::Align self((MyGUI::Align::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        bool result = self.isBottom();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Align::isBottom: %s", error.c_str());
}

// MyGUI::Align::isVStretch() const -> bool  [MyGUI_Align.h:84, inline]
int AlignBinding::isVStretch(lua_State* L)
{
    MyGUI::Align self((MyGUI::Align::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        bool result = self.isVStretch();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Align::isVStretch: %s", error.c_str());
}

// MyGUI::Align::isStretch() const -> bool  [MyGUI_Align.h:89, inline]
int AlignBinding::isStretch(lua_State* L)
{
    MyGUI::Align self((MyGUI::Align::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        bool result = self.isStretch();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Align::isStretch: %s", error.c_str());
}

// MyGUI::Align::isDefault() const -> bool  [MyGUI_Align.h:94, inline]
int AlignBinding::isDefault(lua_State* L)
{
    MyGUI::Align self((MyGUI::Align::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        bool result = self.isDefault();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Align::isDefault: %s", error.c_str());
}

// MyGUI::Align::print() const -> std::string  [MyGUI_Align.h:143, inline]
int AlignBinding::print(lua_State* L)
{
    MyGUI::Align self((MyGUI::Align::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::Align::print: %s", error.c_str());
}

// MyGUI::Align::getValue() const -> int  [MyGUI_Align.h:203, inline]
int AlignBinding::getValue(lua_State* L)
{
    MyGUI::Align self((MyGUI::Align::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::Align::getValue: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Align::parse(const std::string & _value) -> MyGUI::Align  [MyGUI_Align.h:127, inline]
int AlignBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 1);
        MyGUI::Align result = MyGUI::Align::parse(_value);
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Align::parse: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 99: MyGUI::Align & operator_bor_assign(...) - operator
*/

// Registration

void AlignBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg methods[] = {
        { "isHCenter", AlignBinding::isHCenter },
        { "isVCenter", AlignBinding::isVCenter },
        { "isCenter", AlignBinding::isCenter },
        { "isLeft", AlignBinding::isLeft },
        { "isRight", AlignBinding::isRight },
        { "isHStretch", AlignBinding::isHStretch },
        { "isTop", AlignBinding::isTop },
        { "isBottom", AlignBinding::isBottom },
        { "isVStretch", AlignBinding::isVStretch },
        { "isStretch", AlignBinding::isStretch },
        { "isDefault", AlignBinding::isDefault },
        { "print", AlignBinding::print },
        { "getValue", AlignBinding::getValue },
        { 0, 0 }
    };

    pushGlobalTablePath(L, "MyGUI.Align");
    luaL_register(L, NULL, methods);
    registerStaticMethod(L, "parse", AlignBinding::parse);
    lua_pop(L, 1);
}

} // namespace KenshiLua
