// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ScrollBar
// Source: MyGUI_ScrollBar.h class MyGUI::ScrollBar
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_ScrollBar.h>
#include "Bindings/MyGUI/ScrollBarBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::ScrollBar* ScrollBarBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::ScrollBar>(L, idx);
}

// Methods

// MyGUI::ScrollBar::getTypeName() const -> const std::string &  [MyGUI_ScrollBar.h:27, inline]
int ScrollBarBinding::getTypeName(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ScrollBar::getTypeName: %s", error.c_str());
}

// MyGUI::ScrollBar::setVerticalAlignment(bool _value) -> void  [MyGUI_ScrollBar.h:33, exported]
int ScrollBarBinding::setVerticalAlignment(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setVerticalAlignment(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::setVerticalAlignment: %s", error.c_str());
}

// MyGUI::ScrollBar::getVerticalAlignment() const -> bool  [MyGUI_ScrollBar.h:35, exported]
int ScrollBarBinding::getVerticalAlignment(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getVerticalAlignment();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::getVerticalAlignment: %s", error.c_str());
}

// MyGUI::ScrollBar::setScrollRange(size_t _value) -> void  [MyGUI_ScrollBar.h:38, exported]
int ScrollBarBinding::setScrollRange(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _value = (size_t)luaL_checkinteger(L, 2);
        self->setScrollRange(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::setScrollRange: %s", error.c_str());
}

// MyGUI::ScrollBar::getScrollRange() const -> size_t  [MyGUI_ScrollBar.h:40, exported]
int ScrollBarBinding::getScrollRange(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getScrollRange();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::getScrollRange: %s", error.c_str());
}

// MyGUI::ScrollBar::setScrollPosition(size_t _value) -> void  [MyGUI_ScrollBar.h:43, exported]
int ScrollBarBinding::setScrollPosition(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _value = (size_t)luaL_checkinteger(L, 2);
        self->setScrollPosition(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::setScrollPosition: %s", error.c_str());
}

// MyGUI::ScrollBar::getScrollPosition() const -> size_t  [MyGUI_ScrollBar.h:45, exported]
int ScrollBarBinding::getScrollPosition(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getScrollPosition();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::getScrollPosition: %s", error.c_str());
}

// MyGUI::ScrollBar::setScrollPage(size_t _value) -> void  [MyGUI_ScrollBar.h:50, exported]
int ScrollBarBinding::setScrollPage(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _value = (size_t)luaL_checkinteger(L, 2);
        self->setScrollPage(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::setScrollPage: %s", error.c_str());
}

// MyGUI::ScrollBar::getScrollPage() const -> size_t  [MyGUI_ScrollBar.h:52, exported]
int ScrollBarBinding::getScrollPage(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getScrollPage();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::getScrollPage: %s", error.c_str());
}

// MyGUI::ScrollBar::setScrollViewPage(size_t _value) -> void  [MyGUI_ScrollBar.h:57, exported]
int ScrollBarBinding::setScrollViewPage(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _value = (size_t)luaL_checkinteger(L, 2);
        self->setScrollViewPage(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::setScrollViewPage: %s", error.c_str());
}

// MyGUI::ScrollBar::getScrollViewPage() const -> size_t  [MyGUI_ScrollBar.h:59, exported]
int ScrollBarBinding::getScrollViewPage(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getScrollViewPage();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::getScrollViewPage: %s", error.c_str());
}

// MyGUI::ScrollBar::setScrollWheelPage(size_t _value) -> void  [MyGUI_ScrollBar.h:64, exported]
int ScrollBarBinding::setScrollWheelPage(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _value = (size_t)luaL_checkinteger(L, 2);
        self->setScrollWheelPage(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::setScrollWheelPage: %s", error.c_str());
}

// MyGUI::ScrollBar::getScrollWheelPage() const -> size_t  [MyGUI_ScrollBar.h:66, exported]
int ScrollBarBinding::getScrollWheelPage(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getScrollWheelPage();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::getScrollWheelPage: %s", error.c_str());
}

// MyGUI::ScrollBar::getLineSize() const -> int  [MyGUI_ScrollBar.h:69, exported]
int ScrollBarBinding::getLineSize(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getLineSize();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::getLineSize: %s", error.c_str());
}

// MyGUI::ScrollBar::setTrackSize(int _value) -> void  [MyGUI_ScrollBar.h:74, exported]
int ScrollBarBinding::setTrackSize(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _value = (int)luaL_checkinteger(L, 2);
        self->setTrackSize(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::setTrackSize: %s", error.c_str());
}

// MyGUI::ScrollBar::getTrackSize() const -> int  [MyGUI_ScrollBar.h:76, exported]
int ScrollBarBinding::getTrackSize(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getTrackSize();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::getTrackSize: %s", error.c_str());
}

// MyGUI::ScrollBar::setMinTrackSize(int _value) -> void  [MyGUI_ScrollBar.h:79, exported]
int ScrollBarBinding::setMinTrackSize(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _value = (int)luaL_checkinteger(L, 2);
        self->setMinTrackSize(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::setMinTrackSize: %s", error.c_str());
}

// MyGUI::ScrollBar::getMinTrackSize() const -> int  [MyGUI_ScrollBar.h:81, exported]
int ScrollBarBinding::getMinTrackSize(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getMinTrackSize();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::getMinTrackSize: %s", error.c_str());
}

// MyGUI::ScrollBar::setMoveToClick(bool _value) -> void  [MyGUI_ScrollBar.h:87, exported]
int ScrollBarBinding::setMoveToClick(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setMoveToClick(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::setMoveToClick: %s", error.c_str());
}

// MyGUI::ScrollBar::getMoveToClick() const -> bool  [MyGUI_ScrollBar.h:89, exported]
int ScrollBarBinding::getMoveToClick(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getMoveToClick();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::getMoveToClick: %s", error.c_str());
}

// MyGUI::ScrollBar::setRepeatEnabled(bool enabled) -> void  [MyGUI_ScrollBar.h:94, exported]
int ScrollBarBinding::setRepeatEnabled(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        self->setRepeatEnabled(enabled);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::setRepeatEnabled: %s", error.c_str());
}

// MyGUI::ScrollBar::getRepeatEnabled() const -> bool  [MyGUI_ScrollBar.h:98, exported]
int ScrollBarBinding::getRepeatEnabled(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getRepeatEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::getRepeatEnabled: %s", error.c_str());
}

// MyGUI::ScrollBar::setRepeatTriggerTime(float time) -> void  [MyGUI_ScrollBar.h:101, exported]
int ScrollBarBinding::setRepeatTriggerTime(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float time = (float)luaL_checknumber(L, 2);
        self->setRepeatTriggerTime(time);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::setRepeatTriggerTime: %s", error.c_str());
}

// MyGUI::ScrollBar::getRepeatTriggerTime(float time) const -> float  [MyGUI_ScrollBar.h:103, exported]
int ScrollBarBinding::getRepeatTriggerTime(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float time = (float)luaL_checknumber(L, 2);
        float result = self->getRepeatTriggerTime(time);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::getRepeatTriggerTime: %s", error.c_str());
}

// MyGUI::ScrollBar::setRepeatStepTime(float time) -> void  [MyGUI_ScrollBar.h:106, exported]
int ScrollBarBinding::setRepeatStepTime(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float time = (float)luaL_checknumber(L, 2);
        self->setRepeatStepTime(time);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::setRepeatStepTime: %s", error.c_str());
}

// MyGUI::ScrollBar::getRepeatStepTime(float time) const -> float  [MyGUI_ScrollBar.h:108, exported]
int ScrollBarBinding::getRepeatStepTime(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float time = (float)luaL_checknumber(L, 2);
        float result = self->getRepeatStepTime(time);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::getRepeatStepTime: %s", error.c_str());
}

// MyGUI::ScrollBar::setPosition(const MyGUI::IntPoint & _value) -> void  [MyGUI_ScrollBar.h:111, exported]
static int ScrollBar_setPosition_0(lua_State* L, MyGUI::ScrollBar* self, int argc)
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
    return luaL_error(L, "MyGUI::ScrollBar::setPosition: %s", error.c_str());
}

// MyGUI::ScrollBar::setPosition(int _left, int _top) -> void  [MyGUI_ScrollBar.h:118, exported]
static int ScrollBar_setPosition_1(lua_State* L, MyGUI::ScrollBar* self, int argc)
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
    return luaL_error(L, "MyGUI::ScrollBar::setPosition: %s", error.c_str());
}

// Overloads: setPosition(IntPoint _value) and setPosition(integer _left, integer _top).
int ScrollBarBinding::setPosition(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TPoint<int> >(L, 2, IntPointBinding::getMetatableName()) != nullptr) return ScrollBar_setPosition_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return ScrollBar_setPosition_1(L, self, argc);
    return luaL_error(L, "MyGUI::ScrollBar::setPosition: no matching overload; expected setPosition(IntPoint _value) or setPosition(integer _left, integer _top)");
}

// MyGUI::ScrollBar::setSize(const MyGUI::IntSize & _value) -> void  [MyGUI_ScrollBar.h:113, exported]
static int ScrollBar_setSize_0(lua_State* L, MyGUI::ScrollBar* self, int argc)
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
    return luaL_error(L, "MyGUI::ScrollBar::setSize: %s", error.c_str());
}

// MyGUI::ScrollBar::setSize(int _width, int _height) -> void  [MyGUI_ScrollBar.h:120, exported]
static int ScrollBar_setSize_1(lua_State* L, MyGUI::ScrollBar* self, int argc)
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
    return luaL_error(L, "MyGUI::ScrollBar::setSize: %s", error.c_str());
}

// Overloads: setSize(IntSize _value) and setSize(integer _width, integer _height).
int ScrollBarBinding::setSize(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return ScrollBar_setSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return ScrollBar_setSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::ScrollBar::setSize: no matching overload; expected setSize(IntSize _value) or setSize(integer _width, integer _height)");
}

// MyGUI::ScrollBar::setCoord(const MyGUI::IntCoord & _value) -> void  [MyGUI_ScrollBar.h:115, exported]
static int ScrollBar_setCoord_0(lua_State* L, MyGUI::ScrollBar* self, int argc)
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
    return luaL_error(L, "MyGUI::ScrollBar::setCoord: %s", error.c_str());
}

// MyGUI::ScrollBar::setCoord(int _left, int _top, int _width, int _height) -> void  [MyGUI_ScrollBar.h:122, exported]
static int ScrollBar_setCoord_1(lua_State* L, MyGUI::ScrollBar* self, int argc)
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
    return luaL_error(L, "MyGUI::ScrollBar::setCoord: %s", error.c_str());
}

// Overloads: setCoord(IntCoord _value) and setCoord(integer _left, integer _top, integer _width, integer _height).
int ScrollBarBinding::setCoord(lua_State* L)
{
    MyGUI::ScrollBar* self = ScrollBarBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName()) != nullptr) return ScrollBar_setCoord_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return ScrollBar_setCoord_1(L, self, argc);
    return luaL_error(L, "MyGUI::ScrollBar::setCoord: no matching overload; expected setCoord(IntCoord _value) or setCoord(integer _left, integer _top, integer _width, integer _height)");
}

