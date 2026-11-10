#include "pch.h"
#include "kenshi\ResourceLoader.h"
#include "ResourceLoaderBinding.h"
#include "Bindings/Kenshi/Util/OgreFastArrayBinding.h"
#include "Bindings/Ogre/EntityBinding.h"
#include "Bindings/Ogre/InstancedEntityBinding.h"
#include "Bindings/Ogre/MaterialPtrBinding.h"
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/SceneManagerBinding.h"
#include "Bindings/Ogre/SceneNodeBinding.h"
#include "Bindings/Ogre/TextureUnitStateBinding.h"
#include "Compatibility/OgreLightuserdataCompat.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{
typedef OgreFastArrayPtrBinding<ResourceLoader::TextureLoadData*> TextureLoadDataFastArrayBinding;

static ResourceLoader* getInstance(lua_State* L, int idx)
{
    return checkObject<ResourceLoader>(L, idx, ResourceLoaderBinding::getMetatableName());
}

// --- Getters for ResourceLoader ---
static int ResourceLoader_get_running(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");
    lua_pushboolean(L, instance->running ? 1 : 0);
    return 1;
}

static int ResourceLoader_get_sceneManager(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");
    if (!instance->sceneManager) { lua_pushnil(L); return 1; }
    pushObject<Ogre::SceneManager>(L, instance->sceneManager, SceneManagerBinding::getMetatableName());
    return 1;
}

static int ResourceLoader_get_loadingMeshQueueMutex(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");
    lua_pushlightuserdata(L, (void*)&instance->loadingMeshQueueMutex);
    return 1;
}

static int ResourceLoader_get_texturesLoadingMutex(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");
    lua_pushlightuserdata(L, (void*)&instance->texturesLoadingMutex);
    return 1;
}

static int ResourceLoader_get_texturesLoadedMutex(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");
    lua_pushlightuserdata(L, (void*)&instance->texturesLoadedMutex);
    return 1;
}

static int ResourceLoader_get_texturesLoading(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");
    return pushObject<TextureLoadDataFastArrayBinding::ArrayType>(L, &instance->texturesLoading, "Ogre::FastArray<TextureLoadData*>");
}

static int ResourceLoader_get_texturesLoaded(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");
    return pushObject<TextureLoadDataFastArrayBinding::ArrayType>(L, &instance->texturesLoaded, "Ogre::FastArray<TextureLoadData*>");
}

static int ResourceLoader_get_textureUnitsLoading(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");
    return pushObject<ogre_unordered_set<Ogre::TextureUnitState*>::type>(L, &instance->textureUnitsLoading, "ogre_unordered_set<Ogre::TextureUnitState*>");
}

// --- Setters for ResourceLoader ---
static int ResourceLoader_set_running(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");
    instance->running = lua_toboolean(L, 2) != 0;
    return 0;
}

static int ResourceLoader_set_sceneManager(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");
    instance->sceneManager = readOgreObjectCompat<Ogre::SceneManager>(L, 2, SceneManagerBinding::getMetatableName(), "ResourceLoader.sceneManager");
    return 0;
}

static int ResourceLoader_set_loadingMeshQueueMutex(lua_State* L)
{
    return luaL_error(L, "Read-only or unsupported setter type for loadingMeshQueueMutex");
}

static int ResourceLoader_set_texturesLoadingMutex(lua_State* L)
{
    return luaL_error(L, "Read-only or unsupported setter type for texturesLoadingMutex");
}

static int ResourceLoader_set_texturesLoadedMutex(lua_State* L)
{
    return luaL_error(L, "Read-only or unsupported setter type for texturesLoadedMutex");
}

static int ResourceLoader_set_texturesLoading(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");
    if (lua_isnoneornil(L, 2))
    {
        instance->texturesLoading.clear();
        return 0;
    }
    auto* src = TextureLoadDataFastArrayBinding::getInstance(L, 2);
    if (!src) return luaL_error(L, "Argument 2 to set texturesLoading must be Ogre::FastArray<TextureLoadData*>");
    instance->texturesLoading = *src;
    return 0;
}

