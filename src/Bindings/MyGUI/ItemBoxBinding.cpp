// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ItemBox
// Source: MyGUI_ItemBox.h class MyGUI::ItemBox
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_ItemBox.h>
#include "Bindings/MyGUI/ItemBoxBinding.h"
#include "Bindings/MyGUI/DDContainerBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::ItemBox* ItemBoxBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::ItemBox>(L, idx);
}

// Methods

// MyGUI::ItemBox::getTypeName() const -> const std::string &  [MyGUI_ItemBox.h:34, inline]
int ItemBoxBinding::getTypeName(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ItemBox::getTypeName: %s", error.c_str());
}

// MyGUI::ItemBox::getItemCount() const -> size_t  [MyGUI_ItemBox.h:43, exported]
int ItemBoxBinding::getItemCount(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ItemBox::getItemCount: %s", error.c_str());
}

// MyGUI::ItemBox::insertItemAt(size_t _index, MyGUI::Any _data = Any::Null, bool update = true) -> void  [MyGUI_ItemBox.h:46, exported, args 1]
int ItemBoxBinding::insertItemAt(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->insertItemAt(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::insertItemAt: %s", error.c_str());
}

// MyGUI::ItemBox::addItem(MyGUI::Any _data = Any::Null, bool update = true) -> void  [MyGUI_ItemBox.h:49, exported, args 0]
int ItemBoxBinding::addItem(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->addItem();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::addItem: %s", error.c_str());
}

// MyGUI::ItemBox::removeItemAt(size_t _index, bool update = true) -> void  [MyGUI_ItemBox.h:52, exported]
int ItemBoxBinding::removeItemAt(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            bool update = lua_toboolean(L, 3) != 0;
            self->removeItemAt(_index, update);
            return 0;
        }
        self->removeItemAt(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::removeItemAt: %s", error.c_str());
}

// MyGUI::ItemBox::removeAllItems() -> void  [MyGUI_ItemBox.h:55, exported]
int ItemBoxBinding::removeAllItems(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ItemBox::removeAllItems: %s", error.c_str());
}

// MyGUI::ItemBox::redrawItemAt(size_t _index) -> void  [MyGUI_ItemBox.h:58, exported]
int ItemBoxBinding::redrawItemAt(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        self->redrawItemAt(_index);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::redrawItemAt: %s", error.c_str());
}

// MyGUI::ItemBox::redrawAllItems() -> void  [MyGUI_ItemBox.h:61, exported]
int ItemBoxBinding::redrawAllItems(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->redrawAllItems();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::redrawAllItems: %s", error.c_str());
}

// MyGUI::ItemBox::getIndexSelected() const -> size_t  [MyGUI_ItemBox.h:68, exported]
int ItemBoxBinding::getIndexSelected(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ItemBox::getIndexSelected: %s", error.c_str());
}

// MyGUI::ItemBox::setIndexSelected(size_t _index) -> void  [MyGUI_ItemBox.h:71, exported]
int ItemBoxBinding::setIndexSelected(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ItemBox::setIndexSelected: %s", error.c_str());
}

// MyGUI::ItemBox::clearIndexSelected() -> void  [MyGUI_ItemBox.h:74, exported]
int ItemBoxBinding::clearIndexSelected(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ItemBox::clearIndexSelected: %s", error.c_str());
}

// MyGUI::ItemBox::clearItemDataAt(size_t _index) -> void  [MyGUI_ItemBox.h:84, exported]
int ItemBoxBinding::clearItemDataAt(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ItemBox::clearItemDataAt: %s", error.c_str());
}

// MyGUI::ItemBox::setVerticalAlignment(bool _value) -> void  [MyGUI_ItemBox.h:96, exported]
int ItemBoxBinding::setVerticalAlignment(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setVerticalAlignment(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::setVerticalAlignment: %s", error.c_str());
}

// MyGUI::ItemBox::getVerticalAlignment() const -> bool  [MyGUI_ItemBox.h:98, exported]
int ItemBoxBinding::getVerticalAlignment(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getVerticalAlignment();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::getVerticalAlignment: %s", error.c_str());
}

// MyGUI::ItemBox::getIndexByWidget(MyGUI::Widget * _widget) -> size_t  [MyGUI_ItemBox.h:101, exported]
int ItemBoxBinding::getIndexByWidget(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Widget* _widget = MyGUIBindings::checkWidget<MyGUI::Widget>(L, 2);
        size_t result = self->getIndexByWidget(_widget);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::getIndexByWidget: %s", error.c_str());
}

// MyGUI::ItemBox::getWidgetDrag() -> MyGUI::Widget *  [MyGUI_ItemBox.h:104, exported]
int ItemBoxBinding::getWidgetDrag(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Widget* result = self->getWidgetDrag();
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::getWidgetDrag: %s", error.c_str());
}

// MyGUI::ItemBox::getWidgetByIndex(size_t _index) -> MyGUI::Widget *  [MyGUI_ItemBox.h:111, exported]
int ItemBoxBinding::getWidgetByIndex(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::Widget* result = self->getWidgetByIndex(_index);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::getWidgetByIndex: %s", error.c_str());
}

// MyGUI::ItemBox::resetDrag() -> void  [MyGUI_ItemBox.h:114, exported]
int ItemBoxBinding::resetDrag(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->resetDrag();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::resetDrag: %s", error.c_str());
}

// MyGUI::ItemBox::setPosition(const MyGUI::IntPoint & _value) -> void  [MyGUI_ItemBox.h:117, exported]
static int ItemBox_setPosition_0(lua_State* L, MyGUI::ItemBox* self, int argc)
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
    return luaL_error(L, "MyGUI::ItemBox::setPosition: %s", error.c_str());
}

// MyGUI::ItemBox::setPosition(int _left, int _top) -> void  [MyGUI_ItemBox.h:124, exported]
static int ItemBox_setPosition_1(lua_State* L, MyGUI::ItemBox* self, int argc)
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
    return luaL_error(L, "MyGUI::ItemBox::setPosition: %s", error.c_str());
}