// Statics and constructors

// MyGUI::ScrollBar::getClassTypeName() -> const std::string &  [MyGUI_ScrollBar.h:27, inline]
int ScrollBarBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::ScrollBar::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ScrollBar::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 27: bool isType(...) - unsupported arg type (std::type_info)
  line 27: bool isType(...) - template method
*/

/*
Skipped properties needing manual binding:
  line 130: eventScrollChangePosition (MyGUI::EventHandle_ScrollBarPtrSizeT) - event (manual on/off)
*/

// Registration

int ScrollBarBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.ScrollBar", (void*)getInstance(L, 1));
}

void ScrollBarBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ScrollBarBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", ScrollBarBinding::getTypeName },
        { "setVerticalAlignment", ScrollBarBinding::setVerticalAlignment },
        { "getVerticalAlignment", ScrollBarBinding::getVerticalAlignment },
        { "setScrollRange", ScrollBarBinding::setScrollRange },
        { "getScrollRange", ScrollBarBinding::getScrollRange },
        { "setScrollPosition", ScrollBarBinding::setScrollPosition },
        { "getScrollPosition", ScrollBarBinding::getScrollPosition },
        { "setScrollPage", ScrollBarBinding::setScrollPage },
        { "getScrollPage", ScrollBarBinding::getScrollPage },
        { "setScrollViewPage", ScrollBarBinding::setScrollViewPage },
        { "getScrollViewPage", ScrollBarBinding::getScrollViewPage },
        { "setScrollWheelPage", ScrollBarBinding::setScrollWheelPage },
        { "getScrollWheelPage", ScrollBarBinding::getScrollWheelPage },
        { "getLineSize", ScrollBarBinding::getLineSize },
        { "setTrackSize", ScrollBarBinding::setTrackSize },
        { "getTrackSize", ScrollBarBinding::getTrackSize },
        { "setMinTrackSize", ScrollBarBinding::setMinTrackSize },
        { "getMinTrackSize", ScrollBarBinding::getMinTrackSize },
        { "setMoveToClick", ScrollBarBinding::setMoveToClick },
        { "getMoveToClick", ScrollBarBinding::getMoveToClick },
        { "setRepeatEnabled", ScrollBarBinding::setRepeatEnabled },
        { "getRepeatEnabled", ScrollBarBinding::getRepeatEnabled },
        { "setRepeatTriggerTime", ScrollBarBinding::setRepeatTriggerTime },
        { "getRepeatTriggerTime", ScrollBarBinding::getRepeatTriggerTime },
        { "setRepeatStepTime", ScrollBarBinding::setRepeatStepTime },
        { "getRepeatStepTime", ScrollBarBinding::getRepeatStepTime },
        { "setPosition", ScrollBarBinding::setPosition },
        { "setSize", ScrollBarBinding::setSize },
        { "setCoord", ScrollBarBinding::setCoord },
        { 0, 0 }
    };

    registerClass(
        L,
        ScrollBarBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ScrollBarBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.ScrollBar -> MyGUI.Widget) is wired in Register.cpp
    // setMetatableParent(L, ScrollBarBinding::getMetatableName(), WidgetBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.ScrollBar");
    registerStaticMethod(L, "getClassTypeName", ScrollBarBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
