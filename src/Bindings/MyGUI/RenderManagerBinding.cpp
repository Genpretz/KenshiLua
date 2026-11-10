// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class RenderManager
// Source: MyGUI_RenderManager.h class MyGUI::RenderManager
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_RenderManager.h>
#include "Bindings/MyGUI/RenderManagerBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::RenderManager* RenderManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::RenderManager>(L, idx, RenderManagerBinding::getMetatableName());
}

// Methods

// MyGUI::RenderManager::getViewSize() const -> const MyGUI::IntSize &  [MyGUI_RenderManager.h:41, virtual]
int RenderManagerBinding::getViewSize(lua_State* L)
{
    MyGUI::RenderManager* self = RenderManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const MyGUI::types::TSize<int>& result = self->getViewSize();
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::RenderManager::getViewSize: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Singleton::getInstance() -> MyGUI::RenderManager &  [MyGUI_Singleton.h:39, inline]
int RenderManagerBinding::static_getInstance(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::RenderManager& result = MyGUI::RenderManager::getInstance();
        pushObject<MyGUI::RenderManager>(L, &result, RenderManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstance: %s", error.c_str());
}

// MyGUI::Singleton::getInstancePtr() -> MyGUI::RenderManager *  [MyGUI_Singleton.h:45, inline]
int RenderManagerBinding::getInstancePtr(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::RenderManager* result = MyGUI::RenderManager::getInstancePtr();
        pushObject<MyGUI::RenderManager>(L, result, RenderManagerBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Singleton::getInstancePtr: %s", error.c_str());
}

// MyGUI::Singleton::getClassTypeName() -> const char *  [MyGUI_Singleton.h:50, inline]
int RenderManagerBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const char* result = MyGUI::RenderManager::getClassTypeName();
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
  line 29: MyGUI::IVertexBuffer * createVertexBuffer(...) - returns unbound MyGUI type MyGUI::IVertexBuffer (tier 3)
  line 31: void destroyVertexBuffer(...) - returns unbound MyGUI type MyGUI::IVertexBuffer (tier 3)
  line 34: MyGUI::ITexture * createTexture(...) - returns unbound MyGUI type MyGUI::ITexture (tier 3)
  line 36: void destroyTexture(...) - returns unbound MyGUI type MyGUI::ITexture (tier 3)
  line 38: MyGUI::ITexture * getTexture(...) - returns unbound MyGUI type MyGUI::ITexture (tier 3)
  line 44: MyGUI::VertexColourType getVertexFormat(...) - returns unbound MyGUI type MyGUI::VertexColourType (tier 3)
  line 47: bool isFormatSupported(...) - returns unbound MyGUI type MyGUI::PixelFormat (tier 3)
*/

// Registration

int RenderManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.RenderManager", (void*)getInstance(L, 1));
}

void RenderManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", RenderManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getViewSize", RenderManagerBinding::getViewSize },
        { 0, 0 }
    };

    registerClass(
        L,
        RenderManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, RenderManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.RenderManager");
    registerStaticMethod(L, "getInstance", RenderManagerBinding::static_getInstance);
    registerStaticMethod(L, "getInstancePtr", RenderManagerBinding::getInstancePtr);
    registerStaticMethod(L, "getClassTypeName", RenderManagerBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