// Overloads: setPosition(IntPoint _value) and setPosition(integer _left, integer _top).
int ItemBoxBinding::setPosition(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr) return ItemBox_setPosition_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return ItemBox_setPosition_1(L, self, argc);
    return luaL_error(L, "MyGUI::ItemBox::setPosition: no matching overload; expected setPosition(IntPoint _value) or setPosition(integer _left, integer _top)");
}

// MyGUI::ItemBox::setSize(const MyGUI::IntSize & _value) -> void  [MyGUI_ItemBox.h:119, exported]
static int ItemBox_setSize_0(lua_State* L, MyGUI::ItemBox* self, int argc)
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
    return luaL_error(L, "MyGUI::ItemBox::setSize: %s", error.c_str());
}

// MyGUI::ItemBox::setSize(int _width, int _height) -> void  [MyGUI_ItemBox.h:126, exported]
static int ItemBox_setSize_1(lua_State* L, MyGUI::ItemBox* self, int argc)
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
    return luaL_error(L, "MyGUI::ItemBox::setSize: %s", error.c_str());
}

// Overloads: setSize(IntSize _value) and setSize(integer _width, integer _height).
int ItemBoxBinding::setSize(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return ItemBox_setSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return ItemBox_setSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::ItemBox::setSize: no matching overload; expected setSize(IntSize _value) or setSize(integer _width, integer _height)");
}

// MyGUI::ItemBox::setCoord(const MyGUI::IntCoord & _value) -> void  [MyGUI_ItemBox.h:121, exported]
static int ItemBox_setCoord_0(lua_State* L, MyGUI::ItemBox* self, int argc)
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
    return luaL_error(L, "MyGUI::ItemBox::setCoord: %s", error.c_str());
}

// MyGUI::ItemBox::setCoord(int _left, int _top, int _width, int _height) -> void  [MyGUI_ItemBox.h:128, exported]
static int ItemBox_setCoord_1(lua_State* L, MyGUI::ItemBox* self, int argc)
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
    return luaL_error(L, "MyGUI::ItemBox::setCoord: %s", error.c_str());
}

// Overloads: setCoord(IntCoord _value) and setCoord(integer _left, integer _top, integer _width, integer _height).
int ItemBoxBinding::setCoord(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName()) != nullptr) return ItemBox_setCoord_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return ItemBox_setCoord_1(L, self, argc);
    return luaL_error(L, "MyGUI::ItemBox::setCoord: no matching overload; expected setCoord(IntCoord _value) or setCoord(integer _left, integer _top, integer _width, integer _height)");
}

