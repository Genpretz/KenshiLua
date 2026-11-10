// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class InputManager
// Source: MyGUI_InputManager.h class MyGUI::InputManager
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_InputManager.h>
#include "Bindings/MyGUI/InputManagerBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::InputManager* InputManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::InputManager>(L, idx, InputManagerBinding::getMetatableName());
}

// Methods

// MyGUI::InputManager::injectMouseMove(int _absx, int _absy, int _absz) -> bool  [MyGUI_InputManager.h:41, exported]
int InputManagerBinding::injectMouseMove(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _absx = (int)luaL_checkinteger(L, 2);
        int _absy = (int)luaL_checkinteger(L, 3);
        int _absz = (int)luaL_checkinteger(L, 4);
        bool result = self->injectMouseMove(_absx, _absy, _absz);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::injectMouseMove: %s", error.c_str());
}

// MyGUI::InputManager::injectMousePress(int _absx, int _absy, MyGUI::MouseButton _id) -> bool  [MyGUI_InputManager.h:45, exported]
int InputManagerBinding::injectMousePress(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _absx = (int)luaL_checkinteger(L, 2);
        int _absy = (int)luaL_checkinteger(L, 3);
        MyGUI::MouseButton _id = MyGUI::MouseButton((MyGUI::MouseButton::Enum)luaL_checkinteger(L, 4));
        bool result = self->injectMousePress(_absx, _absy, _id);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::injectMousePress: %s", error.c_str());
}

// MyGUI::InputManager::injectMouseRelease(int _absx, int _absy, MyGUI::MouseButton _id) -> bool  [MyGUI_InputManager.h:49, exported]
int InputManagerBinding::injectMouseRelease(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _absx = (int)luaL_checkinteger(L, 2);
        int _absy = (int)luaL_checkinteger(L, 3);
        MyGUI::MouseButton _id = MyGUI::MouseButton((MyGUI::MouseButton::Enum)luaL_checkinteger(L, 4));
        bool result = self->injectMouseRelease(_absx, _absy, _id);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::injectMouseRelease: %s", error.c_str());
}

// MyGUI::InputManager::injectKeyPress(MyGUI::KeyCode _key, MyGUI::Char _text = 0) -> bool  [MyGUI_InputManager.h:54, exported]
int InputManagerBinding::injectKeyPress(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        MyGUI::KeyCode _key = MyGUI::KeyCode((MyGUI::KeyCode::Enum)luaL_checkinteger(L, 2));
        if (argc >= 2)
        {
            MyGUI::Char _text = (MyGUI::Char)luaL_checkinteger(L, 3);
            bool result = self->injectKeyPress(_key, _text);
            lua_pushboolean(L, result ? 1 : 0);
            return 1;
        }
        bool result = self->injectKeyPress(_key);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::injectKeyPress: %s", error.c_str());
}

// MyGUI::InputManager::injectKeyRelease(MyGUI::KeyCode _key) -> bool  [MyGUI_InputManager.h:58, exported]
int InputManagerBinding::injectKeyRelease(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::KeyCode _key = MyGUI::KeyCode((MyGUI::KeyCode::Enum)luaL_checkinteger(L, 2));
        bool result = self->injectKeyRelease(_key);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::injectKeyRelease: %s", error.c_str());
}

// MyGUI::InputManager::isFocusMouse() const -> bool  [MyGUI_InputManager.h:61, exported]
int InputManagerBinding::isFocusMouse(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isFocusMouse();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::isFocusMouse: %s", error.c_str());
}

// MyGUI::InputManager::isFocusKey() const -> bool  [MyGUI_InputManager.h:63, exported]
int InputManagerBinding::isFocusKey(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isFocusKey();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::isFocusKey: %s", error.c_str());
}

// MyGUI::InputManager::isCaptureMouse() const -> bool  [MyGUI_InputManager.h:65, exported]
int InputManagerBinding::isCaptureMouse(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isCaptureMouse();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::isCaptureMouse: %s", error.c_str());
}

// MyGUI::InputManager::setKeyFocusWidget(MyGUI::Widget * _widget) -> void  [MyGUI_InputManager.h:68, exported]
int InputManagerBinding::setKeyFocusWidget(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Widget* _widget = MyGUIBindings::checkWidget<MyGUI::Widget>(L, 2);
        self->setKeyFocusWidget(_widget);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::setKeyFocusWidget: %s", error.c_str());
}

// MyGUI::InputManager::resetKeyFocusWidget() -> void  [MyGUI_InputManager.h:72, exported]
static int InputManager_resetKeyFocusWidget_0(lua_State* L, MyGUI::InputManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        self->resetKeyFocusWidget();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::resetKeyFocusWidget: %s", error.c_str());
}

