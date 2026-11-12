// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ScrollView
// Source: MyGUI_ScrollView.h class MyGUI::ScrollView
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_ScrollView.h>
#include "Bindings/MyGUI/ScrollViewBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::ScrollView* ScrollViewBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::ScrollView>(L, idx);
}

// Methods

// MyGUI::ScrollView::getTypeName() const -> const std::string &  [MyGUI_ScrollView.h:25, inline]
int ScrollViewBinding::getTypeName(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ScrollView::getTypeName: %s", error.c_str());
}

// MyGUI::ScrollView::setPosition(const MyGUI::IntPoint & _value) -> void  [MyGUI_ScrollView.h:31, exported]
static int ScrollView_setPosition_0(lua_State* L, MyGUI::ScrollView* self, int argc)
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
    return luaL_error(L, "MyGUI::ScrollView::setPosition: %s", error.c_str());
}

// MyGUI::ScrollView::setPosition(int _left, int _top) -> void  [MyGUI_ScrollView.h:38, exported]
static int ScrollView_setPosition_1(lua_State* L, MyGUI::ScrollView* self, int argc)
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
    return luaL_error(L, "MyGUI::ScrollView::setPosition: %s", error.c_str());
}

// Overloads: setPosition(IntPoint _value) and setPosition(integer _left, integer _top).
int ScrollViewBinding::setPosition(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr) return ScrollView_setPosition_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return ScrollView_setPosition_1(L, self, argc);
    return luaL_error(L, "MyGUI::ScrollView::setPosition: no matching overload; expected setPosition(IntPoint _value) or setPosition(integer _left, integer _top)");
}

// MyGUI::ScrollView::setSize(const MyGUI::IntSize & _value) -> void  [MyGUI_ScrollView.h:33, exported]
static int ScrollView_setSize_0(lua_State* L, MyGUI::ScrollView* self, int argc)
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
    return luaL_error(L, "MyGUI::ScrollView::setSize: %s", error.c_str());
}

// MyGUI::ScrollView::setSize(int _width, int _height) -> void  [MyGUI_ScrollView.h:40, exported]
static int ScrollView_setSize_1(lua_State* L, MyGUI::ScrollView* self, int argc)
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
    return luaL_error(L, "MyGUI::ScrollView::setSize: %s", error.c_str());
}

// Overloads: setSize(IntSize _value) and setSize(integer _width, integer _height).
int ScrollViewBinding::setSize(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return ScrollView_setSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return ScrollView_setSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::ScrollView::setSize: no matching overload; expected setSize(IntSize _value) or setSize(integer _width, integer _height)");
}

// MyGUI::ScrollView::setCoord(const MyGUI::IntCoord & _value) -> void  [MyGUI_ScrollView.h:35, exported]
static int ScrollView_setCoord_0(lua_State* L, MyGUI::ScrollView* self, int argc)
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
    return luaL_error(L, "MyGUI::ScrollView::setCoord: %s", error.c_str());
}

// MyGUI::ScrollView::setCoord(int _left, int _top, int _width, int _height) -> void  [MyGUI_ScrollView.h:42, exported]
static int ScrollView_setCoord_1(lua_State* L, MyGUI::ScrollView* self, int argc)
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
    return luaL_error(L, "MyGUI::ScrollView::setCoord: %s", error.c_str());
}

// Overloads: setCoord(IntCoord _value) and setCoord(integer _left, integer _top, integer _width, integer _height).
int ScrollViewBinding::setCoord(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName()) != nullptr) return ScrollView_setCoord_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return ScrollView_setCoord_1(L, self, argc);
    return luaL_error(L, "MyGUI::ScrollView::setCoord: no matching overload; expected setCoord(IntCoord _value) or setCoord(integer _left, integer _top, integer _width, integer _height)");
}