// MyGUI::ItemBox::setViewOffset(const MyGUI::IntPoint & _value) -> void  [MyGUI_ItemBox.h:131, exported]
int ItemBoxBinding::setViewOffset(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _value = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
        self->setViewOffset(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::setViewOffset: %s", error.c_str());
}

// MyGUI::ItemBox::getViewOffset() -> MyGUI::IntPoint  [MyGUI_ItemBox.h:133, exported]
int ItemBoxBinding::getViewOffset(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> result = self->getViewOffset();
        pushValue<MyGUI::types::TPoint<int> >(L, result, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::getViewOffset: %s", error.c_str());
}

// MyGUI::ItemBox::getViewSize() -> MyGUI::IntSize  [MyGUI_ItemBox.h:135, exported]
int ItemBoxBinding::getViewSize(lua_State* L)
{
    MyGUI::ItemBox* self = ItemBoxBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> result = self->getViewSize();
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::getViewSize: %s", error.c_str());
}

// Statics and constructors

// MyGUI::ItemBox::getClassTypeName() -> const std::string &  [MyGUI_ItemBox.h:34, inline]
int ItemBoxBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::ItemBox::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ItemBox::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 34: bool isType(...) - unsupported arg type (std::type_info)
  line 34: bool isType(...) - template method
  line 81: void setItemDataAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 88: ValueType * getItemDataAt(...) - template method
  line 190: void _resetContainer(...) - internal API (underscore prefix)
  line 46: void insertItemAt(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 49: void addItem(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
*/

/*
Skipped properties needing manual binding:
  line 143: requestCreateWidgetItem (MyGUI::EventHandle_ItemBoxPtrWidgetPtr) - event (manual on/off)
  line 151: requestCoordItem (MyGUI::EventHandle_ItemBoxPtrIntCoordRefBool) - event (manual on/off)
  line 159: requestDrawItem (MyGUI::EventHandle_ItemBoxPtrWidgetPtrCIBCellDrawInfoRef) - event (manual on/off)
  line 166: eventSelectItemAccept (MyGUI::EventHandle_ItemBoxPtrSizeT) - event (manual on/off)
  line 173: eventChangeItemPosition (MyGUI::EventHandle_ItemBoxPtrSizeT) - event (manual on/off)
  line 180: eventMouseItemActivate (MyGUI::EventHandle_ItemBoxPtrSizeT) - event (manual on/off)
  line 187: eventNotifyItem (MyGUI::EventHandle_ItemBoxPtrCIBNotifyCellDataRef) - event (manual on/off)
*/

// Registration

int ItemBoxBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.ItemBox", (void*)getInstance(L, 1));
}

void ItemBoxBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ItemBoxBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", ItemBoxBinding::getTypeName },
        { "getItemCount", ItemBoxBinding::getItemCount },
        { "insertItemAt", ItemBoxBinding::insertItemAt },
        { "addItem", ItemBoxBinding::addItem },
        { "removeItemAt", ItemBoxBinding::removeItemAt },
        { "removeAllItems", ItemBoxBinding::removeAllItems },
        { "redrawItemAt", ItemBoxBinding::redrawItemAt },
        { "redrawAllItems", ItemBoxBinding::redrawAllItems },
        { "getIndexSelected", ItemBoxBinding::getIndexSelected },
        { "setIndexSelected", ItemBoxBinding::setIndexSelected },
        { "clearIndexSelected", ItemBoxBinding::clearIndexSelected },
        { "clearItemDataAt", ItemBoxBinding::clearItemDataAt },
        { "setVerticalAlignment", ItemBoxBinding::setVerticalAlignment },
        { "getVerticalAlignment", ItemBoxBinding::getVerticalAlignment },
        { "getIndexByWidget", ItemBoxBinding::getIndexByWidget },
        { "getWidgetDrag", ItemBoxBinding::getWidgetDrag },
        { "getWidgetByIndex", ItemBoxBinding::getWidgetByIndex },
        { "resetDrag", ItemBoxBinding::resetDrag },
        { "setPosition", ItemBoxBinding::setPosition },
        { "setSize", ItemBoxBinding::setSize },
        { "setCoord", ItemBoxBinding::setCoord },
        { "setViewOffset", ItemBoxBinding::setViewOffset },
        { "getViewOffset", ItemBoxBinding::getViewOffset },
        { "getViewSize", ItemBoxBinding::getViewSize },
        { 0, 0 }
    };

    registerClass(
        L,
        ItemBoxBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ItemBoxBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.ItemBox -> MyGUI.DDContainer) is wired in Register.cpp
    // setMetatableParent(L, ItemBoxBinding::getMetatableName(), DDContainerBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.ItemBox");
    registerStaticMethod(L, "getClassTypeName", ItemBoxBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
