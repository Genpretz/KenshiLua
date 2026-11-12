// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ProgressBar
// Source: MyGUI_ProgressBar.h class MyGUI::ProgressBar
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_ProgressBar.h>
#include "Bindings/MyGUI/ProgressBarBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::ProgressBar* ProgressBarBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::ProgressBar>(L, idx);
}

// Methods

// MyGUI::ProgressBar::getTypeName() const -> const std::string &  [MyGUI_ProgressBar.h:25, inline]
int ProgressBarBinding::getTypeName(lua_State* L)
{
    MyGUI::ProgressBar* self = ProgressBarBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ProgressBar::getTypeName: %s", error.c_str());
}

// MyGUI::ProgressBar::setProgressRange(size_t _value) -> void  [MyGUI_ProgressBar.h:31, exported]
int ProgressBarBinding::setProgressRange(lua_State* L)
{
    MyGUI::ProgressBar* self = ProgressBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _value = (size_t)luaL_checkinteger(L, 2);
        self->setProgressRange(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ProgressBar::setProgressRange: %s", error.c_str());
}

// MyGUI::ProgressBar::getProgressRange() const -> size_t  [MyGUI_ProgressBar.h:33, exported]
int ProgressBarBinding::getProgressRange(lua_State* L)
{
    MyGUI::ProgressBar* self = ProgressBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getProgressRange();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ProgressBar::getProgressRange: %s", error.c_str());
}

// MyGUI::ProgressBar::setProgressPosition(size_t _value) -> void  [MyGUI_ProgressBar.h:36, exported]
int ProgressBarBinding::setProgressPosition(lua_State* L)
{
    MyGUI::ProgressBar* self = ProgressBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _value = (size_t)luaL_checkinteger(L, 2);
        self->setProgressPosition(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ProgressBar::setProgressPosition: %s", error.c_str());
}

// MyGUI::ProgressBar::getProgressPosition() const -> size_t  [MyGUI_ProgressBar.h:38, exported]
int ProgressBarBinding::getProgressPosition(lua_State* L)
{
    MyGUI::ProgressBar* self = ProgressBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getProgressPosition();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ProgressBar::getProgressPosition: %s", error.c_str());
}

// MyGUI::ProgressBar::setProgressAutoTrack(bool _value) -> void  [MyGUI_ProgressBar.h:41, exported]
int ProgressBarBinding::setProgressAutoTrack(lua_State* L)
{
    MyGUI::ProgressBar* self = ProgressBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setProgressAutoTrack(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ProgressBar::setProgressAutoTrack: %s", error.c_str());
}

// MyGUI::ProgressBar::getProgressAutoTrack() const -> bool  [MyGUI_ProgressBar.h:43, exported]
int ProgressBarBinding::getProgressAutoTrack(lua_State* L)
{
    MyGUI::ProgressBar* self = ProgressBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getProgressAutoTrack();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ProgressBar::getProgressAutoTrack: %s", error.c_str());
}

// MyGUI::ProgressBar::setFlowDirection(MyGUI::FlowDirection _value) -> void  [MyGUI_ProgressBar.h:45, exported]
int ProgressBarBinding::setFlowDirection(lua_State* L)
{
    MyGUI::ProgressBar* self = ProgressBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::FlowDirection _value = MyGUI::FlowDirection((MyGUI::FlowDirection::Enum)luaL_checkinteger(L, 2));
        self->setFlowDirection(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ProgressBar::setFlowDirection: %s", error.c_str());
}

// MyGUI::ProgressBar::getFlowDirection() const -> MyGUI::FlowDirection  [MyGUI_ProgressBar.h:46, exported]
int ProgressBarBinding::getFlowDirection(lua_State* L)
{
    MyGUI::ProgressBar* self = ProgressBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::FlowDirection result = self->getFlowDirection();
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ProgressBar::getFlowDirection: %s", error.c_str());
}

// MyGUI::ProgressBar::setPosition(const MyGUI::IntPoint & _value) -> void  [MyGUI_ProgressBar.h:49, exported]
static int ProgressBar_setPosition_0(lua_State* L, MyGUI::ProgressBar* self, int argc)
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
    return luaL_error(L, "MyGUI::ProgressBar::setPosition: %s", error.c_str());
}

// MyGUI::ProgressBar::setPosition(int _left, int _top) -> void  [MyGUI_ProgressBar.h:56, exported]
static int ProgressBar_setPosition_1(lua_State* L, MyGUI::ProgressBar* self, int argc)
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
    return luaL_error(L, "MyGUI::ProgressBar::setPosition: %s", error.c_str());
}

// Overloads: setPosition(IntPoint _value) and setPosition(integer _left, integer _top).
int ProgressBarBinding::setPosition(lua_State* L)
{
    MyGUI::ProgressBar* self = ProgressBarBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr) return ProgressBar_setPosition_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return ProgressBar_setPosition_1(L, self, argc);
    return luaL_error(L, "MyGUI::ProgressBar::setPosition: no matching overload; expected setPosition(IntPoint _value) or setPosition(integer _left, integer _top)");
}

// MyGUI::ProgressBar::setSize(const MyGUI::IntSize & _value) -> void  [MyGUI_ProgressBar.h:51, exported]
static int ProgressBar_setSize_0(lua_State* L, MyGUI::ProgressBar* self, int argc)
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
    return luaL_error(L, "MyGUI::ProgressBar::setSize: %s", error.c_str());
}

