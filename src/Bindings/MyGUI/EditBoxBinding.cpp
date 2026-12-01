// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class EditBox
// Source: MyGUI_EditBox.h class MyGUI::EditBox
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_EditBox.h>
#include "Bindings/MyGUI/EditBoxBinding.h"
#include "Bindings/MyGUI/ColourBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/TextBoxBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::EditBox* EditBoxBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::EditBox>(L, idx);
}

// Methods

// MyGUI::EditBox::getTypeName() const -> const std::string &  [MyGUI_EditBox.h:30, inline]
int EditBoxBinding::getTypeName(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::EditBox::getTypeName: %s", error.c_str());
}

// MyGUI::EditBox::setTextIntervalColour(size_t _start, size_t _count, const MyGUI::Colour & _colour) -> void  [MyGUI_EditBox.h:36, exported]
int EditBoxBinding::setTextIntervalColour(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _start = (size_t)luaL_checkinteger(L, 2);
        size_t _count = (size_t)luaL_checkinteger(L, 3);
        MyGUI::Colour _colour = *checkObject<MyGUI::Colour>(L, 4, ColourBinding::getMetatableName());
        self->setTextIntervalColour(_start, _count, _colour);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setTextIntervalColour: %s", error.c_str());
}

// MyGUI::EditBox::getTextSelectionStart() const -> size_t  [MyGUI_EditBox.h:39, exported]
int EditBoxBinding::getTextSelectionStart(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getTextSelectionStart();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getTextSelectionStart: %s", error.c_str());
}

// MyGUI::EditBox::getTextSelectionEnd() const -> size_t  [MyGUI_EditBox.h:42, exported]
int EditBoxBinding::getTextSelectionEnd(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getTextSelectionEnd();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getTextSelectionEnd: %s", error.c_str());
}

// MyGUI::EditBox::getTextSelectionLength() const -> size_t  [MyGUI_EditBox.h:45, exported]
int EditBoxBinding::getTextSelectionLength(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getTextSelectionLength();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getTextSelectionLength: %s", error.c_str());
}

// MyGUI::EditBox::getTextInterval(size_t _start, size_t _count) -> MyGUI::UString  [MyGUI_EditBox.h:49, exported]
int EditBoxBinding::getTextInterval(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _start = (size_t)luaL_checkinteger(L, 2);
        size_t _count = (size_t)luaL_checkinteger(L, 3);
        MyGUI::UString result = self->getTextInterval(_start, _count);
        lua_pushstring(L, result.asUTF8_c_str());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getTextInterval: %s", error.c_str());
}

// MyGUI::EditBox::setTextSelection(size_t _start, size_t _end) -> void  [MyGUI_EditBox.h:55, exported]
int EditBoxBinding::setTextSelection(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _start = (size_t)luaL_checkinteger(L, 2);
        size_t _end = (size_t)luaL_checkinteger(L, 3);
        self->setTextSelection(_start, _end);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setTextSelection: %s", error.c_str());
}

// MyGUI::EditBox::deleteTextSelection() -> void  [MyGUI_EditBox.h:58, exported]
int EditBoxBinding::deleteTextSelection(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->deleteTextSelection();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::deleteTextSelection: %s", error.c_str());
}

// MyGUI::EditBox::getTextSelection() -> MyGUI::UString  [MyGUI_EditBox.h:61, exported]
int EditBoxBinding::getTextSelection(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString result = self->getTextSelection();
        lua_pushstring(L, result.asUTF8_c_str());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getTextSelection: %s", error.c_str());
}

// MyGUI::EditBox::isTextSelection() const -> bool  [MyGUI_EditBox.h:64, exported]
int EditBoxBinding::isTextSelection(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isTextSelection();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::isTextSelection: %s", error.c_str());
}