// MyGUI::InputManager::resetKeyFocusWidget(MyGUI::Widget * _widget) -> void  [MyGUI_InputManager.h:70, exported]
static int InputManager_resetKeyFocusWidget_1(lua_State* L, MyGUI::InputManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::Widget* _widget = MyGUIBindings::checkWidget<MyGUI::Widget>(L, 2);
        self->resetKeyFocusWidget(_widget);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::resetKeyFocusWidget: %s", error.c_str());
}

// Overloads: resetKeyFocusWidget() and resetKeyFocusWidget(MyGUI.Widget _widget).
int InputManagerBinding::resetKeyFocusWidget(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return InputManager_resetKeyFocusWidget_0(L, self, argc);
    if (argc == 1 && testObject<MyGUI::Widget>(L, 2, WidgetBinding::getMetatableName()) != nullptr) return InputManager_resetKeyFocusWidget_1(L, self, argc);
    return luaL_error(L, "MyGUI::InputManager::resetKeyFocusWidget: no matching overload; expected resetKeyFocusWidget() or resetKeyFocusWidget(MyGUI.Widget _widget)");
}

// MyGUI::InputManager::getMouseFocusWidget() const -> MyGUI::Widget *  [MyGUI_InputManager.h:75, exported]
int InputManagerBinding::getMouseFocusWidget(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Widget* result = self->getMouseFocusWidget();
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::getMouseFocusWidget: %s", error.c_str());
}

// MyGUI::InputManager::getKeyFocusWidget() const -> MyGUI::Widget *  [MyGUI_InputManager.h:77, exported]
int InputManagerBinding::getKeyFocusWidget(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Widget* result = self->getKeyFocusWidget();
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::getKeyFocusWidget: %s", error.c_str());
}

