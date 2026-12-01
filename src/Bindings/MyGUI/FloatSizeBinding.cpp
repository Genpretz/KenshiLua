// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class FloatSize
// Source: MyGUI_TSize.h class MyGUI::types::TSize<float>
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_TSize.h>
#include "Bindings/MyGUI/FloatSizeBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::types::TSize<float>* FloatSizeBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::types::TSize<float> >(L, idx, FloatSizeBinding::getMetatableName());
}

// Getters and setters

// MyGUI::types::TSize::width: float  [MyGUI_TSize.h:20]
static int FloatSize_get_width(lua_State* L)
{
    MyGUI::types::TSize<float>* self = FloatSizeBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->width);
    return 1;
}

static int FloatSize_set_width(lua_State* L)
{
    MyGUI::types::TSize<float>* self = FloatSizeBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->width = value;
    return 0;
}

// MyGUI::types::TSize::height: float  [MyGUI_TSize.h:21]
static int FloatSize_get_height(lua_State* L)
{
    MyGUI::types::TSize<float>* self = FloatSizeBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->height);
    return 1;
}

static int FloatSize_set_height(lua_State* L)
{
    MyGUI::types::TSize<float>* self = FloatSizeBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->height = value;
    return 0;
}

// Methods

// MyGUI::types::TSize::operator-=(const MyGUI::types::TSize<float> & _obj) -> MyGUI::types::TSize<float> &  [MyGUI_TSize.h:41, inline]
int FloatSizeBinding::operator_sub_assign(lua_State* L)
{
    MyGUI::types::TSize<float>* self = FloatSizeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<float> _obj = *checkObject<MyGUI::types::TSize<float> >(L, 2, FloatSizeBinding::getMetatableName());
        MyGUI::types::TSize<float>& result = (*self) -= _obj;
        pushValue<MyGUI::types::TSize<float> >(L, result, FloatSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TSize::operator-=: %s", error.c_str());
}

// MyGUI::types::TSize::operator+=(const MyGUI::types::TSize<float> & _obj) -> MyGUI::types::TSize<float> &  [MyGUI_TSize.h:48, inline]
int FloatSizeBinding::operator_add_assign(lua_State* L)
{
    MyGUI::types::TSize<float>* self = FloatSizeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<float> _obj = *checkObject<MyGUI::types::TSize<float> >(L, 2, FloatSizeBinding::getMetatableName());
        MyGUI::types::TSize<float>& result = (*self) += _obj;
        pushValue<MyGUI::types::TSize<float> >(L, result, FloatSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TSize::operator+=: %s", error.c_str());
}

// MyGUI::types::TSize::operator-(const MyGUI::types::TSize<float> & _obj) const -> MyGUI::types::TSize<float>  [MyGUI_TSize.h:55, inline]
int FloatSizeBinding::operator_sub(lua_State* L)
{
    MyGUI::types::TSize<float>* self = FloatSizeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<float> _obj = *checkObject<MyGUI::types::TSize<float> >(L, 2, FloatSizeBinding::getMetatableName());
        MyGUI::types::TSize<float> result = (*self) - _obj;
        pushValue<MyGUI::types::TSize<float> >(L, result, FloatSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TSize::operator-: %s", error.c_str());
}

// MyGUI::types::TSize::operator+(const MyGUI::types::TSize<float> & _obj) const -> MyGUI::types::TSize<float>  [MyGUI_TSize.h:60, inline]
int FloatSizeBinding::operator_add(lua_State* L)
{
    MyGUI::types::TSize<float>* self = FloatSizeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<float> _obj = *checkObject<MyGUI::types::TSize<float> >(L, 2, FloatSizeBinding::getMetatableName());
        MyGUI::types::TSize<float> result = (*self) + _obj;
        pushValue<MyGUI::types::TSize<float> >(L, result, FloatSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TSize::operator+: %s", error.c_str());
}

// MyGUI::types::TSize::operator==(const MyGUI::types::TSize<float> & _obj) const -> bool  [MyGUI_TSize.h:80, inline]
int FloatSizeBinding::operator_eq(lua_State* L)
{
    MyGUI::types::TSize<float>* self = FloatSizeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<float> _obj = *checkObject<MyGUI::types::TSize<float> >(L, 2, FloatSizeBinding::getMetatableName());
        bool result = (*self) == _obj;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TSize::operator==: %s", error.c_str());
}

// MyGUI::types::TSize::clear() -> void  [MyGUI_TSize.h:90, inline]
int FloatSizeBinding::clear(lua_State* L)
{
    MyGUI::types::TSize<float>* self = FloatSizeBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::types::TSize::clear: %s", error.c_str());
}

// MyGUI::types::TSize::set(const float & _width, const float & _height) -> void  [MyGUI_TSize.h:95, inline]
int FloatSizeBinding::set(lua_State* L)
{
    MyGUI::types::TSize<float>* self = FloatSizeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float _width = (float)luaL_checknumber(L, 2);
        float _height = (float)luaL_checknumber(L, 3);
        self->set(_width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TSize::set: %s", error.c_str());
}

// MyGUI::types::TSize::swap(MyGUI::types::TSize<float> & _value) -> void  [MyGUI_TSize.h:101, inline]
int FloatSizeBinding::swap(lua_State* L)
{
    MyGUI::types::TSize<float>* self = FloatSizeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<float>* _value = checkObject<MyGUI::types::TSize<float> >(L, 2, FloatSizeBinding::getMetatableName());
        self->swap(*_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TSize::swap: %s", error.c_str());
}

// MyGUI::types::TSize::empty() const -> bool  [MyGUI_TSize.h:108, inline]
int FloatSizeBinding::empty(lua_State* L)
{
    MyGUI::types::TSize<float>* self = FloatSizeBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::types::TSize::empty: %s", error.c_str());
}

// MyGUI::types::TSize::print() const -> std::string  [MyGUI_TSize.h:113, inline]
int FloatSizeBinding::print(lua_State* L)
{
    MyGUI::types::TSize<float>* self = FloatSizeBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::types::TSize::print: %s", error.c_str());
}

// Statics and constructors

// MyGUI::types::TSize::parse(const std::string & _value) -> MyGUI::types::TSize<float>  [MyGUI_TSize.h:120, inline]
int FloatSizeBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 1);
        MyGUI::types::TSize<float> result = MyGUI::types::TSize<float>::parse(_value);
        pushValue<MyGUI::types::TSize<float> >(L, result, FloatSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TSize::parse: %s", error.c_str());
}

// MyGUI::types::TSize::TSize<T>() -> void  [MyGUI_TSize.h:23, inline]
static int FloatSize_FloatSize_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<float> constructed = MyGUI::types::TSize<float>();
        pushValue<MyGUI::types::TSize<float> >(L, constructed, FloatSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.FloatSize: %s", error.c_str());
}

// MyGUI::types::TSize::TSize<T>(const MyGUI::types::TSize<float> & _obj) -> void  [MyGUI_TSize.h:35, inline]
static int FloatSize_FloatSize_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<float> _obj = *checkObject<MyGUI::types::TSize<float> >(L, 2, FloatSizeBinding::getMetatableName());
        MyGUI::types::TSize<float> constructed = MyGUI::types::TSize<float>(_obj);
        pushValue<MyGUI::types::TSize<float> >(L, constructed, FloatSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.FloatSize: %s", error.c_str());
}

// MyGUI::types::TSize::TSize<T>(const float & _width, const float & _height) -> void  [MyGUI_TSize.h:29, inline]
static int FloatSize_FloatSize_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        float _width = (float)luaL_checknumber(L, 2);
        float _height = (float)luaL_checknumber(L, 3);
        MyGUI::types::TSize<float> constructed = MyGUI::types::TSize<float>(_width, _height);
        pushValue<MyGUI::types::TSize<float> >(L, constructed, FloatSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.FloatSize: %s", error.c_str());
}

// Overloads: FloatSize(), FloatSize(FloatSize _obj) and FloatSize(number _width, number _height).
int FloatSizeBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return FloatSize_FloatSize_0(L, argc);
    if (argc == 1 && testObject<MyGUI::types::TSize<float> >(L, 2, FloatSizeBinding::getMetatableName()) != nullptr) return FloatSize_FloatSize_1(L, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return FloatSize_FloatSize_2(L, argc);
    return luaL_error(L, "MyGUI.FloatSize: no matching constructor; expected FloatSize() or FloatSize(FloatSize _obj) or FloatSize(number _width, number _height)");
}

/*
Skipped methods needing manual binding:
  line 65: MyGUI::types::TSize<float> & operator_assign(...) - operator
  line 73: MyGUI::types::TSize<float> & operator_assign(...) - template method
  line 85: bool operator_ne(...) - operator
*/

// Registration

int FloatSizeBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.FloatSize", (void*)getInstance(L, 1));
}

void FloatSizeBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<MyGUI::types::TSize<float> > },
        { "__tostring", FloatSizeBinding::tostring },
        { "__sub", FloatSizeBinding::operator_sub },
        { "__add", FloatSizeBinding::operator_add },
        { "__eq", FloatSizeBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "operator_sub_assign", FloatSizeBinding::operator_sub_assign },
        { "operator_add_assign", FloatSizeBinding::operator_add_assign },
        { "operator_sub", FloatSizeBinding::operator_sub },
        { "operator_add", FloatSizeBinding::operator_add },
        { "operator_eq", FloatSizeBinding::operator_eq },
        { "clear", FloatSizeBinding::clear },
        { "set", FloatSizeBinding::set },
        { "swap", FloatSizeBinding::swap },
        { "empty", FloatSizeBinding::empty },
        { "print", FloatSizeBinding::print },
        { 0, 0 }
    };

    registerClass(
        L,
        FloatSizeBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, FloatSizeBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "width", FloatSize_get_width);
    registerGetter(L, "height", FloatSize_get_height);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "width", FloatSize_set_width);
    registerSetter(L, "height", FloatSize_set_height);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.FloatSize");
    registerStaticMethod(L, "parse", FloatSizeBinding::parse);
    registerConstructor(L, FloatSizeBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
