// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class FloatCoord
// Source: MyGUI_TCoord.h class MyGUI::types::TCoord<float>
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_TCoord.h>
#include "Bindings/MyGUI/FloatCoordBinding.h"
#include "Bindings/MyGUI/FloatPointBinding.h"
#include "Bindings/MyGUI/FloatSizeBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::types::TCoord<float>* FloatCoordBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::types::TCoord<float> >(L, idx, FloatCoordBinding::getMetatableName());
}

// Getters and setters

// MyGUI::types::TCoord::left: float  [MyGUI_TCoord.h:22]
static int FloatCoord_get_left(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->left);
    return 1;
}

static int FloatCoord_set_left(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->left = value;
    return 0;
}

// MyGUI::types::TCoord::top: float  [MyGUI_TCoord.h:23]
static int FloatCoord_get_top(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->top);
    return 1;
}

static int FloatCoord_set_top(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->top = value;
    return 0;
}

// MyGUI::types::TCoord::width: float  [MyGUI_TCoord.h:24]
static int FloatCoord_get_width(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->width);
    return 1;
}

static int FloatCoord_set_width(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->width = value;
    return 0;
}

// MyGUI::types::TCoord::height: float  [MyGUI_TCoord.h:25]
static int FloatCoord_get_height(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->height);
    return 1;
}

static int FloatCoord_set_height(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->height = value;
    return 0;
}

// Methods

