// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class TextBox
// Source: MyGUI_TextBox.h class MyGUI::TextBox
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_TextBox.h>
#include "Bindings/MyGUI/TextBoxBinding.h"
#include "Bindings/MyGUI/ColourBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::TextBox* TextBoxBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::TextBox>(L, idx);
}

// Methods

// MyGUI::TextBox::getTypeName() const -> const std::string &  [MyGUI_TextBox.h:22, inline]
int TextBoxBinding::getTypeName(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::TextBox::getTypeName: %s", error.c_str());
}

// MyGUI::TextBox::getTextRegion() -> MyGUI::IntCoord  [MyGUI_TextBox.h:28, exported]
int TextBoxBinding::getTextRegion(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> result = self->getTextRegion();
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::getTextRegion: %s", error.c_str());
}

// MyGUI::TextBox::getTextSize() -> MyGUI::IntSize  [MyGUI_TextBox.h:31, exported]
int TextBoxBinding::getTextSize(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> result = self->getTextSize();
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::getTextSize: %s", error.c_str());
}

// MyGUI::TextBox::setCaption(const MyGUI::UString & _value) -> void  [MyGUI_TextBox.h:34, exported]
int TextBoxBinding::setCaption(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString _value = luaL_checkstring(L, 2);
        self->setCaption(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::setCaption: %s", error.c_str());
}

// MyGUI::TextBox::getCaption() -> const MyGUI::UString &  [MyGUI_TextBox.h:36, exported]
int TextBoxBinding::getCaption(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const MyGUI::UString& result = self->getCaption();
        lua_pushstring(L, result.asUTF8_c_str());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::getCaption: %s", error.c_str());
}

// MyGUI::TextBox::setFontName(const std::string & _value) -> void  [MyGUI_TextBox.h:39, exported]
int TextBoxBinding::setFontName(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 2);
        self->setFontName(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::setFontName: %s", error.c_str());
}

// MyGUI::TextBox::getFontName() -> const std::string &  [MyGUI_TextBox.h:41, exported]
int TextBoxBinding::getFontName(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const std::string& result = self->getFontName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::getFontName: %s", error.c_str());
}

// MyGUI::TextBox::setFontHeight(int _value) -> void  [MyGUI_TextBox.h:44, exported]
int TextBoxBinding::setFontHeight(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _value = (int)luaL_checkinteger(L, 2);
        self->setFontHeight(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::setFontHeight: %s", error.c_str());
}

// MyGUI::TextBox::getFontHeight() -> int  [MyGUI_TextBox.h:46, exported]
int TextBoxBinding::getFontHeight(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getFontHeight();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::getFontHeight: %s", error.c_str());
}

// MyGUI::TextBox::setTextAlign(MyGUI::Align _value) -> void  [MyGUI_TextBox.h:49, exported]
int TextBoxBinding::setTextAlign(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Align _value = MyGUI::Align((MyGUI::Align::Enum)luaL_checkinteger(L, 2));
        self->setTextAlign(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::setTextAlign: %s", error.c_str());
}

// MyGUI::TextBox::getTextAlign() -> MyGUI::Align  [MyGUI_TextBox.h:51, exported]
int TextBoxBinding::getTextAlign(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Align result = self->getTextAlign();
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::getTextAlign: %s", error.c_str());
}

// MyGUI::TextBox::setTextColour(const MyGUI::Colour & _value) -> void  [MyGUI_TextBox.h:54, exported]
int TextBoxBinding::setTextColour(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Colour _value = *checkObject<MyGUI::Colour>(L, 2, ColourBinding::getMetatableName());
        self->setTextColour(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::setTextColour: %s", error.c_str());
}

// MyGUI::TextBox::getTextColour() -> const MyGUI::Colour &  [MyGUI_TextBox.h:56, exported]
int TextBoxBinding::getTextColour(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const MyGUI::Colour& result = self->getTextColour();
        pushValue<MyGUI::Colour>(L, result, ColourBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::getTextColour: %s", error.c_str());
}

// MyGUI::TextBox::setCaptionWithReplacing(const std::string & _value) -> void  [MyGUI_TextBox.h:63, exported]
int TextBoxBinding::setCaptionWithReplacing(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 2);
        self->setCaptionWithReplacing(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::setCaptionWithReplacing: %s", error.c_str());
}

// MyGUI::TextBox::setTextShadowColour(const MyGUI::Colour & _value) -> void  [MyGUI_TextBox.h:66, exported]
int TextBoxBinding::setTextShadowColour(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Colour _value = *checkObject<MyGUI::Colour>(L, 2, ColourBinding::getMetatableName());
        self->setTextShadowColour(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::setTextShadowColour: %s", error.c_str());
}

// MyGUI::TextBox::getTextShadowColour() -> const MyGUI::Colour &  [MyGUI_TextBox.h:68, exported]
int TextBoxBinding::getTextShadowColour(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const MyGUI::Colour& result = self->getTextShadowColour();
        pushValue<MyGUI::Colour>(L, result, ColourBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::getTextShadowColour: %s", error.c_str());
}

// MyGUI::TextBox::setTextShadow(bool _value) -> void  [MyGUI_TextBox.h:71, exported]
int TextBoxBinding::setTextShadow(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setTextShadow(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::setTextShadow: %s", error.c_str());
}

// MyGUI::TextBox::getTextShadow() -> bool  [MyGUI_TextBox.h:73, exported]
int TextBoxBinding::getTextShadow(lua_State* L)
{
    MyGUI::TextBox* self = TextBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getTextShadow();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::getTextShadow: %s", error.c_str());
}

// Statics and constructors

// MyGUI::TextBox::getClassTypeName() -> const std::string &  [MyGUI_TextBox.h:22, inline]
int TextBoxBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::TextBox::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::TextBox::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 22: bool isType(...) - unsupported arg type (std::type_info)
  line 22: bool isType(...) - template method
*/

// Registration

int TextBoxBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.TextBox", (void*)getInstance(L, 1));
}

void TextBoxBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", TextBoxBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", TextBoxBinding::getTypeName },
        { "getTextRegion", TextBoxBinding::getTextRegion },
        { "getTextSize", TextBoxBinding::getTextSize },
        { "setCaption", TextBoxBinding::setCaption },
        { "getCaption", TextBoxBinding::getCaption },
        { "setFontName", TextBoxBinding::setFontName },
        { "getFontName", TextBoxBinding::getFontName },
        { "setFontHeight", TextBoxBinding::setFontHeight },
        { "getFontHeight", TextBoxBinding::getFontHeight },
        { "setTextAlign", TextBoxBinding::setTextAlign },
        { "getTextAlign", TextBoxBinding::getTextAlign },
        { "setTextColour", TextBoxBinding::setTextColour },
        { "getTextColour", TextBoxBinding::getTextColour },
        { "setCaptionWithReplacing", TextBoxBinding::setCaptionWithReplacing },
        { "setTextShadowColour", TextBoxBinding::setTextShadowColour },
        { "getTextShadowColour", TextBoxBinding::getTextShadowColour },
        { "setTextShadow", TextBoxBinding::setTextShadow },
        { "getTextShadow", TextBoxBinding::getTextShadow },
        { 0, 0 }
    };

    registerClass(
        L,
        TextBoxBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, TextBoxBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.TextBox -> MyGUI.Widget) is wired in Register.cpp
    // setMetatableParent(L, TextBoxBinding::getMetatableName(), WidgetBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.TextBox");
    registerStaticMethod(L, "getClassTypeName", TextBoxBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