// MyGUI::ScrollView::setVisibleVScroll(bool _value) -> void  [MyGUI_ScrollView.h:45, exported]
int ScrollViewBinding::setVisibleVScroll(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setVisibleVScroll(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollView::setVisibleVScroll: %s", error.c_str());
}

// MyGUI::ScrollView::isVisibleVScroll() const -> bool  [MyGUI_ScrollView.h:47, exported]
int ScrollViewBinding::isVisibleVScroll(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isVisibleVScroll();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollView::isVisibleVScroll: %s", error.c_str());
}

// MyGUI::ScrollView::setVisibleHScroll(bool _value) -> void  [MyGUI_ScrollView.h:50, exported]
int ScrollViewBinding::setVisibleHScroll(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setVisibleHScroll(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollView::setVisibleHScroll: %s", error.c_str());
}

// MyGUI::ScrollView::isVisibleHScroll() const -> bool  [MyGUI_ScrollView.h:52, exported]
int ScrollViewBinding::isVisibleHScroll(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isVisibleHScroll();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollView::isVisibleHScroll: %s", error.c_str());
}

// MyGUI::ScrollView::setCanvasAlign(MyGUI::Align _value) -> void  [MyGUI_ScrollView.h:55, exported]
int ScrollViewBinding::setCanvasAlign(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Align _value = MyGUI::Align((MyGUI::Align::Enum)luaL_checkinteger(L, 2));
        self->setCanvasAlign(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollView::setCanvasAlign: %s", error.c_str());
}

// MyGUI::ScrollView::getCanvasAlign() const -> MyGUI::Align  [MyGUI_ScrollView.h:57, exported]
int ScrollViewBinding::getCanvasAlign(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Align result = self->getCanvasAlign();
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollView::getCanvasAlign: %s", error.c_str());
}

// MyGUI::ScrollView::setCanvasSize(const MyGUI::IntSize & _value) -> void  [MyGUI_ScrollView.h:60, exported]
static int ScrollView_setCanvasSize_0(lua_State* L, MyGUI::ScrollView* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _value = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        self->setCanvasSize(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollView::setCanvasSize: %s", error.c_str());
}

// MyGUI::ScrollView::setCanvasSize(int _width, int _height) -> void  [MyGUI_ScrollView.h:62, exported]
static int ScrollView_setCanvasSize_1(lua_State* L, MyGUI::ScrollView* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _width = (int)luaL_checkinteger(L, 2);
        int _height = (int)luaL_checkinteger(L, 3);
        self->setCanvasSize(_width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollView::setCanvasSize: %s", error.c_str());
}

// Overloads: setCanvasSize(IntSize _value) and setCanvasSize(integer _width, integer _height).
int ScrollViewBinding::setCanvasSize(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return ScrollView_setCanvasSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return ScrollView_setCanvasSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::ScrollView::setCanvasSize: no matching overload; expected setCanvasSize(IntSize _value) or setCanvasSize(integer _width, integer _height)");
}

// MyGUI::ScrollView::getCanvasSize() -> MyGUI::IntSize  [MyGUI_ScrollView.h:64, exported]
int ScrollViewBinding::getCanvasSize(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> result = self->getCanvasSize();
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollView::getCanvasSize: %s", error.c_str());
}

// MyGUI::ScrollView::getViewCoord() const -> MyGUI::IntCoord  [MyGUI_ScrollView.h:67, exported]
int ScrollViewBinding::getViewCoord(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> result = self->getViewCoord();
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollView::getViewCoord: %s", error.c_str());
}

// MyGUI::ScrollView::setViewOffset(const MyGUI::IntPoint & _value) -> void  [MyGUI_ScrollView.h:70, exported]
int ScrollViewBinding::setViewOffset(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> _value = *checkObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName());
        self->setViewOffset(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollView::setViewOffset: %s", error.c_str());
}

// MyGUI::ScrollView::getViewOffset() const -> MyGUI::IntPoint  [MyGUI_ScrollView.h:72, exported]
int ScrollViewBinding::getViewOffset(lua_State* L)
{
    MyGUI::ScrollView* self = ScrollViewBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> result = self->getViewOffset();
        pushValue<MyGUI::types::TPoint<int> >(L, result, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollView::getViewOffset: %s", error.c_str());
}

// Statics and constructors

// MyGUI::ScrollView::getClassTypeName() -> const std::string &  [MyGUI_ScrollView.h:25, inline]
int ScrollViewBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::ScrollView::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollView::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 25: bool isType(...) - unsupported arg type (std::type_info)
  line 25: bool isType(...) - template method
*/

// Registration

int ScrollViewBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.ScrollView", (void*)getInstance(L, 1));
}

void ScrollViewBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ScrollViewBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", ScrollViewBinding::getTypeName },
        { "setPosition", ScrollViewBinding::setPosition },
        { "setSize", ScrollViewBinding::setSize },
        { "setCoord", ScrollViewBinding::setCoord },
        { "setVisibleVScroll", ScrollViewBinding::setVisibleVScroll },
        { "isVisibleVScroll", ScrollViewBinding::isVisibleVScroll },
        { "setVisibleHScroll", ScrollViewBinding::setVisibleHScroll },
        { "isVisibleHScroll", ScrollViewBinding::isVisibleHScroll },
        { "setCanvasAlign", ScrollViewBinding::setCanvasAlign },
        { "getCanvasAlign", ScrollViewBinding::getCanvasAlign },
        { "setCanvasSize", ScrollViewBinding::setCanvasSize },
        { "getCanvasSize", ScrollViewBinding::getCanvasSize },
        { "getViewCoord", ScrollViewBinding::getViewCoord },
        { "setViewOffset", ScrollViewBinding::setViewOffset },
        { "getViewOffset", ScrollViewBinding::getViewOffset },
        { 0, 0 }
    };

    registerClass(
        L,
        ScrollViewBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ScrollViewBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.ScrollView -> MyGUI.Widget) is wired in Register.cpp
    // setMetatableParent(L, ScrollViewBinding::getMetatableName(), WidgetBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.ScrollView");
    registerStaticMethod(L, "getClassTypeName", ScrollViewBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