// MyGUI::ProgressBar::setSize(int _width, int _height) -> void  [MyGUI_ProgressBar.h:58, exported]
static int ProgressBar_setSize_1(lua_State* L, MyGUI::ProgressBar* self, int argc)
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
    return luaL_error(L, "MyGUI::ProgressBar::setSize: %s", error.c_str());
}

// Overloads: setSize(IntSize _value) and setSize(integer _width, integer _height).
int ProgressBarBinding::setSize(lua_State* L)
{
    MyGUI::ProgressBar* self = ProgressBarBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return ProgressBar_setSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return ProgressBar_setSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::ProgressBar::setSize: no matching overload; expected setSize(IntSize _value) or setSize(integer _width, integer _height)");
}

// MyGUI::ProgressBar::setCoord(const MyGUI::IntCoord & _value) -> void  [MyGUI_ProgressBar.h:53, exported]
static int ProgressBar_setCoord_0(lua_State* L, MyGUI::ProgressBar* self, int argc)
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
    return luaL_error(L, "MyGUI::ProgressBar::setCoord: %s", error.c_str());
}

// MyGUI::ProgressBar::setCoord(int _left, int _top, int _width, int _height) -> void  [MyGUI_ProgressBar.h:60, exported]
static int ProgressBar_setCoord_1(lua_State* L, MyGUI::ProgressBar* self, int argc)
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
    return luaL_error(L, "MyGUI::ProgressBar::setCoord: %s", error.c_str());
}

// Overloads: setCoord(IntCoord _value) and setCoord(integer _left, integer _top, integer _width, integer _height).
int ProgressBarBinding::setCoord(lua_State* L)
{
    MyGUI::ProgressBar* self = ProgressBarBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName()) != nullptr) return ProgressBar_setCoord_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return ProgressBar_setCoord_1(L, self, argc);
    return luaL_error(L, "MyGUI::ProgressBar::setCoord: no matching overload; expected setCoord(IntCoord _value) or setCoord(integer _left, integer _top, integer _width, integer _height)");
}

// Statics and constructors

// MyGUI::ProgressBar::getClassTypeName() -> const std::string &  [MyGUI_ProgressBar.h:25, inline]
int ProgressBarBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::ProgressBar::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ProgressBar::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 25: bool isType(...) - unsupported arg type (std::type_info)
  line 25: bool isType(...) - template method
*/

// Registration

int ProgressBarBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.ProgressBar", (void*)getInstance(L, 1));
}

void ProgressBarBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ProgressBarBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", ProgressBarBinding::getTypeName },
        { "setProgressRange", ProgressBarBinding::setProgressRange },
        { "getProgressRange", ProgressBarBinding::getProgressRange },
        { "setProgressPosition", ProgressBarBinding::setProgressPosition },
        { "getProgressPosition", ProgressBarBinding::getProgressPosition },
        { "setProgressAutoTrack", ProgressBarBinding::setProgressAutoTrack },
        { "getProgressAutoTrack", ProgressBarBinding::getProgressAutoTrack },
        { "setFlowDirection", ProgressBarBinding::setFlowDirection },
        { "getFlowDirection", ProgressBarBinding::getFlowDirection },
        { "setPosition", ProgressBarBinding::setPosition },
        { "setSize", ProgressBarBinding::setSize },
        { "setCoord", ProgressBarBinding::setCoord },
        { 0, 0 }
    };

    registerClass(
        L,
        ProgressBarBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ProgressBarBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.ProgressBar -> MyGUI.Widget) is wired in Register.cpp
    // setMetatableParent(L, ProgressBarBinding::getMetatableName(), WidgetBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.ProgressBar");
    registerStaticMethod(L, "getClassTypeName", ProgressBarBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
