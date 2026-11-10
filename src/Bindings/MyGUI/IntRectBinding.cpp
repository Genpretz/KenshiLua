// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class IntRect
// Source: MyGUI_TRect.h class MyGUI::types::TRect<int>
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_TRect.h>
#include "Bindings/MyGUI/IntRectBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::types::TRect<int>* IntRectBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::types::TRect<int> >(L, idx, IntRectBinding::getMetatableName());
}

// Getters and setters

// MyGUI::types::TRect::left: int  [MyGUI_TRect.h:20]
static int IntRect_get_left(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->left);
    return 1;
}

static int IntRect_set_left(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    int value = (int)luaL_checkinteger(L, 2);
    self->left = value;
    return 0;
}

// MyGUI::types::TRect::top: int  [MyGUI_TRect.h:21]
static int IntRect_get_top(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->top);
    return 1;
}

static int IntRect_set_top(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    int value = (int)luaL_checkinteger(L, 2);
    self->top = value;
    return 0;
}

// MyGUI::types::TRect::right: int  [MyGUI_TRect.h:22]
static int IntRect_get_right(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->right);
    return 1;
}

static int IntRect_set_right(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    int value = (int)luaL_checkinteger(L, 2);
    self->right = value;
    return 0;
}

// MyGUI::types::TRect::bottom: int  [MyGUI_TRect.h:23]
static int IntRect_get_bottom(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->bottom);
    return 1;
}

static int IntRect_set_bottom(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    int value = (int)luaL_checkinteger(L, 2);
    self->bottom = value;
    return 0;
}

// Methods

