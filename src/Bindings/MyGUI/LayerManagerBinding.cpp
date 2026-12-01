// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class LayerManager
// Source: MyGUI_LayerManager.h class MyGUI::LayerManager
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_LayerManager.h>
#include "Bindings/MyGUI/LayerManagerBinding.h"
#include "Bindings/MyGUI/ILayerBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::LayerManager* LayerManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::LayerManager>(L, idx, LayerManagerBinding::getMetatableName());
}

// Methods

// MyGUI::LayerManager::attachToLayerNode(const std::string & _name, MyGUI::Widget * _item) -> void  [MyGUI_LayerManager.h:41, exported]
int LayerManagerBinding::attachToLayerNode(lua_State* L)
{
    MyGUI::LayerManager* self = LayerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _name = luaL_checkstring(L, 2);
        MyGUI::Widget* _item = MyGUIBindings::checkWidget<MyGUI::Widget>(L, 3);
        self->attachToLayerNode(_name, _item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerManager::attachToLayerNode: %s", error.c_str());
}

// MyGUI::LayerManager::detachFromLayer(MyGUI::Widget * _item) -> void  [MyGUI_LayerManager.h:45, exported]
int LayerManagerBinding::detachFromLayer(lua_State* L)
{
    MyGUI::LayerManager* self = LayerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Widget* _item = MyGUIBindings::checkWidget<MyGUI::Widget>(L, 2);
        self->detachFromLayer(_item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerManager::detachFromLayer: %s", error.c_str());
}

// MyGUI::LayerManager::upLayerItem(MyGUI::Widget * _item) -> void  [MyGUI_LayerManager.h:50, exported]
int LayerManagerBinding::upLayerItem(lua_State* L)
{
    MyGUI::LayerManager* self = LayerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Widget* _item = MyGUIBindings::checkWidget<MyGUI::Widget>(L, 2);
        self->upLayerItem(_item);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerManager::upLayerItem: %s", error.c_str());
}

// MyGUI::LayerManager::isExist(const std::string & _name) const -> bool  [MyGUI_LayerManager.h:53, exported]
int LayerManagerBinding::isExist(lua_State* L)
{
    MyGUI::LayerManager* self = LayerManagerBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::LayerManager::isExist: %s", error.c_str());
}

// MyGUI::LayerManager::createLayerAt(const std::string & _name, const std::string & _type, size_t _index) -> MyGUI::ILayer *  [MyGUI_LayerManager.h:62, exported]
int LayerManagerBinding::createLayerAt(lua_State* L)
{
    MyGUI::LayerManager* self = LayerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _name = luaL_checkstring(L, 2);
        std::string _type = luaL_checkstring(L, 3);
        size_t _index = (size_t)luaL_checkinteger(L, 4);
        MyGUI::ILayer* result = self->createLayerAt(_name, _type, _index);
        pushObject<MyGUI::ILayer>(L, result, ILayerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerManager::createLayerAt: %s", error.c_str());
}

// MyGUI::LayerManager::getByName(const std::string & _name, bool _throw = true) const -> MyGUI::ILayer *  [MyGUI_LayerManager.h:65, exported]
int LayerManagerBinding::getByName(lua_State* L)
{
    MyGUI::LayerManager* self = LayerManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        std::string _name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            bool _throw = lua_toboolean(L, 3) != 0;
            MyGUI::ILayer* result = self->getByName(_name, _throw);
            pushObject<MyGUI::ILayer>(L, result, ILayerBinding::getMetatableName());
            return 1;
        }
        MyGUI::ILayer* result = self->getByName(_name);
        pushObject<MyGUI::ILayer>(L, result, ILayerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerManager::getByName: %s", error.c_str());
}

// MyGUI::LayerManager::getLayerCount() const -> size_t  [MyGUI_LayerManager.h:67, exported]
int LayerManagerBinding::getLayerCount(lua_State* L)
{
    MyGUI::LayerManager* self = LayerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getLayerCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerManager::getLayerCount: %s", error.c_str());
}

// MyGUI::LayerManager::getLayer(size_t _index) -> MyGUI::ILayer *  [MyGUI_LayerManager.h:69, exported]
int LayerManagerBinding::getLayer(lua_State* L)
{
    MyGUI::LayerManager* self = LayerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t _index = (size_t)luaL_checkinteger(L, 2);
        MyGUI::ILayer* result = self->getLayer(_index);
        pushObject<MyGUI::ILayer>(L, result, ILayerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerManager::getLayer: %s", error.c_str());
}

// MyGUI::LayerManager::getWidgetFromPoint(int _left, int _top) -> MyGUI::Widget *  [MyGUI_LayerManager.h:72, exported]
int LayerManagerBinding::getWidgetFromPoint(lua_State* L)
{
    MyGUI::LayerManager* self = LayerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _left = (int)luaL_checkinteger(L, 2);
        int _top = (int)luaL_checkinteger(L, 3);
        MyGUI::Widget* result = self->getWidgetFromPoint(_left, _top);
        MyGUIBindings::pushWidget(L, result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerManager::getWidgetFromPoint: %s", error.c_str());
}

// MyGUI::LayerManager::getCategoryName() const -> const std::string &  [MyGUI_LayerManager.h:79, exported]
int LayerManagerBinding::getCategoryName(lua_State* L)
{
    MyGUI::LayerManager* self = LayerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const std::string& result = self->getCategoryName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::LayerManager::getCategoryName: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Singleton::getInstance() -> MyGUI::LayerManager &  [MyGUI_Singleton.h:39, inline]
int LayerManagerBinding::static_getInstance(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::LayerManager& result = MyGUI::LayerManager::getInstance();
        pushObject<MyGUI::LayerManager>(L, &result, LayerManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstance: %s", error.c_str());
}

// MyGUI::Singleton::getInstancePtr() -> MyGUI::LayerManager *  [MyGUI_Singleton.h:45, inline]
int LayerManagerBinding::getInstancePtr(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::LayerManager* result = MyGUI::LayerManager::getInstancePtr();
        pushObject<MyGUI::LayerManager>(L, result, LayerManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstancePtr: %s", error.c_str());
}

// MyGUI::Singleton::getClassTypeName() -> const char *  [MyGUI_Singleton.h:50, inline]
int LayerManagerBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const char* result = MyGUI::LayerManager::getClassTypeName();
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
  line 34: void initialise(...) - owned by the game's startup and shutdown
  line 35: void shutdown(...) - owned by the game's startup and shutdown
  line 55: MyGUI::LayerManager::EnumeratorLayer getEnumerator(...) - manual binding (published contract) in LayerManagerBinding.manual.cpp
  line 75: void renderToTarget(...) - returns unbound MyGUI type MyGUI::IRenderTarget (tier 3)
  line 77: void resizeView(...) - the game calls it when the window resizes
*/

// Registration

int LayerManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.LayerManager", (void*)getInstance(L, 1));
}

void LayerManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", LayerManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "attachToLayerNode", LayerManagerBinding::attachToLayerNode },
        { "detachFromLayer", LayerManagerBinding::detachFromLayer },
        { "upLayerItem", LayerManagerBinding::upLayerItem },
        { "isExist", LayerManagerBinding::isExist },
        { "createLayerAt", LayerManagerBinding::createLayerAt },
        { "getByName", LayerManagerBinding::getByName },
        { "getLayerCount", LayerManagerBinding::getLayerCount },
        { "getLayer", LayerManagerBinding::getLayer },
        { "getWidgetFromPoint", LayerManagerBinding::getWidgetFromPoint },
        { "getCategoryName", LayerManagerBinding::getCategoryName },
        { 0, 0 }
    };

    registerClass(
        L,
        LayerManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, LayerManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.LayerManager");
    registerStaticMethod(L, "getInstance", LayerManagerBinding::static_getInstance);
    registerStaticMethod(L, "getInstancePtr", LayerManagerBinding::getInstancePtr);
    registerStaticMethod(L, "getClassTypeName", LayerManagerBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
