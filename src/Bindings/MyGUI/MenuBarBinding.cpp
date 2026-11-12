// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class MenuBar
// Source: MyGUI_MenuBar.h class MyGUI::MenuBar
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_MenuBar.h>
#include "Bindings/MyGUI/MenuBarBinding.h"
#include "Bindings/MyGUI/MenuControlBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::MenuBar* MenuBarBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::MenuBar>(L, idx);
}

// Methods

// MyGUI::MenuBar::getTypeName() const -> const std::string &  [MyGUI_MenuBar.h:22, inline]
int MenuBarBinding::getTypeName(lua_State* L)
{
    MyGUI::MenuBar* self = MenuBarBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::MenuBar::getTypeName: %s", error.c_str());
}

// Statics and constructors

// MyGUI::MenuBar::getClassTypeName() -> const std::string &  [MyGUI_MenuBar.h:22, inline]
int MenuBarBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::MenuBar::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::MenuBar::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 22: bool isType(...) - unsupported arg type (std::type_info)
  line 22: bool isType(...) - template method
*/

// Registration

int MenuBarBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.MenuBar", (void*)getInstance(L, 1));
}

void MenuBarBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", MenuBarBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", MenuBarBinding::getTypeName },
        { 0, 0 }
    };

    registerClass(
        L,
        MenuBarBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, MenuBarBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.MenuBar -> MyGUI.MenuControl) is wired in Register.cpp
    // setMetatableParent(L, MenuBarBinding::getMetatableName(), MenuControlBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.MenuBar");
    registerStaticMethod(L, "getClassTypeName", MenuBarBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
