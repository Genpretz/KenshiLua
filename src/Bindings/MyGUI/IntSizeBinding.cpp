// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class IntSize
// Source: MyGUI_TSize.h class MyGUI::types::TSize<int>
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_TSize.h>
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::types::TSize<int>* IntSizeBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::types::TSize<int> >(L, idx, IntSizeBinding::getMetatableName());
}

// Getters and setters

// MyGUI::types::TSize::width: int  [MyGUI_TSize.h:20]
static int IntSize_get_width(lua_State* L)
{
    MyGUI::types::TSize<int>* self = IntSizeBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->width);
    return 1;
}

static int IntSize_set_width(lua_State* L)
{
    MyGUI::types::TSize<int>* self = IntSizeBinding::getInstance(L, 1);
    int value = (int)luaL_checkinteger(L, 2);
    self->width = value;
    return 0;
}

// MyGUI::types::TSize::height: int  [MyGUI_TSize.h:21]
static int IntSize_get_height(lua_State* L)
{
    MyGUI::types::TSize<int>* self = IntSizeBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->height);
    return 1;
}

static int IntSize_set_height(lua_State* L)
{
    MyGUI::types::TSize<int>* self = IntSizeBinding::getInstance(L, 1);
    int value = (int)luaL_checkinteger(L, 2);
    self->height = value;
    return 0;
}

// Methods

// MyGUI::types::TSize::operator-=(const MyGUI::types::TSize<int> & _obj) -> MyGUI::types::TSize<int> &  [MyGUI_TSize.h:41, inline]
int IntSizeBinding::operator_sub_assign(lua_State* L)
{
    MyGUI::types::TSize<int>* self = IntSizeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _obj = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        MyGUI::types::TSize<int>& result = (*self) -= _obj;
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TSize::operator-=: %s", error.c_str());
}

// MyGUI::types::TSize::operator+=(const MyGUI::types::TSize<int> & _obj) -> MyGUI::types::TSize<int> &  [MyGUI_TSize.h:48, inline]
int IntSizeBinding::operator_add_assign(lua_State* L)
{
    MyGUI::types::TSize<int>* self = IntSizeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _obj = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        MyGUI::types::TSize<int>& result = (*self) += _obj;
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TSize::operator+=: %s", error.c_str());
}

// MyGUI::types::TSize::operator-(const MyGUI::types::TSize<int> & _obj) const -> MyGUI::types::TSize<int>  [MyGUI_TSize.h:55, inline]
int IntSizeBinding::operator_sub(lua_State* L)
{
    MyGUI::types::TSize<int>* self = IntSizeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _obj = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        MyGUI::types::TSize<int> result = (*self) - _obj;
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TSize::operator-: %s", error.c_str());
}

// MyGUI::types::TSize::operator+(const MyGUI::types::TSize<int> & _obj) const -> MyGUI::types::TSize<int>  [MyGUI_TSize.h:60, inline]
int IntSizeBinding::operator_add(lua_State* L)
{
    MyGUI::types::TSize<int>* self = IntSizeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _obj = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        MyGUI::types::TSize<int> result = (*self) + _obj;
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TSize::operator+: %s", error.c_str());
}

