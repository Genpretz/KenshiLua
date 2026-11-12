// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class Button
// Source: MyGUI_Button.h class MyGUI::Button
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_Button.h>
#include "Bindings/MyGUI/ButtonBinding.h"
#include "Bindings/MyGUI/TextBoxBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::Button* ButtonBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::Button>(L, idx);
}

// Methods

// MyGUI::Button::getTypeName() const -> const std::string &  [MyGUI_Button.h:23, inline]
int ButtonBinding::getTypeName(lua_State* L)
{
    MyGUI::Button* self = ButtonBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::Button::getTypeName: %s", error.c_str());
}

// MyGUI::Button::setStateSelected(bool _value) -> void  [MyGUI_Button.h:29, exported]
int ButtonBinding::setStateSelected(lua_State* L)
{
    MyGUI::Button* self = ButtonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setStateSelected(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Button::setStateSelected: %s", error.c_str());
}

// MyGUI::Button::getStateSelected() const -> bool  [MyGUI_Button.h:31, exported]
int ButtonBinding::getStateSelected(lua_State* L)
{
    MyGUI::Button* self = ButtonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getStateSelected();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Button::getStateSelected: %s", error.c_str());
}

// MyGUI::Button::setModeImage(bool _value) -> void  [MyGUI_Button.h:37, exported]
int ButtonBinding::setModeImage(lua_State* L)
{
    MyGUI::Button* self = ButtonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setModeImage(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Button::setModeImage: %s", error.c_str());
}

// MyGUI::Button::getModeImage() const -> bool  [MyGUI_Button.h:39, exported]
int ButtonBinding::getModeImage(lua_State* L)
{
    MyGUI::Button* self = ButtonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getModeImage();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Button::getModeImage: %s", error.c_str());
}

// MyGUI::Button::setImageResource(const std::string & _name) -> void  [MyGUI_Button.h:41, exported]
int ButtonBinding::setImageResource(lua_State* L)
{
    MyGUI::Button* self = ButtonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _name = luaL_checkstring(L, 2);
        self->setImageResource(_name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Button::setImageResource: %s", error.c_str());
}

// MyGUI::Button::setImageGroup(const std::string & _name) -> void  [MyGUI_Button.h:43, exported]
int ButtonBinding::setImageGroup(lua_State* L)
{
    MyGUI::Button* self = ButtonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _name = luaL_checkstring(L, 2);
        self->setImageGroup(_name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Button::setImageGroup: %s", error.c_str());
}

// MyGUI::Button::setImageName(const std::string & _name) -> void  [MyGUI_Button.h:45, exported]
int ButtonBinding::setImageName(lua_State* L)
{
    MyGUI::Button* self = ButtonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _name = luaL_checkstring(L, 2);
        self->setImageName(_name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Button::setImageName: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Button::getClassTypeName() -> const std::string &  [MyGUI_Button.h:23, inline]
int ButtonBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::Button::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Button::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 23: bool isType(...) - unsupported arg type (std::type_info)
  line 23: bool isType(...) - template method
  line 48: void _setMouseFocus(...) - internal API (underscore prefix)
  line 50: MyGUI::ImageBox * _getImageBox(...) - internal API (underscore prefix)
*/

// Registration

int ButtonBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.Button", (void*)getInstance(L, 1));
}

void ButtonBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ButtonBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", ButtonBinding::getTypeName },
        { "setStateSelected", ButtonBinding::setStateSelected },
        { "getStateSelected", ButtonBinding::getStateSelected },
        { "setModeImage", ButtonBinding::setModeImage },
        { "getModeImage", ButtonBinding::getModeImage },
        { "setImageResource", ButtonBinding::setImageResource },
        { "setImageGroup", ButtonBinding::setImageGroup },
        { "setImageName", ButtonBinding::setImageName },
        { 0, 0 }
    };

    registerClass(
        L,
        ButtonBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ButtonBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.Button -> MyGUI.TextBox) is wired in Register.cpp
    // setMetatableParent(L, ButtonBinding::getMetatableName(), TextBoxBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.Button");
    registerStaticMethod(L, "getClassTypeName", ButtonBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
