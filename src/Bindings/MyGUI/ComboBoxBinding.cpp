// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ComboBox
// Source: MyGUI_ComboBox.h class MyGUI::ComboBox
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_ComboBox.h>
#include "Bindings/MyGUI/ComboBoxBinding.h"
#include "Bindings/MyGUI/EditBoxBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::ComboBox* ComboBoxBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::ComboBox>(L, idx);
}

// Methods

// MyGUI::ComboBox::getTypeName() const -> const std::string &  [MyGUI_ComboBox.h:33, inline]
int ComboBoxBinding::getTypeName(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ComboBox::getTypeName: %s", error.c_str());
}

// MyGUI::ComboBox::getItemCount() const -> size_t  [MyGUI_ComboBox.h:42, exported]
int ComboBoxBinding::getItemCount(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getItemCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::getItemCount: %s", error.c_str());
}

// MyGUI::ComboBox::insertItemAt(size_t _index, const MyGUI::UString & _name, MyGUI::Any _data = Any::Null) -> void  [MyGUI_ComboBox.h:45, exported, args 2]
int ComboBoxBinding::insertItemAt(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::UString _name = luaL_checkstring(L, 3);
        self->insertItemAt(_index, _name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::insertItemAt: %s", error.c_str());
}

// MyGUI::ComboBox::addItem(const MyGUI::UString & _name, MyGUI::Any _data = Any::Null) -> void  [MyGUI_ComboBox.h:48, exported, args 1]
int ComboBoxBinding::addItem(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString _name = luaL_checkstring(L, 2);
        self->addItem(_name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::addItem: %s", error.c_str());
}

// MyGUI::ComboBox::removeItemAt(size_t _index) -> void  [MyGUI_ComboBox.h:51, exported]
int ComboBoxBinding::removeItemAt(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->removeItemAt(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::removeItemAt: %s", error.c_str());
}

// MyGUI::ComboBox::removeAllItems() -> void  [MyGUI_ComboBox.h:54, exported]
int ComboBoxBinding::removeAllItems(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeAllItems();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::removeAllItems: %s", error.c_str());
}

// MyGUI::ComboBox::findItemIndexWith(const MyGUI::UString & _name) -> size_t  [MyGUI_ComboBox.h:58, exported]
int ComboBoxBinding::findItemIndexWith(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString _name = luaL_checkstring(L, 2);
        size_t result = self->findItemIndexWith(_name);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::findItemIndexWith: %s", error.c_str());
}

// MyGUI::ComboBox::getIndexSelected() const -> size_t  [MyGUI_ComboBox.h:65, exported]
int ComboBoxBinding::getIndexSelected(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getIndexSelected();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::getIndexSelected: %s", error.c_str());
}

// MyGUI::ComboBox::setIndexSelected(size_t _index) -> void  [MyGUI_ComboBox.h:68, exported]
int ComboBoxBinding::setIndexSelected(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->setIndexSelected(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::setIndexSelected: %s", error.c_str());
}

// MyGUI::ComboBox::clearIndexSelected() -> void  [MyGUI_ComboBox.h:71, exported]
int ComboBoxBinding::clearIndexSelected(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->clearIndexSelected();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::clearIndexSelected: %s", error.c_str());
}

// MyGUI::ComboBox::clearItemDataAt(size_t _index) -> void  [MyGUI_ComboBox.h:81, exported]
int ComboBoxBinding::clearItemDataAt(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->clearItemDataAt(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::clearItemDataAt: %s", error.c_str());
}

// MyGUI::ComboBox::setItemNameAt(size_t _index, const MyGUI::UString & _name) -> void  [MyGUI_ComboBox.h:95, exported]
int ComboBoxBinding::setItemNameAt(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::UString _name = luaL_checkstring(L, 3);
        self->setItemNameAt(_index, _name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::setItemNameAt: %s", error.c_str());
}

// MyGUI::ComboBox::getItemNameAt(size_t _index) -> const MyGUI::UString &  [MyGUI_ComboBox.h:98, exported]
int ComboBoxBinding::getItemNameAt(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        const MyGUI::UString& result = self->getItemNameAt(_index);
        lua_pushstring(L, result.asUTF8_c_str());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::getItemNameAt: %s", error.c_str());
}

// MyGUI::ComboBox::beginToItemAt(size_t _index) -> void  [MyGUI_ComboBox.h:105, exported]
int ComboBoxBinding::beginToItemAt(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->beginToItemAt(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::beginToItemAt: %s", error.c_str());
}

// MyGUI::ComboBox::beginToItemFirst() -> void  [MyGUI_ComboBox.h:108, exported]
int ComboBoxBinding::beginToItemFirst(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->beginToItemFirst();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::beginToItemFirst: %s", error.c_str());
}

// MyGUI::ComboBox::beginToItemLast() -> void  [MyGUI_ComboBox.h:111, exported]
int ComboBoxBinding::beginToItemLast(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->beginToItemLast();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::beginToItemLast: %s", error.c_str());
}

// MyGUI::ComboBox::beginToItemSelected() -> void  [MyGUI_ComboBox.h:114, exported]
int ComboBoxBinding::beginToItemSelected(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->beginToItemSelected();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::beginToItemSelected: %s", error.c_str());
}

// MyGUI::ComboBox::setComboModeDrop(bool _value) -> void  [MyGUI_ComboBox.h:121, exported]
int ComboBoxBinding::setComboModeDrop(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setComboModeDrop(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::setComboModeDrop: %s", error.c_str());
}

// MyGUI::ComboBox::getComboModeDrop() const -> bool  [MyGUI_ComboBox.h:123, exported]
int ComboBoxBinding::getComboModeDrop(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getComboModeDrop();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::getComboModeDrop: %s", error.c_str());
}

// MyGUI::ComboBox::setSmoothShow(bool _value) -> void  [MyGUI_ComboBox.h:126, exported]
int ComboBoxBinding::setSmoothShow(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setSmoothShow(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::setSmoothShow: %s", error.c_str());
}

// MyGUI::ComboBox::getSmoothShow() const -> bool  [MyGUI_ComboBox.h:128, exported]
int ComboBoxBinding::getSmoothShow(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getSmoothShow();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::getSmoothShow: %s", error.c_str());
}

// MyGUI::ComboBox::setMaxListLength(int _value) -> void  [MyGUI_ComboBox.h:131, exported]
int ComboBoxBinding::setMaxListLength(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _value = (int)luaL_checkinteger(L, 2);
        self->setMaxListLength(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::setMaxListLength: %s", error.c_str());
}

// MyGUI::ComboBox::getMaxListLength() const -> int  [MyGUI_ComboBox.h:133, exported]
int ComboBoxBinding::getMaxListLength(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getMaxListLength();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::getMaxListLength: %s", error.c_str());
}

// MyGUI::ComboBox::setFlowDirection(MyGUI::FlowDirection _value) -> void  [MyGUI_ComboBox.h:137, exported]
int ComboBoxBinding::setFlowDirection(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::FlowDirection _value = MyGUI::FlowDirection((MyGUI::FlowDirection::Enum)luaL_checkinteger(L, 2));
        self->setFlowDirection(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::setFlowDirection: %s", error.c_str());
}

// MyGUI::ComboBox::getFlowDirection() const -> MyGUI::FlowDirection  [MyGUI_ComboBox.h:139, exported]
int ComboBoxBinding::getFlowDirection(lua_State* L)
{
    MyGUI::ComboBox* self = ComboBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::FlowDirection result = self->getFlowDirection();
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::getFlowDirection: %s", error.c_str());
}

// Statics and constructors

// MyGUI::ComboBox::getClassTypeName() -> const std::string &  [MyGUI_ComboBox.h:33, inline]
int ComboBoxBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::ComboBox::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ComboBox::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 24: size_t _getItemCount(...) - internal API (underscore prefix)
  line 29: void _addItem(...) - internal API (underscore prefix)
  line 31: void _removeItemAt(...) - internal API (underscore prefix)
  line 33: MyGUI::Widget * _getItemAt(...) - internal API (underscore prefix)
  line 33: bool isType(...) - unsupported arg type (std::type_info)
  line 33: bool isType(...) - template method
  line 38: void _setItemNameAt(...) - internal API (underscore prefix)
  line 39: const MyGUI::UString & _getItemNameAt(...) - internal API (underscore prefix)
  line 44: void _setItemSelected(...) - internal API (underscore prefix)
  line 78: void setItemDataAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 85: ValueType * getItemDataAt(...) - template method
  line 159: size_t _getItemCount(...) - internal API (underscore prefix)
  line 160: void _addItem(...) - internal API (underscore prefix)
  line 161: void _removeItemAt(...) - internal API (underscore prefix)
  line 162: void _setItemNameAt(...) - internal API (underscore prefix)
  line 163: const MyGUI::UString & _getItemNameAt(...) - internal API (underscore prefix)
  line 165: void _resetContainer(...) - internal API (underscore prefix)
  line 45: void insertItemAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 48: void addItem(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
*/

/*
Skipped properties needing manual binding:
  line 148: eventComboAccept (MyGUI::EventPair<MyGUI::EventHandle_WidgetVoid, MyGUI::EventHandle_ComboBoxPtrSizeT>) - event (manual on/off)
  line 155: eventComboChangePosition (MyGUI::EventPair<MyGUI::EventHandle_WidgetSizeT, MyGUI::EventHandle_ComboBoxPtrSizeT>) - event (manual on/off)
*/

// Registration

int ComboBoxBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.ComboBox", (void*)getInstance(L, 1));
}

void ComboBoxBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ComboBoxBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", ComboBoxBinding::getTypeName },
        { "getItemCount", ComboBoxBinding::getItemCount },
        { "insertItemAt", ComboBoxBinding::insertItemAt },
        { "addItem", ComboBoxBinding::addItem },
        { "removeItemAt", ComboBoxBinding::removeItemAt },
        { "removeAllItems", ComboBoxBinding::removeAllItems },
        { "findItemIndexWith", ComboBoxBinding::findItemIndexWith },
        { "getIndexSelected", ComboBoxBinding::getIndexSelected },
        { "setIndexSelected", ComboBoxBinding::setIndexSelected },
        { "clearIndexSelected", ComboBoxBinding::clearIndexSelected },
        { "clearItemDataAt", ComboBoxBinding::clearItemDataAt },
        { "setItemNameAt", ComboBoxBinding::setItemNameAt },
        { "getItemNameAt", ComboBoxBinding::getItemNameAt },
        { "beginToItemAt", ComboBoxBinding::beginToItemAt },
        { "beginToItemFirst", ComboBoxBinding::beginToItemFirst },
        { "beginToItemLast", ComboBoxBinding::beginToItemLast },
        { "beginToItemSelected", ComboBoxBinding::beginToItemSelected },
        { "setComboModeDrop", ComboBoxBinding::setComboModeDrop },
        { "getComboModeDrop", ComboBoxBinding::getComboModeDrop },
        { "setSmoothShow", ComboBoxBinding::setSmoothShow },
        { "getSmoothShow", ComboBoxBinding::getSmoothShow },
        { "setMaxListLength", ComboBoxBinding::setMaxListLength },
        { "getMaxListLength", ComboBoxBinding::getMaxListLength },
        { "setFlowDirection", ComboBoxBinding::setFlowDirection },
        { "getFlowDirection", ComboBoxBinding::getFlowDirection },
        { 0, 0 }
    };

    registerClass(
        L,
        ComboBoxBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ComboBoxBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.ComboBox -> MyGUI.EditBox) is wired in Register.cpp
    // setMetatableParent(L, ComboBoxBinding::getMetatableName(), EditBoxBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.ComboBox");
    registerStaticMethod(L, "getClassTypeName", ComboBoxBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