// MyGUI::InputManager::getLastPressedPosition(MyGUI::MouseButton _id) const -> const MyGUI::IntPoint &  [MyGUI_InputManager.h:82, exported]
int InputManagerBinding::getLastPressedPosition(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::MouseButton _id = MyGUI::MouseButton((MyGUI::MouseButton::Enum)luaL_checkinteger(L, 2));
        const MyGUI::types::TPoint<int>& result = self->getLastPressedPosition(_id);
        pushValue<MyGUI::types::TPoint<int> >(L, result, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::getLastPressedPosition: %s", error.c_str());
}

// MyGUI::InputManager::getMousePosition() const -> const MyGUI::IntPoint &  [MyGUI_InputManager.h:85, exported]
int InputManagerBinding::getMousePosition(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const MyGUI::types::TPoint<int>& result = self->getMousePosition();
        pushValue<MyGUI::types::TPoint<int> >(L, result, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::getMousePosition: %s", error.c_str());
}

// MyGUI::InputManager::getMousePositionByLayer() -> MyGUI::IntPoint  [MyGUI_InputManager.h:90, exported]
int InputManagerBinding::getMousePositionByLayer(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TPoint<int> result = self->getMousePositionByLayer();
        pushValue<MyGUI::types::TPoint<int> >(L, result, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::getMousePositionByLayer: %s", error.c_str());
}

// MyGUI::InputManager::addWidgetModal(MyGUI::Widget * _widget) -> void  [MyGUI_InputManager.h:94, exported]
int InputManagerBinding::addWidgetModal(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Widget* _widget = MyGUIBindings::checkWidget<MyGUI::Widget>(L, 2);
        self->addWidgetModal(_widget);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::addWidgetModal: %s", error.c_str());
}

// MyGUI::InputManager::removeWidgetModal(MyGUI::Widget * _widget) -> void  [MyGUI_InputManager.h:96, exported]
int InputManagerBinding::removeWidgetModal(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Widget* _widget = MyGUIBindings::checkWidget<MyGUI::Widget>(L, 2);
        self->removeWidgetModal(_widget);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::removeWidgetModal: %s", error.c_str());
}

// MyGUI::InputManager::isModalAny() const -> bool  [MyGUI_InputManager.h:99, exported]
int InputManagerBinding::isModalAny(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isModalAny();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::isModalAny: %s", error.c_str());
}

// MyGUI::InputManager::isControlPressed() const -> bool  [MyGUI_InputManager.h:102, exported]
int InputManagerBinding::isControlPressed(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isControlPressed();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::isControlPressed: %s", error.c_str());
}

// MyGUI::InputManager::isShiftPressed() const -> bool  [MyGUI_InputManager.h:104, exported]
int InputManagerBinding::isShiftPressed(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isShiftPressed();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::isShiftPressed: %s", error.c_str());
}

// MyGUI::InputManager::resetMouseCaptureWidget() -> void  [MyGUI_InputManager.h:110, exported]
int InputManagerBinding::resetMouseCaptureWidget(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->resetMouseCaptureWidget();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::resetMouseCaptureWidget: %s", error.c_str());
}

// MyGUI::InputManager::unlinkWidget(MyGUI::Widget * _widget) -> void  [MyGUI_InputManager.h:113, exported]
int InputManagerBinding::unlinkWidget(lua_State* L)
{
    MyGUI::InputManager* self = InputManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Widget* _widget = MyGUIBindings::checkWidget<MyGUI::Widget>(L, 2);
        self->unlinkWidget(_widget);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::InputManager::unlinkWidget: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Singleton::getInstance() -> MyGUI::InputManager &  [MyGUI_Singleton.h:39, inline]
int InputManagerBinding::static_getInstance(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::InputManager& result = MyGUI::InputManager::getInstance();
        pushObject<MyGUI::InputManager>(L, &result, InputManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstance: %s", error.c_str());
}

// MyGUI::Singleton::getInstancePtr() -> MyGUI::InputManager *  [MyGUI_Singleton.h:45, inline]
int InputManagerBinding::getInstancePtr(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::InputManager* result = MyGUI::InputManager::getInstancePtr();
        pushObject<MyGUI::InputManager>(L, result, InputManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstancePtr: %s", error.c_str());
}

// MyGUI::Singleton::getClassTypeName() -> const char *  [MyGUI_Singleton.h:50, inline]
int InputManagerBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const char* result = MyGUI::InputManager::getClassTypeName();
        lua_pushstring(L, result ? result : "");
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 20: void _unlinkWidget(...) - internal API (underscore prefix)
  line 35: void initialise(...) - owned by the game's startup and shutdown
  line 36: void shutdown(...) - owned by the game's startup and shutdown
  line 128: void _resetMouseFocusWidget(...) - internal API (underscore prefix)
*/

/*
Skipped properties needing manual binding:
  line 119: eventChangeMouseFocus (delegates::CMultiDelegate1<MyGUI::Widget *>) - event (manual on/off)
  line 125: eventChangeKeyFocus (delegates::CMultiDelegate1<MyGUI::Widget *>) - event (manual on/off)
*/

// Registration

int InputManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.InputManager", (void*)getInstance(L, 1));
}

void InputManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", InputManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "injectMouseMove", InputManagerBinding::injectMouseMove },
        { "injectMousePress", InputManagerBinding::injectMousePress },
        { "injectMouseRelease", InputManagerBinding::injectMouseRelease },
        { "injectKeyPress", InputManagerBinding::injectKeyPress },
        { "injectKeyRelease", InputManagerBinding::injectKeyRelease },
        { "isFocusMouse", InputManagerBinding::isFocusMouse },
        { "isFocusKey", InputManagerBinding::isFocusKey },
        { "isCaptureMouse", InputManagerBinding::isCaptureMouse },
        { "setKeyFocusWidget", InputManagerBinding::setKeyFocusWidget },
        { "resetKeyFocusWidget", InputManagerBinding::resetKeyFocusWidget },
        { "getMouseFocusWidget", InputManagerBinding::getMouseFocusWidget },
        { "getKeyFocusWidget", InputManagerBinding::getKeyFocusWidget },
        { "getLastPressedPosition", InputManagerBinding::getLastPressedPosition },
        { "getMousePosition", InputManagerBinding::getMousePosition },
        { "getMousePositionByLayer", InputManagerBinding::getMousePositionByLayer },
        { "addWidgetModal", InputManagerBinding::addWidgetModal },
        { "removeWidgetModal", InputManagerBinding::removeWidgetModal },
        { "isModalAny", InputManagerBinding::isModalAny },
        { "isControlPressed", InputManagerBinding::isControlPressed },
        { "isShiftPressed", InputManagerBinding::isShiftPressed },
        { "resetMouseCaptureWidget", InputManagerBinding::resetMouseCaptureWidget },
        { "unlinkWidget", InputManagerBinding::unlinkWidget },
        { 0, 0 }
    };

    registerClass(
        L,
        InputManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, InputManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.InputManager");
    registerStaticMethod(L, "getInstance", InputManagerBinding::static_getInstance);
    registerStaticMethod(L, "getInstancePtr", InputManagerBinding::getInstancePtr);
    registerStaticMethod(L, "getClassTypeName", InputManagerBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
