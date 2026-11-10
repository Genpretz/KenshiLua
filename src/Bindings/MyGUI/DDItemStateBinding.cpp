// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class DDItemState
// Source: MyGUI_DDItemInfo.h struct MyGUI::DDItemState
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_DDItemInfo.h>
#include "Bindings/MyGUI/DDItemStateBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (enum struct; the receiver is the integer value at index 1)
// structure: no metatable (enum struct; its functions sit on the constant table MyGUI.DDItemState)

// Methods

// MyGUI::DDItemState::getValue() const -> int  [MyGUI_DDItemInfo.h:43, inline]
int DDItemStateBinding::getValue(lua_State* L)
{
    MyGUI::DDItemState self((MyGUI::DDItemState::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::DDItemState::getValue: %s", error.c_str());
}

// Registration

void DDItemStateBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg methods[] = {
        { "getValue", DDItemStateBinding::getValue },
        { 0, 0 }
    };

    pushGlobalTablePath(L, "MyGUI.DDItemState");
    luaL_register(L, NULL, methods);
    lua_pop(L, 1);
}

} // namespace KenshiLua
