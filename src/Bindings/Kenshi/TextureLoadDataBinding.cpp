#include "pch.h"
#include "kenshi\ResourceLoader.h"
#include "TextureLoadDataBinding.h"
#include "Bindings/Ogre/TexturePtrBinding.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{
typedef ResourceLoader::TextureLoadData TextureLoadData;

static TextureLoadData* getInstance(lua_State* L, int idx)
{
    return checkObject<TextureLoadData>(L, idx, TextureLoadDataBinding::getMetatableName());
}

// --- Getters for TextureLoadData ---
static int TextureLoadData_get_name(lua_State* L)
{
    TextureLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureLoadData is nil");
    lua_pushstring(L, instance->name.c_str());
    return 1;
}

static int TextureLoadData_get_group(lua_State* L)
{
    TextureLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureLoadData is nil");
    lua_pushstring(L, instance->group.c_str());
    return 1;
}

static int TextureLoadData_get_loaded(lua_State* L)
{
    TextureLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureLoadData is nil");
    lua_pushboolean(L, instance->loaded ? 1 : 0);
    return 1;
}

static int TextureLoadData_get_queued(lua_State* L)
{
    TextureLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureLoadData is nil");
    lua_pushboolean(L, instance->queued ? 1 : 0);
    return 1;
}

static int TextureLoadData_get_success(lua_State* L)
{
    TextureLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureLoadData is nil");
    lua_pushboolean(L, instance->success ? 1 : 0);
    return 1;
}

// --- Setters for TextureLoadData ---
static int TextureLoadData_set_name(lua_State* L)
{
    TextureLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureLoadData is nil");
    instance->name = luaL_checkstring(L, 2);
    return 0;
}

static int TextureLoadData_set_group(lua_State* L)
{
    TextureLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureLoadData is nil");
    instance->group = luaL_checkstring(L, 2);
    return 0;
}

static int TextureLoadData_set_loaded(lua_State* L)
{
    TextureLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureLoadData is nil");
    instance->loaded = lua_toboolean(L, 2) != 0;
    return 0;
}

static int TextureLoadData_set_queued(lua_State* L)
{
    TextureLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureLoadData is nil");
    instance->queued = lua_toboolean(L, 2) != 0;
    return 0;
}

static int TextureLoadData_set_success(lua_State* L)
{
    TextureLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureLoadData is nil");
    instance->success = lua_toboolean(L, 2) != 0;
    return 0;
}

int TextureLoadDataBinding::loadImage(lua_State* L)
{
    TextureLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureLoadData is nil");

    instance->loadImage();
    return 0;
}

int TextureLoadDataBinding::_NV_loadImage(lua_State* L)
{
    TextureLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureLoadData is nil");

    instance->_NV_loadImage();
    return 0;
}

int TextureLoadDataBinding::getTexture(lua_State* L)
{
    TextureLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureLoadData is nil");

    Ogre::SharedPtr<Ogre::Texture> result = instance->getTexture();
    return pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
}

int TextureLoadDataBinding::_NV_getTexture(lua_State* L)
{
    TextureLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureLoadData is nil");

    Ogre::SharedPtr<Ogre::Texture> result = instance->_NV_getTexture();
    return pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
}

/*
Skipped properties needing manual binding:
  line 23: image (Ogre::Image) - unsupported type
*/

int TextureLoadDataBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int TextureLoadDataBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.TextureLoadData object");
    return 1;
}

void TextureLoadDataBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       TextureLoadDataBinding::gc },
        { "__tostring", TextureLoadDataBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "loadImage", TextureLoadDataBinding::loadImage },
        { "_NV_loadImage", TextureLoadDataBinding::_NV_loadImage },
        { "getTexture", TextureLoadDataBinding::getTexture },
        { "_NV_getTexture", TextureLoadDataBinding::_NV_getTexture },
        { 0, 0 }
    };

    registerClass(
        L, 
        TextureLoadDataBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, TextureLoadDataBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "name", TextureLoadData_get_name);
    registerGetter(L, "group", TextureLoadData_get_group);
    registerGetter(L, "loaded", TextureLoadData_get_loaded);
    registerGetter(L, "queued", TextureLoadData_get_queued);
    registerGetter(L, "success", TextureLoadData_get_success);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "name", TextureLoadData_set_name);
    registerSetter(L, "group", TextureLoadData_set_group);
    registerSetter(L, "loaded", TextureLoadData_set_loaded);
    registerSetter(L, "queued", TextureLoadData_set_queued);
    registerSetter(L, "success", TextureLoadData_set_success);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    lua_pop(L, 1); // Pop the metatable off the stack
}

} // namespace KenshiLua