// MyGUI::types::TRect::operator-=(const MyGUI::types::TRect<int> & _obj) -> MyGUI::types::TRect<int> &  [MyGUI_TRect.h:49, inline]
int IntRectBinding::operator_sub_assign(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<int> _obj = *checkObject<MyGUI::types::TRect<int> >(L, 2, IntRectBinding::getMetatableName());
        MyGUI::types::TRect<int>& result = (*self) -= _obj;
        pushValue<MyGUI::types::TRect<int> >(L, result, IntRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::operator-=: %s", error.c_str());
}

// MyGUI::types::TRect::operator+=(const MyGUI::types::TRect<int> & _obj) -> MyGUI::types::TRect<int> &  [MyGUI_TRect.h:58, inline]
int IntRectBinding::operator_add_assign(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<int> _obj = *checkObject<MyGUI::types::TRect<int> >(L, 2, IntRectBinding::getMetatableName());
        MyGUI::types::TRect<int>& result = (*self) += _obj;
        pushValue<MyGUI::types::TRect<int> >(L, result, IntRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::operator+=: %s", error.c_str());
}

// MyGUI::types::TRect::operator-(const MyGUI::types::TRect<int> & _obj) const -> MyGUI::types::TRect<int>  [MyGUI_TRect.h:67, inline]
int IntRectBinding::operator_sub(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<int> _obj = *checkObject<MyGUI::types::TRect<int> >(L, 2, IntRectBinding::getMetatableName());
        MyGUI::types::TRect<int> result = (*self) - _obj;
        pushValue<MyGUI::types::TRect<int> >(L, result, IntRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::operator-: %s", error.c_str());
}

// MyGUI::types::TRect::operator+(const MyGUI::types::TRect<int> & _obj) const -> MyGUI::types::TRect<int>  [MyGUI_TRect.h:72, inline]
int IntRectBinding::operator_add(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<int> _obj = *checkObject<MyGUI::types::TRect<int> >(L, 2, IntRectBinding::getMetatableName());
        MyGUI::types::TRect<int> result = (*self) + _obj;
        pushValue<MyGUI::types::TRect<int> >(L, result, IntRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::operator+: %s", error.c_str());
}

// MyGUI::types::TRect::operator==(const MyGUI::types::TRect<int> & _obj) const -> bool  [MyGUI_TRect.h:96, inline]
int IntRectBinding::operator_eq(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<int> _obj = *checkObject<MyGUI::types::TRect<int> >(L, 2, IntRectBinding::getMetatableName());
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

// MyGUI::types::TRect::width() const -> int  [MyGUI_TRect.h:106, inline]
int IntRectBinding::width(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->width();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::width: %s", error.c_str());
}

// MyGUI::types::TRect::height() const -> int  [MyGUI_TRect.h:111, inline]
int IntRectBinding::height(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->height();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::height: %s", error.c_str());
}

// MyGUI::types::TRect::clear() -> void  [MyGUI_TRect.h:116, inline]
int IntRectBinding::clear(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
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

// MyGUI::types::TRect::set(const int & _left, const int & _top, const int & _right, const int & _bottom) -> void  [MyGUI_TRect.h:121, inline]
int IntRectBinding::set(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _left = (int)luaL_checkinteger(L, 2);
        int _top = (int)luaL_checkinteger(L, 3);
        int _right = (int)luaL_checkinteger(L, 4);
        int _bottom = (int)luaL_checkinteger(L, 5);
        self->set(_left, _top, _right, _bottom);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::set: %s", error.c_str());
}

// MyGUI::types::TRect::swap(MyGUI::types::TRect<int> & _value) -> void  [MyGUI_TRect.h:129, inline]
int IntRectBinding::swap(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<int>* _value = checkObject<MyGUI::types::TRect<int> >(L, 2, IntRectBinding::getMetatableName());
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
int IntRectBinding::empty(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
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

// MyGUI::types::TRect::inside(const MyGUI::types::TRect<int> & _value) const -> bool  [MyGUI_TRect.h:141, inline]
static int IntRect_inside_0(lua_State* L, MyGUI::types::TRect<int>* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TRect<int> _value = *checkObject<MyGUI::types::TRect<int> >(L, 2, IntRectBinding::getMetatableName());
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

// MyGUI::types::TRect::inside(const MyGUI::types::TPoint<int> & _value) const -> bool  [MyGUI_TRect.h:151, inline]
static int IntRect_inside_1(lua_State* L, MyGUI::types::TRect<int>* self, int argc)
{
    (void)argc;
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
    return luaL_error(L, "MyGUI::types::TRect::inside: %s", error.c_str());
}

// Overloads: inside(IntRect _value) and inside(IntPoint _value).
int IntRectBinding::inside(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TRect<int> >(L, 2, IntRectBinding::getMetatableName()) != nullptr) return IntRect_inside_0(L, self, argc);
    if (argc == 1 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr) return IntRect_inside_1(L, self, argc);
    return luaL_error(L, "MyGUI::types::TRect::inside: no matching overload; expected inside(IntRect _value) or inside(IntPoint _value)");
}

// MyGUI::types::TRect::intersect(const MyGUI::types::TRect<int> & _value) const -> bool  [MyGUI_TRect.h:146, inline]
int IntRectBinding::intersect(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<int> _value = *checkObject<MyGUI::types::TRect<int> >(L, 2, IntRectBinding::getMetatableName());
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
int IntRectBinding::print(lua_State* L)
{
    MyGUI::types::TRect<int>* self = IntRectBinding::getInstance(L, 1);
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

// MyGUI::types::TRect::parse(const std::string & _value) -> MyGUI::types::TRect<int>  [MyGUI_TRect.h:163, inline]
int IntRectBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        const char* _value = luaL_checkstring(L, 1);
        MyGUI::types::TRect<int> result = MyGUI::types::TRect<int>::parse(_value);
        pushValue<MyGUI::types::TRect<int> >(L, result, IntRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::types::TRect::parse: %s", error.c_str());
}

// MyGUI::types::TRect::TRect<T>() -> void  [MyGUI_TRect.h:25, inline]
static int IntRect_IntRect_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TRect<int> constructed = MyGUI::types::TRect<int>();
        pushValue<MyGUI::types::TRect<int> >(L, constructed, IntRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.IntRect: %s", error.c_str());
}

// MyGUI::types::TRect::TRect<T>(const MyGUI::types::TRect<int> & _obj) -> void  [MyGUI_TRect.h:41, inline]
static int IntRect_IntRect_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TRect<int> _obj = *checkObject<MyGUI::types::TRect<int> >(L, 2, IntRectBinding::getMetatableName());
        MyGUI::types::TRect<int> constructed = MyGUI::types::TRect<int>(_obj);
        pushValue<MyGUI::types::TRect<int> >(L, constructed, IntRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.IntRect: %s", error.c_str());
}

// MyGUI::types::TRect::TRect<T>(const int & _left, const int & _top, const int & _right, const int & _bottom) -> void  [MyGUI_TRect.h:33, inline]
static int IntRect_IntRect_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _left = (int)luaL_checkinteger(L, 2);
        int _top = (int)luaL_checkinteger(L, 3);
        int _right = (int)luaL_checkinteger(L, 4);
        int _bottom = (int)luaL_checkinteger(L, 5);
        MyGUI::types::TRect<int> constructed = MyGUI::types::TRect<int>(_left, _top, _right, _bottom);
        pushValue<MyGUI::types::TRect<int> >(L, constructed, IntRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.IntRect: %s", error.c_str());
}

// Overloads: IntRect(), IntRect(IntRect _obj) and IntRect(integer _left, integer _top, integer _right, integer _bottom).
int IntRectBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return IntRect_IntRect_0(L, argc);
    if (argc == 1 && testObject<MyGUI::types::TRect<int> >(L, 2, IntRectBinding::getMetatableName()) != nullptr) return IntRect_IntRect_1(L, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return IntRect_IntRect_2(L, argc);
    return luaL_error(L, "MyGUI.IntRect: no matching constructor; expected IntRect() or IntRect(IntRect _obj) or IntRect(integer _left, integer _top, integer _right, integer _bottom)");
}

/*
Skipped methods needing manual binding:
  line 77: MyGUI::types::TRect<int> & operator_assign(...) - operator
  line 87: MyGUI::types::TRect<int> & operator_assign(...) - template method
  line 101: bool operator_ne(...) - operator
*/

// Registration

int IntRectBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.IntRect", (void*)getInstance(L, 1));
}

void IntRectBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<MyGUI::types::TRect<int> > },
        { "__tostring", IntRectBinding::tostring },
        { "__sub", IntRectBinding::operator_sub },
        { "__add", IntRectBinding::operator_add },
        { "__eq", IntRectBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "operator_sub_assign", IntRectBinding::operator_sub_assign },
        { "operator_add_assign", IntRectBinding::operator_add_assign },
        { "operator_sub", IntRectBinding::operator_sub },
        { "operator_add", IntRectBinding::operator_add },
        { "operator_eq", IntRectBinding::operator_eq },
        { "width", IntRectBinding::width },
        { "height", IntRectBinding::height },
        { "clear", IntRectBinding::clear },
        { "set", IntRectBinding::set },
        { "swap", IntRectBinding::swap },
        { "empty", IntRectBinding::empty },
        { "inside", IntRectBinding::inside },
        { "intersect", IntRectBinding::intersect },
        { "print", IntRectBinding::print },
        { 0, 0 }
    };

    registerClass(
        L,
        IntRectBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, IntRectBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "left", IntRect_get_left);
    registerGetter(L, "top", IntRect_get_top);
    registerGetter(L, "right", IntRect_get_right);
    registerGetter(L, "bottom", IntRect_get_bottom);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "left", IntRect_set_left);
    registerSetter(L, "top", IntRect_set_top);
    registerSetter(L, "right", IntRect_set_right);
    registerSetter(L, "bottom", IntRect_set_bottom);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.IntRect");
    registerStaticMethod(L, "parse", IntRectBinding::parse);
    registerConstructor(L, IntRectBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
