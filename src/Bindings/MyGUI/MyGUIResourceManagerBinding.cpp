// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ResourceManager
// Source: MyGUI_ResourceManager.h class MyGUI::ResourceManager
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_ResourceManager.h>
#include "Bindings/MyGUI/MyGUIResourceManagerBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::ResourceManager* MyGUIResourceManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::ResourceManager>(L, idx, MyGUIResourceManagerBinding::getMetatableName());
}

// Methods

// MyGUI::ResourceManager::load(const std::string & _file) -> bool  [MyGUI_ResourceManager.h:33, exported]
int MyGUIResourceManagerBinding::load(lua_State* L)
{
    MyGUI::ResourceManager* self = MyGUIResourceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _file = luaL_checkstring(L, 2);
        bool result = self->load(_file);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ResourceManager::load: %s", error.c_str());
}

// MyGUI::ResourceManager::isExist(const std::string & _name) const -> bool  [MyGUI_ResourceManager.h:52, exported]
int MyGUIResourceManagerBinding::isExist(lua_State* L)
{
    MyGUI::ResourceManager* self = MyGUIResourceManagerBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ResourceManager::isExist: %s", error.c_str());
}

// MyGUI::ResourceManager::removeByName(const std::string & _name) -> bool  [MyGUI_ResourceManager.h:60, exported]
int MyGUIResourceManagerBinding::removeByName(lua_State* L)
{
    MyGUI::ResourceManager* self = MyGUIResourceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const char* _name = luaL_checkstring(L, 2);
        bool result = self->removeByName(_name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ResourceManager::removeByName: %s", error.c_str());
}

// MyGUI::ResourceManager::getCount() const -> size_t  [MyGUI_ResourceManager.h:69, exported]
int MyGUIResourceManagerBinding::getCount(lua_State* L)
{
    MyGUI::ResourceManager* self = MyGUIResourceManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ResourceManager::getCount: %s", error.c_str());
}

// MyGUI::ResourceManager::getCategoryName() const -> const std::string &  [MyGUI_ResourceManager.h:71, exported]
int MyGUIResourceManagerBinding::getCategoryName(lua_State* L)
{
    MyGUI::ResourceManager* self = MyGUIResourceManagerBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::ResourceManager::getCategoryName: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Singleton::getInstance() -> MyGUI::ResourceManager &  [MyGUI_Singleton.h:39, inline]
int MyGUIResourceManagerBinding::static_getInstance(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::ResourceManager& result = MyGUI::ResourceManager::getInstance();
        pushObject<MyGUI::ResourceManager>(L, &result, MyGUIResourceManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstance: %s", error.c_str());
}

// MyGUI::Singleton::getInstancePtr() -> MyGUI::ResourceManager *  [MyGUI_Singleton.h:45, inline]
int MyGUIResourceManagerBinding::getInstancePtr(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::ResourceManager* result = MyGUI::ResourceManager::getInstancePtr();
        pushObject<MyGUI::ResourceManager>(L, result, MyGUIResourceManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstancePtr: %s", error.c_str());
}

// MyGUI::Singleton::getClassTypeName() -> const char *  [MyGUI_Singleton.h:50, inline]
int MyGUIResourceManagerBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const char* result = MyGUI::ResourceManager::getClassTypeName();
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
  line 35: void loadFromXmlNode(...) - returns unbound MyGUI type xml::ElementPtr (tier 3)
  line 38: void addResource(...) - returns unbound MyGUI type MyGUI::IResourcePtr (tier 3)
  line 41: void removeResource(...) - returns unbound MyGUI type MyGUI::IResourcePtr (tier 3)
  line 46: MyGUI::ResourceManager::LoadXmlDelegate & registerLoadXmlDelegate(...) - returns unbound MyGUI type MyGUI::ResourceManager::LoadXmlDelegate (tier 3)
  line 49: void unregisterLoadXmlDelegate(...) - owned by the game's startup and shutdown
  line 55: MyGUI::IResource * findByName(...) - returns unbound MyGUI type MyGUI::IResource (tier 3)
  line 58: MyGUI::IResource * getByName(...) - returns unbound MyGUI type MyGUI::IResource (tier 3)
  line 62: void clear(...) - owned by the game's startup and shutdown
  line 67: MyGUI::ResourceManager::EnumeratorPtr getEnumerator(...) - returns unbound MyGUI type MyGUI::ResourceManager::EnumeratorPtr (tier 3)
*/

// Registration

int MyGUIResourceManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.ResourceManager", (void*)getInstance(L, 1));
}

void MyGUIResourceManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", MyGUIResourceManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "load", MyGUIResourceManagerBinding::load },
        { "isExist", MyGUIResourceManagerBinding::isExist },
        { "removeByName", MyGUIResourceManagerBinding::removeByName },
        { "getCount", MyGUIResourceManagerBinding::getCount },
        { "getCategoryName", MyGUIResourceManagerBinding::getCategoryName },
        { 0, 0 }
    };

    registerClass(
        L,
        MyGUIResourceManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, MyGUIResourceManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.ResourceManager");
    registerStaticMethod(L, "getInstance", MyGUIResourceManagerBinding::static_getInstance);
    registerStaticMethod(L, "getInstancePtr", MyGUIResourceManagerBinding::getInstancePtr);
    registerStaticMethod(L, "getClassTypeName", MyGUIResourceManagerBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
