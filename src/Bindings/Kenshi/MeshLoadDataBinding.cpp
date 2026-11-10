#include "pch.h"
#include "kenshi\ResourceLoader.h"
#include "MeshLoadDataBinding.h"
#include "Bindings/Ogre/MaterialPtrBinding.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{
typedef ResourceLoader::MeshLoadData MeshLoadData;

static MeshLoadData* getInstance(lua_State* L, int idx)
{
    return checkObject<MeshLoadData>(L, idx, MeshLoadDataBinding::getMetatableName());
}

// --- Getters for MeshLoadData ---
static int MeshLoadData_get_skeletonName(lua_State* L)
{
    MeshLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "MeshLoadData is nil");
    lua_pushstring(L, instance->skeletonName.c_str());
    return 1;
}

static int MeshLoadData_get_materialName(lua_State* L)
{
    MeshLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "MeshLoadData is nil");
    lua_pushstring(L, instance->materialName.c_str());
    return 1;
}

static int MeshLoadData_get_material(lua_State* L)
{
    MeshLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "MeshLoadData is nil");
    return pushValue<Ogre::SharedPtr<Ogre::Material> >(L, instance->material, MaterialPtrBinding::getMetatableName());
}

static int MeshLoadData_get_renderQueue(lua_State* L)
{
    MeshLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "MeshLoadData is nil");
    lua_pushinteger(L, instance->renderQueue);
    return 1;
}

// --- Setters for MeshLoadData ---
static int MeshLoadData_set_skeletonName(lua_State* L)
{
    MeshLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "MeshLoadData is nil");
    instance->skeletonName = luaL_checkstring(L, 2);
    return 0;
}

static int MeshLoadData_set_materialName(lua_State* L)
{
    MeshLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "MeshLoadData is nil");
    instance->materialName = luaL_checkstring(L, 2);
    return 0;
}

static int MeshLoadData_set_material(lua_State* L)
{
    MeshLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "MeshLoadData is nil");
    instance->material = *checkObject<Ogre::SharedPtr<Ogre::Material> >(L, 2, MaterialPtrBinding::getMetatableName());
    return 0;
}

static int MeshLoadData_set_renderQueue(lua_State* L)
{
    MeshLoadData* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "MeshLoadData is nil");
    instance->renderQueue = (unsigned char)luaL_checkinteger(L, 2);
    return 0;
}

int MeshLoadDataBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int MeshLoadDataBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.MeshLoadData object");
    return 1;
}

void MeshLoadDataBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       MeshLoadDataBinding::gc },
        { "__tostring", MeshLoadDataBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { 0, 0 }
    };

    registerClass(
        L, 
        MeshLoadDataBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, MeshLoadDataBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "skeletonName", MeshLoadData_get_skeletonName);
    registerGetter(L, "materialName", MeshLoadData_get_materialName);
    registerGetter(L, "material", MeshLoadData_get_material);
    registerGetter(L, "renderQueue", MeshLoadData_get_renderQueue);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "skeletonName", MeshLoadData_set_skeletonName);
    registerSetter(L, "materialName", MeshLoadData_set_materialName);
    registerSetter(L, "material", MeshLoadData_set_material);
    registerSetter(L, "renderQueue", MeshLoadData_set_renderQueue);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    lua_pop(L, 1); // Pop the metatable off the stack
}

} // namespace KenshiLua