// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class PopupMenu
// Source: MyGUI_PopupMenu.h class MyGUI::PopupMenu
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_PopupMenu.h>
#include "Bindings/MyGUI/PopupMenuBinding.h"
#include "Bindings/MyGUI/MenuControlBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::PopupMenu* PopupMenuBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::PopupMenu>(L, idx);
}

// Methods

// MyGUI::PopupMenu::getTypeName() const -> const std::string &  [MyGUI_PopupMenu.h:22, inline]
int PopupMenuBinding::getTypeName(lua_State* L)
{
    MyGUI::PopupMenu* self = PopupMenuBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const std::string& result = self->getTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::PopupMenu::getTypeName: %s", error.c_str());
}

// Statics and constructors

// MyGUI::PopupMenu::getClassTypeName() -> const std::string &  [MyGUI_PopupMenu.h:22, inline]
int PopupMenuBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::PopupMenu::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::PopupMenu::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 22: bool isType(...) - unsupported arg type (std::type_info)
  line 22: bool isType(...) - template method
*/

// Registration

int PopupMenuBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.PopupMenu", (void*)getInstance(L, 1));
}

void PopupMenuBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", PopupMenuBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", PopupMenuBinding::getTypeName },
        { 0, 0 }
    };

    registerClass(
        L,
        PopupMenuBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, PopupMenuBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.PopupMenu -> MyGUI.MenuControl) is wired in Register.cpp
    // setMetatableParent(L, PopupMenuBinding::getMetatableName(), MenuControlBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.PopupMenu");
    registerStaticMethod(L, "getClassTypeName", PopupMenuBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
