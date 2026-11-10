// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class Gui
// Source: MyGUI_Gui.h class MyGUI::Gui
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_Gui.h>
#include "Bindings/MyGUI/GuiBinding.h"
#include "Bindings/MyGUI/FloatCoordBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::Gui* GuiBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::Gui>(L, idx, GuiBinding::getMetatableName());
}

// Methods

// MyGUI::Gui::createWidgetT(const std::string & _type, const std::string & _skin, const MyGUI::IntCoord & _coord, MyGUI::Align _align, const std::string & _layer, const std::string & _name = "") -> MyGUI::Widget *  [MyGUI_Gui.h:58, exported]
static int Gui_createWidgetT_0(lua_State* L, MyGUI::Gui* self, int argc)
{
    std::string error;
    try
    {
        const char* _type = luaL_checkstring(L, 2);
        const char* _skin = luaL_checkstring(L, 3);
        MyGUI::types::TCoord<int> _coord = *checkObject<MyGUI::types::TCoord<int> >(L, 4, IntCoordBinding::getMetatableName());
        MyGUI::Align _align = MyGUI::Align((MyGUI::Align::Enum)luaL_checkinteger(L, 5));
        const char* _layer = luaL_checkstring(L, 6);
        if (argc >= 6)
        {
            const char* _name = luaL_checkstring(L, 7);
            MyGUI::Widget* result = self->createWidgetT(_type, _skin, _coord, _align, _layer, _name);
            MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::Widget* result = self->createWidgetT(_type, _skin, _coord, _align, _layer);
        MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Gui::createWidgetT: %s", error.c_str());
}

// MyGUI::Gui::createWidgetT(const std::string & _type, const std::string & _skin, int _left, int _top, int _width, int _height, MyGUI::Align _align, const std::string & _layer, const std::string & _name = "") -> MyGUI::Widget *  [MyGUI_Gui.h:60, exported]
static int Gui_createWidgetT_1(lua_State* L, MyGUI::Gui* self, int argc)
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
        const char* _layer = luaL_checkstring(L, 9);
        if (argc >= 9)
        {
            const char* _name = luaL_checkstring(L, 10);
            MyGUI::Widget* result = self->createWidgetT(_type, _skin, _left, _top, _width, _height, _align, _layer, _name);
            MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::Widget* result = self->createWidgetT(_type, _skin, _left, _top, _width, _height, _align, _layer);
        MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Gui::createWidgetT: %s", error.c_str());
}

// Overloads: createWidgetT(string _type, string _skin, IntCoord _coord, Align _align, string _layer, [string _name]) and createWidgetT(string _type, string _skin, integer _left, integer _top, integer _width, integer _height, Align _align, string _layer, [string _name]).
int GuiBinding::createWidgetT(lua_State* L)
{
    MyGUI::Gui* self = GuiBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 5 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && testObject<MyGUI::types::TCoord<int> >(L, 4, IntCoordBinding::getMetatableName()) != nullptr && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TSTRING) return Gui_createWidgetT_0(L, self, argc);
    if (argc == 6 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && testObject<MyGUI::types::TCoord<int> >(L, 4, IntCoordBinding::getMetatableName()) != nullptr && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TSTRING && lua_type(L, 7) == LUA_TSTRING) return Gui_createWidgetT_0(L, self, argc);
    if (argc == 8 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TNUMBER && lua_type(L, 8) == LUA_TNUMBER && lua_type(L, 9) == LUA_TSTRING) return Gui_createWidgetT_1(L, self, argc);
    if (argc == 9 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TNUMBER && lua_type(L, 8) == LUA_TNUMBER && lua_type(L, 9) == LUA_TSTRING && lua_type(L, 10) == LUA_TSTRING) return Gui_createWidgetT_1(L, self, argc);
    return luaL_error(L, "MyGUI::Gui::createWidgetT: no matching overload; expected createWidgetT(string _type, string _skin, IntCoord _coord, Align _align, string _layer, [string _name]) or createWidgetT(string _type, string _skin, integer _left, integer _top, integer _width, integer _height, Align _align, string _layer, [string _name])");
}

// MyGUI::Gui::createWidgetRealT(const std::string & _type, const std::string & _skin, const MyGUI::FloatCoord & _coord, MyGUI::Align _align, const std::string & _layer, const std::string & _name = "") -> MyGUI::Widget *  [MyGUI_Gui.h:62, exported]
static int Gui_createWidgetRealT_0(lua_State* L, MyGUI::Gui* self, int argc)
{
    std::string error;
    try
    {
        const char* _type = luaL_checkstring(L, 2);
        const char* _skin = luaL_checkstring(L, 3);
        MyGUI::types::TCoord<float> _coord = *checkObject<MyGUI::types::TCoord<float> >(L, 4, FloatCoordBinding::getMetatableName());
        MyGUI::Align _align = MyGUI::Align((MyGUI::Align::Enum)luaL_checkinteger(L, 5));
        const char* _layer = luaL_checkstring(L, 6);
        if (argc >= 6)
        {
            const char* _name = luaL_checkstring(L, 7);
            MyGUI::Widget* result = self->createWidgetRealT(_type, _skin, _coord, _align, _layer, _name);
            MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::Widget* result = self->createWidgetRealT(_type, _skin, _coord, _align, _layer);
        MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Gui::createWidgetRealT: %s", error.c_str());
}

// MyGUI::Gui::createWidgetRealT(const std::string & _type, const std::string & _skin, float _left, float _top, float _width, float _height, MyGUI::Align _align, const std::string & _layer, const std::string & _name = "") -> MyGUI::Widget *  [MyGUI_Gui.h:64, exported]
static int Gui_createWidgetRealT_1(lua_State* L, MyGUI::Gui* self, int argc)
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
        const char* _layer = luaL_checkstring(L, 9);
        if (argc >= 9)
        {
            const char* _name = luaL_checkstring(L, 10);
            MyGUI::Widget* result = self->createWidgetRealT(_type, _skin, _left, _top, _width, _height, _align, _layer, _name);
            MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::Widget* result = self->createWidgetRealT(_type, _skin, _left, _top, _width, _height, _align, _layer);
        MyGUIBindings::trackCreatedWidget(L, result, _type, _skin);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Gui::createWidgetRealT: %s", error.c_str());
}

// Overloads: createWidgetRealT(string _type, string _skin, FloatCoord _coord, Align _align, string _layer, [string _name]) and createWidgetRealT(string _type, string _skin, number _left, number _top, number _width, number _height, Align _align, string _layer, [string _name]).
int GuiBinding::createWidgetRealT(lua_State* L)
{
    MyGUI::Gui* self = GuiBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 5 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && testObject<MyGUI::types::TCoord<float> >(L, 4, FloatCoordBinding::getMetatableName()) != nullptr && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TSTRING) return Gui_createWidgetRealT_0(L, self, argc);
    if (argc == 6 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && testObject<MyGUI::types::TCoord<float> >(L, 4, FloatCoordBinding::getMetatableName()) != nullptr && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TSTRING && lua_type(L, 7) == LUA_TSTRING) return Gui_createWidgetRealT_0(L, self, argc);
    if (argc == 8 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TNUMBER && lua_type(L, 8) == LUA_TNUMBER && lua_type(L, 9) == LUA_TSTRING) return Gui_createWidgetRealT_1(L, self, argc);
    if (argc == 9 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER && lua_type(L, 7) == LUA_TNUMBER && lua_type(L, 8) == LUA_TNUMBER && lua_type(L, 9) == LUA_TSTRING && lua_type(L, 10) == LUA_TSTRING) return Gui_createWidgetRealT_1(L, self, argc);
    return luaL_error(L, "MyGUI::Gui::createWidgetRealT: no matching overload; expected createWidgetRealT(string _type, string _skin, FloatCoord _coord, Align _align, string _layer, [string _name]) or createWidgetRealT(string _type, string _skin, number _left, number _top, number _width, number _height, Align _align, string _layer, [string _name])");
}

// MyGUI::Gui::destroyWidget(MyGUI::Widget * _widget) -> void  [MyGUI_Gui.h:93, exported]
int GuiBinding::destroyWidget(lua_State* L)
{
    MyGUI::Gui* self = GuiBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Widget* _widget = MyGUIBindings::checkWidget<MyGUI::Widget>(L, 2);
        self->destroyWidget(_widget);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Gui::destroyWidget: %s", error.c_str());
}

// MyGUI::Gui::destroyWidgets(const MyGUI::VectorWidgetPtr & _widgets) -> void  [MyGUI_Gui.h:96, exported]
int GuiBinding::destroyWidgets(lua_State* L)
{
    MyGUI::Gui* self = GuiBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::VectorWidgetPtr _widgets;
        luaL_checktype(L, 2, LUA_TTABLE);
        for (int i = 1, n = (int)lua_objlen(L, 2); i <= n; ++i)
        {
            lua_rawgeti(L, 2, i);
            MyGUI::Widget* item = MyGUIBindings::checkWidget<MyGUI::Widget>(L, -1);
            _widgets.push_back(item);
            lua_pop(L, 1);
        }
        self->destroyWidgets(_widgets);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Gui::destroyWidgets: %s", error.c_str());
}

// MyGUI::Gui::findWidgetT(const std::string & _name, bool _throw = true) -> MyGUI::Widget *  [MyGUI_Gui.h:104, exported]
static int Gui_findWidgetT_0(lua_State* L, MyGUI::Gui* self, int argc)
{
    std::string error;
    try
    {
        const char* _name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            bool _throw = lua_toboolean(L, 3) != 0;
            MyGUI::Widget* result = self->findWidgetT(_name, _throw);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::Widget* result = self->findWidgetT(_name);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Gui::findWidgetT: %s", error.c_str());
}

// MyGUI::Gui::findWidgetT(const std::string & _name, const std::string & _prefix, bool _throw = true) -> MyGUI::Widget *  [MyGUI_Gui.h:109, exported]
static int Gui_findWidgetT_1(lua_State* L, MyGUI::Gui* self, int argc)
{
    std::string error;
    try
    {
        const char* _name = luaL_checkstring(L, 2);
        const char* _prefix = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            bool _throw = lua_toboolean(L, 4) != 0;
            MyGUI::Widget* result = self->findWidgetT(_name, _prefix, _throw);
            MyGUIBindings::pushWidget(L, result);
            return 1;
        }
        MyGUI::Widget* result = self->findWidgetT(_name, _prefix);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Gui::findWidgetT: %s", error.c_str());
}

// Overloads: findWidgetT(string _name, [boolean _throw]) and findWidgetT(string _name, string _prefix, [boolean _throw]).
int GuiBinding::findWidgetT(lua_State* L)
{
    MyGUI::Gui* self = GuiBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Gui_findWidgetT_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TBOOLEAN) return Gui_findWidgetT_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING) return Gui_findWidgetT_1(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TBOOLEAN) return Gui_findWidgetT_1(L, self, argc);
    return luaL_error(L, "MyGUI::Gui::findWidgetT: no matching overload; expected findWidgetT(string _name, [boolean _throw]) or findWidgetT(string _name, string _prefix, [boolean _throw])");
}

// MyGUI::Gui::destroyChildWidget(MyGUI::Widget * _widget) -> void  [MyGUI_Gui.h:132, exported]
int GuiBinding::destroyChildWidget(lua_State* L)
{
    MyGUI::Gui* self = GuiBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Widget* _widget = MyGUIBindings::checkWidget<MyGUI::Widget>(L, 2);
        self->destroyChildWidget(_widget);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Gui::destroyChildWidget: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Singleton::getInstance() -> MyGUI::Gui &  [MyGUI_Singleton.h:39, inline]
int GuiBinding::static_getInstance(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::Gui& result = MyGUI::Gui::getInstance();
        pushObject<MyGUI::Gui>(L, &result, GuiBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstance: %s", error.c_str());
}

// MyGUI::Singleton::getInstancePtr() -> MyGUI::Gui *  [MyGUI_Singleton.h:45, inline]
int GuiBinding::getInstancePtr(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::Gui* result = MyGUI::Gui::getInstancePtr();
        pushObject<MyGUI::Gui>(L, result, GuiBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstancePtr: %s", error.c_str());
}

// MyGUI::Singleton::getClassTypeName() -> const char *  [MyGUI_Singleton.h:50, inline]
int GuiBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const char* result = MyGUI::Gui::getClassTypeName();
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
  line 39: void initialise(...) - owned by the game's startup and shutdown
  line 43: void initialise(...) - owned by the game's startup and shutdown
  line 47: void shutdown(...) - owned by the game's startup and shutdown
  line 69: T * createWidget(...) - template method
  line 75: T * createWidget(...) - template method
  line 81: T * createWidgetReal(...) - template method
  line 87: T * createWidgetReal(...) - template method
  line 99: void destroyWidgets(...) - returns unbound MyGUI type MyGUI::EnumeratorWidgetPtr (tier 3)
  line 115: T * findWidget(...) - template method
  line 126: T * findWidget(...) - template method
  line 135: void destroyAllChildWidget(...) - destroys every root widget, the game's interface included
  line 138: MyGUI::EnumeratorWidgetPtr getEnumerator(...) - manual binding (published contract) in GuiBinding.manual.cpp
  line 143: void frameEvent(...) - re-enters render loop
  line 153: void _linkChildWidget(...) - internal API (underscore prefix)
  line 154: void _unlinkChildWidget(...) - internal API (underscore prefix)
*/

/*
Skipped properties needing manual binding:
  line 150: eventFrameStart (MyGUI::EventHandle_FrameEventDelegate) - event (manual on/off)
*/

// Registration

int GuiBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.Gui", (void*)getInstance(L, 1));
}

void GuiBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", GuiBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "createWidgetT", GuiBinding::createWidgetT },
        { "createWidgetRealT", GuiBinding::createWidgetRealT },
        { "destroyWidget", GuiBinding::destroyWidget },
        { "destroyWidgets", GuiBinding::destroyWidgets },
        { "findWidgetT", GuiBinding::findWidgetT },
        { "destroyChildWidget", GuiBinding::destroyChildWidget },
        { 0, 0 }
    };

    registerClass(
        L,
        GuiBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, GuiBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.Gui");
    registerStaticMethod(L, "getInstance", GuiBinding::static_getInstance);
    registerStaticMethod(L, "getInstancePtr", GuiBinding::getInstancePtr);
    registerStaticMethod(L, "getClassTypeName", GuiBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
