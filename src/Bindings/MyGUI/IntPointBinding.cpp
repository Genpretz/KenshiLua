// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class IntPoint
// Source: MyGUI_TPoint.h class MyGUI::types::TPoint<int>
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_TPoint.h>
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::types::TPoint<int>* IntPointBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::types::TPoint<int> >(L, idx, IntPointBinding::getMetatableName());
}

// Getters and setters

// MyGUI::types::TPoint::left: int  [MyGUI_TPoint.h:20]
static int IntPoint_get_left(lua_State* L)
{
    MyGUI::types::TPoint<int>* self = IntPointBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->left);
    return 1;
}

static int IntPoint_set_left(lua_State* L)
{
    MyGUI::types::TPoint<int>* self = IntPointBinding::getInstance(L, 1);
    int value = (int)luaL_checkinteger(L, 2);
    self->left = value;
    return 0;
}

// MyGUI::types::TPoint::top: int  [MyGUI_TPoint.h:21]
static int IntPoint_get_top(lua_State* L)
{
    MyGUI::types::TPoint<int>* self = IntPointBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->top);
    return 1;
}

static int IntPoint_set_top(lua_State* L)
{
    MyGUI::types::TPoint<int>* self = IntPointBinding::getInstance(L, 1);
    int value = (int)luaL_checkinteger(L, 2);
    self->top = value;
    return 0;
}

// Methods