// MyGUI::types::TCoord::operator-=(const MyGUI::types::TCoord<float> & _obj) -> MyGUI::types::TCoord<float> &  [MyGUI_TCoord.h:59, inline]
int FloatCoordBinding::operator_sub_assign(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TCoord<float> _obj = *checkObject<MyGUI::types::TCoord<float> >(L, 2, FloatCoordBinding::getMetatableName());
        MyGUI::types::TCoord<float>& result = (*self) -= _obj;
        pushValue<MyGUI::types::TCoord<float> >(L, result, FloatCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator-=: %s", error.c_str());
}

// MyGUI::types::TCoord::operator+=(const MyGUI::types::TCoord<float> & _obj) -> MyGUI::types::TCoord<float> &  [MyGUI_TCoord.h:68, inline]
int FloatCoordBinding::operator_add_assign(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TCoord<float> _obj = *checkObject<MyGUI::types::TCoord<float> >(L, 2, FloatCoordBinding::getMetatableName());
        MyGUI::types::TCoord<float>& result = (*self) += _obj;
        pushValue<MyGUI::types::TCoord<float> >(L, result, FloatCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator+=: %s", error.c_str());
}

// MyGUI::types::TCoord::operator-(const MyGUI::types::TCoord<float> & _obj) const -> MyGUI::types::TCoord<float>  [MyGUI_TCoord.h:77, inline]
static int FloatCoord_operator_sub_0(lua_State* L, MyGUI::types::TCoord<float>* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TCoord<float> _obj = *checkObject<MyGUI::types::TCoord<float> >(L, 2, FloatCoordBinding::getMetatableName());
        MyGUI::types::TCoord<float> result = (*self) - _obj;
        pushValue<MyGUI::types::TCoord<float> >(L, result, FloatCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator-: %s", error.c_str());
}

// MyGUI::types::TCoord::operator-(const MyGUI::types::TPoint<float> & _obj) const -> MyGUI::types::TCoord<float>  [MyGUI_TCoord.h:82, inline]
static int FloatCoord_operator_sub_1(lua_State* L, MyGUI::types::TCoord<float>* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TPoint<float> _obj = *checkObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName());
        MyGUI::types::TCoord<float> result = (*self) - _obj;
        pushValue<MyGUI::types::TCoord<float> >(L, result, FloatCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator-: %s", error.c_str());
}

// MyGUI::types::TCoord::operator-(const MyGUI::types::TSize<float> & _obj) const -> MyGUI::types::TCoord<float>  [MyGUI_TCoord.h:87, inline]
static int FloatCoord_operator_sub_2(lua_State* L, MyGUI::types::TCoord<float>* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<float> _obj = *checkObject<MyGUI::types::TSize<float> >(L, 2, FloatSizeBinding::getMetatableName());
        MyGUI::types::TCoord<float> result = (*self) - _obj;
        pushValue<MyGUI::types::TCoord<float> >(L, result, FloatCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator-: %s", error.c_str());
}

// Overloads: operator_sub(FloatCoord _obj), operator_sub(FloatPoint _obj) and operator_sub(FloatSize _obj).
int FloatCoordBinding::operator_sub(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<float> >(L, 2, FloatCoordBinding::getMetatableName()) != nullptr) return FloatCoord_operator_sub_0(L, self, argc);
    if (argc == 1 && testObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName()) != nullptr) return FloatCoord_operator_sub_1(L, self, argc);
    if (argc == 1 && testObject<MyGUI::types::TSize<float> >(L, 2, FloatSizeBinding::getMetatableName()) != nullptr) return FloatCoord_operator_sub_2(L, self, argc);
    return luaL_error(L, "MyGUI::types::TCoord::operator-: no matching overload; expected operator_sub(FloatCoord _obj) or operator_sub(FloatPoint _obj) or operator_sub(FloatSize _obj)");
}

// MyGUI::types::TCoord::operator+(const MyGUI::types::TCoord<float> & _obj) const -> MyGUI::types::TCoord<float>  [MyGUI_TCoord.h:92, inline]
static int FloatCoord_operator_add_0(lua_State* L, MyGUI::types::TCoord<float>* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TCoord<float> _obj = *checkObject<MyGUI::types::TCoord<float> >(L, 2, FloatCoordBinding::getMetatableName());
        MyGUI::types::TCoord<float> result = (*self) + _obj;
        pushValue<MyGUI::types::TCoord<float> >(L, result, FloatCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator+: %s", error.c_str());
}

// MyGUI::types::TCoord::operator+(const MyGUI::types::TPoint<float> & _obj) const -> MyGUI::types::TCoord<float>  [MyGUI_TCoord.h:97, inline]
static int FloatCoord_operator_add_1(lua_State* L, MyGUI::types::TCoord<float>* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TPoint<float> _obj = *checkObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName());
        MyGUI::types::TCoord<float> result = (*self) + _obj;
        pushValue<MyGUI::types::TCoord<float> >(L, result, FloatCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator+: %s", error.c_str());
}

// MyGUI::types::TCoord::operator+(const MyGUI::types::TSize<float> & _obj) const -> MyGUI::types::TCoord<float>  [MyGUI_TCoord.h:102, inline]
static int FloatCoord_operator_add_2(lua_State* L, MyGUI::types::TCoord<float>* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<float> _obj = *checkObject<MyGUI::types::TSize<float> >(L, 2, FloatSizeBinding::getMetatableName());
        MyGUI::types::TCoord<float> result = (*self) + _obj;
        pushValue<MyGUI::types::TCoord<float> >(L, result, FloatCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::operator+: %s", error.c_str());
}

// Overloads: operator_add(FloatCoord _obj), operator_add(FloatPoint _obj) and operator_add(FloatSize _obj).
int FloatCoordBinding::operator_add(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<float> >(L, 2, FloatCoordBinding::getMetatableName()) != nullptr) return FloatCoord_operator_add_0(L, self, argc);
    if (argc == 1 && testObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName()) != nullptr) return FloatCoord_operator_add_1(L, self, argc);
    if (argc == 1 && testObject<MyGUI::types::TSize<float> >(L, 2, FloatSizeBinding::getMetatableName()) != nullptr) return FloatCoord_operator_add_2(L, self, argc);
    return luaL_error(L, "MyGUI::types::TCoord::operator+: no matching overload; expected operator_add(FloatCoord _obj) or operator_add(FloatPoint _obj) or operator_add(FloatSize _obj)");
}

// MyGUI::types::TCoord::operator==(const MyGUI::types::TCoord<float> & _obj) const -> bool  [MyGUI_TCoord.h:140, inline]
int FloatCoordBinding::operator_eq(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TCoord<float> _obj = *checkObject<MyGUI::types::TCoord<float> >(L, 2, FloatCoordBinding::getMetatableName());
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

// MyGUI::types::TCoord::right() const -> float  [MyGUI_TCoord.h:150, inline]
int FloatCoordBinding::right(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float result = self->right();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::right: %s", error.c_str());
}

// MyGUI::types::TCoord::bottom() const -> float  [MyGUI_TCoord.h:155, inline]
int FloatCoordBinding::bottom(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float result = self->bottom();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::bottom: %s", error.c_str());
}

// MyGUI::types::TCoord::clear() -> void  [MyGUI_TCoord.h:160, inline]
int FloatCoordBinding::clear(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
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

// MyGUI::types::TCoord::set(const float & _left, const float & _top, const float & _width, const float & _height) -> void  [MyGUI_TCoord.h:165, inline]
int FloatCoordBinding::set(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float _left = (float)luaL_checknumber(L, 2);
        float _top = (float)luaL_checknumber(L, 3);
        float _width = (float)luaL_checknumber(L, 4);
        float _height = (float)luaL_checknumber(L, 5);
        self->set(_left, _top, _width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::set: %s", error.c_str());
}

// MyGUI::types::TCoord::swap(MyGUI::types::TCoord<float> & _value) -> void  [MyGUI_TCoord.h:173, inline]
int FloatCoordBinding::swap(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TCoord<float>* _value = checkObject<MyGUI::types::TCoord<float> >(L, 2, FloatCoordBinding::getMetatableName());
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
int FloatCoordBinding::empty(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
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

// MyGUI::types::TCoord::point() const -> MyGUI::types::TPoint<float>  [MyGUI_TCoord.h:185, inline]
int FloatCoordBinding::point(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<float> result = self->point();
        pushValue<MyGUI::types::TPoint<float> >(L, result, FloatPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::point: %s", error.c_str());
}

// MyGUI::types::TCoord::size() const -> MyGUI::types::TSize<float>  [MyGUI_TCoord.h:190, inline]
int FloatCoordBinding::size(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<float> result = self->size();
        pushValue<MyGUI::types::TSize<float> >(L, result, FloatSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::size: %s", error.c_str());
}

// MyGUI::types::TCoord::inside(const MyGUI::types::TPoint<float> & _value) const -> bool  [MyGUI_TCoord.h:195, inline]
int FloatCoordBinding::inside(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<float> _value = *checkObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName());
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
int FloatCoordBinding::print(lua_State* L)
{
    MyGUI::types::TCoord<float>* self = FloatCoordBinding::getInstance(L, 1);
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

// MyGUI::types::TCoord::parse(const std::string & _value) -> MyGUI::types::TCoord<float>  [MyGUI_TCoord.h:207, inline]
int FloatCoordBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        const char* _value = luaL_checkstring(L, 1);
        MyGUI::types::TCoord<float> result = MyGUI::types::TCoord<float>::parse(_value);
        pushValue<MyGUI::types::TCoord<float> >(L, result, FloatCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TCoord::parse: %s", error.c_str());
}

// MyGUI::types::TCoord::TCoord<T>() -> void  [MyGUI_TCoord.h:27, inline]
static int FloatCoord_FloatCoord_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TCoord<float> constructed = MyGUI::types::TCoord<float>();
        pushValue<MyGUI::types::TCoord<float> >(L, constructed, FloatCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.FloatCoord: %s", error.c_str());
}

// MyGUI::types::TCoord::TCoord<T>(const MyGUI::types::TCoord<float> & _obj) -> void  [MyGUI_TCoord.h:43, inline]
static int FloatCoord_FloatCoord_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TCoord<float> _obj = *checkObject<MyGUI::types::TCoord<float> >(L, 2, FloatCoordBinding::getMetatableName());
        MyGUI::types::TCoord<float> constructed = MyGUI::types::TCoord<float>(_obj);
        pushValue<MyGUI::types::TCoord<float> >(L, constructed, FloatCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.FloatCoord: %s", error.c_str());
}

// MyGUI::types::TCoord::TCoord<T>(const MyGUI::types::TPoint<float> & _point, const MyGUI::types::TSize<float> & _size) -> void  [MyGUI_TCoord.h:51, inline]
static int FloatCoord_FloatCoord_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TPoint<float> _point = *checkObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName());
        MyGUI::types::TSize<float> _size = *checkObject<MyGUI::types::TSize<float> >(L, 3, FloatSizeBinding::getMetatableName());
        MyGUI::types::TCoord<float> constructed = MyGUI::types::TCoord<float>(_point, _size);
        pushValue<MyGUI::types::TCoord<float> >(L, constructed, FloatCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.FloatCoord: %s", error.c_str());
}

// MyGUI::types::TCoord::TCoord<T>(const float & _left, const float & _top, const float & _width, const float & _height) -> void  [MyGUI_TCoord.h:35, inline]
static int FloatCoord_FloatCoord_3(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        float _left = (float)luaL_checknumber(L, 2);
        float _top = (float)luaL_checknumber(L, 3);
        float _width = (float)luaL_checknumber(L, 4);
        float _height = (float)luaL_checknumber(L, 5);
        MyGUI::types::TCoord<float> constructed = MyGUI::types::TCoord<float>(_left, _top, _width, _height);
        pushValue<MyGUI::types::TCoord<float> >(L, constructed, FloatCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.FloatCoord: %s", error.c_str());
}

// Overloads: FloatCoord(), FloatCoord(FloatCoord _obj), FloatCoord(FloatPoint _point, FloatSize _size) and FloatCoord(number _left, number _top, number _width, number _height).
int FloatCoordBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return FloatCoord_FloatCoord_0(L, argc);
    if (argc == 1 && testObject<MyGUI::types::TCoord<float> >(L, 2, FloatCoordBinding::getMetatableName()) != nullptr) return FloatCoord_FloatCoord_1(L, argc);
    if (argc == 2 && testObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName()) != nullptr && testObject<MyGUI::types::TSize<float> >(L, 3, FloatSizeBinding::getMetatableName()) != nullptr) return FloatCoord_FloatCoord_2(L, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return FloatCoord_FloatCoord_3(L, argc);
    return luaL_error(L, "MyGUI.FloatCoord: no matching constructor; expected FloatCoord() or FloatCoord(FloatCoord _obj) or FloatCoord(FloatPoint _point, FloatSize _size) or FloatCoord(number _left, number _top, number _width, number _height)");
}

/*
Skipped methods needing manual binding:
  line 107: MyGUI::types::TCoord<float> & operator_assign(...) - operator
  line 117: MyGUI::types::TCoord<float> & operator_assign(...) - template method
  line 126: MyGUI::types::TCoord<float> & operator_assign(...) - operator
  line 133: MyGUI::types::TCoord<float> & operator_assign(...) - operator
  line 145: bool operator_ne(...) - operator
*/

// Registration

int FloatCoordBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.FloatCoord", (void*)getInstance(L, 1));
}

void FloatCoordBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<MyGUI::types::TCoord<float> > },
        { "__tostring", FloatCoordBinding::tostring },
        { "__sub", FloatCoordBinding::operator_sub },
        { "__add", FloatCoordBinding::operator_add },
        { "__eq", FloatCoordBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "operator_sub_assign", FloatCoordBinding::operator_sub_assign },
        { "operator_add_assign", FloatCoordBinding::operator_add_assign },
        { "operator_sub", FloatCoordBinding::operator_sub },
        { "operator_add", FloatCoordBinding::operator_add },
        { "operator_eq", FloatCoordBinding::operator_eq },
        { "right", FloatCoordBinding::right },
        { "bottom", FloatCoordBinding::bottom },
        { "clear", FloatCoordBinding::clear },
        { "set", FloatCoordBinding::set },
        { "swap", FloatCoordBinding::swap },
        { "empty", FloatCoordBinding::empty },
        { "point", FloatCoordBinding::point },
        { "size", FloatCoordBinding::size },
        { "inside", FloatCoordBinding::inside },
        { "print", FloatCoordBinding::print },
        { 0, 0 }
    };

    registerClass(
        L,
        FloatCoordBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, FloatCoordBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "left", FloatCoord_get_left);
    registerGetter(L, "top", FloatCoord_get_top);
    registerGetter(L, "width", FloatCoord_get_width);
    registerGetter(L, "height", FloatCoord_get_height);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "left", FloatCoord_set_left);
    registerSetter(L, "top", FloatCoord_set_top);
    registerSetter(L, "width", FloatCoord_set_width);
    registerSetter(L, "height", FloatCoord_set_height);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.FloatCoord");
    registerStaticMethod(L, "parse", FloatCoordBinding::parse);
    registerConstructor(L, FloatCoordBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
