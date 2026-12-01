// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ClipboardManager
// Source: MyGUI_ClipboardManager.h class MyGUI::ClipboardManager
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_ClipboardManager.h>
#include "Bindings/MyGUI/ClipboardManagerBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::ClipboardManager* ClipboardManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::ClipboardManager>(L, idx, ClipboardManagerBinding::getMetatableName());
}

// Methods

// MyGUI::ClipboardManager::setClipboardData(const std::string & _type, const std::string & _data) -> void  [MyGUI_ClipboardManager.h:33, exported]
int ClipboardManagerBinding::setClipboardData(lua_State* L)
{
    MyGUI::ClipboardManager* self = ClipboardManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _type = luaL_checkstring(L, 2);
        std::string _data = luaL_checkstring(L, 3);
        self->setClipboardData(_type, _data);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ClipboardManager::setClipboardData: %s", error.c_str());
}

// MyGUI::ClipboardManager::clearClipboardData(const std::string & _type) -> void  [MyGUI_ClipboardManager.h:38, exported]
int ClipboardManagerBinding::clearClipboardData(lua_State* L)
{
    MyGUI::ClipboardManager* self = ClipboardManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _type = luaL_checkstring(L, 2);
        self->clearClipboardData(_type);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ClipboardManager::clearClipboardData: %s", error.c_str());
}

// MyGUI::ClipboardManager::getClipboardData(const std::string & _type) -> std::string  [MyGUI_ClipboardManager.h:43, exported]
int ClipboardManagerBinding::getClipboardData(lua_State* L)
{
    MyGUI::ClipboardManager* self = ClipboardManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        std::string _type = luaL_checkstring(L, 2);
        std::string result = self->getClipboardData(_type);
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ClipboardManager::getClipboardData: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Singleton::getInstance() -> MyGUI::ClipboardManager &  [MyGUI_Singleton.h:39, inline]
int ClipboardManagerBinding::static_getInstance(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::ClipboardManager& result = MyGUI::ClipboardManager::getInstance();
        pushObject<MyGUI::ClipboardManager>(L, &result, ClipboardManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstance: %s", error.c_str());
}

// MyGUI::Singleton::getInstancePtr() -> MyGUI::ClipboardManager *  [MyGUI_Singleton.h:45, inline]
int ClipboardManagerBinding::getInstancePtr(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::ClipboardManager* result = MyGUI::ClipboardManager::getInstancePtr();
        pushObject<MyGUI::ClipboardManager>(L, result, ClipboardManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstancePtr: %s", error.c_str());
}

// MyGUI::Singleton::getClassTypeName() -> const char *  [MyGUI_Singleton.h:50, inline]
int ClipboardManagerBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const char* result = MyGUI::ClipboardManager::getClassTypeName();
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
  line 26: void initialise(...) - owned by the game's startup and shutdown
  line 27: void shutdown(...) - owned by the game's startup and shutdown
*/

/*
Skipped properties needing manual binding:
  line 51: eventClipboardChanged (delegates::CMultiDelegate2<const std::string &, const std::string &>) - event (manual on/off)
  line 59: eventClipboardRequested (delegates::CMultiDelegate2<const std::string &, std::string &>) - event (manual on/off)
*/

// Registration

int ClipboardManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.ClipboardManager", (void*)getInstance(L, 1));
}

void ClipboardManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ClipboardManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setClipboardData", ClipboardManagerBinding::setClipboardData },
        { "clearClipboardData", ClipboardManagerBinding::clearClipboardData },
        { "getClipboardData", ClipboardManagerBinding::getClipboardData },
        { 0, 0 }
    };

    registerClass(
        L,
        ClipboardManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ClipboardManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.ClipboardManager");
    registerStaticMethod(L, "getInstance", ClipboardManagerBinding::static_getInstance);
    registerStaticMethod(L, "getInstancePtr", ClipboardManagerBinding::getInstancePtr);
    registerStaticMethod(L, "getClassTypeName", ClipboardManagerBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
