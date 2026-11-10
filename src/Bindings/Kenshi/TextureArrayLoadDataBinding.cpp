#include "pch.h"
#include "kenshi\ResourceLoader.h"
#include "TextureArrayLoadDataBinding.h"
#include "Bindings/Ogre/TexturePtrBinding.h"
#include "Lua/BindingHelpers.h"
#include "TextureLoadDataBinding.h"

namespace KenshiLua
{
typedef ResourceLoader::TextureArrayLoadData TextureArrayLoadData;

static TextureArrayLoadData* getInstance(lua_State* L, int idx)
{
    return checkObject<TextureArrayLoadData>(L, idx, TextureArrayLoadDataBinding::getMetatableName());
}

// --- Getters for TextureArrayLoadData ---
// --- Setters for TextureArrayLoadData ---

/*
Skipped constructors needing manual binding:
  line 122: TextureArrayLoadData(...) - no owned wrapper for a Lua-created TextureArrayLoadData
*/

int TextureArrayLoadDataBinding::loadImage(lua_State* L)
{
    TextureArrayLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureArrayLoadData is nil");

    instance->loadImage();
    return 0;
}

int TextureArrayLoadDataBinding::_NV_loadImage(lua_State* L)
{
    TextureArrayLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureArrayLoadData is nil");

    instance->_NV_loadImage();
    return 0;
}

int TextureArrayLoadDataBinding::getTexture(lua_State* L)
{
    TextureArrayLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureArrayLoadData is nil");

    Ogre::SharedPtr<Ogre::Texture> result = instance->getTexture();
    return pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
}

int TextureArrayLoadDataBinding::_NV_getTexture(lua_State* L)
{
    TextureArrayLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TextureArrayLoadData is nil");

    Ogre::SharedPtr<Ogre::Texture> result = instance->_NV_getTexture();
    return pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, result, TexturePtrBinding::getMetatableName());
}

/*
Skipped properties needing manual binding:
  line 119: filesNames (Ogre::vector<std::string>::type) - unsupported type
  line 120: images (Ogre::vector<Ogre::Image>::type) - unsupported type
*/

int TextureArrayLoadDataBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int TextureArrayLoadDataBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.TextureArrayLoadData object");
    return 1;
}

void TextureArrayLoadDataBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       TextureArrayLoadDataBinding::gc },
        { "__tostring", TextureArrayLoadDataBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "loadImage", TextureArrayLoadDataBinding::loadImage },
        { "_NV_loadImage", TextureArrayLoadDataBinding::_NV_loadImage },
        { "getTexture", TextureArrayLoadDataBinding::getTexture },
        { "_NV_getTexture", TextureArrayLoadDataBinding::_NV_getTexture },
        { 0, 0 }
    };

    registerClass(
        L, 
        TextureArrayLoadDataBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, TextureArrayLoadDataBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    // Inheritance wired in RegisterBindings.cpp::registerInheritance()
    // setMetatableParent(L, TextureArrayLoadDataBinding::getMetatableName(), TextureLoadDataBinding::getMetatableName());

    lua_pop(L, 1); // Pop the metatable off the stack
}

} // namespace KenshiLua
