// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class FloatRect
// Source: MyGUI_TRect.h class MyGUI::types::TRect<float>
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_TRect.h>
#include "Bindings/MyGUI/FloatRectBinding.h"
#include "Bindings/MyGUI/FloatPointBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::types::TRect<float>* FloatRectBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::types::TRect<float> >(L, idx, FloatRectBinding::getMetatableName());
}

// Getters and setters

// MyGUI::types::TRect::left: float  [MyGUI_TRect.h:20]
static int FloatRect_get_left(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->left);
    return 1;
}

static int FloatRect_set_left(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->left = value;
    return 0;
}

// MyGUI::types::TRect::top: float  [MyGUI_TRect.h:21]
static int FloatRect_get_top(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->top);
    return 1;
}

static int FloatRect_set_top(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->top = value;
    return 0;
}

// MyGUI::types::TRect::right: float  [MyGUI_TRect.h:22]
static int FloatRect_get_right(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->right);
    return 1;
}

static int FloatRect_set_right(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->right = value;
    return 0;
}

// MyGUI::types::TRect::bottom: float  [MyGUI_TRect.h:23]
static int FloatRect_get_bottom(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->bottom);
    return 1;
}

static int FloatRect_set_bottom(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->bottom = value;
    return 0;
}

// Methods

// MyGUI::types::TRect::operator-=(const MyGUI::types::TRect<float> & _obj) -> MyGUI::types::TRect<float> &  [MyGUI_TRect.h:49, inline]
int FloatRectBinding::operator_sub_assign(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<float> _obj = *checkObject<MyGUI::types::TRect<float> >(L, 2, FloatRectBinding::getMetatableName());
        MyGUI::types::TRect<float>& result = (*self) -= _obj;
        pushValue<MyGUI::types::TRect<float> >(L, result, FloatRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::operator-=: %s", error.c_str());
}

// MyGUI::types::TRect::operator+=(const MyGUI::types::TRect<float> & _obj) -> MyGUI::types::TRect<float> &  [MyGUI_TRect.h:58, inline]
int FloatRectBinding::operator_add_assign(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<float> _obj = *checkObject<MyGUI::types::TRect<float> >(L, 2, FloatRectBinding::getMetatableName());
        MyGUI::types::TRect<float>& result = (*self) += _obj;
        pushValue<MyGUI::types::TRect<float> >(L, result, FloatRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::operator+=: %s", error.c_str());
}

// MyGUI::types::TRect::operator-(const MyGUI::types::TRect<float> & _obj) const -> MyGUI::types::TRect<float>  [MyGUI_TRect.h:67, inline]
int FloatRectBinding::operator_sub(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<float> _obj = *checkObject<MyGUI::types::TRect<float> >(L, 2, FloatRectBinding::getMetatableName());
        MyGUI::types::TRect<float> result = (*self) - _obj;
        pushValue<MyGUI::types::TRect<float> >(L, result, FloatRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::operator-: %s", error.c_str());
}

// MyGUI::types::TRect::operator+(const MyGUI::types::TRect<float> & _obj) const -> MyGUI::types::TRect<float>  [MyGUI_TRect.h:72, inline]
int FloatRectBinding::operator_add(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<float> _obj = *checkObject<MyGUI::types::TRect<float> >(L, 2, FloatRectBinding::getMetatableName());
        MyGUI::types::TRect<float> result = (*self) + _obj;
        pushValue<MyGUI::types::TRect<float> >(L, result, FloatRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::operator+: %s", error.c_str());
}

// MyGUI::types::TRect::operator==(const MyGUI::types::TRect<float> & _obj) const -> bool  [MyGUI_TRect.h:96, inline]
int FloatRectBinding::operator_eq(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<float> _obj = *checkObject<MyGUI::types::TRect<float> >(L, 2, FloatRectBinding::getMetatableName());
        bool result = (*self) == _obj;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::operator==: %s", error.c_str());
}

// MyGUI::types::TRect::width() const -> float  [MyGUI_TRect.h:106, inline]
int FloatRectBinding::width(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float result = self->width();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::width: %s", error.c_str());
}

// MyGUI::types::TRect::height() const -> float  [MyGUI_TRect.h:111, inline]
int FloatRectBinding::height(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float result = self->height();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::height: %s", error.c_str());
}

// MyGUI::types::TRect::clear() -> void  [MyGUI_TRect.h:116, inline]
int FloatRectBinding::clear(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::types::TRect::clear: %s", error.c_str());
}

// MyGUI::types::TRect::set(const float & _left, const float & _top, const float & _right, const float & _bottom) -> void  [MyGUI_TRect.h:121, inline]
int FloatRectBinding::set(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float _left = (float)luaL_checknumber(L, 2);
        float _top = (float)luaL_checknumber(L, 3);
        float _right = (float)luaL_checknumber(L, 4);
        float _bottom = (float)luaL_checknumber(L, 5);
        self->set(_left, _top, _right, _bottom);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::set: %s", error.c_str());
}

// MyGUI::types::TRect::swap(MyGUI::types::TRect<float> & _value) -> void  [MyGUI_TRect.h:129, inline]
int FloatRectBinding::swap(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<float>* _value = checkObject<MyGUI::types::TRect<float> >(L, 2, FloatRectBinding::getMetatableName());
        self->swap(*_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::swap: %s", error.c_str());
}

// MyGUI::types::TRect::empty() const -> bool  [MyGUI_TRect.h:136, inline]
int FloatRectBinding::empty(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::types::TRect::empty: %s", error.c_str());
}

// MyGUI::types::TRect::inside(const MyGUI::types::TRect<float> & _value) const -> bool  [MyGUI_TRect.h:141, inline]
static int FloatRect_inside_0(lua_State* L, MyGUI::types::TRect<float>* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TRect<float> _value = *checkObject<MyGUI::types::TRect<float> >(L, 2, FloatRectBinding::getMetatableName());
        bool result = self->inside(_value);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::inside: %s", error.c_str());
}

// MyGUI::types::TRect::inside(const MyGUI::types::TPoint<float> & _value) const -> bool  [MyGUI_TRect.h:151, inline]
static int FloatRect_inside_1(lua_State* L, MyGUI::types::TRect<float>* self, int argc)
{
    (void)argc;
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
    return luaL_error(L, "MyGUI::types::TRect::inside: %s", error.c_str());
}

// Overloads: inside(FloatRect _value) and inside(FloatPoint _value).
int FloatRectBinding::inside(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TRect<float> >(L, 2, FloatRectBinding::getMetatableName()) != nullptr) return FloatRect_inside_0(L, self, argc);
    if (argc == 1 && testObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName()) != nullptr) return FloatRect_inside_1(L, self, argc);
    return luaL_error(L, "MyGUI::types::TRect::inside: no matching overload; expected inside(FloatRect _value) or inside(FloatPoint _value)");
}

// MyGUI::types::TRect::intersect(const MyGUI::types::TRect<float> & _value) const -> bool  [MyGUI_TRect.h:146, inline]
int FloatRectBinding::intersect(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<float> _value = *checkObject<MyGUI::types::TRect<float> >(L, 2, FloatRectBinding::getMetatableName());
        bool result = self->intersect(_value);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::intersect: %s", error.c_str());
}

// MyGUI::types::TRect::print() const -> std::string  [MyGUI_TRect.h:156, inline]
int FloatRectBinding::print(lua_State* L)
{
    MyGUI::types::TRect<float>* self = FloatRectBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::types::TRect::print: %s", error.c_str());
}

// Statics and constructors

// MyGUI::types::TRect::parse(const std::string & _value) -> MyGUI::types::TRect<float>  [MyGUI_TRect.h:163, inline]
int FloatRectBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        const char* _value = luaL_checkstring(L, 1);
        MyGUI::types::TRect<float> result = MyGUI::types::TRect<float>::parse(_value);
        pushValue<MyGUI::types::TRect<float> >(L, result, FloatRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::parse: %s", error.c_str());
}

// MyGUI::types::TRect::TRect<T>() -> void  [MyGUI_TRect.h:25, inline]
static int FloatRect_FloatRect_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TRect<float> constructed = MyGUI::types::TRect<float>();
        pushValue<MyGUI::types::TRect<float> >(L, constructed, FloatRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.FloatRect: %s", error.c_str());
}

// MyGUI::types::TRect::TRect<T>(const MyGUI::types::TRect<float> & _obj) -> void  [MyGUI_TRect.h:41, inline]
static int FloatRect_FloatRect_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TRect<float> _obj = *checkObject<MyGUI::types::TRect<float> >(L, 2, FloatRectBinding::getMetatableName());
        MyGUI::types::TRect<float> constructed = MyGUI::types::TRect<float>(_obj);
        pushValue<MyGUI::types::TRect<float> >(L, constructed, FloatRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.FloatRect: %s", error.c_str());
}

// MyGUI::types::TRect::TRect<T>(const float & _left, const float & _top, const float & _right, const float & _bottom) -> void  [MyGUI_TRect.h:33, inline]
static int FloatRect_FloatRect_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        float _left = (float)luaL_checknumber(L, 2);
        float _top = (float)luaL_checknumber(L, 3);
        float _right = (float)luaL_checknumber(L, 4);
        float _bottom = (float)luaL_checknumber(L, 5);
        MyGUI::types::TRect<float> constructed = MyGUI::types::TRect<float>(_left, _top, _right, _bottom);
        pushValue<MyGUI::types::TRect<float> >(L, constructed, FloatRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.FloatRect: %s", error.c_str());
}

// Overloads: FloatRect(), FloatRect(FloatRect _obj) and FloatRect(number _left, number _top, number _right, number _bottom).
int FloatRectBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return FloatRect_FloatRect_0(L, argc);
    if (argc == 1 && testObject<MyGUI::types::TRect<float> >(L, 2, FloatRectBinding::getMetatableName()) != nullptr) return FloatRect_FloatRect_1(L, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return FloatRect_FloatRect_2(L, argc);
    return luaL_error(L, "MyGUI.FloatRect: no matching constructor; expected FloatRect() or FloatRect(FloatRect _obj) or FloatRect(number _left, number _top, number _right, number _bottom)");
}

/*
Skipped methods needing manual binding:
  line 77: MyGUI::types::TRect<float> & operator_assign(...) - operator
  line 87: MyGUI::types::TRect<float> & operator_assign(...) - template method
  line 101: bool operator_ne(...) - operator
*/

// Registration

int FloatRectBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.FloatRect", (void*)getInstance(L, 1));
}

void FloatRectBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<MyGUI::types::TRect<float> > },
        { "__tostring", FloatRectBinding::tostring },
        { "__sub", FloatRectBinding::operator_sub },
        { "__add", FloatRectBinding::operator_add },
        { "__eq", FloatRectBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "operator_sub_assign", FloatRectBinding::operator_sub_assign },
        { "operator_add_assign", FloatRectBinding::operator_add_assign },
        { "operator_sub", FloatRectBinding::operator_sub },
        { "operator_add", FloatRectBinding::operator_add },
        { "operator_eq", FloatRectBinding::operator_eq },
        { "width", FloatRectBinding::width },
        { "height", FloatRectBinding::height },
        { "clear", FloatRectBinding::clear },
        { "set", FloatRectBinding::set },
        { "swap", FloatRectBinding::swap },
        { "empty", FloatRectBinding::empty },
        { "inside", FloatRectBinding::inside },
        { "intersect", FloatRectBinding::intersect },
        { "print", FloatRectBinding::print },
        { 0, 0 }
    };

    registerClass(
        L,
        FloatRectBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, FloatRectBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "left", FloatRect_get_left);
    registerGetter(L, "top", FloatRect_get_top);
    registerGetter(L, "right", FloatRect_get_right);
    registerGetter(L, "bottom", FloatRect_get_bottom);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "left", FloatRect_set_left);
    registerSetter(L, "top", FloatRect_set_top);
    registerSetter(L, "right", FloatRect_set_right);
    registerSetter(L, "bottom", FloatRect_set_bottom);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.FloatRect");
    registerStaticMethod(L, "parse", FloatRectBinding::parse);
    registerConstructor(L, FloatRectBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
