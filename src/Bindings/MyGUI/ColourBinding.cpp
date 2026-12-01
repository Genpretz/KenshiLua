// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class Colour
// Source: MyGUI_Colour.h struct MyGUI::Colour
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_Colour.h>
#include "Bindings/MyGUI/ColourBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::Colour* ColourBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::Colour>(L, idx, ColourBinding::getMetatableName());
}

// Getters and setters

// MyGUI::Colour::red: float  [MyGUI_Colour.h:49]
static int Colour_get_red(lua_State* L)
{
    MyGUI::Colour* self = ColourBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->red);
    return 1;
}

static int Colour_set_red(lua_State* L)
{
    MyGUI::Colour* self = ColourBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->red = value;
    return 0;
}

// MyGUI::Colour::green: float  [MyGUI_Colour.h:50]
static int Colour_get_green(lua_State* L)
{
    MyGUI::Colour* self = ColourBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->green);
    return 1;
}

static int Colour_set_green(lua_State* L)
{
    MyGUI::Colour* self = ColourBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->green = value;
    return 0;
}

// MyGUI::Colour::blue: float  [MyGUI_Colour.h:51]
static int Colour_get_blue(lua_State* L)
{
    MyGUI::Colour* self = ColourBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->blue);
    return 1;
}

static int Colour_set_blue(lua_State* L)
{
    MyGUI::Colour* self = ColourBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->blue = value;
    return 0;
}

// MyGUI::Colour::alpha: float  [MyGUI_Colour.h:52]
static int Colour_get_alpha(lua_State* L)
{
    MyGUI::Colour* self = ColourBinding::getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->alpha);
    return 1;
}

static int Colour_set_alpha(lua_State* L)
{
    MyGUI::Colour* self = ColourBinding::getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->alpha = value;
    return 0;
}

// Methods

// MyGUI::Colour::operator==(const MyGUI::Colour & _value) const -> bool  [MyGUI_Colour.h:24, exported]
int ColourBinding::operator_eq(lua_State* L)
{
    MyGUI::Colour* self = ColourBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Colour _value = *checkObject<MyGUI::Colour>(L, 2, ColourBinding::getMetatableName());
        bool result = (*self) == _value;
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Colour::operator==: %s", error.c_str());
}

// MyGUI::Colour::set(float _red, float _green, float _blue, float _alpha = 1) -> void  [MyGUI_Colour.h:27, exported]
int ColourBinding::set(lua_State* L)
{
    MyGUI::Colour* self = ColourBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        float _red = (float)luaL_checknumber(L, 2);
        float _green = (float)luaL_checknumber(L, 3);
        float _blue = (float)luaL_checknumber(L, 4);
        if (argc >= 4)
        {
            float _alpha = (float)luaL_checknumber(L, 5);
            self->set(_red, _green, _blue, _alpha);
            return 0;
        }
        self->set(_red, _green, _blue);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Colour::set: %s", error.c_str());
}

// MyGUI::Colour::clear() -> void  [MyGUI_Colour.h:29, exported]
int ColourBinding::clear(lua_State* L)
{
    MyGUI::Colour* self = ColourBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::Colour::clear: %s", error.c_str());
}