// MyGUI::types::TPoint::operator-=(const MyGUI::types::TPoint<int> & _obj) -> MyGUI::types::TPoint<int> &  [MyGUI_TPoint.h:41, inline]
int IntPointBinding::operator_sub_assign(lua_State* L)
{
    MyGUI::types::TPoint<int>* self = IntPointBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _obj = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
        MyGUI::types::TPoint<int>& result = (*self) -= _obj;
        pushValue<MyGUI::types::TPoint<int> >(L, result, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TPoint::operator-=: %s", error.c_str());
}

// MyGUI::types::TPoint::operator+=(const MyGUI::types::TPoint<int> & _obj) -> MyGUI::types::TPoint<int> &  [MyGUI_TPoint.h:48, inline]
int IntPointBinding::operator_add_assign(lua_State* L)
{
    MyGUI::types::TPoint<int>* self = IntPointBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _obj = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
        MyGUI::types::TPoint<int>& result = (*self) += _obj;
        pushValue<MyGUI::types::TPoint<int> >(L, result, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TPoint::operator+=: %s", error.c_str());
}

// MyGUI::types::TPoint::operator-(const MyGUI::types::TPoint<int> & _obj) const -> MyGUI::types::TPoint<int>  [MyGUI_TPoint.h:55, inline]
int IntPointBinding::operator_sub(lua_State* L)
{
    MyGUI::types::TPoint<int>* self = IntPointBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _obj = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
        MyGUI::types::TPoint<int> result = (*self) - _obj;
        pushValue<MyGUI::types::TPoint<int> >(L, result, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TPoint::operator-: %s", error.c_str());
}

// MyGUI::types::TPoint::operator+(const MyGUI::types::TPoint<int> & _obj) const -> MyGUI::types::TPoint<int>  [MyGUI_TPoint.h:60, inline]
int IntPointBinding::operator_add(lua_State* L)
{
    MyGUI::types::TPoint<int>* self = IntPointBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _obj = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
        MyGUI::types::TPoint<int> result = (*self) + _obj;
        pushValue<MyGUI::types::TPoint<int> >(L, result, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TPoint::operator+: %s", error.c_str());
}

// MyGUI::types::TPoint::operator==(const MyGUI::types::TPoint<int> & _obj) const -> bool  [MyGUI_TPoint.h:80, inline]
int IntPointBinding::operator_eq(lua_State* L)
{
    MyGUI::types::TPoint<int>* self = IntPointBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _obj = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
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
int IntPointBinding::clear(lua_State* L)
{
    MyGUI::types::TPoint<int>* self = IntPointBinding::getInstance(L, 1);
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

// MyGUI::types::TPoint::set(const int & _left, const int & _top) -> void  [MyGUI_TPoint.h:95, inline]
int IntPointBinding::set(lua_State* L)
{
    MyGUI::types::TPoint<int>* self = IntPointBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _left = (int)luaL_checkinteger(L, 2);
        int _top = (int)luaL_checkinteger(L, 3);
        self->set(_left, _top);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TPoint::set: %s", error.c_str());
}

// MyGUI::types::TPoint::swap(MyGUI::types::TPoint<int> & _value) -> void  [MyGUI_TPoint.h:101, inline]
int IntPointBinding::swap(lua_State* L)
{
    MyGUI::types::TPoint<int>* self = IntPointBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int>* _value = checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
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
int IntPointBinding::empty(lua_State* L)
{
    MyGUI::types::TPoint<int>* self = IntPointBinding::getInstance(L, 1);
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
int IntPointBinding::print(lua_State* L)
{
    MyGUI::types::TPoint<int>* self = IntPointBinding::getInstance(L, 1);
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

// MyGUI::types::TPoint::parse(const std::string & _value) -> MyGUI::types::TPoint<int>  [MyGUI_TPoint.h:120, inline]
int IntPointBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 1);
        MyGUI::types::TPoint<int> result = MyGUI::types::TPoint<int>::parse(_value);
        pushValue<MyGUI::types::TPoint<int> >(L, result, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TPoint::parse: %s", error.c_str());
}

// MyGUI::types::TPoint::TPoint<T>() -> void  [MyGUI_TPoint.h:23, inline]
static int IntPoint_IntPoint_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> constructed = MyGUI::types::TPoint<int>();
        pushValue<MyGUI::types::TPoint<int> >(L, constructed, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.IntPoint: %s", error.c_str());
}

// MyGUI::types::TPoint::TPoint<T>(const MyGUI::types::TPoint<int> & _obj) -> void  [MyGUI_TPoint.h:35, inline]
static int IntPoint_IntPoint_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _obj = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
        MyGUI::types::TPoint<int> constructed = MyGUI::types::TPoint<int>(_obj);
        pushValue<MyGUI::types::TPoint<int> >(L, constructed, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.IntPoint: %s", error.c_str());
}

// MyGUI::types::TPoint::TPoint<T>(const int & _left, const int & _top) -> void  [MyGUI_TPoint.h:29, inline]
static int IntPoint_IntPoint_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _left = (int)luaL_checkinteger(L, 2);
        int _top = (int)luaL_checkinteger(L, 3);
        MyGUI::types::TPoint<int> constructed = MyGUI::types::TPoint<int>(_left, _top);
        pushValue<MyGUI::types::TPoint<int> >(L, constructed, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.IntPoint: %s", error.c_str());
}

// Overloads: IntPoint(), IntPoint(IntPoint _obj) and IntPoint(integer _left, integer _top).
int IntPointBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return IntPoint_IntPoint_0(L, argc);
    if (argc == 1 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr) return IntPoint_IntPoint_1(L, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return IntPoint_IntPoint_2(L, argc);
    return luaL_error(L, "MyGUI.IntPoint: no matching constructor; expected IntPoint() or IntPoint(IntPoint _obj) or IntPoint(integer _left, integer _top)");
}

/*
Skipped methods needing manual binding:
  line 65: MyGUI::types::TPoint<int> & operator_assign(...) - operator
  line 73: MyGUI::types::TPoint<int> & operator_assign(...) - template method
  line 85: bool operator_ne(...) - operator
*/

// Registration

int IntPointBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.IntPoint", (void*)getInstance(L, 1));
}

void IntPointBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<MyGUI::types::TPoint<int> > },
        { "__tostring", IntPointBinding::tostring },
        { "__sub", IntPointBinding::operator_sub },
        { "__add", IntPointBinding::operator_add },
        { "__eq", IntPointBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "operator_sub_assign", IntPointBinding::operator_sub_assign },
        { "operator_add_assign", IntPointBinding::operator_add_assign },
        { "operator_sub", IntPointBinding::operator_sub },
        { "operator_add", IntPointBinding::operator_add },
        { "operator_eq", IntPointBinding::operator_eq },
        { "clear", IntPointBinding::clear },
        { "set", IntPointBinding::set },
        { "swap", IntPointBinding::swap },
        { "empty", IntPointBinding::empty },
        { "print", IntPointBinding::print },
        { 0, 0 }
    };

    registerClass(
        L,
        IntPointBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, IntPointBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "left", IntPoint_get_left);
    registerGetter(L, "top", IntPoint_get_top);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "left", IntPoint_set_left);
    registerSetter(L, "top", IntPoint_set_top);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.IntPoint");
    registerStaticMethod(L, "parse", IntPointBinding::parse);
    registerConstructor(L, IntPointBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
