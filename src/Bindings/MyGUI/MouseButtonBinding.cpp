// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class MouseButton
// Source: MyGUI_MouseButton.h struct MyGUI::MouseButton
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_MouseButton.h>
#include "Bindings/MyGUI/MouseButtonBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (enum struct; the receiver is the integer value at index 1)
// structure: no metatable (enum struct; its functions sit on the constant table MyGUI.MouseButton)

// Methods

// MyGUI::MouseButton::getValue() const -> int  [MyGUI_MouseButton.h:51, inline]
int MouseButtonBinding::getValue(lua_State* L)
{
    MyGUI::MouseButton self((MyGUI::MouseButton::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::MouseButton::getValue: %s", error.c_str());
}

// Registration

void MouseButtonBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg methods[] = {
        { "getValue", MouseButtonBinding::getValue },
        { 0, 0 }
    };

    pushGlobalTablePath(L, "MyGUI.MouseButton");
    luaL_register(L, NULL, methods);
    lua_pop(L, 1);
}

} // namespace KenshiLua
