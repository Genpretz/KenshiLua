// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class VertexColourType
// Source: MyGUI_RenderFormat.h struct MyGUI::VertexColourType
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_RenderFormat.h>
#include "Bindings/MyGUI/VertexColourTypeBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

// structure: no getInstance (enum struct; the receiver is the integer value at index 1)
// structure: no metatable (enum struct; its functions sit on the constant table MyGUI.VertexColourType)

// Methods

// MyGUI::VertexColourType::getValue() const -> int  [MyGUI_RenderFormat.h:40, inline]
int VertexColourTypeBinding::getValue(lua_State* L)
{
    MyGUI::VertexColourType self((MyGUI::VertexColourType::Enum)luaL_checkinteger(L, 1));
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
    return luaL_error(L, "MyGUI::VertexColourType::getValue: %s", error.c_str());
}

// Registration

void VertexColourTypeBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg methods[] = {
        { "getValue", VertexColourTypeBinding::getValue },
        { 0, 0 }
    };

    pushGlobalTablePath(L, "MyGUI.VertexColourType");
    luaL_register(L, NULL, methods);
    lua_pop(L, 1);
}

} // namespace KenshiLua
