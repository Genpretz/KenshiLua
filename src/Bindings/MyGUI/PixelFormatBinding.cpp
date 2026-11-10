// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class PixelFormat
// Source: MyGUI_RenderFormat.h struct MyGUI::PixelFormat
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_RenderFormat.h>
#include "Bindings/MyGUI/PixelFormatBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (enum struct; the receiver is the integer value at index 1)
// structure: no metatable (enum struct; its functions sit on the constant table MyGUI.PixelFormat)

// Methods

// MyGUI::PixelFormat::getValue() const -> int  [MyGUI_RenderFormat.h:75, inline]
int PixelFormatBinding::getValue(lua_State* L)
{
    MyGUI::PixelFormat self((MyGUI::PixelFormat::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::PixelFormat::getValue: %s", error.c_str());
}

// Registration

void PixelFormatBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg methods[] = {
        { "getValue", PixelFormatBinding::getValue },
        { 0, 0 }
    };

    pushGlobalTablePath(L, "MyGUI.PixelFormat");
    luaL_register(L, NULL, methods);
    lua_pop(L, 1);
}

} // namespace KenshiLua