// MyGUI::types::TSize::operator==(const MyGUI::types::TSize<int> & _obj) const -> bool  [MyGUI_TSize.h:80, inline]
int IntSizeBinding::operator_eq(lua_State* L)
{
    MyGUI::types::TSize<int>* self = IntSizeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _obj = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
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
int IntSizeBinding::clear(lua_State* L)
{
    MyGUI::types::TSize<int>* self = IntSizeBinding::getInstance(L, 1);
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

// MyGUI::types::TSize::set(const int & _width, const int & _height) -> void  [MyGUI_TSize.h:95, inline]
int IntSizeBinding::set(lua_State* L)
{
    MyGUI::types::TSize<int>* self = IntSizeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _width = (int)luaL_checkinteger(L, 2);
        int _height = (int)luaL_checkinteger(L, 3);
        self->set(_width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TSize::set: %s", error.c_str());
}

// MyGUI::types::TSize::swap(MyGUI::types::TSize<int> & _value) -> void  [MyGUI_TSize.h:101, inline]
int IntSizeBinding::swap(lua_State* L)
{
    MyGUI::types::TSize<int>* self = IntSizeBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int>* _value = checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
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
int IntSizeBinding::empty(lua_State* L)
{
    MyGUI::types::TSize<int>* self = IntSizeBinding::getInstance(L, 1);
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
int IntSizeBinding::print(lua_State* L)
{
    MyGUI::types::TSize<int>* self = IntSizeBinding::getInstance(L, 1);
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

// MyGUI::types::TSize::parse(const std::string & _value) -> MyGUI::types::TSize<int>  [MyGUI_TSize.h:120, inline]
int IntSizeBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 1);
        MyGUI::types::TSize<int> result = MyGUI::types::TSize<int>::parse(_value);
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TSize::parse: %s", error.c_str());
}

// MyGUI::types::TSize::TSize<T>() -> void  [MyGUI_TSize.h:23, inline]
static int IntSize_IntSize_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<int> constructed = MyGUI::types::TSize<int>();
        pushValue<MyGUI::types::TSize<int> >(L, constructed, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.IntSize: %s", error.c_str());
}

// MyGUI::types::TSize::TSize<T>(const MyGUI::types::TSize<int> & _obj) -> void  [MyGUI_TSize.h:35, inline]
static int IntSize_IntSize_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _obj = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        MyGUI::types::TSize<int> constructed = MyGUI::types::TSize<int>(_obj);
        pushValue<MyGUI::types::TSize<int> >(L, constructed, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.IntSize: %s", error.c_str());
}

// MyGUI::types::TSize::TSize<T>(const int & _width, const int & _height) -> void  [MyGUI_TSize.h:29, inline]
static int IntSize_IntSize_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _width = (int)luaL_checkinteger(L, 2);
        int _height = (int)luaL_checkinteger(L, 3);
        MyGUI::types::TSize<int> constructed = MyGUI::types::TSize<int>(_width, _height);
        pushValue<MyGUI::types::TSize<int> >(L, constructed, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.IntSize: %s", error.c_str());
}

// Overloads: IntSize(), IntSize(IntSize _obj) and IntSize(integer _width, integer _height).
int IntSizeBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return IntSize_IntSize_0(L, argc);
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return IntSize_IntSize_1(L, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return IntSize_IntSize_2(L, argc);
    return luaL_error(L, "MyGUI.IntSize: no matching constructor; expected IntSize() or IntSize(IntSize _obj) or IntSize(integer _width, integer _height)");
}

/*
Skipped methods needing manual binding:
  line 65: MyGUI::types::TSize<int> & operator_assign(...) - operator
  line 73: MyGUI::types::TSize<int> & operator_assign(...) - template method
  line 85: bool operator_ne(...) - operator
*/

// Registration

int IntSizeBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.IntSize", (void*)getInstance(L, 1));
}

void IntSizeBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<MyGUI::types::TSize<int> > },
        { "__tostring", IntSizeBinding::tostring },
        { "__sub", IntSizeBinding::operator_sub },
        { "__add", IntSizeBinding::operator_add },
        { "__eq", IntSizeBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "operator_sub_assign", IntSizeBinding::operator_sub_assign },
        { "operator_add_assign", IntSizeBinding::operator_add_assign },
        { "operator_sub", IntSizeBinding::operator_sub },
        { "operator_add", IntSizeBinding::operator_add },
        { "operator_eq", IntSizeBinding::operator_eq },
        { "clear", IntSizeBinding::clear },
        { "set", IntSizeBinding::set },
        { "swap", IntSizeBinding::swap },
        { "empty", IntSizeBinding::empty },
        { "print", IntSizeBinding::print },
        { 0, 0 }
    };

    registerClass(
        L,
        IntSizeBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, IntSizeBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "width", IntSize_get_width);
    registerGetter(L, "height", IntSize_get_height);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "width", IntSize_set_width);
    registerSetter(L, "height", IntSize_set_height);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.IntSize");
    registerStaticMethod(L, "parse", IntSizeBinding::parse);
    registerConstructor(L, IntSizeBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
