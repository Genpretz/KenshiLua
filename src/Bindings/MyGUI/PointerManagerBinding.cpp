// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class PointerManager
// Source: MyGUI_PointerManager.h class MyGUI::PointerManager
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_PointerManager.h>
#include "Bindings/MyGUI/PointerManagerBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::PointerManager* PointerManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::PointerManager>(L, idx, PointerManagerBinding::getMetatableName());
}

// Methods

// MyGUI::PointerManager::setVisible(bool _visible) -> void  [MyGUI_PointerManager.h:32, exported]
int PointerManagerBinding::setVisible(lua_State* L)
{
    MyGUI::PointerManager* self = PointerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _visible = lua_toboolean(L, 2) != 0;
        self->setVisible(_visible);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::PointerManager::setVisible: %s", error.c_str());
}

// MyGUI::PointerManager::isVisible() const -> bool  [MyGUI_PointerManager.h:34, exported]
int PointerManagerBinding::isVisible(lua_State* L)
{
    MyGUI::PointerManager* self = PointerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isVisible();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::PointerManager::isVisible: %s", error.c_str());
}

// MyGUI::PointerManager::setPointer(const std::string & _name) -> void  [MyGUI_PointerManager.h:39, exported]
int PointerManagerBinding::setPointer(lua_State* L)
{
    MyGUI::PointerManager* self = PointerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _name = luaL_checkstring(L, 2);
        self->setPointer(_name);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::PointerManager::setPointer: %s", error.c_str());
}

// MyGUI::PointerManager::resetToDefaultPointer() -> void  [MyGUI_PointerManager.h:41, exported]
int PointerManagerBinding::resetToDefaultPointer(lua_State* L)
{
    MyGUI::PointerManager* self = PointerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->resetToDefaultPointer();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::PointerManager::resetToDefaultPointer: %s", error.c_str());
}

// MyGUI::PointerManager::getDefaultPointer() const -> const std::string &  [MyGUI_PointerManager.h:44, exported]
int PointerManagerBinding::getDefaultPointer(lua_State* L)
{
    MyGUI::PointerManager* self = PointerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const std::string& result = self->getDefaultPointer();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::PointerManager::getDefaultPointer: %s", error.c_str());
}

// MyGUI::PointerManager::setDefaultPointer(const std::string & _value) -> void  [MyGUI_PointerManager.h:46, exported]
int PointerManagerBinding::setDefaultPointer(lua_State* L)
{
    MyGUI::PointerManager* self = PointerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _value = luaL_checkstring(L, 2);
        self->setDefaultPointer(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::PointerManager::setDefaultPointer: %s", error.c_str());
}

// MyGUI::PointerManager::getLayerName() const -> const std::string &  [MyGUI_PointerManager.h:49, exported]
int PointerManagerBinding::getLayerName(lua_State* L)
{
    MyGUI::PointerManager* self = PointerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const std::string& result = self->getLayerName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::PointerManager::getLayerName: %s", error.c_str());
}

// MyGUI::PointerManager::setLayerName(const std::string & _value) -> void  [MyGUI_PointerManager.h:51, exported]
int PointerManagerBinding::setLayerName(lua_State* L)
{
    MyGUI::PointerManager* self = PointerManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _value = luaL_checkstring(L, 2);
        self->setLayerName(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::PointerManager::setLayerName: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Singleton::getInstance() -> MyGUI::PointerManager &  [MyGUI_Singleton.h:39, inline]
int PointerManagerBinding::static_getInstance(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::PointerManager& result = MyGUI::PointerManager::getInstance();
        pushObject<MyGUI::PointerManager>(L, &result, PointerManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstance: %s", error.c_str());
}

// MyGUI::Singleton::getInstancePtr() -> MyGUI::PointerManager *  [MyGUI_Singleton.h:45, inline]
int PointerManagerBinding::getInstancePtr(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::PointerManager* result = MyGUI::PointerManager::getInstancePtr();
        pushObject<MyGUI::PointerManager>(L, result, PointerManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstancePtr: %s", error.c_str());
}

// MyGUI::Singleton::getClassTypeName() -> const char *  [MyGUI_Singleton.h:50, inline]
int PointerManagerBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const char* result = MyGUI::PointerManager::getClassTypeName();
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
  line 28: void initialise(...) - owned by the game's startup and shutdown
  line 29: void shutdown(...) - owned by the game's startup and shutdown
  line 54: MyGUI::IPointer * getByName(...) - returns unbound MyGUI type MyGUI::IPointer (tier 3)
*/

/*
Skipped properties needing manual binding:
  line 61: eventChangeMousePointer (delegates::CMultiDelegate1<const std::string &>) - event (manual on/off)
*/

// Registration

int PointerManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.PointerManager", (void*)getInstance(L, 1));
}

void PointerManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", PointerManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setVisible", PointerManagerBinding::setVisible },
        { "isVisible", PointerManagerBinding::isVisible },
        { "setPointer", PointerManagerBinding::setPointer },
        { "resetToDefaultPointer", PointerManagerBinding::resetToDefaultPointer },
        { "getDefaultPointer", PointerManagerBinding::getDefaultPointer },
        { "setDefaultPointer", PointerManagerBinding::setDefaultPointer },
        { "getLayerName", PointerManagerBinding::getLayerName },
        { "setLayerName", PointerManagerBinding::setLayerName },
        { 0, 0 }
    };

    registerClass(
        L,
        PointerManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, PointerManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.PointerManager");
    registerStaticMethod(L, "getInstance", PointerManagerBinding::static_getInstance);
    registerStaticMethod(L, "getInstancePtr", PointerManagerBinding::getInstancePtr);
    registerStaticMethod(L, "getClassTypeName", PointerManagerBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
