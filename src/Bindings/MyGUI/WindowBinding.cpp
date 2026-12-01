// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class Window
// Source: MyGUI_Window.h class MyGUI::Window
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_Window.h>
#include "Bindings/MyGUI/WindowBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/TextBoxBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::Window* WindowBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::Window>(L, idx);
}

// Methods

// MyGUI::Window::getTypeName() const -> const std::string &  [MyGUI_Window.h:31, inline]
int WindowBinding::getTypeName(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::Window::getTypeName: %s", error.c_str());
}

// MyGUI::Window::setVisible(bool _value) -> void  [MyGUI_Window.h:37, exported]
int WindowBinding::setVisible(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::Window::setVisible: %s", error.c_str());
}

// MyGUI::Window::setVisibleSmooth(bool _value) -> void  [MyGUI_Window.h:40, exported]
int WindowBinding::setVisibleSmooth(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setVisibleSmooth(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::setVisibleSmooth: %s", error.c_str());
}

// MyGUI::Window::destroySmooth() -> void  [MyGUI_Window.h:42, exported]
int WindowBinding::destroySmooth(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->destroySmooth();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::destroySmooth: %s", error.c_str());
}

// MyGUI::Window::setAutoAlpha(bool _value) -> void  [MyGUI_Window.h:45, exported]
int WindowBinding::setAutoAlpha(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setAutoAlpha(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::setAutoAlpha: %s", error.c_str());
}

// MyGUI::Window::getAutoAlpha() const -> bool  [MyGUI_Window.h:47, exported]
int WindowBinding::getAutoAlpha(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getAutoAlpha();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::getAutoAlpha: %s", error.c_str());
}

// MyGUI::Window::setCaption(const MyGUI::UString & _value) -> void  [MyGUI_Window.h:50, exported]
int WindowBinding::setCaption(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::UString _value = luaL_checkstring(L, 2);
        self->setCaption(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::setCaption: %s", error.c_str());
}

// MyGUI::Window::getCaption() -> const MyGUI::UString &  [MyGUI_Window.h:52, exported]
int WindowBinding::getCaption(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const MyGUI::UString& result = self->getCaption();
        lua_pushstring(L, result.asUTF8_c_str());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::getCaption: %s", error.c_str());
}

// MyGUI::Window::getCaptionWidget() -> MyGUI::TextBox *  [MyGUI_Window.h:55, exported]
int WindowBinding::getCaptionWidget(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::TextBox* result = self->getCaptionWidget();
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::getCaptionWidget: %s", error.c_str());
}

// MyGUI::Window::setMinSize(const MyGUI::IntSize & _value) -> void  [MyGUI_Window.h:58, exported]
static int Window_setMinSize_0(lua_State* L, MyGUI::Window* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _value = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        self->setMinSize(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::setMinSize: %s", error.c_str());
}

// MyGUI::Window::setMinSize(int _width, int _height) -> void  [MyGUI_Window.h:60, exported]
static int Window_setMinSize_1(lua_State* L, MyGUI::Window* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _width = (int)luaL_checkinteger(L, 2);
        int _height = (int)luaL_checkinteger(L, 3);
        self->setMinSize(_width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::setMinSize: %s", error.c_str());
}

// Overloads: setMinSize(IntSize _value) and setMinSize(integer _width, integer _height).
int WindowBinding::setMinSize(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return Window_setMinSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Window_setMinSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::Window::setMinSize: no matching overload; expected setMinSize(IntSize _value) or setMinSize(integer _width, integer _height)");
}

// MyGUI::Window::getMinSize() -> MyGUI::IntSize  [MyGUI_Window.h:62, exported]
int WindowBinding::getMinSize(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> result = self->getMinSize();
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::getMinSize: %s", error.c_str());
}

// MyGUI::Window::setMaxSize(const MyGUI::IntSize & _value) -> void  [MyGUI_Window.h:65, exported]
static int Window_setMaxSize_0(lua_State* L, MyGUI::Window* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _value = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        self->setMaxSize(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::setMaxSize: %s", error.c_str());
}

// MyGUI::Window::setMaxSize(int _width, int _height) -> void  [MyGUI_Window.h:67, exported]
static int Window_setMaxSize_1(lua_State* L, MyGUI::Window* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _width = (int)luaL_checkinteger(L, 2);
        int _height = (int)luaL_checkinteger(L, 3);
        self->setMaxSize(_width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::setMaxSize: %s", error.c_str());
}

// Overloads: setMaxSize(IntSize _value) and setMaxSize(integer _width, integer _height).
int WindowBinding::setMaxSize(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return Window_setMaxSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Window_setMaxSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::Window::setMaxSize: no matching overload; expected setMaxSize(IntSize _value) or setMaxSize(integer _width, integer _height)");
}

// MyGUI::Window::getMaxSize() -> MyGUI::IntSize  [MyGUI_Window.h:69, exported]
int WindowBinding::getMaxSize(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> result = self->getMaxSize();
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::getMaxSize: %s", error.c_str());
}

// MyGUI::Window::setPosition(const MyGUI::IntPoint & _value) -> void  [MyGUI_Window.h:72, exported]
static int Window_setPosition_0(lua_State* L, MyGUI::Window* self, int argc)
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
    return luaL_error(L, "MyGUI::Window::setPosition: %s", error.c_str());
}

// MyGUI::Window::setPosition(int _left, int _top) -> void  [MyGUI_Window.h:79, exported]
static int Window_setPosition_1(lua_State* L, MyGUI::Window* self, int argc)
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
    return luaL_error(L, "MyGUI::Window::setPosition: %s", error.c_str());
}

// Overloads: setPosition(IntPoint _value) and setPosition(integer _left, integer _top).
int WindowBinding::setPosition(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr) return Window_setPosition_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Window_setPosition_1(L, self, argc);
    return luaL_error(L, "MyGUI::Window::setPosition: no matching overload; expected setPosition(IntPoint _value) or setPosition(integer _left, integer _top)");
}

// MyGUI::Window::setSize(const MyGUI::IntSize & _value) -> void  [MyGUI_Window.h:74, exported]
static int Window_setSize_0(lua_State* L, MyGUI::Window* self, int argc)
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
    return luaL_error(L, "MyGUI::Window::setSize: %s", error.c_str());
}

// MyGUI::Window::setSize(int _width, int _height) -> void  [MyGUI_Window.h:81, exported]
static int Window_setSize_1(lua_State* L, MyGUI::Window* self, int argc)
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
    return luaL_error(L, "MyGUI::Window::setSize: %s", error.c_str());
}

// Overloads: setSize(IntSize _value) and setSize(integer _width, integer _height).
int WindowBinding::setSize(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return Window_setSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Window_setSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::Window::setSize: no matching overload; expected setSize(IntSize _value) or setSize(integer _width, integer _height)");
}

// MyGUI::Window::setCoord(const MyGUI::IntCoord & _value) -> void  [MyGUI_Window.h:76, exported]
static int Window_setCoord_0(lua_State* L, MyGUI::Window* self, int argc)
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
    return luaL_error(L, "MyGUI::Window::setCoord: %s", error.c_str());
}

// MyGUI::Window::setCoord(int _left, int _top, int _width, int _height) -> void  [MyGUI_Window.h:83, exported]
static int Window_setCoord_1(lua_State* L, MyGUI::Window* self, int argc)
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
    return luaL_error(L, "MyGUI::Window::setCoord: %s", error.c_str());
}

