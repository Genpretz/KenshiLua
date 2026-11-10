#include "pch.h"
#include "kenshi\ResourceLoader.h"
#include "ResourceLoadRequestTextureBinding.h"
#include "Bindings/Ogre/MaterialPtrBinding.h"
#include "Bindings/Ogre/TexturePtrBinding.h"
#include "Bindings/Ogre/TextureUnitStateBinding.h"
#include "Compatibility/OgreLightuserdataCompat.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{
typedef ResourceLoader::ResourceLoadRequestTexture ResourceLoadRequestTexture;

static ResourceLoadRequestTexture* getInstance(lua_State* L, int idx)
{
    return checkObject<ResourceLoadRequestTexture>(L, idx, ResourceLoadRequestTextureBinding::getMetatableName());
}

// --- Getters for ResourceLoadRequestTexture ---
static int ResourceLoadRequestTexture_get_material(lua_State* L)
{
    ResourceLoadRequestTexture* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoadRequestTexture is nil");
    return pushValue<Ogre::SharedPtr<Ogre::Material> >(L, instance->material, MaterialPtrBinding::getMetatableName());
}

static int ResourceLoadRequestTexture_get_textureUnitState(lua_State* L)
{
    ResourceLoadRequestTexture* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoadRequestTexture is nil");
    if (!instance->textureUnitState) { lua_pushnil(L); return 1; }
    pushObject<Ogre::TextureUnitState>(L, instance->textureUnitState, TextureUnitStateBinding::getMetatableName());
    return 1;
}

// --- Setters for ResourceLoadRequestTexture ---
static int ResourceLoadRequestTexture_set_material(lua_State* L)
{
    ResourceLoadRequestTexture* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoadRequestTexture is nil");
    instance->material = *checkObject<Ogre::SharedPtr<Ogre::Material> >(L, 2, MaterialPtrBinding::getMetatableName());
    return 0;
}

static int ResourceLoadRequestTexture_set_textureUnitState(lua_State* L)
{
    ResourceLoadRequestTexture* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoadRequestTexture is nil");
    instance->textureUnitState = readOgreObjectCompat<Ogre::TextureUnitState>(L, 2, TextureUnitStateBinding::getMetatableName(), "ResourceLoadRequestTexture.textureUnitState");
    return 0;
}

int ResourceLoadRequestTextureBinding::isMaterialValid(lua_State* L)
{
    ResourceLoadRequestTexture* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoadRequestTexture is nil");

    bool result = instance->isMaterialValid();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ResourceLoadRequestTextureBinding::setTexture(lua_State* L)
{
    ResourceLoadRequestTexture* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoadRequestTexture is nil");

    Ogre::SharedPtr<Ogre::Texture>* texture = checkObject<Ogre::SharedPtr<Ogre::Texture> >(L, 2, TexturePtrBinding::getMetatableName());
    instance->setTexture(*texture);
    return 0;
}

int ResourceLoadRequestTextureBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int ResourceLoadRequestTextureBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.ResourceLoadRequestTexture object");
    return 1;
}

void ResourceLoadRequestTextureBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ResourceLoadRequestTextureBinding::gc },
        { "__tostring", ResourceLoadRequestTextureBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "isMaterialValid", ResourceLoadRequestTextureBinding::isMaterialValid },
        { "setTexture", ResourceLoadRequestTextureBinding::setTexture },
        { 0, 0 }
    };

    registerClass(
        L, 
        ResourceLoadRequestTextureBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ResourceLoadRequestTextureBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "material", ResourceLoadRequestTexture_get_material);
    registerGetter(L, "textureUnitState", ResourceLoadRequestTexture_get_textureUnitState);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "material", ResourceLoadRequestTexture_set_material);
    registerSetter(L, "textureUnitState", ResourceLoadRequestTexture_set_textureUnitState);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    lua_pop(L, 1); // Pop the metatable off the stack
}

} // namespace KenshiLua