// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class FloatPoint
// Source: MyGUI_TPoint.h class MyGUI::types::TPoint<float>
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_TPoint.h>
#include "Bindings/MyGUI/FloatPointBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::types::TPoint<float>* FloatPointBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::types::TPoint<float> >(L, idx, FloatPointBinding::getMetatableName());
}

// Getters and setters

// MyGUI::types::TPoint::left: float  [MyGUI_TPoint.h:20]
static int FloatPoint_get_left(lua_State* L)
{
    MyGUI::types::TPoint<float>* self = FloatPointBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->left);
    return 1;
}

static int FloatPoint_set_left(lua_State* L)
{
    MyGUI::types::TPoint<float>* self = FloatPointBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->left = value;
    return 0;
}

// MyGUI::types::TPoint::top: float  [MyGUI_TPoint.h:21]
static int FloatPoint_get_top(lua_State* L)
{
    MyGUI::types::TPoint<float>* self = FloatPointBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->top);
    return 1;
}

static int FloatPoint_set_top(lua_State* L)
{
    MyGUI::types::TPoint<float>* self = FloatPointBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->top = value;
    return 0;
}

// Methods

// MyGUI::types::TPoint::operator-=(const MyGUI::types::TPoint<float> & _obj) -> MyGUI::types::TPoint<float> &  [MyGUI_TPoint.h:41, inline]
int FloatPointBinding::operator_sub_assign(lua_State* L)
{
    MyGUI::types::TPoint<float>* self = FloatPointBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<float> _obj = *checkObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName());
        MyGUI::types::TPoint<float>& result = (*self) -= _obj;
        pushValue<MyGUI::types::TPoint<float> >(L, result, FloatPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TPoint::operator-=: %s", error.c_str());
}

// MyGUI::types::TPoint::operator+=(const MyGUI::types::TPoint<float> & _obj) -> MyGUI::types::TPoint<float> &  [MyGUI_TPoint.h:48, inline]
int FloatPointBinding::operator_add_assign(lua_State* L)
{
    MyGUI::types::TPoint<float>* self = FloatPointBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<float> _obj = *checkObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName());
        MyGUI::types::TPoint<float>& result = (*self) += _obj;
        pushValue<MyGUI::types::TPoint<float> >(L, result, FloatPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TPoint::operator+=: %s", error.c_str());
}

// MyGUI::types::TPoint::operator-(const MyGUI::types::TPoint<float> & _obj) const -> MyGUI::types::TPoint<float>  [MyGUI_TPoint.h:55, inline]
int FloatPointBinding::operator_sub(lua_State* L)
{
    MyGUI::types::TPoint<float>* self = FloatPointBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<float> _obj = *checkObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName());
        MyGUI::types::TPoint<float> result = (*self) - _obj;
        pushValue<MyGUI::types::TPoint<float> >(L, result, FloatPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TPoint::operator-: %s", error.c_str());
}

// MyGUI::types::TPoint::operator+(const MyGUI::types::TPoint<float> & _obj) const -> MyGUI::types::TPoint<float>  [MyGUI_TPoint.h:60, inline]
int FloatPointBinding::operator_add(lua_State* L)
{
    MyGUI::types::TPoint<float>* self = FloatPointBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<float> _obj = *checkObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName());
        MyGUI::types::TPoint<float> result = (*self) + _obj;
        pushValue<MyGUI::types::TPoint<float> >(L, result, FloatPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TPoint::operator+: %s", error.c_str());
}

// MyGUI::types::TPoint::operator==(const MyGUI::types::TPoint<float> & _obj) const -> bool  [MyGUI_TPoint.h:80, inline]
int FloatPointBinding::operator_eq(lua_State* L)
{
    MyGUI::types::TPoint<float>* self = FloatPointBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<float> _obj = *checkObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName());
        bool result = (*self) == _obj;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TPoint::operator==: %s", error.c_str());
}

// MyGUI::types::TPoint::clear() -> void  [MyGUI_TPoint.h:90, inline]
int FloatPointBinding::clear(lua_State* L)
{
    MyGUI::types::TPoint<float>* self = FloatPointBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::types::TPoint::clear: %s", error.c_str());
}

// MyGUI::types::TPoint::set(const float & _left, const float & _top) -> void  [MyGUI_TPoint.h:95, inline]
int FloatPointBinding::set(lua_State* L)
{
    MyGUI::types::TPoint<float>* self = FloatPointBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float _left = (float)luaL_checknumber(L, 2);
        float _top = (float)luaL_checknumber(L, 3);
        self->set(_left, _top);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TPoint::set: %s", error.c_str());
}

// MyGUI::types::TPoint::swap(MyGUI::types::TPoint<float> & _value) -> void  [MyGUI_TPoint.h:101, inline]
int FloatPointBinding::swap(lua_State* L)
{
    MyGUI::types::TPoint<float>* self = FloatPointBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<float>* _value = checkObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName());
        self->swap(*_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TPoint::swap: %s", error.c_str());
}