// Overloads: setCoord(IntCoord _value) and setCoord(integer _left, integer _top, integer _width, integer _height).
int WindowBinding::setCoord(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName()) != nullptr) return Window_setCoord_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Window_setCoord_1(L, self, argc);
    return luaL_error(L, "MyGUI::Window::setCoord: no matching overload; expected setCoord(IntCoord _value) or setCoord(integer _left, integer _top, integer _width, integer _height)");
}

// MyGUI::Window::setSnap(bool _value) -> void  [MyGUI_Window.h:86, exported]
int WindowBinding::setSnap(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setSnap(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::setSnap: %s", error.c_str());
}

// MyGUI::Window::getSnap() const -> bool  [MyGUI_Window.h:88, exported]
int WindowBinding::getSnap(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getSnap();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::getSnap: %s", error.c_str());
}

// MyGUI::Window::getActionScale() const -> const MyGUI::IntCoord &  [MyGUI_Window.h:91, exported]
int WindowBinding::getActionScale(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const MyGUI::types::TCoord<int>& result = self->getActionScale();
        pushValue<MyGUI::types::TCoord<int> >(L, result, IntCoordBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::getActionScale: %s", error.c_str());
}

// MyGUI::Window::setMovable(bool _value) -> void  [MyGUI_Window.h:94, exported]
int WindowBinding::setMovable(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setMovable(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::setMovable: %s", error.c_str());
}

// MyGUI::Window::getMovable() const -> bool  [MyGUI_Window.h:96, exported]
int WindowBinding::getMovable(lua_State* L)
{
    MyGUI::Window* self = WindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getMovable();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::getMovable: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Window::getClassTypeName() -> const std::string &  [MyGUI_Window.h:31, inline]
int WindowBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::Window::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Window::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 31: bool isType(...) - unsupported arg type (std::type_info)
  line 31: bool isType(...) - template method
*/

/*
Skipped properties needing manual binding:
  line 104: eventWindowButtonPressed (MyGUI::EventPair<MyGUI::EventHandle_WidgetString, MyGUI::EventHandle_WindowPtrCStringRef>) - event (manual on/off)
  line 110: eventWindowChangeCoord (MyGUI::EventPair<MyGUI::EventHandle_WidgetVoid, MyGUI::EventHandle_WindowPtr>) - event (manual on/off)
*/

// Registration

int WindowBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.Window", (void*)getInstance(L, 1));
}

void WindowBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", WindowBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", WindowBinding::getTypeName },
        { "setVisible", WindowBinding::setVisible },
        { "setVisibleSmooth", WindowBinding::setVisibleSmooth },
        { "destroySmooth", WindowBinding::destroySmooth },
        { "setAutoAlpha", WindowBinding::setAutoAlpha },
        { "getAutoAlpha", WindowBinding::getAutoAlpha },
        { "setCaption", WindowBinding::setCaption },
        { "getCaption", WindowBinding::getCaption },
        { "getCaptionWidget", WindowBinding::getCaptionWidget },
        { "setMinSize", WindowBinding::setMinSize },
        { "getMinSize", WindowBinding::getMinSize },
        { "setMaxSize", WindowBinding::setMaxSize },
        { "getMaxSize", WindowBinding::getMaxSize },
        { "setPosition", WindowBinding::setPosition },
        { "setSize", WindowBinding::setSize },
        { "setCoord", WindowBinding::setCoord },
        { "setSnap", WindowBinding::setSnap },
        { "getSnap", WindowBinding::getSnap },
        { "getActionScale", WindowBinding::getActionScale },
        { "setMovable", WindowBinding::setMovable },
        { "getMovable", WindowBinding::getMovable },
        { 0, 0 }
    };

    registerClass(
        L,
        WindowBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, WindowBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.Window -> MyGUI.TextBox) is wired in Register.cpp
    // setMetatableParent(L, WindowBinding::getMetatableName(), TextBoxBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.Window");
    registerStaticMethod(L, "getClassTypeName", WindowBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
