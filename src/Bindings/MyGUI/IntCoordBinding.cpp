// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class IntCoord
// Source: MyGUI_TCoord.h class MyGUI::types::TCoord<int>
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_TCoord.h>
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::types::TCoord<int>* IntCoordBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::types::TCoord<int> >(L, idx, IntCoordBinding::getMetatableName());
}

// Getters and setters

// MyGUI::types::TCoord::left: int  [MyGUI_TCoord.h:22]
static int IntCoord_get_left(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->left);
    return 1;
}

static int IntCoord_set_left(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    int value = (int)luaL_checkinteger(L, 2);
    self->left = value;
    return 0;
}

// MyGUI::types::TCoord::top: int  [MyGUI_TCoord.h:23]
static int IntCoord_get_top(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->top);
    return 1;
}

static int IntCoord_set_top(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    int value = (int)luaL_checkinteger(L, 2);
    self->top = value;
    return 0;
}

// MyGUI::types::TCoord::width: int  [MyGUI_TCoord.h:24]
static int IntCoord_get_width(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->width);
    return 1;
}

static int IntCoord_set_width(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    int value = (int)luaL_checkinteger(L, 2);
    self->width = value;
    return 0;
}

// MyGUI::types::TCoord::height: int  [MyGUI_TCoord.h:25]
static int IntCoord_get_height(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->height);
    return 1;
}

static int IntCoord_set_height(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    int value = (int)luaL_checkinteger(L, 2);
    self->height = value;
    return 0;
}

// Methods

// MyGUI::types::TCoord::operator-=(const MyGUI::types::TCoord<int> & _obj) -> MyGUI::types::TCoord<int> &  [MyGUI_TCoord.h:59, inline]
int IntCoordBinding::operator_sub_assign(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> _obj = *checkObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName());
        MyGUI::types::TCoord<int>& result = (*self) -= _obj;
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator-=: %s", error.c_str());
}

// MyGUI::types::TCoord::operator+=(const MyGUI::types::TCoord<int> & _obj) -> MyGUI::types::TCoord<int> &  [MyGUI_TCoord.h:68, inline]
int IntCoordBinding::operator_add_assign(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> _obj = *checkObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName());
        MyGUI::types::TCoord<int>& result = (*self) += _obj;
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator+=: %s", error.c_str());
}

// MyGUI::types::TCoord::operator-(const MyGUI::types::TCoord<int> & _obj) const -> MyGUI::types::TCoord<int>  [MyGUI_TCoord.h:77, inline]
static int IntCoord_operator_sub_0(lua_State* L, MyGUI::types::TCoord<int>* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> _obj = *checkObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName());
        MyGUI::types::TCoord<int> result = (*self) - _obj;
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator-: %s", error.c_str());
}

// MyGUI::types::TCoord::operator-(const MyGUI::types::TPoint<int> & _obj) const -> MyGUI::types::TCoord<int>  [MyGUI_TCoord.h:82, inline]
static int IntCoord_operator_sub_1(lua_State* L, MyGUI::types::TCoord<int>* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _obj = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
        MyGUI::types::TCoord<int> result = (*self) - _obj;
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator-: %s", error.c_str());
}

// MyGUI::types::TCoord::operator-(const MyGUI::types::TSize<int> & _obj) const -> MyGUI::types::TCoord<int>  [MyGUI_TCoord.h:87, inline]
static int IntCoord_operator_sub_2(lua_State* L, MyGUI::types::TCoord<int>* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _obj = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        MyGUI::types::TCoord<int> result = (*self) - _obj;
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator-: %s", error.c_str());
}

// Overloads: operator_sub(IntCoord _obj), operator_sub(IntPoint _obj) and operator_sub(IntSize _obj).
int IntCoordBinding::operator_sub(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName()) != nullptr) return IntCoord_operator_sub_0(L, self, argc);
    if (argc == 1 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr) return IntCoord_operator_sub_1(L, self, argc);
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return IntCoord_operator_sub_2(L, self, argc);
    return luaL_error(L, "MyGUI::types::TCoord::operator-: no matching overload; expected operator_sub(IntCoord _obj) or operator_sub(IntPoint _obj) or operator_sub(IntSize _obj)");
}

// MyGUI::types::TCoord::operator+(const MyGUI::types::TCoord<int> & _obj) const -> MyGUI::types::TCoord<int>  [MyGUI_TCoord.h:92, inline]
static int IntCoord_operator_add_0(lua_State* L, MyGUI::types::TCoord<int>* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> _obj = *checkObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName());
        MyGUI::types::TCoord<int> result = (*self) + _obj;
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator+: %s", error.c_str());
}

// MyGUI::types::TCoord::operator+(const MyGUI::types::TPoint<int> & _obj) const -> MyGUI::types::TCoord<int>  [MyGUI_TCoord.h:97, inline]
static int IntCoord_operator_add_1(lua_State* L, MyGUI::types::TCoord<int>* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _obj = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
        MyGUI::types::TCoord<int> result = (*self) + _obj;
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator+: %s", error.c_str());
}

