// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class TextureUsage
// Source: MyGUI_RenderFormat.h struct MyGUI::TextureUsage
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_RenderFormat.h>
#include "Bindings/MyGUI/TextureUsageBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (enum struct; the receiver is the integer value at index 1)
// structure: no metatable (enum struct; its functions sit on the constant table MyGUI.TextureUsage)

// Methods

// MyGUI::TextureUsage::isValue(MyGUI::TextureUsage::Enum _value) const -> bool  [MyGUI_RenderFormat.h:128, inline]
int TextureUsageBinding::isValue(lua_State* L)
{
    MyGUI::TextureUsage self((MyGUI::TextureUsage::Enum)luaL_checkinteger(L, 1));
    std::string error;
    try
    {
        MyGUI::TextureUsage::Enum _value = (MyGUI::TextureUsage::Enum)luaL_checkinteger(L, 2);
        bool result = self.isValue(_value);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextureUsage::isValue: %s", error.c_str());
}

// MyGUI::TextureUsage::getValue() const -> int  [MyGUI_RenderFormat.h:133, inline]
int TextureUsageBinding::getValue(lua_State* L)
{
    MyGUI::TextureUsage self((MyGUI::TextureUsage::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::TextureUsage::getValue: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 112: MyGUI::TextureUsage & operator_bor_assign(...) - operator
*/

// Registration

void TextureUsageBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg methods[] = {
        { "isValue", TextureUsageBinding::isValue },
        { "getValue", TextureUsageBinding::getValue },
        { 0, 0 }
    };

    pushGlobalTablePath(L, "MyGUI.TextureUsage");
    luaL_register(L, NULL, methods);
    lua_pop(L, 1);
}

} // namespace KenshiLua