// MyGUI::types::TPoint::empty() const -> bool  [MyGUI_TPoint.h:108, inline]
int FloatPointBinding::empty(lua_State* L)
{
    MyGUI::types::TPoint<float>* self = FloatPointBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::types::TPoint::empty: %s", error.c_str());
}

// MyGUI::types::TPoint::print() const -> std::string  [MyGUI_TPoint.h:113, inline]
int FloatPointBinding::print(lua_State* L)
{
    MyGUI::types::TPoint<float>* self = FloatPointBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::types::TPoint::print: %s", error.c_str());
}

// Statics and constructors

// MyGUI::types::TPoint::parse(const std::string & _value) -> MyGUI::types::TPoint<float>  [MyGUI_TPoint.h:120, inline]
int FloatPointBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        const char* _value = luaL_checkstring(L, 1);
        MyGUI::types::TPoint<float> result = MyGUI::types::TPoint<float>::parse(_value);
        pushValue<MyGUI::types::TPoint<float> >(L, result, FloatPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TPoint::parse: %s", error.c_str());
}

// MyGUI::types::TPoint::TPoint<T>() -> void  [MyGUI_TPoint.h:23, inline]
static int FloatPoint_FloatPoint_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TPoint<float> constructed = MyGUI::types::TPoint<float>();
        pushValue<MyGUI::types::TPoint<float> >(L, constructed, FloatPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.FloatPoint: %s", error.c_str());
}

// MyGUI::types::TPoint::TPoint<T>(const MyGUI::types::TPoint<float> & _obj) -> void  [MyGUI_TPoint.h:35, inline]
static int FloatPoint_FloatPoint_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TPoint<float> _obj = *checkObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName());
        MyGUI::types::TPoint<float> constructed = MyGUI::types::TPoint<float>(_obj);
        pushValue<MyGUI::types::TPoint<float> >(L, constructed, FloatPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.FloatPoint: %s", error.c_str());
}

// MyGUI::types::TPoint::TPoint<T>(const float & _left, const float & _top) -> void  [MyGUI_TPoint.h:29, inline]
static int FloatPoint_FloatPoint_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        float _left = (float)luaL_checknumber(L, 2);
        float _top = (float)luaL_checknumber(L, 3);
        MyGUI::types::TPoint<float> constructed = MyGUI::types::TPoint<float>(_left, _top);
        pushValue<MyGUI::types::TPoint<float> >(L, constructed, FloatPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.FloatPoint: %s", error.c_str());
}

// Overloads: FloatPoint(), FloatPoint(FloatPoint _obj) and FloatPoint(number _left, number _top).
int FloatPointBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return FloatPoint_FloatPoint_0(L, argc);
    if (argc == 1 && testObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName()) != nullptr) return FloatPoint_FloatPoint_1(L, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return FloatPoint_FloatPoint_2(L, argc);
    return luaL_error(L, "MyGUI.FloatPoint: no matching constructor; expected FloatPoint() or FloatPoint(FloatPoint _obj) or FloatPoint(number _left, number _top)");
}

/*
Skipped methods needing manual binding:
  line 65: MyGUI::types::TPoint<float> & operator_assign(...) - operator
  line 73: MyGUI::types::TPoint<float> & operator_assign(...) - template method
  line 85: bool operator_ne(...) - operator
*/

// Registration

int FloatPointBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.FloatPoint", (void*)getInstance(L, 1));
}

void FloatPointBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<MyGUI::types::TPoint<float> > },
        { "__tostring", FloatPointBinding::tostring },
        { "__sub", FloatPointBinding::operator_sub },
        { "__add", FloatPointBinding::operator_add },
        { "__eq", FloatPointBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "operator_sub_assign", FloatPointBinding::operator_sub_assign },
        { "operator_add_assign", FloatPointBinding::operator_add_assign },
        { "operator_sub", FloatPointBinding::operator_sub },
        { "operator_add", FloatPointBinding::operator_add },
        { "operator_eq", FloatPointBinding::operator_eq },
        { "clear", FloatPointBinding::clear },
        { "set", FloatPointBinding::set },
        { "swap", FloatPointBinding::swap },
        { "empty", FloatPointBinding::empty },
        { "print", FloatPointBinding::print },
        { 0, 0 }
    };

    registerClass(
        L,
        FloatPointBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, FloatPointBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "left", FloatPoint_get_left);
    registerGetter(L, "top", FloatPoint_get_top);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "left", FloatPoint_set_left);
    registerSetter(L, "top", FloatPoint_set_top);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.FloatPoint");
    registerStaticMethod(L, "parse", FloatPointBinding::parse);
    registerConstructor(L, FloatPointBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