// MyGUI::Colour::print() const -> std::string  [MyGUI_Colour.h:31, exported]
int ColourBinding::print(lua_State* L)
{
    MyGUI::Colour* self = ColourBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::Colour::print: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Colour::parse(const std::string & _value) -> MyGUI::Colour  [MyGUI_Colour.h:33, exported]
int ColourBinding::parse(lua_State* L)
{
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 1);
        MyGUI::Colour result = MyGUI::Colour::parse(_value);
        pushValue<MyGUI::Colour>(L, result, ColourBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Colour::parse: %s", error.c_str());
}

// MyGUI::Colour::Colour() -> void  [MyGUI_Colour.h:19, exported]
static int Colour_Colour_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::Colour constructed = MyGUI::Colour();
        pushValue<MyGUI::Colour>(L, constructed, ColourBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.Colour: %s", error.c_str());
}

// MyGUI::Colour::Colour(const MyGUI::Colour & other) -> void  [MyGUI_Colour.h:16, inline]
static int Colour_Colour_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::Colour other = *checkObject<MyGUI::Colour>(L, 2, ColourBinding::getMetatableName());
        MyGUI::Colour constructed = MyGUI::Colour(other);
        pushValue<MyGUI::Colour>(L, constructed, ColourBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.Colour: %s", error.c_str());
}

// MyGUI::Colour::Colour(const std::string & _value) -> void  [MyGUI_Colour.h:21, exported]
static int Colour_Colour_2(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        std::string _value = luaL_checkstring(L, 2);
        MyGUI::Colour constructed = MyGUI::Colour(_value);
        pushValue<MyGUI::Colour>(L, constructed, ColourBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.Colour: %s", error.c_str());
}

// MyGUI::Colour::Colour(float _red, float _green, float _blue, float _alpha = 1) -> void  [MyGUI_Colour.h:20, exported]
static int Colour_Colour_3(lua_State* L, int argc)
{
    std::string error;
    try
    {
        float _red = (float)luaL_checknumber(L, 2);
        float _green = (float)luaL_checknumber(L, 3);
        float _blue = (float)luaL_checknumber(L, 4);
        if (argc >= 4)
        {
            float _alpha = (float)luaL_checknumber(L, 5);
            MyGUI::Colour constructed = MyGUI::Colour(_red, _green, _blue, _alpha);
            pushValue<MyGUI::Colour>(L, constructed, ColourBinding::getMetatableName());
            return 1;
        }
        MyGUI::Colour constructed = MyGUI::Colour(_red, _green, _blue);
        pushValue<MyGUI::Colour>(L, constructed, ColourBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI.Colour: %s", error.c_str());
}

// Overloads: Colour(), Colour(Colour other), Colour(string _value) and Colour(number _red, number _green, number _blue, [number _alpha]).
int ColourBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Colour_Colour_0(L, argc);
    if (argc == 1 && testObject<MyGUI::Colour>(L, 2, ColourBinding::getMetatableName()) != nullptr) return Colour_Colour_1(L, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Colour_Colour_2(L, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Colour_Colour_3(L, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Colour_Colour_3(L, argc);
    return luaL_error(L, "MyGUI.Colour: no matching constructor; expected Colour() or Colour(Colour other) or Colour(string _value) or Colour(number _red, number _green, number _blue, [number _alpha])");
}

static int Colour_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "Zero") == 0)
    {
        pushValue<MyGUI::Colour>(L, MyGUI::Colour::Zero, ColourBinding::getMetatableName());
        return 1;
    }
    if (strcmp(key, "Black") == 0)
    {
        pushValue<MyGUI::Colour>(L, MyGUI::Colour::Black, ColourBinding::getMetatableName());
        return 1;
    }
    if (strcmp(key, "White") == 0)
    {
        pushValue<MyGUI::Colour>(L, MyGUI::Colour::White, ColourBinding::getMetatableName());
        return 1;
    }
    if (strcmp(key, "Red") == 0)
    {
        pushValue<MyGUI::Colour>(L, MyGUI::Colour::Red, ColourBinding::getMetatableName());
        return 1;
    }
    if (strcmp(key, "Green") == 0)
    {
        pushValue<MyGUI::Colour>(L, MyGUI::Colour::Green, ColourBinding::getMetatableName());
        return 1;
    }
    if (strcmp(key, "Blue") == 0)
    {
        pushValue<MyGUI::Colour>(L, MyGUI::Colour::Blue, ColourBinding::getMetatableName());
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 23: MyGUI::Colour & operator_assign(...) - operator
  line 25: bool operator_ne(...) - operator
  line 45: std::ostream & operatorShiftLeft(...) - unsupported return type (std::ostream)
  line 46: std::istream & operatorShiftRight(...) - unsupported return type (std::istream)
*/

// Registration

int ColourBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.Colour", (void*)getInstance(L, 1));
}

void ColourBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<MyGUI::Colour> },
        { "__tostring", ColourBinding::tostring },
        { "__eq", ColourBinding::operator_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "operator_eq", ColourBinding::operator_eq },
        { "set", ColourBinding::set },
        { "clear", ColourBinding::clear },
        { "print", ColourBinding::print },
        { 0, 0 }
    };

    registerClass(
        L,
        ColourBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ColourBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "red", Colour_get_red);
    registerGetter(L, "green", Colour_get_green);
    registerGetter(L, "blue", Colour_get_blue);
    registerGetter(L, "alpha", Colour_get_alpha);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "red", Colour_set_red);
    registerSetter(L, "green", Colour_set_green);
    registerSetter(L, "blue", Colour_set_blue);
    registerSetter(L, "alpha", Colour_set_alpha);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.Colour");
    registerStaticMethod(L, "parse", ColourBinding::parse);
    registerConstructor(L, ColourBinding::construct);
    lua_getmetatable(L, -1);
    lua_pushcfunction(L, Colour_class_index);
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);
    lua_pop(L, 1);
}

} // namespace KenshiLua