// MyGUI::types::TCoord::operator+(const MyGUI::types::TSize<int> & _obj) const -> MyGUI::types::TCoord<int>  [MyGUI_TCoord.h:102, inline]
static int IntCoord_operator_add_2(lua_State* L, MyGUI::types::TCoord<int>* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _obj = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        MyGUI::types::TCoord<int> result = (*self) + _obj;
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator+: %s", error.c_str());
}

// Overloads: operator_add(IntCoord _obj), operator_add(IntPoint _obj) and operator_add(IntSize _obj).
int IntCoordBinding::operator_add(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName()) != nullptr) return IntCoord_operator_add_0(L, self, argc);
    if (argc == 1 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr) return IntCoord_operator_add_1(L, self, argc);
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return IntCoord_operator_add_2(L, self, argc);
    return luaL_error(L, "MyGUI::types::TCoord::operator+: no matching overload; expected operator_add(IntCoord _obj) or operator_add(IntPoint _obj) or operator_add(IntSize _obj)");
}

// MyGUI::types::TCoord::operator==(const MyGUI::types::TCoord<int> & _obj) const -> bool  [MyGUI_TCoord.h:140, inline]
int IntCoordBinding::operator_eq(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> _obj = *checkObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName());
        bool result = (*self) == _obj;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator==: %s", error.c_str());
}

// MyGUI::types::TCoord::right() const -> int  [MyGUI_TCoord.h:150, inline]
int IntCoordBinding::right(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->right();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::right: %s", error.c_str());
}

// MyGUI::types::TCoord::bottom() const -> int  [MyGUI_TCoord.h:155, inline]
int IntCoordBinding::bottom(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->bottom();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::bottom: %s", error.c_str());
}

// MyGUI::types::TCoord::clear() -> void  [MyGUI_TCoord.h:160, inline]
int IntCoordBinding::clear(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->clear();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::clear: %s", error.c_str());
}

// MyGUI::types::TCoord::set(const int & _left, const int & _top, const int & _width, const int & _height) -> void  [MyGUI_TCoord.h:165, inline]
int IntCoordBinding::set(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _left = (int)luaL_checkinteger(L, 2);
        int _top = (int)luaL_checkinteger(L, 3);
        int _width = (int)luaL_checkinteger(L, 4);
        int _height = (int)luaL_checkinteger(L, 5);
        self->set(_left, _top, _width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::set: %s", error.c_str());
}

// MyGUI::types::TCoord::swap(MyGUI::types::TCoord<int> & _value) -> void  [MyGUI_TCoord.h:173, inline]
int IntCoordBinding::swap(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TCoord<int>* _value = checkObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName());
        self->swap(*_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::swap: %s", error.c_str());
}

// MyGUI::types::TCoord::empty() const -> bool  [MyGUI_TCoord.h:180, inline]
int IntCoordBinding::empty(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->empty();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::empty: %s", error.c_str());
}

// MyGUI::types::TCoord::point() const -> MyGUI::types::TPoint<int>  [MyGUI_TCoord.h:185, inline]
int IntCoordBinding::point(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> result = self->point();
        pushValue<MyGUI::types::TPoint<int> >(L, result, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::point: %s", error.c_str());
}

// MyGUI::types::TCoord::size() const -> MyGUI::types::TSize<int>  [MyGUI_TCoord.h:190, inline]
int IntCoordBinding::size(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> result = self->size();
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::size: %s", error.c_str());
}

// MyGUI::types::TCoord::inside(const MyGUI::types::TPoint<int> & _value) const -> bool  [MyGUI_TCoord.h:195, inline]
int IntCoordBinding::inside(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _value = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
        bool result = self->inside(_value);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::inside: %s", error.c_str());
}

// MyGUI::types::TCoord::print() const -> std::string  [MyGUI_TCoord.h:200, inline]
int IntCoordBinding::print(lua_State* L)
{
    MyGUI::types::TCoord<int>* self = IntCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string result = self->print();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::print: %s", error.c_str());
}

// Statics and constructors

// MyGUI::types::TCoord::parse(const std::string & _value) -> MyGUI::types::TCoord<int>  [MyGUI_TCoord.h:207, inline]
int IntCoordBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        const char* _value = luaL_checkstring(L, 1);
        MyGUI::types::TCoord<int> result = MyGUI::types::TCoord<int>::parse(_value);
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::parse: %s", error.c_str());
}

// MyGUI::types::TCoord::TCoord<T>() -> void  [MyGUI_TCoord.h:27, inline]
static int IntCoord_IntCoord_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> constructed = MyGUI::types::TCoord<int>();
        pushValue<MyGUI::types::TCoord<int> >(L, constructed, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.IntCoord: %s", error.c_str());
}

// MyGUI::types::TCoord::TCoord<T>(const MyGUI::types::TCoord<int> & _obj) -> void  [MyGUI_TCoord.h:43, inline]
static int IntCoord_IntCoord_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> _obj = *checkObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName());
        MyGUI::types::TCoord<int> constructed = MyGUI::types::TCoord<int>(_obj);
        pushValue<MyGUI::types::TCoord<int> >(L, constructed, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.IntCoord: %s", error.c_str());
}