// MyGUI::EditBox::setTextSelectionColour(const MyGUI::Colour & _value) -> void  [MyGUI_EditBox.h:67, exported]
int EditBoxBinding::setTextSelectionColour(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Colour _value = *checkObject<MyGUI::Colour>(L, 2, ColourBinding::getMetatableName());
        self->setTextSelectionColour(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setTextSelectionColour: %s", error.c_str());
}

// MyGUI::EditBox::setTextCursor(size_t _index) -> void  [MyGUI_EditBox.h:70, exported]
int EditBoxBinding::setTextCursor(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->setTextCursor(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setTextCursor: %s", error.c_str());
}

// MyGUI::EditBox::getTextCursor() const -> size_t  [MyGUI_EditBox.h:72, exported]
int EditBoxBinding::getTextCursor(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getTextCursor();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getTextCursor: %s", error.c_str());
}

// MyGUI::EditBox::setCaption(const MyGUI::UString & _value) -> void  [MyGUI_EditBox.h:76, exported]
int EditBoxBinding::setCaption(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::EditBox::setCaption: %s", error.c_str());
}

// MyGUI::EditBox::getCaption() -> const MyGUI::UString &  [MyGUI_EditBox.h:78, exported]
int EditBoxBinding::getCaption(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::EditBox::getCaption: %s", error.c_str());
}

// MyGUI::EditBox::setOnlyText(const MyGUI::UString & _value) -> void  [MyGUI_EditBox.h:81, exported]
int EditBoxBinding::setOnlyText(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString _value = luaL_checkstring(L, 2);
        self->setOnlyText(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setOnlyText: %s", error.c_str());
}

// MyGUI::EditBox::getOnlyText() -> MyGUI::UString  [MyGUI_EditBox.h:83, exported]
int EditBoxBinding::getOnlyText(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString result = self->getOnlyText();
        lua_pushstring(L, result.asUTF8_c_str());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getOnlyText: %s", error.c_str());
}

// MyGUI::EditBox::getTextLength() const -> size_t  [MyGUI_EditBox.h:89, exported]
int EditBoxBinding::getTextLength(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getTextLength();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getTextLength: %s", error.c_str());
}

// MyGUI::EditBox::setOverflowToTheLeft(bool _value) -> void  [MyGUI_EditBox.h:92, exported]
int EditBoxBinding::setOverflowToTheLeft(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setOverflowToTheLeft(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setOverflowToTheLeft: %s", error.c_str());
}

// MyGUI::EditBox::getOverflowToTheLeft() const -> bool  [MyGUI_EditBox.h:94, exported]
int EditBoxBinding::getOverflowToTheLeft(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getOverflowToTheLeft();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getOverflowToTheLeft: %s", error.c_str());
}

// MyGUI::EditBox::setMaxTextLength(size_t _value) -> void  [MyGUI_EditBox.h:97, exported]
int EditBoxBinding::setMaxTextLength(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _value = (size_t)luaL_checkinteger(L, 2);
        self->setMaxTextLength(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setMaxTextLength: %s", error.c_str());
}

// MyGUI::EditBox::getMaxTextLength() const -> size_t  [MyGUI_EditBox.h:99, exported]
int EditBoxBinding::getMaxTextLength(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getMaxTextLength();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getMaxTextLength: %s", error.c_str());
}

// MyGUI::EditBox::insertText(const MyGUI::UString & _text, size_t _index = ITEM_NONE) -> void  [MyGUI_EditBox.h:102, exported]
int EditBoxBinding::insertText(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        MyGUI::UString _text = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            size_t _index = (size_t)luaL_checkinteger(L, 3);
            self->insertText(_text, _index);
            return 0;
        }
        self->insertText(_text);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::insertText: %s", error.c_str());
}

// MyGUI::EditBox::addText(const MyGUI::UString & _text) -> void  [MyGUI_EditBox.h:104, exported]
int EditBoxBinding::addText(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString _text = luaL_checkstring(L, 2);
        self->addText(_text);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::addText: %s", error.c_str());
}

// MyGUI::EditBox::eraseText(size_t _start, size_t _count = 1) -> void  [MyGUI_EditBox.h:106, exported]
int EditBoxBinding::eraseText(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        size_t _start = (size_t)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            size_t _count = (size_t)luaL_checkinteger(L, 3);
            self->eraseText(_start, _count);
            return 0;
        }
        self->eraseText(_start);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::eraseText: %s", error.c_str());
}

// MyGUI::EditBox::setEditReadOnly(bool _value) -> void  [MyGUI_EditBox.h:112, exported]
int EditBoxBinding::setEditReadOnly(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setEditReadOnly(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setEditReadOnly: %s", error.c_str());
}

// MyGUI::EditBox::getEditReadOnly() const -> bool  [MyGUI_EditBox.h:114, exported]
int EditBoxBinding::getEditReadOnly(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getEditReadOnly();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getEditReadOnly: %s", error.c_str());
}

// MyGUI::EditBox::setEditPassword(bool _value) -> void  [MyGUI_EditBox.h:120, exported]
int EditBoxBinding::setEditPassword(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setEditPassword(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setEditPassword: %s", error.c_str());
}

// MyGUI::EditBox::getEditPassword() const -> bool  [MyGUI_EditBox.h:122, exported]
int EditBoxBinding::getEditPassword(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getEditPassword();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getEditPassword: %s", error.c_str());
}

// MyGUI::EditBox::setEditMultiLine(bool _value) -> void  [MyGUI_EditBox.h:129, exported]
int EditBoxBinding::setEditMultiLine(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setEditMultiLine(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setEditMultiLine: %s", error.c_str());
}

// MyGUI::EditBox::getEditMultiLine() const -> bool  [MyGUI_EditBox.h:131, exported]
int EditBoxBinding::getEditMultiLine(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getEditMultiLine();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getEditMultiLine: %s", error.c_str());
}

// MyGUI::EditBox::setEditStatic(bool _value) -> void  [MyGUI_EditBox.h:137, exported]
int EditBoxBinding::setEditStatic(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setEditStatic(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setEditStatic: %s", error.c_str());
}

// MyGUI::EditBox::getEditStatic() const -> bool  [MyGUI_EditBox.h:139, exported]
int EditBoxBinding::getEditStatic(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getEditStatic();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getEditStatic: %s", error.c_str());
}

// MyGUI::EditBox::setPasswordChar(const MyGUI::UString & _char) -> void  [MyGUI_EditBox.h:144, exported]
static int EditBox_setPasswordChar_0(lua_State* L, MyGUI::EditBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::UString _char = luaL_checkstring(L, 2);
        self->setPasswordChar(_char);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setPasswordChar: %s", error.c_str());
}

// MyGUI::EditBox::setPasswordChar(MyGUI::Char _value) -> void  [MyGUI_EditBox.h:142, exported]
static int EditBox_setPasswordChar_1(lua_State* L, MyGUI::EditBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::Char _value = (MyGUI::Char)luaL_checkinteger(L, 2);
        self->setPasswordChar(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setPasswordChar: %s", error.c_str());
}

// Overloads: setPasswordChar(string _char) and setPasswordChar(integer _value).
int EditBoxBinding::setPasswordChar(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return EditBox_setPasswordChar_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return EditBox_setPasswordChar_1(L, self, argc);
    return luaL_error(L, "MyGUI::EditBox::setPasswordChar: no matching overload; expected setPasswordChar(string _char) or setPasswordChar(integer _value)");
}

// MyGUI::EditBox::getPasswordChar() const -> MyGUI::Char  [MyGUI_EditBox.h:146, exported]
int EditBoxBinding::getPasswordChar(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Char result = self->getPasswordChar();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getPasswordChar: %s", error.c_str());
}

// MyGUI::EditBox::setEditWordWrap(bool _value) -> void  [MyGUI_EditBox.h:153, exported]
int EditBoxBinding::setEditWordWrap(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setEditWordWrap(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setEditWordWrap: %s", error.c_str());
}

// MyGUI::EditBox::getEditWordWrap() const -> bool  [MyGUI_EditBox.h:155, exported]
int EditBoxBinding::getEditWordWrap(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getEditWordWrap();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getEditWordWrap: %s", error.c_str());
}

// MyGUI::EditBox::setTabPrinting(bool _value) -> void  [MyGUI_EditBox.h:162, exported]
int EditBoxBinding::setTabPrinting(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setTabPrinting(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setTabPrinting: %s", error.c_str());
}

// MyGUI::EditBox::getTabPrinting() const -> bool  [MyGUI_EditBox.h:164, exported]
int EditBoxBinding::getTabPrinting(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getTabPrinting();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getTabPrinting: %s", error.c_str());
}

// MyGUI::EditBox::getInvertSelected() -> bool  [MyGUI_EditBox.h:167, exported]
int EditBoxBinding::getInvertSelected(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getInvertSelected();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getInvertSelected: %s", error.c_str());
}

// MyGUI::EditBox::setInvertSelected(bool _value) -> void  [MyGUI_EditBox.h:171, exported]
int EditBoxBinding::setInvertSelected(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setInvertSelected(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setInvertSelected: %s", error.c_str());
}

// MyGUI::EditBox::setPosition(const MyGUI::IntPoint & _value) -> void  [MyGUI_EditBox.h:174, exported]
static int EditBox_setPosition_0(lua_State* L, MyGUI::EditBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _value = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
        self->setPosition(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setPosition: %s", error.c_str());
}

// MyGUI::EditBox::setPosition(int _left, int _top) -> void  [MyGUI_EditBox.h:181, exported]
static int EditBox_setPosition_1(lua_State* L, MyGUI::EditBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _left = (int)luaL_checkinteger(L, 2);
        int _top = (int)luaL_checkinteger(L, 3);
        self->setPosition(_left, _top);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setPosition: %s", error.c_str());
}

// Overloads: setPosition(IntPoint _value) and setPosition(integer _left, integer _top).
int EditBoxBinding::setPosition(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr) return EditBox_setPosition_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return EditBox_setPosition_1(L, self, argc);
    return luaL_error(L, "MyGUI::EditBox::setPosition: no matching overload; expected setPosition(IntPoint _value) or setPosition(integer _left, integer _top)");
}

// MyGUI::EditBox::setSize(const MyGUI::IntSize & _value) -> void  [MyGUI_EditBox.h:176, exported]
static int EditBox_setSize_0(lua_State* L, MyGUI::EditBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _value = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        self->setSize(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setSize: %s", error.c_str());
}

// MyGUI::EditBox::setSize(int _width, int _height) -> void  [MyGUI_EditBox.h:183, exported]
static int EditBox_setSize_1(lua_State* L, MyGUI::EditBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _width = (int)luaL_checkinteger(L, 2);
        int _height = (int)luaL_checkinteger(L, 3);
        self->setSize(_width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setSize: %s", error.c_str());
}

// Overloads: setSize(IntSize _value) and setSize(integer _width, integer _height).
int EditBoxBinding::setSize(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return EditBox_setSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return EditBox_setSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::EditBox::setSize: no matching overload; expected setSize(IntSize _value) or setSize(integer _width, integer _height)");
}

// MyGUI::EditBox::setCoord(const MyGUI::IntCoord & _value) -> void  [MyGUI_EditBox.h:178, exported]
static int EditBox_setCoord_0(lua_State* L, MyGUI::EditBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> _value = *checkObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName());
        self->setCoord(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setCoord: %s", error.c_str());
}

// MyGUI::EditBox::setCoord(int _left, int _top, int _width, int _height) -> void  [MyGUI_EditBox.h:185, exported]
static int EditBox_setCoord_1(lua_State* L, MyGUI::EditBox* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _left = (int)luaL_checkinteger(L, 2);
        int _top = (int)luaL_checkinteger(L, 3);
        int _width = (int)luaL_checkinteger(L, 4);
        int _height = (int)luaL_checkinteger(L, 5);
        self->setCoord(_left, _top, _width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setCoord: %s", error.c_str());
}

// Overloads: setCoord(IntCoord _value) and setCoord(integer _left, integer _top, integer _width, integer _height).
int EditBoxBinding::setCoord(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName()) != nullptr) return EditBox_setCoord_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return EditBox_setCoord_1(L, self, argc);
    return luaL_error(L, "MyGUI::EditBox::setCoord: no matching overload; expected setCoord(IntCoord _value) or setCoord(integer _left, integer _top, integer _width, integer _height)");
}

// MyGUI::EditBox::setVisibleVScroll(bool _value) -> void  [MyGUI_EditBox.h:188, exported]
int EditBoxBinding::setVisibleVScroll(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setVisibleVScroll(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setVisibleVScroll: %s", error.c_str());
}

// MyGUI::EditBox::isVisibleVScroll() const -> bool  [MyGUI_EditBox.h:190, exported]
int EditBoxBinding::isVisibleVScroll(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isVisibleVScroll();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::isVisibleVScroll: %s", error.c_str());
}

// MyGUI::EditBox::getVScrollRange() const -> size_t  [MyGUI_EditBox.h:197, exported]
int EditBoxBinding::getVScrollRange(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getVScrollRange();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getVScrollRange: %s", error.c_str());
}

// MyGUI::EditBox::getVScrollPosition() -> size_t  [MyGUI_EditBox.h:199, exported]
int EditBoxBinding::getVScrollPosition(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getVScrollPosition();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getVScrollPosition: %s", error.c_str());
}

// MyGUI::EditBox::setVScrollPosition(size_t _index) -> void  [MyGUI_EditBox.h:201, exported]
int EditBoxBinding::setVScrollPosition(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->setVScrollPosition(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setVScrollPosition: %s", error.c_str());
}

// MyGUI::EditBox::setVisibleHScroll(bool _value) -> void  [MyGUI_EditBox.h:204, exported]
int EditBoxBinding::setVisibleHScroll(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setVisibleHScroll(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setVisibleHScroll: %s", error.c_str());
}

// MyGUI::EditBox::isVisibleHScroll() const -> bool  [MyGUI_EditBox.h:206, exported]
int EditBoxBinding::isVisibleHScroll(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isVisibleHScroll();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::isVisibleHScroll: %s", error.c_str());
}

// MyGUI::EditBox::getHScrollRange() const -> size_t  [MyGUI_EditBox.h:212, exported]
int EditBoxBinding::getHScrollRange(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getHScrollRange();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getHScrollRange: %s", error.c_str());
}

// MyGUI::EditBox::getHScrollPosition() -> size_t  [MyGUI_EditBox.h:214, exported]
int EditBoxBinding::getHScrollPosition(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getHScrollPosition();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getHScrollPosition: %s", error.c_str());
}

// MyGUI::EditBox::setHScrollPosition(size_t _index) -> void  [MyGUI_EditBox.h:216, exported]
int EditBoxBinding::setHScrollPosition(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->setHScrollPosition(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::setHScrollPosition: %s", error.c_str());
}

// MyGUI::EditBox::setFontName(const std::string & _value) -> void  [MyGUI_EditBox.h:220, exported]
int EditBoxBinding::setFontName(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::EditBox::setFontName: %s", error.c_str());
}

// MyGUI::EditBox::setFontHeight(int _value) -> void  [MyGUI_EditBox.h:222, exported]
int EditBoxBinding::setFontHeight(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::EditBox::setFontHeight: %s", error.c_str());
}

// MyGUI::EditBox::setTextAlign(MyGUI::Align _value) -> void  [MyGUI_EditBox.h:225, exported]
int EditBoxBinding::setTextAlign(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::EditBox::setTextAlign: %s", error.c_str());
}

// MyGUI::EditBox::setTextColour(const MyGUI::Colour & _value) -> void  [MyGUI_EditBox.h:227, exported]
int EditBoxBinding::setTextColour(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::EditBox::setTextColour: %s", error.c_str());
}

// MyGUI::EditBox::getTextRegion() -> MyGUI::IntCoord  [MyGUI_EditBox.h:230, exported]
int EditBoxBinding::getTextRegion(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::EditBox::getTextRegion: %s", error.c_str());
}

// MyGUI::EditBox::getTextSize() -> MyGUI::IntSize  [MyGUI_EditBox.h:233, exported]
int EditBoxBinding::getTextSize(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::EditBox::getTextSize: %s", error.c_str());
}

// MyGUI::EditBox::setTextShadowColour(const MyGUI::Colour & _value) -> void  [MyGUI_EditBox.h:236, exported]
int EditBoxBinding::setTextShadowColour(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::EditBox::setTextShadowColour: %s", error.c_str());
}

// MyGUI::EditBox::setTextShadow(bool _value) -> void  [MyGUI_EditBox.h:239, exported]
int EditBoxBinding::setTextShadow(lua_State* L)
{
    MyGUI::EditBox* self = EditBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::EditBox::setTextShadow: %s", error.c_str());
}

// Statics and constructors

// MyGUI::EditBox::getClassTypeName() -> const std::string &  [MyGUI_EditBox.h:30, inline]
int EditBoxBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::EditBox::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::EditBox::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 30: bool isType(...) - unsupported arg type (std::type_info)
  line 30: bool isType(...) - template method
*/

/*
Skipped properties needing manual binding:
  line 246: eventEditSelectAccept (MyGUI::EventPair<MyGUI::EventHandle_WidgetVoid, MyGUI::EventHandle_EditPtr>) - event (manual on/off)
  line 252: eventEditTextChange (MyGUI::EventPair<MyGUI::EventHandle_WidgetVoid, MyGUI::EventHandle_EditPtr>) - event (manual on/off)
*/

// Registration

int EditBoxBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.EditBox", (void*)getInstance(L, 1));
}

void EditBoxBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", EditBoxBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", EditBoxBinding::getTypeName },
        { "setTextIntervalColour", EditBoxBinding::setTextIntervalColour },
        { "getTextSelectionStart", EditBoxBinding::getTextSelectionStart },
        { "getTextSelectionEnd", EditBoxBinding::getTextSelectionEnd },
        { "getTextSelectionLength", EditBoxBinding::getTextSelectionLength },
        { "getTextInterval", EditBoxBinding::getTextInterval },
        { "setTextSelection", EditBoxBinding::setTextSelection },
        { "deleteTextSelection", EditBoxBinding::deleteTextSelection },
        { "getTextSelection", EditBoxBinding::getTextSelection },
        { "isTextSelection", EditBoxBinding::isTextSelection },
        { "setTextSelectionColour", EditBoxBinding::setTextSelectionColour },
        { "setTextCursor", EditBoxBinding::setTextCursor },
        { "getTextCursor", EditBoxBinding::getTextCursor },
        { "setCaption", EditBoxBinding::setCaption },
        { "getCaption", EditBoxBinding::getCaption },
        { "setOnlyText", EditBoxBinding::setOnlyText },
        { "getOnlyText", EditBoxBinding::getOnlyText },
        { "getTextLength", EditBoxBinding::getTextLength },
        { "setOverflowToTheLeft", EditBoxBinding::setOverflowToTheLeft },
        { "getOverflowToTheLeft", EditBoxBinding::getOverflowToTheLeft },
        { "setMaxTextLength", EditBoxBinding::setMaxTextLength },
        { "getMaxTextLength", EditBoxBinding::getMaxTextLength },
        { "insertText", EditBoxBinding::insertText },
        { "addText", EditBoxBinding::addText },
        { "eraseText", EditBoxBinding::eraseText },
        { "setEditReadOnly", EditBoxBinding::setEditReadOnly },
        { "getEditReadOnly", EditBoxBinding::getEditReadOnly },
        { "setEditPassword", EditBoxBinding::setEditPassword },
        { "getEditPassword", EditBoxBinding::getEditPassword },
        { "setEditMultiLine", EditBoxBinding::setEditMultiLine },
        { "getEditMultiLine", EditBoxBinding::getEditMultiLine },
        { "setEditStatic", EditBoxBinding::setEditStatic },
        { "getEditStatic", EditBoxBinding::getEditStatic },
        { "setPasswordChar", EditBoxBinding::setPasswordChar },
        { "getPasswordChar", EditBoxBinding::getPasswordChar },
        { "setEditWordWrap", EditBoxBinding::setEditWordWrap },
        { "getEditWordWrap", EditBoxBinding::getEditWordWrap },
        { "setTabPrinting", EditBoxBinding::setTabPrinting },
        { "getTabPrinting", EditBoxBinding::getTabPrinting },
        { "getInvertSelected", EditBoxBinding::getInvertSelected },
        { "setInvertSelected", EditBoxBinding::setInvertSelected },
        { "setPosition", EditBoxBinding::setPosition },
        { "setSize", EditBoxBinding::setSize },
        { "setCoord", EditBoxBinding::setCoord },
        { "setVisibleVScroll", EditBoxBinding::setVisibleVScroll },
        { "isVisibleVScroll", EditBoxBinding::isVisibleVScroll },
        { "getVScrollRange", EditBoxBinding::getVScrollRange },
        { "getVScrollPosition", EditBoxBinding::getVScrollPosition },
        { "setVScrollPosition", EditBoxBinding::setVScrollPosition },
        { "setVisibleHScroll", EditBoxBinding::setVisibleHScroll },
        { "isVisibleHScroll", EditBoxBinding::isVisibleHScroll },
        { "getHScrollRange", EditBoxBinding::getHScrollRange },
        { "getHScrollPosition", EditBoxBinding::getHScrollPosition },
        { "setHScrollPosition", EditBoxBinding::setHScrollPosition },
        { "setFontName", EditBoxBinding::setFontName },
        { "setFontHeight", EditBoxBinding::setFontHeight },
        { "setTextAlign", EditBoxBinding::setTextAlign },
        { "setTextColour", EditBoxBinding::setTextColour },
        { "getTextRegion", EditBoxBinding::getTextRegion },
        { "getTextSize", EditBoxBinding::getTextSize },
        { "setTextShadowColour", EditBoxBinding::setTextShadowColour },
        { "setTextShadow", EditBoxBinding::setTextShadow },
        { 0, 0 }
    };

    registerClass(
        L,
        EditBoxBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, EditBoxBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.EditBox -> MyGUI.TextBox) is wired in Register.cpp
    // setMetatableParent(L, EditBoxBinding::getMetatableName(), TextBoxBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.EditBox");
    registerStaticMethod(L, "getClassTypeName", EditBoxBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
