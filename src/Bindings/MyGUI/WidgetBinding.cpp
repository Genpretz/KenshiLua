// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class Widget
// Source: MyGUI_Widget.h class MyGUI::Widget
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_Widget.h>
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/ColourBinding.h"
#include "Bindings/MyGUI/FloatCoordBinding.h"
#include "Bindings/MyGUI/FloatPointBinding.h"
#include "Bindings/MyGUI/FloatSizeBinding.h"
#include "Bindings/MyGUI/ILayerBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntRectBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::Widget* WidgetBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::Widget>(L, idx);
}

// Methods

// MyGUI::Widget::getTypeName() const -> const std::string &  [MyGUI_Widget.h:41, inline]
int WidgetBinding::getTypeName(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::Widget::getTypeName: %s", error.c_str());
}

// MyGUI::Widget::createWidgetT(const std::string & _type, const std::string & _skin, const MyGUI::IntCoord & _coord, MyGUI::Align _align, const std::string & _name = "") -> MyGUI::Widget *  [MyGUI_Widget.h:53, exported]
static int Widget_createWidgetT_0(lua_State* L, MyGUI::Widget* self, int argc)
{
    std::string error;
    try
    {
        const char* _type = luaL_checkstring(L, 2);
        const char* _skin = luaL_checkstring(L, 3);
        MyGUI::types::TCoord<int> _coord = *checkObject<MyGUI::types::TCoord<int> >(L, 4, IntCoordBinding::getMetatableName());
        MyGUI::Align _align = MyGUI::Align((MyGUI::Align::Enum)luaL_checkinteger(L, 5));
        if (argc >= 5)
        {
            const char* _name = luaL_checkstring(L, 6);
            MyGUI::Widget* result = self->createWidgetT(_type, _skin, _coord, _align, _name);
            MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::Widget* result = self->createWidgetT(_type, _skin, _coord, _align);
        MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::createWidgetT: %s", error.c_str());
}

// MyGUI::Widget::createWidgetT(MyGUI::WidgetStyle _style, const std::string & _type, const std::string & _skin, const MyGUI::IntCoord & _coord, MyGUI::Align _align, const std::string & _layer = "", const std::string & _name = "") -> MyGUI::Widget *  [MyGUI_Widget.h:102, exported]
static int Widget_createWidgetT_1(lua_State* L, MyGUI::Widget* self, int argc)
{
    std::string error;
    try
    {
        MyGUI::WidgetStyle _style = MyGUI::WidgetStyle((MyGUI::WidgetStyle::Enum)luaL_checkinteger(L, 2));
        const char* _type = luaL_checkstring(L, 3);
        const char* _skin = luaL_checkstring(L, 4);
        MyGUI::types::TCoord<int> _coord = *checkObject<MyGUI::types::TCoord<int> >(L, 5, IntCoordBinding::getMetatableName());
        MyGUI::Align _align = MyGUI::Align((MyGUI::Align::Enum)luaL_checkinteger(L, 6));
        if (argc >= 6)
        {
            const char* _layer = luaL_checkstring(L, 7);
            if (argc >= 7)
            {
                const char* _name = luaL_checkstring(L, 8);
                MyGUI::Widget* result = self->createWidgetT(_style, _type, _skin, _coord, _align, _layer, _name);
                MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
                MyGUIBindings::pushWidget(L, result);
                return 1;
            }
            MyGUI::Widget* result = self->createWidgetT(_style, _type, _skin, _coord, _align, _layer);
            MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::Widget* result = self->createWidgetT(_style, _type, _skin, _coord, _align);
        MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::createWidgetT: %s", error.c_str());
}

// MyGUI::Widget::createWidgetT(const std::string & _type, const std::string & _skin, int _left, int _top, int _width, int _height, MyGUI::Align _align, const std::string & _name = "") -> MyGUI::Widget *  [MyGUI_Widget.h:56, exported]
static int Widget_createWidgetT_2(lua_State* L, MyGUI::Widget* self, int argc)
{
    std::string error;
    try
    {
        const char* _type = luaL_checkstring(L, 2);
        const char* _skin = luaL_checkstring(L, 3);
        int _left = (int)luaL_checkinteger(L, 4);
        int _top = (int)luaL_checkinteger(L, 5);
        int _width = (int)luaL_checkinteger(L, 6);
        int _height = (int)luaL_checkinteger(L, 7);
        MyGUI::Align _align = MyGUI::Align((MyGUI::Align::Enum)luaL_checkinteger(L, 8));
        if (argc >= 8)
        {
            const char* _name = luaL_checkstring(L, 9);
            MyGUI::Widget* result = self->createWidgetT(_type, _skin, _left, _top, _width, _height, _align, _name);
            MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::Widget* result = self->createWidgetT(_type, _skin, _left, _top, _width, _height, _align);
        MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::createWidgetT: %s", error.c_str());
}

// Overloads: createWidgetT(string _type, string _skin, IntCoord _coord, Align _align, [string _name]), createWidgetT(WidgetStyle _style, string _type, string _skin, IntCoord _coord, Align _align, [string _layer], [string _name]) and createWidgetT(string _type, string _skin, integer _left, integer _top, integer _width, integer _height, Align _align, [string _name]).
int WidgetBinding::createWidgetT(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 4 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && testObject<MyGUI::types::TCoord<int> >(L, 4, IntCoordBinding::getMetatableName()) != nullptr && lua_type(L, 5) == LUA_TNUMBER) return Widget_createWidgetT_0(L, self, argc);
    if (argc == 5 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && testObject<MyGUI::types::TCoord<int> >(L, 4, IntCoordBinding::getMetatableName()) != nullptr && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TSTRING) return Widget_createWidgetT_0(L, self, argc);
    if (argc == 5 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TSTRING && testObject<MyGUI::types::TCoord<int> >(L, 5, IntCoordBinding::getMetatableName()) != nullptr && lua_type(L, 6) == LUA_TNUMBER) return Widget_createWidgetT_1(L, self, argc);
    if (argc == 6 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TSTRING && testObject<MyGUI::types::TCoord<int> >(L, 5, IntCoordBinding::getMetatableName()) != nullptr && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TSTRING) return Widget_createWidgetT_1(L, self, argc);
    if (argc == 7 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TSTRING && testObject<MyGUI::types::TCoord<int> >(L, 5, IntCoordBinding::getMetatableName()) != nullptr && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TSTRING && lua_type(L, 8) == LUA_TSTRING) return Widget_createWidgetT_1(L, self, argc);
    if (argc == 7 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TNUMBER && lua_type(L, 8) == LUA_TNUMBER) return Widget_createWidgetT_2(L, self, argc);
    if (argc == 8 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TNUMBER && lua_type(L, 8) == LUA_TNUMBER && lua_type(L, 9) == LUA_TSTRING) return Widget_createWidgetT_2(L, self, argc);
    return luaL_error(L, "MyGUI::Widget::createWidgetT: no matching overload; expected createWidgetT(string _type, string _skin, IntCoord _coord, Align _align, [string _name]) or createWidgetT(WidgetStyle _style, string _type, string _skin, IntCoord _coord, Align _align, [string _layer], [string _name]) or createWidgetT(string _type, string _skin, integer _left, integer _top, integer _width, integer _height, Align _align, [string _name])");
}

// MyGUI::Widget::createWidgetRealT(const std::string & _type, const std::string & _skin, const MyGUI::FloatCoord & _coord, MyGUI::Align _align, const std::string & _name = "") -> MyGUI::Widget *  [MyGUI_Widget.h:59, exported]
static int Widget_createWidgetRealT_0(lua_State* L, MyGUI::Widget* self, int argc)
{
    std::string error;
    try
    {
        const char* _type = luaL_checkstring(L, 2);
        const char* _skin = luaL_checkstring(L, 3);
        MyGUI::types::TCoord<float> _coord = *checkObject<MyGUI::types::TCoord<float> >(L, 4, FloatCoordBinding::getMetatableName());
        MyGUI::Align _align = MyGUI::Align((MyGUI::Align::Enum)luaL_checkinteger(L, 5));
        if (argc >= 5)
        {
            const char* _name = luaL_checkstring(L, 6);
            MyGUI::Widget* result = self->createWidgetRealT(_type, _skin, _coord, _align, _name);
            MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::Widget* result = self->createWidgetRealT(_type, _skin, _coord, _align);
        MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::createWidgetRealT: %s", error.c_str());
}

// MyGUI::Widget::createWidgetRealT(const std::string & _type, const std::string & _skin, float _left, float _top, float _width, float _height, MyGUI::Align _align, const std::string & _name = "") -> MyGUI::Widget *  [MyGUI_Widget.h:62, exported]
static int Widget_createWidgetRealT_1(lua_State* L, MyGUI::Widget* self, int argc)
{
    std::string error;
    try
    {
        const char* _type = luaL_checkstring(L, 2);
        const char* _skin = luaL_checkstring(L, 3);
        float _left = (float)luaL_checknumber(L, 4);
        float _top = (float)luaL_checknumber(L, 5);
        float _width = (float)luaL_checknumber(L, 6);
        float _height = (float)luaL_checknumber(L, 7);
        MyGUI::Align _align = MyGUI::Align((MyGUI::Align::Enum)luaL_checkinteger(L, 8));
        if (argc >= 8)
        {
            const char* _name = luaL_checkstring(L, 9);
            MyGUI::Widget* result = self->createWidgetRealT(_type, _skin, _left, _top, _width, _height, _align, _name);
            MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::Widget* result = self->createWidgetRealT(_type, _skin, _left, _top, _width, _height, _align);
        MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::createWidgetRealT: %s", error.c_str());
}

// Overloads: createWidgetRealT(string _type, string _skin, FloatCoord _coord, Align _align, [string _name]) and createWidgetRealT(string _type, string _skin, number _left, number _top, number _width, number _height, Align _align, [string _name]).
int WidgetBinding::createWidgetRealT(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 4 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && testObject<MyGUI::types::TCoord<float> >(L, 4, FloatCoordBinding::getMetatableName()) != nullptr && lua_type(L, 5) == LUA_TNUMBER) return Widget_createWidgetRealT_0(L, self, argc);
    if (argc == 5 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && testObject<MyGUI::types::TCoord<float> >(L, 4, FloatCoordBinding::getMetatableName()) != nullptr && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TSTRING) return Widget_createWidgetRealT_0(L, self, argc);
    if (argc == 7 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TNUMBER && lua_type(L, 8) == LUA_TNUMBER) return Widget_createWidgetRealT_1(L, self, argc);
    if (argc == 8 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TNUMBER && lua_type(L, 8) == LUA_TNUMBER && lua_type(L, 9) == LUA_TSTRING) return Widget_createWidgetRealT_1(L, self, argc);
    return luaL_error(L, "MyGUI::Widget::createWidgetRealT: no matching overload; expected createWidgetRealT(string _type, string _skin, FloatCoord _coord, Align _align, [string _name]) or createWidgetRealT(string _type, string _skin, number _left, number _top, number _width, number _height, Align _align, [string _name])");
}

// MyGUI::Widget::setPosition(const MyGUI::IntPoint & _value) -> void  [MyGUI_Widget.h:112, exported]
static int Widget_setPosition_0(lua_State* L, MyGUI::Widget* self, int argc)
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
    return luaL_error(L, "MyGUI::Widget::setPosition: %s", error.c_str());
}

// MyGUI::Widget::setPosition(int _left, int _top) -> void  [MyGUI_Widget.h:119, exported]
static int Widget_setPosition_1(lua_State* L, MyGUI::Widget* self, int argc)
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
    return luaL_error(L, "MyGUI::Widget::setPosition: %s", error.c_str());
}

// Overloads: setPosition(IntPoint _value) and setPosition(integer _left, integer _top).
int WidgetBinding::setPosition(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr) return Widget_setPosition_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Widget_setPosition_1(L, self, argc);
    return luaL_error(L, "MyGUI::Widget::setPosition: no matching overload; expected setPosition(IntPoint _value) or setPosition(integer _left, integer _top)");
}

// MyGUI::Widget::setSize(const MyGUI::IntSize & _value) -> void  [MyGUI_Widget.h:114, exported]
static int Widget_setSize_0(lua_State* L, MyGUI::Widget* self, int argc)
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
    return luaL_error(L, "MyGUI::Widget::setSize: %s", error.c_str());
}

// MyGUI::Widget::setSize(int _width, int _height) -> void  [MyGUI_Widget.h:121, exported]
static int Widget_setSize_1(lua_State* L, MyGUI::Widget* self, int argc)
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
    return luaL_error(L, "MyGUI::Widget::setSize: %s", error.c_str());
}

// Overloads: setSize(IntSize _value) and setSize(integer _width, integer _height).
int WidgetBinding::setSize(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return Widget_setSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Widget_setSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::Widget::setSize: no matching overload; expected setSize(IntSize _value) or setSize(integer _width, integer _height)");
}

// MyGUI::Widget::setCoord(const MyGUI::IntCoord & _value) -> void  [MyGUI_Widget.h:116, exported]
static int Widget_setCoord_0(lua_State* L, MyGUI::Widget* self, int argc)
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
    return luaL_error(L, "MyGUI::Widget::setCoord: %s", error.c_str());
}

// MyGUI::Widget::setCoord(int _left, int _top, int _width, int _height) -> void  [MyGUI_Widget.h:123, exported]
static int Widget_setCoord_1(lua_State* L, MyGUI::Widget* self, int argc)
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
    return luaL_error(L, "MyGUI::Widget::setCoord: %s", error.c_str());
}

// Overloads: setCoord(IntCoord _value) and setCoord(integer _left, integer _top, integer _width, integer _height).
int WidgetBinding::setCoord(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName()) != nullptr) return Widget_setCoord_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Widget_setCoord_1(L, self, argc);
    return luaL_error(L, "MyGUI::Widget::setCoord: no matching overload; expected setCoord(IntCoord _value) or setCoord(integer _left, integer _top, integer _width, integer _height)");
}