static int ResourceLoader_set_texturesLoaded(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");
    if (lua_isnoneornil(L, 2))
    {
        instance->texturesLoaded.clear();
        return 0;
    }
    auto* src = TextureLoadDataFastArrayBinding::getInstance(L, 2);
    if (!src) return luaL_error(L, "Argument 2 to set texturesLoaded must be Ogre::FastArray<TextureLoadData*>");
    instance->texturesLoaded = *src;
    return 0;
}

static int ResourceLoader_set_textureUnitsLoading(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");
    ogre_unordered_set<Ogre::TextureUnitState*>::type* val = checkObject<ogre_unordered_set<Ogre::TextureUnitState*>::type>(L, 2, "ogre_unordered_set<Ogre::TextureUnitState*>");
    if (val) instance->textureUnitsLoading = *val;
    return 0;
}

int ResourceLoaderBinding::updateMT(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");

    instance->updateMT();
    return 0;
}

int ResourceLoaderBinding::updateBT(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");

    bool result = instance->updateBT();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ResourceLoaderBinding::isLoading(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");

    bool result = instance->isLoading();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ResourceLoaderBinding::init(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");

    instance->init();
    return 0;
}

int ResourceLoaderBinding::threadProc(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");

    unsigned long result = instance->threadProc();
    lua_pushinteger(L, result);
    return 1;
}

int ResourceLoaderBinding::_NV_threadProc(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");

    unsigned long result = instance->_NV_threadProc();
    lua_pushinteger(L, result);
    return 1;
}

int ResourceLoaderBinding::getInstanceMethod(lua_State* L)
{
    ResourceLoader* result = ResourceLoader::getInstance();
    return pushObject(L, result, ResourceLoaderBinding::getMetatableName());
}

// Overloads: destroy(), destroy(MaterialPtr material, bool destroyManualTextures),
// destroy(Entity entity, bool destroyParent), destroy(InstancedEntity entity, bool destroyParent) and
// destroy(MovableObject obj, bool destroyParent), dispatched on the argument's type.
int ResourceLoaderBinding::destroy(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");

    if (lua_isnoneornil(L, 2))
    {
        instance->destroy();
        return 0;
    }
    bool destroyFlag = lua_toboolean(L, 3) != 0;
    Ogre::SharedPtr<Ogre::Material>* material = testObject<Ogre::SharedPtr<Ogre::Material> >(L, 2, MaterialPtrBinding::getMetatableName());
    if (material)
    {
        instance->destroy(*material, destroyFlag);
        return 0;
    }
    Ogre::Entity* entity = testObject<Ogre::Entity>(L, 2, EntityBinding::getMetatableName());
    if (entity)
    {
        instance->destroy(entity, destroyFlag);
        return 0;
    }
    Ogre::InstancedEntity* instanced = testObject<Ogre::InstancedEntity>(L, 2, InstancedEntityBinding::getMetatableName());
    if (instanced)
    {
        instance->destroy(instanced, destroyFlag);
        return 0;
    }
    Ogre::MovableObject* obj = testObject<Ogre::MovableObject>(L, 2, MovableObjectBinding::getMetatableName());
    if (obj)
    {
        instance->destroy(obj, destroyFlag);
        return 0;
    }
    const char* msg = lua_pushfstring(L, "Ogre.MaterialPtr, Ogre.Entity, Ogre.InstancedEntity or Ogre.MovableObject expected, got %s", pushArgumentTypeName(L, 2));
    return luaL_argerror(L, 2, msg);
}

int ResourceLoaderBinding::loadTextureUnit(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");

    const char* textureName = luaL_checkstring(L, 2);
    Ogre::SharedPtr<Ogre::Material>* material = checkObject<Ogre::SharedPtr<Ogre::Material> >(L, 3, MaterialPtrBinding::getMetatableName());
    Ogre::TextureUnitState* textureUnit = readOgreObjectCompat<Ogre::TextureUnitState>(L, 4, TextureUnitStateBinding::getMetatableName(), "ResourceLoader:loadTextureUnit");
    const char* group = luaL_checkstring(L, 5);
    instance->loadTextureUnit(textureName ? textureName : "", *material, textureUnit, group ? group : "");
    return 0;
}

int ResourceLoaderBinding::isTextureLoaded(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");

    Ogre::Entity* entity = readOgreObjectCompat<Ogre::Entity>(L, 2, EntityBinding::getMetatableName(), "ResourceLoader:isTextureLoaded");
    bool result = instance->isTextureLoaded(entity);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int ResourceLoaderBinding::getSceneNode(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");

    Ogre::SceneNode* parent = readOgreObjectCompat<Ogre::SceneNode>(L, 2, SceneNodeBinding::getMetatableName(), "ResourceLoader:getSceneNode");
    Ogre::SceneMemoryMgrTypes type = (Ogre::SceneMemoryMgrTypes)luaL_checkinteger(L, 3);
    Ogre::SceneNode* result = instance->getSceneNode(parent, type);
    if (!result) { lua_pushnil(L); return 1; }
    pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
    return 1;
}

int ResourceLoaderBinding::releaseSceneNode(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");

    Ogre::SceneNode* node = readOgreObjectCompat<Ogre::SceneNode>(L, 2, SceneNodeBinding::getMetatableName(), "ResourceLoader:releaseSceneNode");
    instance->releaseSceneNode(node);
    return 0;
}

int ResourceLoaderBinding::removeRequest(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");

    Ogre::Entity* entity = readOgreObjectCompat<Ogre::Entity>(L, 2, EntityBinding::getMetatableName(), "ResourceLoader:removeRequest");
    instance->removeRequest(entity);
    return 0;
}

int ResourceLoaderBinding::abortLoadRequest(lua_State* L)
{
    ResourceLoader* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ResourceLoader is nil");

    unsigned __int64 requestId = (unsigned __int64)luaL_checknumber(L, 2);
    bool result = instance->abortLoadRequest(requestId);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 97: boost::function<void __cdecl(...) - static method
  line 104: Ogre::Entity* loadModelEntity(...) - unsupported arg type
  line 105: Ogre::Entity* loadModelEntityDetached(...) - unsupported arg type
  line 106: void loadTextureUnitArray(...) - unsupported arg type
  line 139: unsigned __int64 setupResourceMesh(...) - unsupported return type
  line 140: Ogre::Entity* createLoadRequestMesh(...) - unsupported arg type
  line 141: void operationCompleted(...) - unsupported arg type
  line 142: void _NV_operationCompleted(...) - unsupported arg type
  line 161: void SetMeshData(...) - static method
*/

/*
LIGHTUSERDATA DEPENDENCIES:
  - TextureLoadDataFastArrayBinding: TextureLoadData* (unbound pointer element)
*/

/*
Skipped properties needing manual binding:
  line 148: activeMeshLoaders (ogre_unordered_map<unsigned __int64, ResourceLoadRequestMesh*>::type) - unsupported type
  line 149: abortedMeshLoaders (ogre_unordered_map<unsigned __int64, ResourceLoadRequestMesh*>::type) - unsupported type
  line 150: loadedMeshesList (std::list<ResourceLoadRequestMesh*, Ogre::STLAllocator<ResourceLoadRequestMesh*, Ogre::GeneralAllocPolicy > >) - unsupported type
  line 151: loadingMeshQueue (std::list<ResourceLoadRequestMesh*, Ogre::STLAllocator<ResourceLoadRequestMesh*, Ogre::GeneralAllocPolicy > >) - unsupported type
  line 152: loadingMeshQueueMutex (boost::shared_mutex) - unsupported setter type (read-only)
  line 153: activeTextureLoaders (boost::unordered::unordered_map<TextureLoadData*, Ogre::FastArray<ResourceLoadRequestTexture*>, boost::hash<TextureLoadData*>, std::equal_to<TextureLoadData*>, Ogre::STLAllocator<std::pair<TextureLoadData*const, Ogre::FastArray<ResourceLoadRequestTexture*> >, Ogre::GeneralAllocPolicy > >) - unsupported type
  line 154: texturesToLoad (ogre_unordered_set<TextureLoadData*>::type) - unsupported type
  line 155: texturesLoadingMutex (boost::shared_mutex) - unsupported setter type (read-only)
  line 156: texturesLoadedMutex (boost::shared_mutex) - unsupported setter type (read-only)
  line 159: manualTexturesLoaded (boost::unordered::unordered_map<Ogre::SharedPtr<Ogre::Texture>, float, boost::hash<Ogre::SharedPtr<Ogre::Texture> >, std::equal_to<Ogre::SharedPtr<Ogre::Texture> >, Ogre::STLAllocator<std::pair<Ogre::SharedPtr<Ogre::Texture> const, float>, Ogre::GeneralAllocPolicy > >) - unsupported type
*/

int ResourceLoaderBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int ResourceLoaderBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.ResourceLoader object");
    return 1;
}

void ResourceLoaderBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ResourceLoaderBinding::gc },
        { "__tostring", ResourceLoaderBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "updateMT", ResourceLoaderBinding::updateMT },
        { "updateBT", ResourceLoaderBinding::updateBT },
        { "isLoading", ResourceLoaderBinding::isLoading },
        { "init", ResourceLoaderBinding::init },
        { "threadProc", ResourceLoaderBinding::threadProc },
        { "_NV_threadProc", ResourceLoaderBinding::_NV_threadProc },
        { "getInstance", ResourceLoaderBinding::getInstanceMethod },
        { "destroy", ResourceLoaderBinding::destroy },
        { "loadTextureUnit", ResourceLoaderBinding::loadTextureUnit },
        { "isTextureLoaded", ResourceLoaderBinding::isTextureLoaded },
        { "getSceneNode", ResourceLoaderBinding::getSceneNode },
        { "releaseSceneNode", ResourceLoaderBinding::releaseSceneNode },
        { "removeRequest", ResourceLoaderBinding::removeRequest },
        { "abortLoadRequest", ResourceLoaderBinding::abortLoadRequest },
        { 0, 0 }
    };

    registerClass(
        L, 
        ResourceLoaderBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ResourceLoaderBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "running", ResourceLoader_get_running);
    registerGetter(L, "sceneManager", ResourceLoader_get_sceneManager);
    registerGetter(L, "loadingMeshQueueMutex", ResourceLoader_get_loadingMeshQueueMutex);
    registerGetter(L, "texturesLoadingMutex", ResourceLoader_get_texturesLoadingMutex);
    registerGetter(L, "texturesLoadedMutex", ResourceLoader_get_texturesLoadedMutex);
    registerGetter(L, "texturesLoading", ResourceLoader_get_texturesLoading);
    registerGetter(L, "texturesLoaded", ResourceLoader_get_texturesLoaded);
    registerGetter(L, "textureUnitsLoading", ResourceLoader_get_textureUnitsLoading);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "running", ResourceLoader_set_running);
    registerSetter(L, "sceneManager", ResourceLoader_set_sceneManager);
    registerSetter(L, "loadingMeshQueueMutex", ResourceLoader_set_loadingMeshQueueMutex);
    registerSetter(L, "texturesLoadingMutex", ResourceLoader_set_texturesLoadingMutex);
    registerSetter(L, "texturesLoadedMutex", ResourceLoader_set_texturesLoadedMutex);
    registerSetter(L, "texturesLoading", ResourceLoader_set_texturesLoading);
    registerSetter(L, "texturesLoaded", ResourceLoader_set_texturesLoaded);
    registerSetter(L, "textureUnitsLoading", ResourceLoader_set_textureUnitsLoading);
    lua_setfield(L, -2, "__setters"); // Bind to metatable


    // Wire up inheritance to Ogre::ResourceBackgroundQueue::Listener
    // setMetatableParent(L, ResourceLoaderBinding::getMetatableName(), Ogre::ResourceBackgroundQueue::ListenerBinding::getMetatableName());

    lua_pop(L, 1); // Pop the metatable off the stack

    // Register global class table for static methods
    pushGlobalTable(L, "ResourceLoader");
    registerStaticMethod(L, "getInstance", ResourceLoaderBinding::getInstanceMethod);
    lua_setglobal(L, "ResourceLoader");
}

} // namespace KenshiLua
