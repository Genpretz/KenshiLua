// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class SkinManager
// Source: MyGUI_SkinManager.h class MyGUI::SkinManager
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_SkinManager.h>
#include "Bindings/MyGUI/SkinManagerBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::SkinManager* SkinManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::SkinManager>(L, idx, SkinManagerBinding::getMetatableName());
}

// Methods

// MyGUI::SkinManager::isExist(const std::string & _name) const -> bool  [MyGUI_SkinManager.h:35, exported]
int SkinManagerBinding::isExist(lua_State* L)
{
    MyGUI::SkinManager* self = SkinManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _name = luaL_checkstring(L, 2);
        bool result = self->isExist(_name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::SkinManager::isExist: %s", error.c_str());
}

// MyGUI::SkinManager::getDefaultSkin() const -> const std::string  [MyGUI_SkinManager.h:40, exported]
int SkinManagerBinding::getDefaultSkin(lua_State* L)
{
    MyGUI::SkinManager* self = SkinManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string result = self->getDefaultSkin();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::SkinManager::getDefaultSkin: %s", error.c_str());
}

// MyGUI::SkinManager::setDefaultSkin(const std::string & _value) -> void  [MyGUI_SkinManager.h:44, exported]
int SkinManagerBinding::setDefaultSkin(lua_State* L)
{
    MyGUI::SkinManager* self = SkinManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _value = luaL_checkstring(L, 2);
        self->setDefaultSkin(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::SkinManager::setDefaultSkin: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Singleton::getInstance() -> MyGUI::SkinManager &  [MyGUI_Singleton.h:39, inline]
int SkinManagerBinding::static_getInstance(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::SkinManager& result = MyGUI::SkinManager::getInstance();
        pushObject<MyGUI::SkinManager>(L, &result, SkinManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstance: %s", error.c_str());
}

// MyGUI::Singleton::getInstancePtr() -> MyGUI::SkinManager *  [MyGUI_Singleton.h:45, inline]
int SkinManagerBinding::getInstancePtr(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::SkinManager* result = MyGUI::SkinManager::getInstancePtr();
        pushObject<MyGUI::SkinManager>(L, result, SkinManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstancePtr: %s", error.c_str());
}

// MyGUI::Singleton::getClassTypeName() -> const char *  [MyGUI_Singleton.h:50, inline]
int SkinManagerBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const char* result = MyGUI::SkinManager::getClassTypeName();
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
  line 28: void initialise(...) - owned by the game's startup and shutdown
  line 29: void shutdown(...) - owned by the game's startup and shutdown
  line 32: MyGUI::ResourceSkin * getByName(...) - returns unbound MyGUI type MyGUI::ResourceSkin (tier 3)
*/

// Registration

int SkinManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.SkinManager", (void*)getInstance(L, 1));
}

void SkinManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", SkinManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "isExist", SkinManagerBinding::isExist },
        { "getDefaultSkin", SkinManagerBinding::getDefaultSkin },
        { "setDefaultSkin", SkinManagerBinding::setDefaultSkin },
        { 0, 0 }
    };

    registerClass(
        L,
        SkinManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, SkinManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.SkinManager");
    registerStaticMethod(L, "getInstance", SkinManagerBinding::static_getInstance);
    registerStaticMethod(L, "getInstancePtr", SkinManagerBinding::getInstancePtr);
    registerStaticMethod(L, "getClassTypeName", SkinManagerBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