// MyGUI::Widget::setRealPosition(const MyGUI::FloatPoint & _value) -> void  [MyGUI_Widget.h:126, exported]
static int Widget_setRealPosition_0(lua_State* L, MyGUI::Widget* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TPoint<float> _value = *checkObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName());
        self->setRealPosition(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setRealPosition: %s", error.c_str());
}

// MyGUI::Widget::setRealPosition(float _left, float _top) -> void  [MyGUI_Widget.h:133, exported]
static int Widget_setRealPosition_1(lua_State* L, MyGUI::Widget* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        float _left = (float)luaL_checknumber(L, 2);
        float _top = (float)luaL_checknumber(L, 3);
        self->setRealPosition(_left, _top);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setRealPosition: %s", error.c_str());
}

// Overloads: setRealPosition(FloatPoint _value) and setRealPosition(number _left, number _top).
int WidgetBinding::setRealPosition(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TPoint<float> >(L, 2, FloatPointBinding::getMetatableName()) != nullptr) return Widget_setRealPosition_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Widget_setRealPosition_1(L, self, argc);
    return luaL_error(L, "MyGUI::Widget::setRealPosition: no matching overload; expected setRealPosition(FloatPoint _value) or setRealPosition(number _left, number _top)");
}

// MyGUI::Widget::setRealSize(const MyGUI::FloatSize & _value) -> void  [MyGUI_Widget.h:128, exported]
static int Widget_setRealSize_0(lua_State* L, MyGUI::Widget* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<float> _value = *checkObject<MyGUI::types::TSize<float> >(L, 2, FloatSizeBinding::getMetatableName());
        self->setRealSize(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setRealSize: %s", error.c_str());
}

// MyGUI::Widget::setRealSize(float _width, float _height) -> void  [MyGUI_Widget.h:135, exported]
static int Widget_setRealSize_1(lua_State* L, MyGUI::Widget* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        float _width = (float)luaL_checknumber(L, 2);
        float _height = (float)luaL_checknumber(L, 3);
        self->setRealSize(_width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setRealSize: %s", error.c_str());
}

// Overloads: setRealSize(FloatSize _value) and setRealSize(number _width, number _height).
int WidgetBinding::setRealSize(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<float> >(L, 2, FloatSizeBinding::getMetatableName()) != nullptr) return Widget_setRealSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Widget_setRealSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::Widget::setRealSize: no matching overload; expected setRealSize(FloatSize _value) or setRealSize(number _width, number _height)");
}

// MyGUI::Widget::setRealCoord(const MyGUI::FloatCoord & _value) -> void  [MyGUI_Widget.h:130, exported]
static int Widget_setRealCoord_0(lua_State* L, MyGUI::Widget* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TCoord<float> _value = *checkObject<MyGUI::types::TCoord<float> >(L, 2, FloatCoordBinding::getMetatableName());
        self->setRealCoord(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setRealCoord: %s", error.c_str());
}

// MyGUI::Widget::setRealCoord(float _left, float _top, float _width, float _height) -> void  [MyGUI_Widget.h:137, exported]
static int Widget_setRealCoord_1(lua_State* L, MyGUI::Widget* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        float _left = (float)luaL_checknumber(L, 2);
        float _top = (float)luaL_checknumber(L, 3);
        float _width = (float)luaL_checknumber(L, 4);
        float _height = (float)luaL_checknumber(L, 5);
        self->setRealCoord(_left, _top, _width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setRealCoord: %s", error.c_str());
}

// Overloads: setRealCoord(FloatCoord _value) and setRealCoord(number _left, number _top, number _width, number _height).
int WidgetBinding::setRealCoord(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<float> >(L, 2, FloatCoordBinding::getMetatableName()) != nullptr) return Widget_setRealCoord_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Widget_setRealCoord_1(L, self, argc);
    return luaL_error(L, "MyGUI::Widget::setRealCoord: no matching overload; expected setRealCoord(FloatCoord _value) or setRealCoord(number _left, number _top, number _width, number _height)");
}

// MyGUI::Widget::getName() const -> const std::string &  [MyGUI_Widget.h:140, exported]
int WidgetBinding::getName(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const std::string& result = self->getName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getName: %s", error.c_str());
}

// MyGUI::Widget::setVisible(bool _value) -> void  [MyGUI_Widget.h:143, exported]
int WidgetBinding::setVisible(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setVisible(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setVisible: %s", error.c_str());
}

// MyGUI::Widget::getVisible() const -> bool  [MyGUI_Widget.h:145, exported]
int WidgetBinding::getVisible(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getVisible();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getVisible: %s", error.c_str());
}

// MyGUI::Widget::setDepth(int _value) -> void  [MyGUI_Widget.h:151, exported]
int WidgetBinding::setDepth(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _value = (int)luaL_checkinteger(L, 2);
        self->setDepth(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setDepth: %s", error.c_str());
}

// MyGUI::Widget::getDepth() const -> int  [MyGUI_Widget.h:153, exported]
int WidgetBinding::getDepth(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getDepth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getDepth: %s", error.c_str());
}

// MyGUI::Widget::getInheritedVisible() const -> bool  [MyGUI_Widget.h:156, exported]
int WidgetBinding::getInheritedVisible(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getInheritedVisible();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getInheritedVisible: %s", error.c_str());
}

// MyGUI::Widget::setAlign(MyGUI::Align _value) -> void  [MyGUI_Widget.h:159, exported]
int WidgetBinding::setAlign(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Align _value = MyGUI::Align((MyGUI::Align::Enum)luaL_checkinteger(L, 2));
        self->setAlign(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setAlign: %s", error.c_str());
}

// MyGUI::Widget::getAlign() const -> MyGUI::Align  [MyGUI_Widget.h:161, exported]
int WidgetBinding::getAlign(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Align result = self->getAlign();
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getAlign: %s", error.c_str());
}

// MyGUI::Widget::setAlpha(float _value) -> void  [MyGUI_Widget.h:164, exported]
int WidgetBinding::setAlpha(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float _value = (float)luaL_checknumber(L, 2);
        self->setAlpha(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setAlpha: %s", error.c_str());
}

// MyGUI::Widget::getAlpha() const -> float  [MyGUI_Widget.h:166, exported]
int WidgetBinding::getAlpha(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float result = self->getAlpha();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getAlpha: %s", error.c_str());
}

// MyGUI::Widget::setInheritsAlpha(bool _value) -> void  [MyGUI_Widget.h:178, exported]
int WidgetBinding::setInheritsAlpha(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setInheritsAlpha(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setInheritsAlpha: %s", error.c_str());
}

// MyGUI::Widget::getInheritsAlpha() const -> bool  [MyGUI_Widget.h:180, exported]
int WidgetBinding::getInheritsAlpha(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getInheritsAlpha();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getInheritsAlpha: %s", error.c_str());
}

// MyGUI::Widget::setColour(const MyGUI::Colour & _value) -> void  [MyGUI_Widget.h:182, exported]
int WidgetBinding::setColour(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Colour _value = *checkObject<MyGUI::Colour>(L, 2, ColourBinding::getMetatableName());
        self->setColour(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setColour: %s", error.c_str());
}

// MyGUI::Widget::isRootWidget() const -> bool  [MyGUI_Widget.h:186, exported]
int WidgetBinding::isRootWidget(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isRootWidget();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::isRootWidget: %s", error.c_str());
}

// MyGUI::Widget::getParent() const -> MyGUI::Widget *  [MyGUI_Widget.h:189, exported]
int WidgetBinding::getParent(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Widget* result = self->getParent();
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getParent: %s", error.c_str());
}

// MyGUI::Widget::getParentSize() const -> MyGUI::IntSize  [MyGUI_Widget.h:191, exported]
int WidgetBinding::getParentSize(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> result = self->getParentSize();
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getParentSize: %s", error.c_str());
}

// MyGUI::Widget::getChildCount() -> size_t  [MyGUI_Widget.h:197, exported]
int WidgetBinding::getChildCount(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getChildCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getChildCount: %s", error.c_str());
}

// MyGUI::Widget::getChildAt(size_t _index) -> MyGUI::Widget *  [MyGUI_Widget.h:200, exported]
int WidgetBinding::getChildAt(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::Widget* result = self->getChildAt(_index);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getChildAt: %s", error.c_str());
}

// MyGUI::Widget::findWidget(const std::string & _name) -> MyGUI::Widget *  [MyGUI_Widget.h:206, exported]
int WidgetBinding::findWidget(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _name = luaL_checkstring(L, 2);
        MyGUI::Widget* result = self->findWidget(_name);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::findWidget: %s", error.c_str());
}

// MyGUI::Widget::setEnabled(bool _value) -> void  [MyGUI_Widget.h:214, exported]
int WidgetBinding::setEnabled(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setEnabled(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setEnabled: %s", error.c_str());
}

// MyGUI::Widget::setEnabledSilent(bool _value) -> void  [MyGUI_Widget.h:216, exported]
int WidgetBinding::setEnabledSilent(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setEnabledSilent(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setEnabledSilent: %s", error.c_str());
}

// MyGUI::Widget::getEnabled() const -> bool  [MyGUI_Widget.h:218, exported]
int WidgetBinding::getEnabled(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getEnabled: %s", error.c_str());
}

// MyGUI::Widget::getInheritedEnabled() const -> bool  [MyGUI_Widget.h:221, exported]
int WidgetBinding::getInheritedEnabled(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getInheritedEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getInheritedEnabled: %s", error.c_str());
}

// MyGUI::Widget::getClientCoord() -> MyGUI::IntCoord  [MyGUI_Widget.h:224, exported]
int WidgetBinding::getClientCoord(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> result = self->getClientCoord();
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getClientCoord: %s", error.c_str());
}

// MyGUI::Widget::getClientWidget() -> MyGUI::Widget *  [MyGUI_Widget.h:227, exported]
int WidgetBinding::getClientWidget(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Widget* result = self->getClientWidget();
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getClientWidget: %s", error.c_str());
}

// MyGUI::Widget::detachFromWidget(const std::string & _layer = "") -> void  [MyGUI_Widget.h:232, exported]
int WidgetBinding::detachFromWidget(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            const char* _layer = luaL_checkstring(L, 2);
            self->detachFromWidget(_layer);
            return 0;
        }
        self->detachFromWidget();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::detachFromWidget: %s", error.c_str());
}

// MyGUI::Widget::attachToWidget(MyGUI::Widget * _parent, MyGUI::WidgetStyle _style = WidgetStyle::Child, const std::string & _layer = "") -> void  [MyGUI_Widget.h:239, exported]
int WidgetBinding::attachToWidget(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        MyGUI::Widget* _parent = MyGUIBindings::checkWidget<MyGUI::Widget>(L, 2);
        if (argc >= 2)
        {
            MyGUI::WidgetStyle _style = MyGUI::WidgetStyle((MyGUI::WidgetStyle::Enum)luaL_checkinteger(L, 3));
            if (argc >= 3)
            {
                const char* _layer = luaL_checkstring(L, 4);
                self->attachToWidget(_parent, _style, _layer);
                return 0;
            }
            self->attachToWidget(_parent, _style);
            return 0;
        }
        self->attachToWidget(_parent);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::attachToWidget: %s", error.c_str());
}

// MyGUI::Widget::changeWidgetSkin(const std::string & _skinName) -> void  [MyGUI_Widget.h:242, exported]
int WidgetBinding::changeWidgetSkin(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _skinName = luaL_checkstring(L, 2);
        self->changeWidgetSkin(_skinName);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::changeWidgetSkin: %s", error.c_str());
}

// MyGUI::Widget::setWidgetStyle(MyGUI::WidgetStyle _style, const std::string & _layer = "") -> void  [MyGUI_Widget.h:249, exported]
int WidgetBinding::setWidgetStyle(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        MyGUI::WidgetStyle _style = MyGUI::WidgetStyle((MyGUI::WidgetStyle::Enum)luaL_checkinteger(L, 2));
        if (argc >= 2)
        {
            const char* _layer = luaL_checkstring(L, 3);
            self->setWidgetStyle(_style, _layer);
            return 0;
        }
        self->setWidgetStyle(_style);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setWidgetStyle: %s", error.c_str());
}

// MyGUI::Widget::getWidgetStyle() const -> MyGUI::WidgetStyle  [MyGUI_Widget.h:251, exported]
int WidgetBinding::getWidgetStyle(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::WidgetStyle result = self->getWidgetStyle();
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getWidgetStyle: %s", error.c_str());
}

// MyGUI::Widget::setProperty(const std::string & _key, const std::string & _value) -> void  [MyGUI_Widget.h:257, exported]
int WidgetBinding::setProperty(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _key = luaL_checkstring(L, 2);
        const char* _value = luaL_checkstring(L, 3);
        self->setProperty(_key, _value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::setProperty: %s", error.c_str());
}

// MyGUI::ICroppedRectangle::getPosition() const -> MyGUI::IntPoint  [MyGUI_ICroppedRectangle.h:51, inline]
int WidgetBinding::getPosition(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> result = self->getPosition();
        pushValue<MyGUI::types::TPoint<int> >(L, result, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ICroppedRectangle::getPosition: %s", error.c_str());
}

// MyGUI::ICroppedRectangle::getSize() const -> MyGUI::IntSize  [MyGUI_ICroppedRectangle.h:56, inline]
int WidgetBinding::getSize(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> result = self->getSize();
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ICroppedRectangle::getSize: %s", error.c_str());
}

// MyGUI::ICroppedRectangle::getCoord() const -> const MyGUI::IntCoord &  [MyGUI_ICroppedRectangle.h:61, inline]
int WidgetBinding::getCoord(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const MyGUI::types::TCoord<int>& result = self->getCoord();
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ICroppedRectangle::getCoord: %s", error.c_str());
}

// MyGUI::ICroppedRectangle::getAbsolutePosition() const -> const MyGUI::IntPoint &  [MyGUI_ICroppedRectangle.h:67, inline]
int WidgetBinding::getAbsolutePosition(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const MyGUI::types::TPoint<int>& result = self->getAbsolutePosition();
        pushValue<MyGUI::types::TPoint<int> >(L, result, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ICroppedRectangle::getAbsolutePosition: %s", error.c_str());
}

// MyGUI::ICroppedRectangle::getAbsoluteRect() const -> MyGUI::IntRect  [MyGUI_ICroppedRectangle.h:72, inline]
int WidgetBinding::getAbsoluteRect(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TRect<int> result = self->getAbsoluteRect();
        pushValue<MyGUI::types::TRect<int> >(L, result, IntRectBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ICroppedRectangle::getAbsoluteRect: %s", error.c_str());
}

// MyGUI::ICroppedRectangle::getAbsoluteCoord() const -> MyGUI::IntCoord  [MyGUI_ICroppedRectangle.h:77, inline]
int WidgetBinding::getAbsoluteCoord(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> result = self->getAbsoluteCoord();
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ICroppedRectangle::getAbsoluteCoord: %s", error.c_str());
}

// MyGUI::ICroppedRectangle::getAbsoluteLeft() const -> int  [MyGUI_ICroppedRectangle.h:83, inline]
int WidgetBinding::getAbsoluteLeft(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getAbsoluteLeft();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ICroppedRectangle::getAbsoluteLeft: %s", error.c_str());
}

// MyGUI::ICroppedRectangle::getAbsoluteTop() const -> int  [MyGUI_ICroppedRectangle.h:88, inline]
int WidgetBinding::getAbsoluteTop(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getAbsoluteTop();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ICroppedRectangle::getAbsoluteTop: %s", error.c_str());
}

// MyGUI::ICroppedRectangle::getLeft() const -> int  [MyGUI_ICroppedRectangle.h:94, inline]
int WidgetBinding::getLeft(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getLeft();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ICroppedRectangle::getLeft: %s", error.c_str());
}

// MyGUI::ICroppedRectangle::getRight() const -> int  [MyGUI_ICroppedRectangle.h:99, inline]
int WidgetBinding::getRight(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getRight();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ICroppedRectangle::getRight: %s", error.c_str());
}

// MyGUI::ICroppedRectangle::getTop() const -> int  [MyGUI_ICroppedRectangle.h:104, inline]
int WidgetBinding::getTop(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getTop();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ICroppedRectangle::getTop: %s", error.c_str());
}

// MyGUI::ICroppedRectangle::getBottom() const -> int  [MyGUI_ICroppedRectangle.h:109, inline]
int WidgetBinding::getBottom(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getBottom();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ICroppedRectangle::getBottom: %s", error.c_str());
}

// MyGUI::ICroppedRectangle::getWidth() const -> int  [MyGUI_ICroppedRectangle.h:114, inline]
int WidgetBinding::getWidth(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getWidth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ICroppedRectangle::getWidth: %s", error.c_str());
}

// MyGUI::ICroppedRectangle::getHeight() const -> int  [MyGUI_ICroppedRectangle.h:119, inline]
int WidgetBinding::getHeight(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getHeight();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ICroppedRectangle::getHeight: %s", error.c_str());
}

// MyGUI::UserData::setUserString(const std::string & _key, const std::string & _value) -> void  [MyGUI_WidgetUserData.h:24, exported]
int WidgetBinding::setUserString(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _key = luaL_checkstring(L, 2);
        const char* _value = luaL_checkstring(L, 3);
        self->setUserString(_key, _value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::UserData::setUserString: %s", error.c_str());
}

// MyGUI::UserData::getUserString(const std::string & _key) const -> const std::string &  [MyGUI_WidgetUserData.h:27, exported]
int WidgetBinding::getUserString(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _key = luaL_checkstring(L, 2);
        const std::string& result = self->getUserString(_key);
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::UserData::getUserString: %s", error.c_str());
}

// MyGUI::UserData::clearUserString(const std::string & _key) -> bool  [MyGUI_WidgetUserData.h:33, exported]
int WidgetBinding::clearUserString(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _key = luaL_checkstring(L, 2);
        bool result = self->clearUserString(_key);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::UserData::clearUserString: %s", error.c_str());
}

// MyGUI::UserData::isUserString(const std::string & _key) const -> bool  [MyGUI_WidgetUserData.h:36, exported]
int WidgetBinding::isUserString(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _key = luaL_checkstring(L, 2);
        bool result = self->isUserString(_key);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::UserData::isUserString: %s", error.c_str());
}

// MyGUI::UserData::clearUserStrings() -> void  [MyGUI_WidgetUserData.h:39, exported]
int WidgetBinding::clearUserStrings(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->clearUserStrings();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::UserData::clearUserStrings: %s", error.c_str());
}

// MyGUI::WidgetInput::setNeedToolTip(bool _value) -> void  [MyGUI_WidgetInput.h:66, exported]
int WidgetBinding::setNeedToolTip(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setNeedToolTip(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetInput::setNeedToolTip: %s", error.c_str());
}

// MyGUI::WidgetInput::getNeedToolTip() const -> bool  [MyGUI_WidgetInput.h:68, exported]
int WidgetBinding::getNeedToolTip(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getNeedToolTip();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetInput::getNeedToolTip: %s", error.c_str());
}

// MyGUI::WidgetInput::setPointer(const std::string & _value) -> void  [MyGUI_WidgetInput.h:71, exported]
int WidgetBinding::setPointer(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _value = luaL_checkstring(L, 2);
        self->setPointer(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetInput::setPointer: %s", error.c_str());
}

// MyGUI::WidgetInput::getPointer() const -> const std::string &  [MyGUI_WidgetInput.h:73, exported]
int WidgetBinding::getPointer(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const std::string& result = self->getPointer();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetInput::getPointer: %s", error.c_str());
}

// MyGUI::WidgetInput::setNeedKeyFocus(bool _value) -> void  [MyGUI_WidgetInput.h:76, exported]
int WidgetBinding::setNeedKeyFocus(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setNeedKeyFocus(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetInput::setNeedKeyFocus: %s", error.c_str());
}

// MyGUI::WidgetInput::getNeedKeyFocus() const -> bool  [MyGUI_WidgetInput.h:81, exported]
int WidgetBinding::getNeedKeyFocus(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getNeedKeyFocus();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetInput::getNeedKeyFocus: %s", error.c_str());
}

// MyGUI::WidgetInput::setNeedMouseFocus(bool _value) -> void  [MyGUI_WidgetInput.h:84, exported]
int WidgetBinding::setNeedMouseFocus(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setNeedMouseFocus(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetInput::setNeedMouseFocus: %s", error.c_str());
}

// MyGUI::WidgetInput::getNeedMouseFocus() const -> bool  [MyGUI_WidgetInput.h:89, exported]
int WidgetBinding::getNeedMouseFocus(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getNeedMouseFocus();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetInput::getNeedMouseFocus: %s", error.c_str());
}

// MyGUI::WidgetInput::setInheritsPick(bool _value) -> void  [MyGUI_WidgetInput.h:96, exported]
int WidgetBinding::setInheritsPick(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setInheritsPick(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetInput::setInheritsPick: %s", error.c_str());
}

// MyGUI::WidgetInput::getInheritsPick() const -> bool  [MyGUI_WidgetInput.h:98, exported]
int WidgetBinding::getInheritsPick(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getInheritsPick();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetInput::getInheritsPick: %s", error.c_str());
}

// MyGUI::WidgetInput::setMaskPick(const std::string & _filename) -> void  [MyGUI_WidgetInput.h:101, exported]
int WidgetBinding::setMaskPick(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _filename = luaL_checkstring(L, 2);
        self->setMaskPick(_filename);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetInput::setMaskPick: %s", error.c_str());
}

// MyGUI::WidgetInput::isMaskPickInside(const MyGUI::IntPoint & _point, const MyGUI::IntCoord & _coord) const -> bool  [MyGUI_WidgetInput.h:105, exported]
int WidgetBinding::isMaskPickInside(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _point = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
        MyGUI::types::TCoord<int> _coord = *checkObject<MyGUI::types::TCoord<int> >(L, 3, IntCoordBinding::getMetatableName());
        bool result = self->isMaskPickInside(_point, _coord);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetInput::isMaskPickInside: %s", error.c_str());
}

// MyGUI::WidgetInput::getRootMouseFocus() const -> bool  [MyGUI_WidgetInput.h:107, exported]
int WidgetBinding::getRootMouseFocus(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getRootMouseFocus();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetInput::getRootMouseFocus: %s", error.c_str());
}

// MyGUI::WidgetInput::getRootKeyFocus() const -> bool  [MyGUI_WidgetInput.h:108, exported]
int WidgetBinding::getRootKeyFocus(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getRootKeyFocus();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::WidgetInput::getRootKeyFocus: %s", error.c_str());
}

// MyGUI::LayerItem::getLayer() const -> MyGUI::ILayer *  [MyGUI_LayerItem.h:27, exported]
int WidgetBinding::getLayer(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::ILayer* result = self->getLayer();
        pushObject<MyGUI::ILayer>(L, result, ILayerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerItem::getLayer: %s", error.c_str());
}

// MyGUI::LayerItem::detachFromLayer() -> void  [MyGUI_LayerItem.h:31, exported]
int WidgetBinding::detachFromLayer(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->detachFromLayer();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerItem::detachFromLayer: %s", error.c_str());
}

// MyGUI::LayerItem::upLayerItem() -> void  [MyGUI_LayerItem.h:32, exported]
int WidgetBinding::upLayerItem(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->upLayerItem();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerItem::upLayerItem: %s", error.c_str());
}

// MyGUI::LayerItem::removeAllRenderItems() -> void  [MyGUI_LayerItem.h:43, exported]
int WidgetBinding::removeAllRenderItems(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeAllRenderItems();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerItem::removeAllRenderItems: %s", error.c_str());
}

// MyGUI::LayerItem::saveLayerItem() -> void  [MyGUI_LayerItem.h:45, exported]
int WidgetBinding::saveLayerItem(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->saveLayerItem();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerItem::saveLayerItem: %s", error.c_str());
}

// MyGUI::LayerItem::restoreLayerItem() -> void  [MyGUI_LayerItem.h:46, exported]
int WidgetBinding::restoreLayerItem(lua_State* L)
{
    MyGUI::Widget* self = WidgetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->restoreLayerItem();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerItem::restoreLayerItem: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Widget::getClassTypeName() -> const std::string &  [MyGUI_Widget.h:41, inline]
int WidgetBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::Widget::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Widget::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 18: Type * castType(...) - template method
  line 18: const Type * castType(...) - template method
  line 18: bool isType(...) - unsupported arg type (std::type_info)
  line 18: bool isType(...) - template method
  line 24: MyGUI::ILayerItem * getLayerItemByPoint(...) - returns unbound MyGUI type MyGUI::ILayerItem (tier 3)
  line 25: const MyGUI::IntCoord & getLayerItemCoord(...) - protected in MyGUI::Widget, which overrides the public ILayerItem member
  line 26: MyGUI::ISubWidgetText * getSubWidgetText(...) - returns unbound MyGUI type MyGUI::ISubWidgetText (tier 3)
  line 27: MyGUI::ICroppedRectangle * getCroppedParent(...) - returns unbound MyGUI type MyGUI::ICroppedRectangle (tier 3)
  line 27: void resizeLayerItemView(...) - the game calls it when the window resizes
  line 28: MyGUI::ILayerNode * getLayerNode(...) - returns unbound MyGUI type MyGUI::ILayerNode (tier 3)
  line 28: MyGUI::ISubWidgetRect * getSubWidgetMain(...) - returns unbound MyGUI type MyGUI::ISubWidgetRect (tier 3)
  line 29: void attachItemToNode(...) - returns unbound MyGUI type MyGUI::ILayerNode (tier 3)
  line 30: void _setTextureName(...) - internal API (underscore prefix)
  line 30: void attachItemToNode(...) - returns unbound MyGUI type MyGUI::ILayerNode (tier 3)
  line 30: const MyGUI::MapString & getUserStrings(...) - unsupported return type (MyGUI::MapString)
  line 31: const std::string & _getTextureName(...) - internal API (underscore prefix)
  line 34: bool compare(...) - returns unbound MyGUI type MyGUI::delegates::IDelegateUnlink (tier 3)
  line 34: void setRenderItemTexture(...) - returns unbound MyGUI type MyGUI::ITexture (tier 3)
  line 36: void addChildItem(...) - returns unbound MyGUI type MyGUI::LayerItem (tier 3)
  line 37: void removeChildItem(...) - returns unbound MyGUI type MyGUI::LayerItem (tier 3)
  line 39: void addChildNode(...) - returns unbound MyGUI type MyGUI::LayerItem (tier 3)
  line 40: void removeChildNode(...) - returns unbound MyGUI type MyGUI::LayerItem (tier 3)
  line 41: bool isType(...) - unsupported arg type (std::type_info)
  line 41: bool isType(...) - template method
  line 42: void addRenderItem(...) - returns unbound MyGUI type MyGUI::ISubWidget (tier 3)
  line 42: void setUserData(...) - returns unbound MyGUI type MyGUI::Any (tier 3)
  line 46: ValueType * getUserData(...) - template method
  line 52: void _setInternalData(...) - internal API (underscore prefix)
  line 55: ValueType * _getInternalData(...) - internal API (underscore prefix)
  line 67: T * createWidget(...) - template method
  line 74: T * createWidget(...) - template method
  line 81: T * createWidgetReal(...) - template method
  line 88: T * createWidgetReal(...) - template method
  line 103: void setMaskPick(...) - returns unbound MyGUI type MyGUI::MaskPickInfo (tier 3)
  line 106: T * createWidget(...) - template method
  line 127: bool _isMargin(...) - internal API (underscore prefix)
  line 133: int _getViewLeft(...) - internal API (underscore prefix)
  line 137: int _getViewRight(...) - internal API (underscore prefix)
  line 141: int _getViewTop(...) - internal API (underscore prefix)
  line 145: int _getViewBottom(...) - internal API (underscore prefix)
  line 149: int _getViewWidth(...) - internal API (underscore prefix)
  line 153: int _getViewHeight(...) - internal API (underscore prefix)
  line 158: void _setCroppedParent(...) - internal API (underscore prefix)
  line 163: const MyGUI::IntRect & _getMargin(...) - internal API (underscore prefix)
  line 167: int _getMarginLeft(...) - internal API (underscore prefix)
  line 171: int _getMarginRight(...) - internal API (underscore prefix)
  line 175: int _getMarginTop(...) - internal API (underscore prefix)
  line 179: int _getMarginBottom(...) - internal API (underscore prefix)
  line 194: MyGUI::EnumeratorWidgetPtr getEnumerator(...) - manual binding (published contract) in WidgetBinding.manual.cpp
  line 211: void findWidgets(...) - out parameter (MyGUI::VectorWidgetPtr & _result)
  line 230: void _riseMouseLostFocus(...) - internal API (underscore prefix)
  line 231: void _riseMouseSetFocus(...) - internal API (underscore prefix)
  line 232: void _riseMouseDrag(...) - internal API (underscore prefix)
  line 233: void _riseMouseMove(...) - internal API (underscore prefix)
  line 234: void _riseMouseWheel(...) - internal API (underscore prefix)
  line 235: void _riseMouseButtonPressed(...) - internal API (underscore prefix)
  line 236: void _riseMouseButtonReleased(...) - internal API (underscore prefix)
  line 237: void _riseMouseButtonClick(...) - internal API (underscore prefix)
  line 238: void _riseMouseButtonDoubleClick(...) - internal API (underscore prefix)
  line 239: void _riseKeyLostFocus(...) - internal API (underscore prefix)
  line 240: void _riseKeySetFocus(...) - internal API (underscore prefix)
  line 241: void _riseKeyButtonPressed(...) - internal API (underscore prefix)
  line 242: void _riseKeyButtonReleased(...) - internal API (underscore prefix)
  line 243: void _riseMouseChangeRootFocus(...) - internal API (underscore prefix)
  line 244: void _riseKeyChangeRootFocus(...) - internal API (underscore prefix)
  line 246: void _setRootMouseFocus(...) - internal API (underscore prefix)
  line 247: void _setRootKeyFocus(...) - internal API (underscore prefix)
  line 276: size_t _getItemIndex(...) - internal API (underscore prefix)
  line 279: void _forcePick(...) - internal API (underscore prefix)
  line 281: void _initialise(...) - internal API (underscore prefix)
  line 282: void _shutdown(...) - internal API (underscore prefix)
  line 285: void _destroyChildWidget(...) - internal API (underscore prefix)
  line 287: void _setContainer(...) - internal API (underscore prefix)
  line 288: MyGUI::Widget * _getContainer(...) - internal API (underscore prefix)
  line 290: void _setAlign(...) - internal API (underscore prefix)
  line 291: bool _checkPoint(...) - internal API (underscore prefix)
  line 293: MyGUI::Widget * _createSkinWidget(...) - internal API (underscore prefix)
  line 296: void _resetContainer(...) - internal API (underscore prefix)
  line 298: bool _setWidgetState(...) - internal API (underscore prefix)
  line 301: void _updateChilds(...) - internal API (underscore prefix)
*/

/*
Skipped properties needing manual binding:
  line 115: eventMouseLostFocus (MyGUI::EventHandle_WidgetWidget) - event (manual on/off)
  line 122: eventMouseSetFocus (MyGUI::EventHandle_WidgetWidget) - event (manual on/off)
  line 130: eventMouseDrag (MyGUI::EventPairAddParameter<MyGUI::EventHandle_WidgetIntInt, MyGUI::EventHandle_WidgetIntIntButton>) - event (manual on/off)
  line 138: eventMouseMove (MyGUI::EventHandle_WidgetIntInt) - event (manual on/off)
  line 145: eventMouseWheel (MyGUI::EventHandle_WidgetInt) - event (manual on/off)
  line 154: eventMouseButtonPressed (MyGUI::EventHandle_WidgetIntIntButton) - event (manual on/off)
  line 163: eventMouseButtonReleased (MyGUI::EventHandle_WidgetIntIntButton) - event (manual on/off)
  line 169: eventMouseButtonClick (MyGUI::EventHandle_WidgetVoid) - event (manual on/off)
  line 175: eventMouseButtonDoubleClick (MyGUI::EventHandle_WidgetVoid) - event (manual on/off)
  line 182: eventKeyLostFocus (MyGUI::EventHandle_WidgetWidget) - event (manual on/off)
  line 189: eventKeySetFocus (MyGUI::EventHandle_WidgetWidget) - event (manual on/off)
  line 197: eventKeyButtonPressed (MyGUI::EventHandle_WidgetKeyCodeChar) - event (manual on/off)
  line 204: eventKeyButtonReleased (MyGUI::EventHandle_WidgetKeyCode) - event (manual on/off)
  line 212: eventRootMouseChangeFocus (MyGUI::EventHandle_WidgetBool) - event (manual on/off)
  line 220: eventRootKeyChangeFocus (MyGUI::EventHandle_WidgetBool) - event (manual on/off)
  line 227: eventToolTip (MyGUI::EventHandle_WidgetToolTip) - event (manual on/off)
  line 266: eventChangeProperty (MyGUI::EventHandle_WidgetStringString) - event (manual on/off)
  line 272: eventChangeCoord (MyGUI::EventHandle_WidgetVoid) - event (manual on/off)
*/

// Registration

int WidgetBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.Widget", (void*)getInstance(L, 1));
}

void WidgetBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", WidgetBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", WidgetBinding::getTypeName },
        { "createWidgetT", WidgetBinding::createWidgetT },
        { "createWidgetRealT", WidgetBinding::createWidgetRealT },
        { "setPosition", WidgetBinding::setPosition },
        { "setSize", WidgetBinding::setSize },
        { "setCoord", WidgetBinding::setCoord },
        { "setRealPosition", WidgetBinding::setRealPosition },
        { "setRealSize", WidgetBinding::setRealSize },
        { "setRealCoord", WidgetBinding::setRealCoord },
        { "getName", WidgetBinding::getName },
        { "setVisible", WidgetBinding::setVisible },
        { "getVisible", WidgetBinding::getVisible },
        { "setDepth", WidgetBinding::setDepth },
        { "getDepth", WidgetBinding::getDepth },
        { "getInheritedVisible", WidgetBinding::getInheritedVisible },
        { "setAlign", WidgetBinding::setAlign },
        { "getAlign", WidgetBinding::getAlign },
        { "setAlpha", WidgetBinding::setAlpha },
        { "getAlpha", WidgetBinding::getAlpha },
        { "setInheritsAlpha", WidgetBinding::setInheritsAlpha },
        { "getInheritsAlpha", WidgetBinding::getInheritsAlpha },
        { "setColour", WidgetBinding::setColour },
        { "isRootWidget", WidgetBinding::isRootWidget },
        { "getParent", WidgetBinding::getParent },
        { "getParentSize", WidgetBinding::getParentSize },
        { "getChildCount", WidgetBinding::getChildCount },
        { "getChildAt", WidgetBinding::getChildAt },
        { "findWidget", WidgetBinding::findWidget },
        { "setEnabled", WidgetBinding::setEnabled },
        { "setEnabledSilent", WidgetBinding::setEnabledSilent },
        { "getEnabled", WidgetBinding::getEnabled },
        { "getInheritedEnabled", WidgetBinding::getInheritedEnabled },
        { "getClientCoord", WidgetBinding::getClientCoord },
        { "getClientWidget", WidgetBinding::getClientWidget },
        { "detachFromWidget", WidgetBinding::detachFromWidget },
        { "attachToWidget", WidgetBinding::attachToWidget },
        { "changeWidgetSkin", WidgetBinding::changeWidgetSkin },
        { "setWidgetStyle", WidgetBinding::setWidgetStyle },
        { "getWidgetStyle", WidgetBinding::getWidgetStyle },
        { "setProperty", WidgetBinding::setProperty },
        { "getPosition", WidgetBinding::getPosition },
        { "getSize", WidgetBinding::getSize },
        { "getCoord", WidgetBinding::getCoord },
        { "getAbsolutePosition", WidgetBinding::getAbsolutePosition },
        { "getAbsoluteRect", WidgetBinding::getAbsoluteRect },
        { "getAbsoluteCoord", WidgetBinding::getAbsoluteCoord },
        { "getAbsoluteLeft", WidgetBinding::getAbsoluteLeft },
        { "getAbsoluteTop", WidgetBinding::getAbsoluteTop },
        { "getLeft", WidgetBinding::getLeft },
        { "getRight", WidgetBinding::getRight },
        { "getTop", WidgetBinding::getTop },
        { "getBottom", WidgetBinding::getBottom },
        { "getWidth", WidgetBinding::getWidth },
        { "getHeight", WidgetBinding::getHeight },
        { "setUserString", WidgetBinding::setUserString },
        { "getUserString", WidgetBinding::getUserString },
        { "clearUserString", WidgetBinding::clearUserString },
        { "isUserString", WidgetBinding::isUserString },
        { "clearUserStrings", WidgetBinding::clearUserStrings },
        { "setNeedToolTip", WidgetBinding::setNeedToolTip },
        { "getNeedToolTip", WidgetBinding::getNeedToolTip },
        { "setPointer", WidgetBinding::setPointer },
        { "getPointer", WidgetBinding::getPointer },
        { "setNeedKeyFocus", WidgetBinding::setNeedKeyFocus },
        { "getNeedKeyFocus", WidgetBinding::getNeedKeyFocus },
        { "setNeedMouseFocus", WidgetBinding::setNeedMouseFocus },
        { "getNeedMouseFocus", WidgetBinding::getNeedMouseFocus },
        { "setInheritsPick", WidgetBinding::setInheritsPick },
        { "getInheritsPick", WidgetBinding::getInheritsPick },
        { "setMaskPick", WidgetBinding::setMaskPick },
        { "isMaskPickInside", WidgetBinding::isMaskPickInside },
        { "getRootMouseFocus", WidgetBinding::getRootMouseFocus },
        { "getRootKeyFocus", WidgetBinding::getRootKeyFocus },
        { "getLayer", WidgetBinding::getLayer },
        { "detachFromLayer", WidgetBinding::detachFromLayer },
        { "upLayerItem", WidgetBinding::upLayerItem },
        { "removeAllRenderItems", WidgetBinding::removeAllRenderItems },
        { "saveLayerItem", WidgetBinding::saveLayerItem },
        { "restoreLayerItem", WidgetBinding::restoreLayerItem },
        { 0, 0 }
    };

    registerClass(
        L,
        WidgetBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, WidgetBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.Widget");
    registerStaticMethod(L, "getClassTypeName", WidgetBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