// MyGUI::types::TCoord::TCoord<T>(const MyGUI::types::TPoint<int> & _point, const MyGUI::types::TSize<int> & _size) -> void  [MyGUI_TCoord.h:51, inline]
static int IntCoord_IntCoord_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _point = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
        MyGUI::types::TSize<int> _size = *checkObject<MyGUI::types::TSize<int> >(L, 3, IntSizeBinding::getMetatableName());
        MyGUI::types::TCoord<int> constructed = MyGUI::types::TCoord<int>(_point, _size);
        pushValue<MyGUI::types::TCoord<int> >(L, constructed, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.IntCoord: %s", error.c_str());
}

// MyGUI::types::TCoord::TCoord<T>(const int & _left, const int & _top, const int & _width, const int & _height) -> void  [MyGUI_TCoord.h:35, inline]
static int IntCoord_IntCoord_3(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _left = (int)luaL_checkinteger(L, 2);
        int _top = (int)luaL_checkinteger(L, 3);
        int _width = (int)luaL_checkinteger(L, 4);
        int _height = (int)luaL_checkinteger(L, 5);
        MyGUI::types::TCoord<int> constructed = MyGUI::types::TCoord<int>(_left, _top, _width, _height);
        pushValue<MyGUI::types::TCoord<int> >(L, constructed, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.IntCoord: %s", error.c_str());
}

// Overloads: IntCoord(), IntCoord(IntCoord _obj), IntCoord(IntPoint _point, IntSize _size) and IntCoord(integer _left, integer _top, integer _width, integer _height).
int IntCoordBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return IntCoord_IntCoord_0(L, argc);
    if (argc == 1 && testObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName()) != nullptr) return IntCoord_IntCoord_1(L, argc);
    if (argc == 2 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr && testObject<MyGUI::types::TSize<int> >(L, 3, IntSizeBinding::getMetatableName()) != nullptr) return IntCoord_IntCoord_2(L, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return IntCoord_IntCoord_3(L, argc);
    return luaL_error(L, "MyGUI.IntCoord: no matching constructor; expected IntCoord() or IntCoord(IntCoord _obj) or IntCoord(IntPoint _point, IntSize _size) or IntCoord(integer _left, integer _top, integer _width, integer _height)");
}

/*
Skipped methods needing manual binding:
  line 107: MyGUI::types::TCoord<int> & operator_assign(...) - operator
  line 117: MyGUI::types::TCoord<int> & operator_assign(...) - template method
  line 126: MyGUI::types::TCoord<int> & operator_assign(...) - operator
  line 133: MyGUI::types::TCoord<int> & operator_assign(...) - operator
  line 145: bool operator_ne(...) - operator
*/

// Registration

int IntCoordBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.IntCoord", (void*)getInstance(L, 1));
}

void IntCoordBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<MyGUI::types::TCoord<int> > },
        { "__tostring", IntCoordBinding::tostring },
        { "__sub", IntCoordBinding::operator_sub },
        { "__add", IntCoordBinding::operator_add },
        { "__eq", IntCoordBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "operator_sub_assign", IntCoordBinding::operator_sub_assign },
        { "operator_add_assign", IntCoordBinding::operator_add_assign },
        { "operator_sub", IntCoordBinding::operator_sub },
        { "operator_add", IntCoordBinding::operator_add },
        { "operator_eq", IntCoordBinding::operator_eq },
        { "right", IntCoordBinding::right },
        { "bottom", IntCoordBinding::bottom },
        { "clear", IntCoordBinding::clear },
        { "set", IntCoordBinding::set },
        { "swap", IntCoordBinding::swap },
        { "empty", IntCoordBinding::empty },
        { "point", IntCoordBinding::point },
        { "size", IntCoordBinding::size },
        { "inside", IntCoordBinding::inside },
        { "print", IntCoordBinding::print },
        { 0, 0 }
    };

    registerClass(
        L,
        IntCoordBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, IntCoordBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "left", IntCoord_get_left);
    registerGetter(L, "top", IntCoord_get_top);
    registerGetter(L, "width", IntCoord_get_width);
    registerGetter(L, "height", IntCoord_get_height);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "left", IntCoord_set_left);
    registerSetter(L, "top", IntCoord_set_top);
    registerSetter(L, "width", IntCoord_set_width);
    registerSetter(L, "height", IntCoord_set_height);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.IntCoord");
    registerStaticMethod(L, "parse", IntCoordBinding::parse);
    registerConstructor(L, IntCoordBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
