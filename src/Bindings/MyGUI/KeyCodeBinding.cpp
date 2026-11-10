// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class KeyCode
// Source: MyGUI_KeyCode.h struct MyGUI::KeyCode
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_KeyCode.h>
#include "Bindings/MyGUI/KeyCodeBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (enum struct; the receiver is the integer value at index 1)
// structure: no metatable (enum struct; its functions sit on the constant table MyGUI.KeyCode)

// Methods

// MyGUI::KeyCode::getValue() const -> int  [MyGUI_KeyCode.h:202, inline]
int KeyCodeBinding::getValue(lua_State* L)
{
    MyGUI::KeyCode self((MyGUI::KeyCode::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::KeyCode::getValue: %s", error.c_str());
}

// Registration

void KeyCodeBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg methods[] = {
        { "getValue", KeyCodeBinding::getValue },
        { 0, 0 }
    };

    pushGlobalTablePath(L, "MyGUI.KeyCode");
    luaL_register(L, NULL, methods);
    lua_pop(L, 1);
}

} // namespace KenshiLua
