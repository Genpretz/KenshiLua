// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class LayoutManager
// Source: MyGUI_LayoutManager.h class MyGUI::LayoutManager
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_LayoutManager.h>
#include "Bindings/MyGUI/LayoutManagerBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::LayoutManager* LayoutManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::LayoutManager>(L, idx, LayoutManagerBinding::getMetatableName());
}

// Methods

// MyGUI::LayoutManager::loadLayout(const std::string & _file, const std::string & _prefix = "", MyGUI::Widget * _parent = nullptr) -> MyGUI::VectorWidgetPtr  [MyGUI_LayoutManager.h:38, exported]
int LayoutManagerBinding::loadLayout(lua_State* L)
{
    MyGUI::LayoutManager* self = LayoutManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        std::string _file = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            std::string _prefix = luaL_checkstring(L, 3);
            if (argc >= 3)
            {
                MyGUI::Widget* _parent = lua_isnoneornil(L, 4) ? nullptr : MyGUIBindings::checkWidget<MyGUI::Widget>(L, 4);
                MyGUI::VectorWidgetPtr result = self->loadLayout(_file, _prefix, _parent);
                MyGUIBindings::trackCreatedWidgets(L, result);
                lua_createtable(L, (int)result.size(), 0);
                for (size_t i = 0; i < result.size(); ++i)
                {
                    MyGUIBindings::pushWidget(L, result[i]);
                    lua_rawseti(L, -2, (int)i + 1);
                }
                return 1;
            }
            MyGUI::VectorWidgetPtr result = self->loadLayout(_file, _prefix);
            MyGUIBindings::trackCreatedWidgets(L, result);
            lua_createtable(L, (int)result.size(), 0);
            for (size_t i = 0; i < result.size(); ++i)
            {
                MyGUIBindings::pushWidget(L, result[i]);
                lua_rawseti(L, -2, (int)i + 1);
            }
            return 1;
        }
        MyGUI::VectorWidgetPtr result = self->loadLayout(_file);
        MyGUIBindings::trackCreatedWidgets(L, result);
        lua_createtable(L, (int)result.size(), 0);
        for (size_t i = 0; i < result.size(); ++i)
        {
            MyGUIBindings::pushWidget(L, result[i]);
            lua_rawseti(L, -2, (int)i + 1);
        }
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayoutManager::loadLayout: %s", error.c_str());
}

// MyGUI::LayoutManager::unloadLayout(MyGUI::VectorWidgetPtr & _widgets) -> void  [MyGUI_LayoutManager.h:41, exported]
int LayoutManagerBinding::unloadLayout(lua_State* L)
{
    MyGUI::LayoutManager* self = LayoutManagerBinding::getInstance(L, 1);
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
        self->unloadLayout(_widgets);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayoutManager::unloadLayout: %s", error.c_str());
}

// MyGUI::LayoutManager::isExist(const std::string & _name) const -> bool  [MyGUI_LayoutManager.h:47, exported]
int LayoutManagerBinding::isExist(lua_State* L)
{
    MyGUI::LayoutManager* self = LayoutManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _name = luaL_checkstring(L, 2);
        bool result = self->isExist(_name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayoutManager::isExist: %s", error.c_str());
}

// MyGUI::LayoutManager::getCurrentLayout() const -> const std::string &  [MyGUI_LayoutManager.h:58, exported]
int LayoutManagerBinding::getCurrentLayout(lua_State* L)
{
    MyGUI::LayoutManager* self = LayoutManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const std::string& result = self->getCurrentLayout();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayoutManager::getCurrentLayout: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Singleton::getInstance() -> MyGUI::LayoutManager &  [MyGUI_Singleton.h:39, inline]
int LayoutManagerBinding::static_getInstance(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::LayoutManager& result = MyGUI::LayoutManager::getInstance();
        pushObject<MyGUI::LayoutManager>(L, &result, LayoutManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstance: %s", error.c_str());
}

// MyGUI::Singleton::getInstancePtr() -> MyGUI::LayoutManager *  [MyGUI_Singleton.h:45, inline]
int LayoutManagerBinding::getInstancePtr(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::LayoutManager* result = MyGUI::LayoutManager::getInstancePtr();
        pushObject<MyGUI::LayoutManager>(L, result, LayoutManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstancePtr: %s", error.c_str());
}

// MyGUI::Singleton::getClassTypeName() -> const char *  [MyGUI_Singleton.h:50, inline]
int LayoutManagerBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const char* result = MyGUI::LayoutManager::getClassTypeName();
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
  line 29: void initialise(...) - owned by the game's startup and shutdown
  line 30: void shutdown(...) - owned by the game's startup and shutdown
  line 44: MyGUI::ResourceLayout * getByName(...) - returns unbound MyGUI type MyGUI::ResourceLayout (tier 3)
*/

/*
Skipped properties needing manual binding:
  line 56: eventAddUserString (MyGUI::EventHandle_AddUserStringDelegate) - event (manual on/off)
*/

// Registration

int LayoutManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.LayoutManager", (void*)getInstance(L, 1));
}

void LayoutManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", LayoutManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "loadLayout", LayoutManagerBinding::loadLayout },
        { "unloadLayout", LayoutManagerBinding::unloadLayout },
        { "isExist", LayoutManagerBinding::isExist },
        { "getCurrentLayout", LayoutManagerBinding::getCurrentLayout },
        { 0, 0 }
    };

    registerClass(
        L,
        LayoutManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, LayoutManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.LayoutManager");
    registerStaticMethod(L, "getInstance", LayoutManagerBinding::static_getInstance);
    registerStaticMethod(L, "getInstancePtr", LayoutManagerBinding::getInstancePtr);
    registerStaticMethod(L, "getClassTypeName", LayoutManagerBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
