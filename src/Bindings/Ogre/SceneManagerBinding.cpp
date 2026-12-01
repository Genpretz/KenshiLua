// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class SceneManager
// Source: ogre/OgreSceneManager.h class Ogre::SceneManager
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSceneManager.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/SceneManagerBinding.h"
#include "Bindings/Ogre/AnimationBinding.h"
#include "Bindings/Ogre/AnimationStateBinding.h"
#include "Bindings/Ogre/AxisAlignedBoxBinding.h"
#include "Bindings/Ogre/CameraBinding.h"
#include "Bindings/Ogre/EntityBinding.h"
#include "Bindings/Ogre/FrustumBinding.h"
#include "Bindings/Ogre/IdStringBinding.h"
#include "Bindings/Ogre/InstanceManagerBinding.h"
#include "Bindings/Ogre/InstancedEntityBinding.h"
#include "Bindings/Ogre/LightBinding.h"
#include "Bindings/Ogre/ManualObjectBinding.h"
#include "Bindings/Ogre/MeshPtrBinding.h"
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/NodeBinding.h"
#include "Bindings/Ogre/ObjectMemoryManagerBinding.h"
#include "Bindings/Ogre/PlaneBinding.h"
#include "Bindings/Ogre/RenderQueueBinding.h"
#include "Bindings/Ogre/RenderSystemBinding.h"
#include "Bindings/Ogre/SceneNodeBinding.h"
#include "Bindings/Ogre/ViewportBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::SceneManager* SceneManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::SceneManager>(L, idx, SceneManagerBinding::getMetatableName());
}

// Methods

// Ogre::SceneManager::getName() const -> const Ogre::String &  [OgreSceneManager.h:1169, inline]
int SceneManagerBinding::getName(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getName: %s", error.c_str());
}

// Ogre::SceneManager::getTypeName() const -> const Ogre::String &  [OgreSceneManager.h:1177, virtual]
int SceneManagerBinding::getTypeName(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getTypeName: %s", error.c_str());
}

// Ogre::SceneManager::getNumWorkerThreads() const -> size_t  [OgreSceneManager.h:1179, inline]
int SceneManagerBinding::getNumWorkerThreads(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getNumWorkerThreads();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getNumWorkerThreads: %s", error.c_str());
}

// Ogre::SceneManager::createCamera(const Ogre::String & name, bool notShadowCaster = true, bool forCubemapping = false) -> Ogre::Camera *  [OgreSceneManager.h:1197, exported]
int SceneManagerBinding::createCamera(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            bool notShadowCaster = lua_toboolean(L, 3) != 0;
            if (argc >= 3)
            {
                bool forCubemapping = lua_toboolean(L, 4) != 0;
                Ogre::Camera* result = self->createCamera(name, notShadowCaster, forCubemapping);
                pushObject<Ogre::Camera>(L, result, CameraBinding::getMetatableName());
                return 1;
            }
            Ogre::Camera* result = self->createCamera(name, notShadowCaster);
            pushObject<Ogre::Camera>(L, result, CameraBinding::getMetatableName());
            return 1;
        }
        Ogre::Camera* result = self->createCamera(name);
        pushObject<Ogre::Camera>(L, result, CameraBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::createCamera: %s", error.c_str());
}

// Ogre::SceneManager::findCamera(Ogre::IdString name) const -> Ogre::Camera *  [OgreSceneManager.h:1205, exported]
int SceneManagerBinding::findCamera(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::IdString name;
        if (!IdStringBinding::read(L, 2, name)) return luaL_argerror(L, 2, "Ogre.IdString or string or number expected");
        Ogre::Camera* result = self->findCamera(name);
        pushObject<Ogre::Camera>(L, result, CameraBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::findCamera: %s", error.c_str());
}

// Ogre::SceneManager::findCameraNoThrow(Ogre::IdString name) const -> Ogre::Camera *  [OgreSceneManager.h:1213, exported]
int SceneManagerBinding::findCameraNoThrow(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::IdString name;
        if (!IdStringBinding::read(L, 2, name)) return luaL_argerror(L, 2, "Ogre.IdString or string or number expected");
        Ogre::Camera* result = self->findCameraNoThrow(name);
        pushObject<Ogre::Camera>(L, result, CameraBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::findCameraNoThrow: %s", error.c_str());
}

// Ogre::SceneManager::destroyCamera(Ogre::Camera * cam) -> void  [OgreSceneManager.h:1223, exported]
int SceneManagerBinding::destroyCamera(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Camera* cam = checkObject<Ogre::Camera>(L, 2, CameraBinding::getMetatableName());
        self->destroyCamera(cam);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::destroyCamera: %s", error.c_str());
}

// Ogre::SceneManager::createLight() -> Ogre::Light *  [OgreSceneManager.h:1240, exported]
int SceneManagerBinding::createLight(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Light* result = self->createLight();
        pushObject<Ogre::Light>(L, result, LightBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::createLight: %s", error.c_str());
}

// Ogre::SceneManager::clearFrameData() -> void  [OgreSceneManager.h:1243, exported]
int SceneManagerBinding::clearFrameData(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->clearFrameData();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::clearFrameData: %s", error.c_str());
}

// Ogre::SceneManager::destroyLight(Ogre::Light * light) -> void  [OgreSceneManager.h:1259, exported]
int SceneManagerBinding::destroyLight(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Light* light = checkObject<Ogre::Light>(L, 2, LightBinding::getMetatableName());
        self->destroyLight(light);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::destroyLight: %s", error.c_str());
}

// Ogre::SceneManager::createSceneNode(Ogre::SceneMemoryMgrTypes sceneType = SCENE_DYNAMIC) -> Ogre::SceneNode *  [OgreSceneManager.h:1290, exported]
int SceneManagerBinding::createSceneNode(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Ogre::SceneMemoryMgrTypes sceneType = (Ogre::SceneMemoryMgrTypes)luaL_checkinteger(L, 2);
            Ogre::SceneNode* result = self->createSceneNode(sceneType);
            pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
            return 1;
        }
        Ogre::SceneNode* result = self->createSceneNode();
        pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::createSceneNode: %s", error.c_str());
}

// Ogre::SceneManager::destroySceneNode(Ogre::SceneNode * sn) -> void  [OgreSceneManager.h:1298, exported]
int SceneManagerBinding::destroySceneNode(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneNode* sn = checkObject<Ogre::SceneNode>(L, 2, SceneNodeBinding::getMetatableName());
        self->destroySceneNode(sn);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::destroySceneNode: %s", error.c_str());
}

// Ogre::SceneManager::getRootSceneNode(Ogre::SceneMemoryMgrTypes sceneType = SCENE_DYNAMIC) -> Ogre::SceneNode *  [OgreSceneManager.h:1318, exported]
int SceneManagerBinding::getRootSceneNode(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Ogre::SceneMemoryMgrTypes sceneType = (Ogre::SceneMemoryMgrTypes)luaL_checkinteger(L, 2);
            Ogre::SceneNode* result = self->getRootSceneNode(sceneType);
            pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
            return 1;
        }
        Ogre::SceneNode* result = self->getRootSceneNode();
        pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getRootSceneNode: %s", error.c_str());
}

// Ogre::SceneManager::getSceneNode(Ogre::IdType id) -> Ogre::SceneNode *  [OgreSceneManager.h:1326, exported]
int SceneManagerBinding::getSceneNode(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::IdType id = (Ogre::IdType)luaL_checkinteger(L, 2);
        Ogre::SceneNode* result = self->getSceneNode(id);
        pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getSceneNode: %s", error.c_str());
}

// Ogre::SceneManager::registerSceneNodeListener(Ogre::SceneNode * sceneNode) -> void  [OgreSceneManager.h:1332, exported]
int SceneManagerBinding::registerSceneNodeListener(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneNode* sceneNode = checkObject<Ogre::SceneNode>(L, 2, SceneNodeBinding::getMetatableName());
        self->registerSceneNodeListener(sceneNode);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::registerSceneNodeListener: %s", error.c_str());
}

// Ogre::SceneManager::unregisterSceneNodeListener(Ogre::SceneNode * sceneNode) -> void  [OgreSceneManager.h:1336, exported]
int SceneManagerBinding::unregisterSceneNodeListener(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneNode* sceneNode = checkObject<Ogre::SceneNode>(L, 2, SceneNodeBinding::getMetatableName());
        self->unregisterSceneNodeListener(sceneNode);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::unregisterSceneNodeListener: %s", error.c_str());
}

// Ogre::SceneManager::createEntity(const Ogre::String & meshName, const Ogre::String & groupName = ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME, Ogre::SceneMemoryMgrTypes sceneType = SCENE_DYNAMIC) -> Ogre::Entity *  [OgreSceneManager.h:1352, exported]
static int SceneManager_createEntity_0(lua_State* L, Ogre::SceneManager* self, int argc)
{
    std::string error;
    try
    {
        Ogre::String meshName = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::String groupName = luaL_checkstring(L, 3);
            if (argc >= 3)
            {
                Ogre::SceneMemoryMgrTypes sceneType = (Ogre::SceneMemoryMgrTypes)luaL_checkinteger(L, 4);
                Ogre::Entity* result = self->createEntity(meshName, groupName, sceneType);
                pushObject<Ogre::Entity>(L, result, EntityBinding::getMetatableName());
                return 1;
            }
            Ogre::Entity* result = self->createEntity(meshName, groupName);
            pushObject<Ogre::Entity>(L, result, EntityBinding::getMetatableName());
            return 1;
        }
        Ogre::Entity* result = self->createEntity(meshName);
        pushObject<Ogre::Entity>(L, result, EntityBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::createEntity: %s", error.c_str());
}

// Ogre::SceneManager::createEntity(const Ogre::MeshPtr & pMesh, Ogre::SceneMemoryMgrTypes sceneType = SCENE_DYNAMIC) -> Ogre::Entity *  [OgreSceneManager.h:1359, exported]
static int SceneManager_createEntity_1(lua_State* L, Ogre::SceneManager* self, int argc)
{
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Mesh> pMesh = *checkObject<Ogre::SharedPtr<Ogre::Mesh> >(L, 2, MeshPtrBinding::getMetatableName());
        if (argc >= 2)
        {
            Ogre::SceneMemoryMgrTypes sceneType = (Ogre::SceneMemoryMgrTypes)luaL_checkinteger(L, 3);
            Ogre::Entity* result = self->createEntity(pMesh, sceneType);
            pushObject<Ogre::Entity>(L, result, EntityBinding::getMetatableName());
            return 1;
        }
        Ogre::Entity* result = self->createEntity(pMesh);
        pushObject<Ogre::Entity>(L, result, EntityBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::createEntity: %s", error.c_str());
}

// Ogre::SceneManager::createEntity(Ogre::SceneManager::PrefabType ptype, Ogre::SceneMemoryMgrTypes sceneType = SCENE_DYNAMIC) -> Ogre::Entity *  [OgreSceneManager.h:1376, exported]
static int SceneManager_createEntity_2(lua_State* L, Ogre::SceneManager* self, int argc)
{
    std::string error;
    try
    {
        Ogre::SceneManager::PrefabType ptype = (Ogre::SceneManager::PrefabType)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            Ogre::SceneMemoryMgrTypes sceneType = (Ogre::SceneMemoryMgrTypes)luaL_checkinteger(L, 3);
            Ogre::Entity* result = self->createEntity(ptype, sceneType);
            pushObject<Ogre::Entity>(L, result, EntityBinding::getMetatableName());
            return 1;
        }
        Ogre::Entity* result = self->createEntity(ptype);
        pushObject<Ogre::Entity>(L, result, EntityBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::createEntity: %s", error.c_str());
}

// Overloads: createEntity(string meshName, [string groupName], [SceneMemoryMgrTypes sceneType]), createEntity(MeshPtr pMesh, [SceneMemoryMgrTypes sceneType]) and createEntity(PrefabType ptype, [SceneMemoryMgrTypes sceneType]).
int SceneManagerBinding::createEntity(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return SceneManager_createEntity_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING) return SceneManager_createEntity_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TSTRING && lua_type(L, 4) == LUA_TNUMBER) return SceneManager_createEntity_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::SharedPtr<Ogre::Mesh> >(L, 2, MeshPtrBinding::getMetatableName()) != nullptr) return SceneManager_createEntity_1(L, self, argc);
    if (argc == 2 && testObject<Ogre::SharedPtr<Ogre::Mesh> >(L, 2, MeshPtrBinding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TNUMBER) return SceneManager_createEntity_1(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return SceneManager_createEntity_2(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return SceneManager_createEntity_2(L, self, argc);
    return luaL_error(L, "Ogre::SceneManager::createEntity: no matching overload; expected createEntity(string meshName, [string groupName], [SceneMemoryMgrTypes sceneType]) or createEntity(MeshPtr pMesh, [SceneMemoryMgrTypes sceneType]) or createEntity(PrefabType ptype, [SceneMemoryMgrTypes sceneType])");
}

// Ogre::SceneManager::destroyEntity(Ogre::Entity * ent) -> void  [OgreSceneManager.h:1386, exported]
int SceneManagerBinding::destroyEntity(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Entity* ent = checkObject<Ogre::Entity>(L, 2, EntityBinding::getMetatableName());
        self->destroyEntity(ent);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::destroyEntity: %s", error.c_str());
}

// Ogre::SceneManager::getNumCompositorTextures() const -> size_t  [OgreSceneManager.h:1410, inline]
int SceneManagerBinding::getNumCompositorTextures(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getNumCompositorTextures();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getNumCompositorTextures: %s", error.c_str());
}

// Ogre::SceneManager::createManualObject(Ogre::SceneMemoryMgrTypes sceneType = SCENE_DYNAMIC) -> Ogre::ManualObject *  [OgreSceneManager.h:1423, exported]
int SceneManagerBinding::createManualObject(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Ogre::SceneMemoryMgrTypes sceneType = (Ogre::SceneMemoryMgrTypes)luaL_checkinteger(L, 2);
            Ogre::ManualObject* result = self->createManualObject(sceneType);
            pushObject<Ogre::ManualObject>(L, result, ManualObjectBinding::getMetatableName());
            return 1;
        }
        Ogre::ManualObject* result = self->createManualObject();
        pushObject<Ogre::ManualObject>(L, result, ManualObjectBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::createManualObject: %s", error.c_str());
}

// Ogre::SceneManager::destroyManualObject(Ogre::ManualObject * obj) -> void  [OgreSceneManager.h:1426, exported]
int SceneManagerBinding::destroyManualObject(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ManualObject* obj = checkObject<Ogre::ManualObject>(L, 2, ManualObjectBinding::getMetatableName());
        self->destroyManualObject(obj);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::destroyManualObject: %s", error.c_str());
}

// Ogre::SceneManager::setAmbientLight(const Ogre::ColourValue & colour) -> void  [OgreSceneManager.h:1516, exported]
int SceneManagerBinding::setAmbientLight(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ColourValue colour;
        checkColourValue(L, 2, colour);
        self->setAmbientLight(colour);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setAmbientLight: %s", error.c_str());
}

// Ogre::SceneManager::getAmbientLight() const -> const Ogre::ColourValue &  [OgreSceneManager.h:1520, exported]
int SceneManagerBinding::getAmbientLight(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::ColourValue& result = self->getAmbientLight();
        pushColourValue(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getAmbientLight: %s", error.c_str());
}

// Ogre::SceneManager::prepareWorldGeometry(const Ogre::String & filename) -> void  [OgreSceneManager.h:1537, exported]
int SceneManagerBinding::prepareWorldGeometry(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String filename = luaL_checkstring(L, 2);
        self->prepareWorldGeometry(filename);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::prepareWorldGeometry: %s", error.c_str());
}

// Ogre::SceneManager::setWorldGeometry(const Ogre::String & filename) -> void  [OgreSceneManager.h:1571, exported]
int SceneManagerBinding::setWorldGeometry(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String filename = luaL_checkstring(L, 2);
        self->setWorldGeometry(filename);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setWorldGeometry: %s", error.c_str());
}

// Ogre::SceneManager::estimateWorldGeometry(const Ogre::String & filename) -> size_t  [OgreSceneManager.h:1603, inline]
int SceneManagerBinding::estimateWorldGeometry(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String filename = luaL_checkstring(L, 2);
        size_t result = self->estimateWorldGeometry(filename);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::estimateWorldGeometry: %s", error.c_str());
}

// Ogre::SceneManager::hasOption(const Ogre::String & strKey) const -> bool  [OgreSceneManager.h:1679, inline]
int SceneManagerBinding::hasOption(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String strKey = luaL_checkstring(L, 2);
        bool result = self->hasOption(strKey);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::hasOption: %s", error.c_str());
}

// Ogre::SceneManager::getInstancingThreadedCullingMethod() const -> Ogre::InstancingThreadedCullingMethod  [OgreSceneManager.h:1711, inline]
int SceneManagerBinding::getInstancingThreadedCullingMethod(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::InstancingThreadedCullingMethod result = self->getInstancingThreadedCullingMethod();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getInstancingThreadedCullingMethod: %s", error.c_str());
}

// Ogre::SceneManager::notifyStaticAabbDirty(Ogre::MovableObject * movableObject) -> void  [OgreSceneManager.h:1719, exported]
int SceneManagerBinding::notifyStaticAabbDirty(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::MovableObject* movableObject = checkObject<Ogre::MovableObject>(L, 2, MovableObjectBinding::getMetatableName());
        self->notifyStaticAabbDirty(movableObject);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::notifyStaticAabbDirty: %s", error.c_str());
}

// Ogre::SceneManager::notifyStaticDirty(Ogre::Node * node) -> void  [OgreSceneManager.h:1732, exported]
int SceneManagerBinding::notifyStaticDirty(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Node* node = checkObject<Ogre::Node>(L, 2, NodeBinding::getMetatableName());
        self->notifyStaticDirty(node);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::notifyStaticDirty: %s", error.c_str());
}

// Ogre::SceneManager::updateAllAnimations() -> void  [OgreSceneManager.h:1739, exported]
int SceneManagerBinding::updateAllAnimations(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->updateAllAnimations();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::updateAllAnimations: %s", error.c_str());
}

// Ogre::SceneManager::updateAllTransforms() -> void  [OgreSceneManager.h:1751, exported]
int SceneManagerBinding::updateAllTransforms(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->updateAllTransforms();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::updateAllTransforms: %s", error.c_str());
}

// Ogre::SceneManager::updateAllLods(const Ogre::Camera * lodCamera, Ogre::Real lodBias, Ogre::uint8 firstRq, Ogre::uint8 lastRq) -> void  [OgreSceneManager.h:1765, exported]
int SceneManagerBinding::updateAllLods(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Camera* lodCamera = checkObject<Ogre::Camera>(L, 2, CameraBinding::getMetatableName());
        Ogre::Real lodBias = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::uint8 firstRq = (Ogre::uint8)luaL_checkinteger(L, 4);
        Ogre::uint8 lastRq = (Ogre::uint8)luaL_checkinteger(L, 5);
        self->updateAllLods(lodCamera, lodBias, firstRq, lastRq);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::updateAllLods: %s", error.c_str());
}

// Ogre::SceneManager::setSkyPlane(bool enable, const Ogre::Plane & plane, const Ogre::String & materialName, Ogre::Real scale = 1000, Ogre::Real tiling = 10, bool drawFirst = true, Ogre::Real bow = 0, int xsegments = 1, int ysegments = 1, const Ogre::String & groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME) -> void  [OgreSceneManager.h:1886, exported]
int SceneManagerBinding::setSkyPlane(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        bool enable = lua_toboolean(L, 2) != 0;
        Ogre::Plane plane = *checkObject<Ogre::Plane>(L, 3, PlaneBinding::getMetatableName());
        Ogre::String materialName = luaL_checkstring(L, 4);
        if (argc >= 4)
        {
            Ogre::Real scale = (Ogre::Real)luaL_checknumber(L, 5);
            if (argc >= 5)
            {
                Ogre::Real tiling = (Ogre::Real)luaL_checknumber(L, 6);
                if (argc >= 6)
                {
                    bool drawFirst = lua_toboolean(L, 7) != 0;
                    if (argc >= 7)
                    {
                        Ogre::Real bow = (Ogre::Real)luaL_checknumber(L, 8);
                        if (argc >= 8)
                        {
                            int xsegments = (int)luaL_checkinteger(L, 9);
                            if (argc >= 9)
                            {
                                int ysegments = (int)luaL_checkinteger(L, 10);
                                if (argc >= 10)
                                {
                                    Ogre::String groupName = luaL_checkstring(L, 11);
                                    self->setSkyPlane(enable, plane, materialName, scale, tiling, drawFirst, bow, xsegments, ysegments, groupName);
                                    return 0;
                                }
                                self->setSkyPlane(enable, plane, materialName, scale, tiling, drawFirst, bow, xsegments, ysegments);
                                return 0;
                            }
                            self->setSkyPlane(enable, plane, materialName, scale, tiling, drawFirst, bow, xsegments);
                            return 0;
                        }
                        self->setSkyPlane(enable, plane, materialName, scale, tiling, drawFirst, bow);
                        return 0;
                    }
                    self->setSkyPlane(enable, plane, materialName, scale, tiling, drawFirst);
                    return 0;
                }
                self->setSkyPlane(enable, plane, materialName, scale, tiling);
                return 0;
            }
            self->setSkyPlane(enable, plane, materialName, scale);
            return 0;
        }
        self->setSkyPlane(enable, plane, materialName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setSkyPlane: %s", error.c_str());
}

// Ogre::SceneManager::setSkyPlaneEnabled(bool enable) -> void  [OgreSceneManager.h:1943, inline]
int SceneManagerBinding::setSkyPlaneEnabled(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enable = lua_toboolean(L, 2) != 0;
        self->setSkyPlaneEnabled(enable);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setSkyPlaneEnabled: %s", error.c_str());
}

// Ogre::SceneManager::isSkyPlaneEnabled() const -> bool  [OgreSceneManager.h:1946, inline]
int SceneManagerBinding::isSkyPlaneEnabled(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isSkyPlaneEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::isSkyPlaneEnabled: %s", error.c_str());
}

// Ogre::SceneManager::getSkyPlaneNode() const -> Ogre::SceneNode *  [OgreSceneManager.h:1949, inline]
int SceneManagerBinding::getSkyPlaneNode(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneNode* result = self->getSkyPlaneNode();
        pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getSkyPlaneNode: %s", error.c_str());
}

// Ogre::SceneManager::setSkyBox(bool enable, const Ogre::String & materialName, Ogre::Real distance = 5000, bool drawFirst = true, const Ogre::Quaternion & orientation = Quaternion::IDENTITY, const Ogre::String & groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME) -> void  [OgreSceneManager.h:1995, exported]
int SceneManagerBinding::setSkyBox(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        bool enable = lua_toboolean(L, 2) != 0;
        Ogre::String materialName = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            Ogre::Real distance = (Ogre::Real)luaL_checknumber(L, 4);
            if (argc >= 4)
            {
                bool drawFirst = lua_toboolean(L, 5) != 0;
                if (argc >= 5)
                {
                    Ogre::Quaternion orientation;
                    checkQuaternion(L, 6, orientation);
                    if (argc >= 6)
                    {
                        Ogre::String groupName = luaL_checkstring(L, 7);
                        self->setSkyBox(enable, materialName, distance, drawFirst, orientation, groupName);
                        return 0;
                    }
                    self->setSkyBox(enable, materialName, distance, drawFirst, orientation);
                    return 0;
                }
                self->setSkyBox(enable, materialName, distance, drawFirst);
                return 0;
            }
            self->setSkyBox(enable, materialName, distance);
            return 0;
        }
        self->setSkyBox(enable, materialName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setSkyBox: %s", error.c_str());
}

// Ogre::SceneManager::setSkyBoxEnabled(bool enable) -> void  [OgreSceneManager.h:2038, inline]
int SceneManagerBinding::setSkyBoxEnabled(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enable = lua_toboolean(L, 2) != 0;
        self->setSkyBoxEnabled(enable);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setSkyBoxEnabled: %s", error.c_str());
}

// Ogre::SceneManager::isSkyBoxEnabled() const -> bool  [OgreSceneManager.h:2041, inline]
int SceneManagerBinding::isSkyBoxEnabled(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isSkyBoxEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::isSkyBoxEnabled: %s", error.c_str());
}

// Ogre::SceneManager::getSkyBoxNode() const -> Ogre::SceneNode *  [OgreSceneManager.h:2044, inline]
int SceneManagerBinding::getSkyBoxNode(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneNode* result = self->getSkyBoxNode();
        pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getSkyBoxNode: %s", error.c_str());
}

// Ogre::SceneManager::setSkyDome(bool enable, const Ogre::String & materialName, Ogre::Real curvature = 10, Ogre::Real tiling = 8, Ogre::Real distance = 4000, bool drawFirst = true, const Ogre::Quaternion & orientation = Quaternion::IDENTITY, int xsegments = 16, int ysegments = 16, int ysegments_keep = - 1, const Ogre::String & groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME) -> void  [OgreSceneManager.h:2104, exported]
int SceneManagerBinding::setSkyDome(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        bool enable = lua_toboolean(L, 2) != 0;
        Ogre::String materialName = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            Ogre::Real curvature = (Ogre::Real)luaL_checknumber(L, 4);
            if (argc >= 4)
            {
                Ogre::Real tiling = (Ogre::Real)luaL_checknumber(L, 5);
                if (argc >= 5)
                {
                    Ogre::Real distance = (Ogre::Real)luaL_checknumber(L, 6);
                    if (argc >= 6)
                    {
                        bool drawFirst = lua_toboolean(L, 7) != 0;
                        if (argc >= 7)
                        {
                            Ogre::Quaternion orientation;
                            checkQuaternion(L, 8, orientation);
                            if (argc >= 8)
                            {
                                int xsegments = (int)luaL_checkinteger(L, 9);
                                if (argc >= 9)
                                {
                                    int ysegments = (int)luaL_checkinteger(L, 10);
                                    if (argc >= 10)
                                    {
                                        int ysegments_keep = (int)luaL_checkinteger(L, 11);
                                        if (argc >= 11)
                                        {
                                            Ogre::String groupName = luaL_checkstring(L, 12);
                                            self->setSkyDome(enable, materialName, curvature, tiling, distance, drawFirst, orientation, xsegments, ysegments, ysegments_keep, groupName);
                                            return 0;
                                        }
                                        self->setSkyDome(enable, materialName, curvature, tiling, distance, drawFirst, orientation, xsegments, ysegments, ysegments_keep);
                                        return 0;
                                    }
                                    self->setSkyDome(enable, materialName, curvature, tiling, distance, drawFirst, orientation, xsegments, ysegments);
                                    return 0;
                                }
                                self->setSkyDome(enable, materialName, curvature, tiling, distance, drawFirst, orientation, xsegments);
                                return 0;
                            }
                            self->setSkyDome(enable, materialName, curvature, tiling, distance, drawFirst, orientation);
                            return 0;
                        }
                        self->setSkyDome(enable, materialName, curvature, tiling, distance, drawFirst);
                        return 0;
                    }
                    self->setSkyDome(enable, materialName, curvature, tiling, distance);
                    return 0;
                }
                self->setSkyDome(enable, materialName, curvature, tiling);
                return 0;
            }
            self->setSkyDome(enable, materialName, curvature);
            return 0;
        }
        self->setSkyDome(enable, materialName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setSkyDome: %s", error.c_str());
}

// Ogre::SceneManager::setSkyDomeEnabled(bool enable) -> void  [OgreSceneManager.h:2165, inline]
int SceneManagerBinding::setSkyDomeEnabled(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enable = lua_toboolean(L, 2) != 0;
        self->setSkyDomeEnabled(enable);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setSkyDomeEnabled: %s", error.c_str());
}

// Ogre::SceneManager::isSkyDomeEnabled() const -> bool  [OgreSceneManager.h:2168, inline]
int SceneManagerBinding::isSkyDomeEnabled(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isSkyDomeEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::isSkyDomeEnabled: %s", error.c_str());
}

// Ogre::SceneManager::getSkyDomeNode() const -> Ogre::SceneNode *  [OgreSceneManager.h:2171, inline]
int SceneManagerBinding::getSkyDomeNode(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneNode* result = self->getSkyDomeNode();
        pushObject<Ogre::SceneNode>(L, result, SceneNodeBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getSkyDomeNode: %s", error.c_str());
}

// Ogre::SceneManager::setFog(Ogre::FogMode mode = FOG_NONE, const Ogre::ColourValue & colour = ColourValue::White, Ogre::Real expDensity = 0.001, Ogre::Real linearStart = 0.0, Ogre::Real linearEnd = 1.0) -> void  [OgreSceneManager.h:2200, exported]
int SceneManagerBinding::setFog(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Ogre::FogMode mode = (Ogre::FogMode)luaL_checkinteger(L, 2);
            if (argc >= 2)
            {
                Ogre::ColourValue colour;
                checkColourValue(L, 3, colour);
                if (argc >= 3)
                {
                    Ogre::Real expDensity = (Ogre::Real)luaL_checknumber(L, 4);
                    if (argc >= 4)
                    {
                        Ogre::Real linearStart = (Ogre::Real)luaL_checknumber(L, 5);
                        if (argc >= 5)
                        {
                            Ogre::Real linearEnd = (Ogre::Real)luaL_checknumber(L, 6);
                            self->setFog(mode, colour, expDensity, linearStart, linearEnd);
                            return 0;
                        }
                        self->setFog(mode, colour, expDensity, linearStart);
                        return 0;
                    }
                    self->setFog(mode, colour, expDensity);
                    return 0;
                }
                self->setFog(mode, colour);
                return 0;
            }
            self->setFog(mode);
            return 0;
        }
        self->setFog();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setFog: %s", error.c_str());
}

// Ogre::SceneManager::getFogMode() const -> Ogre::FogMode  [OgreSceneManager.h:2206, exported]
int SceneManagerBinding::getFogMode(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::FogMode result = self->getFogMode();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getFogMode: %s", error.c_str());
}

// Ogre::SceneManager::getFogColour() const -> const Ogre::ColourValue &  [OgreSceneManager.h:2210, exported]
int SceneManagerBinding::getFogColour(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::ColourValue& result = self->getFogColour();
        pushColourValue(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getFogColour: %s", error.c_str());
}

// Ogre::SceneManager::getFogStart() const -> Ogre::Real  [OgreSceneManager.h:2214, exported]
int SceneManagerBinding::getFogStart(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getFogStart();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getFogStart: %s", error.c_str());
}

// Ogre::SceneManager::getFogEnd() const -> Ogre::Real  [OgreSceneManager.h:2218, exported]
int SceneManagerBinding::getFogEnd(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getFogEnd();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getFogEnd: %s", error.c_str());
}

// Ogre::SceneManager::getFogDensity() const -> Ogre::Real  [OgreSceneManager.h:2222, exported]
int SceneManagerBinding::getFogDensity(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getFogDensity();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getFogDensity: %s", error.c_str());
}

// Ogre::SceneManager::setDisplaySceneNodes(bool display) -> void  [OgreSceneManager.h:2268, exported]
int SceneManagerBinding::setDisplaySceneNodes(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool display = lua_toboolean(L, 2) != 0;
        self->setDisplaySceneNodes(display);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setDisplaySceneNodes: %s", error.c_str());
}

// Ogre::SceneManager::getDisplaySceneNodes() const -> bool  [OgreSceneManager.h:2270, inline]
int SceneManagerBinding::getDisplaySceneNodes(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getDisplaySceneNodes();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getDisplaySceneNodes: %s", error.c_str());
}

// Ogre::SceneManager::createAnimation(const Ogre::String & name, Ogre::Real length) -> Ogre::Animation *  [OgreSceneManager.h:2292, exported]
int SceneManagerBinding::createAnimation(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::Real length = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Animation* result = self->createAnimation(name, length);
        pushObject<Ogre::Animation>(L, result, AnimationBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::createAnimation: %s", error.c_str());
}

// Ogre::SceneManager::getAnimation(const Ogre::String & name) const -> Ogre::Animation *  [OgreSceneManager.h:2297, exported]
int SceneManagerBinding::getAnimation(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::Animation* result = self->getAnimation(name);
        pushObject<Ogre::Animation>(L, result, AnimationBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getAnimation: %s", error.c_str());
}

// Ogre::SceneManager::hasAnimation(const Ogre::String & name) const -> bool  [OgreSceneManager.h:2300, exported]
int SceneManagerBinding::hasAnimation(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        bool result = self->hasAnimation(name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::hasAnimation: %s", error.c_str());
}

// Ogre::SceneManager::destroyAnimation(const Ogre::String & name) -> void  [OgreSceneManager.h:2307, exported]
int SceneManagerBinding::destroyAnimation(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->destroyAnimation(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::destroyAnimation: %s", error.c_str());
}

// Ogre::SceneManager::createAnimationState(const Ogre::String & animName) -> Ogre::AnimationState *  [OgreSceneManager.h:2339, exported]
int SceneManagerBinding::createAnimationState(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String animName = luaL_checkstring(L, 2);
        Ogre::AnimationState* result = self->createAnimationState(animName);
        pushObject<Ogre::AnimationState>(L, result, AnimationStateBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::createAnimationState: %s", error.c_str());
}

// Ogre::SceneManager::getAnimationState(const Ogre::String & animName) const -> Ogre::AnimationState *  [OgreSceneManager.h:2344, exported]
int SceneManagerBinding::getAnimationState(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String animName = luaL_checkstring(L, 2);
        Ogre::AnimationState* result = self->getAnimationState(animName);
        pushObject<Ogre::AnimationState>(L, result, AnimationStateBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getAnimationState: %s", error.c_str());
}

// Ogre::SceneManager::hasAnimationState(const Ogre::String & name) const -> bool  [OgreSceneManager.h:2347, exported]
int SceneManagerBinding::hasAnimationState(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        bool result = self->hasAnimationState(name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::hasAnimationState: %s", error.c_str());
}

// Ogre::SceneManager::destroyAnimationState(const Ogre::String & name) -> void  [OgreSceneManager.h:2354, exported]
int SceneManagerBinding::destroyAnimationState(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->destroyAnimationState(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::destroyAnimationState: %s", error.c_str());
}

// Ogre::SceneManager::getRenderQueue() -> Ogre::RenderQueue *  [OgreSceneManager.h:2419, exported]
int SceneManagerBinding::getRenderQueue(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::RenderQueue* result = self->getRenderQueue();
        pushObject<Ogre::RenderQueue>(L, result, RenderQueueBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getRenderQueue: %s", error.c_str());
}

// Ogre::SceneManager::addSpecialCaseRenderQueue(Ogre::uint8 qid) -> void  [OgreSceneManager.h:2448, exported]
int SceneManagerBinding::addSpecialCaseRenderQueue(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint8 qid = (Ogre::uint8)luaL_checkinteger(L, 2);
        self->addSpecialCaseRenderQueue(qid);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::addSpecialCaseRenderQueue: %s", error.c_str());
}

// Ogre::SceneManager::removeSpecialCaseRenderQueue(Ogre::uint8 qid) -> void  [OgreSceneManager.h:2454, exported]
int SceneManagerBinding::removeSpecialCaseRenderQueue(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint8 qid = (Ogre::uint8)luaL_checkinteger(L, 2);
        self->removeSpecialCaseRenderQueue(qid);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::removeSpecialCaseRenderQueue: %s", error.c_str());
}

// Ogre::SceneManager::clearSpecialCaseRenderQueues() -> void  [OgreSceneManager.h:2458, exported]
int SceneManagerBinding::clearSpecialCaseRenderQueues(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->clearSpecialCaseRenderQueues();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::clearSpecialCaseRenderQueues: %s", error.c_str());
}

// Ogre::SceneManager::setSpecialCaseRenderQueueMode(Ogre::SceneManager::SpecialCaseRenderQueueMode mode) -> void  [OgreSceneManager.h:2463, exported]
int SceneManagerBinding::setSpecialCaseRenderQueueMode(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneManager::SpecialCaseRenderQueueMode mode = (Ogre::SceneManager::SpecialCaseRenderQueueMode)luaL_checkinteger(L, 2);
        self->setSpecialCaseRenderQueueMode(mode);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setSpecialCaseRenderQueueMode: %s", error.c_str());
}

// Ogre::SceneManager::getSpecialCaseRenderQueueMode() -> Ogre::SceneManager::SpecialCaseRenderQueueMode  [OgreSceneManager.h:2465, exported]
int SceneManagerBinding::getSpecialCaseRenderQueueMode(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneManager::SpecialCaseRenderQueueMode result = self->getSpecialCaseRenderQueueMode();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getSpecialCaseRenderQueueMode: %s", error.c_str());
}

// Ogre::SceneManager::isRenderQueueToBeProcessed(Ogre::uint8 qid) -> bool  [OgreSceneManager.h:2472, exported]
int SceneManagerBinding::isRenderQueueToBeProcessed(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint8 qid = (Ogre::uint8)luaL_checkinteger(L, 2);
        bool result = self->isRenderQueueToBeProcessed(qid);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::isRenderQueueToBeProcessed: %s", error.c_str());
}

// Ogre::SceneManager::setWorldGeometryRenderQueue(Ogre::uint8 qid) -> void  [OgreSceneManager.h:2489, exported]
int SceneManagerBinding::setWorldGeometryRenderQueue(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint8 qid = (Ogre::uint8)luaL_checkinteger(L, 2);
        self->setWorldGeometryRenderQueue(qid);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setWorldGeometryRenderQueue: %s", error.c_str());
}

// Ogre::SceneManager::getWorldGeometryRenderQueue() -> Ogre::uint8  [OgreSceneManager.h:2500, exported]
int SceneManagerBinding::getWorldGeometryRenderQueue(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint8 result = self->getWorldGeometryRenderQueue();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getWorldGeometryRenderQueue: %s", error.c_str());
}

// Ogre::SceneManager::showBoundingBoxes(bool bShow) -> void  [OgreSceneManager.h:2503, exported]
int SceneManagerBinding::showBoundingBoxes(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool bShow = lua_toboolean(L, 2) != 0;
        self->showBoundingBoxes(bShow);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::showBoundingBoxes: %s", error.c_str());
}

// Ogre::SceneManager::getShowBoundingBoxes() const -> bool  [OgreSceneManager.h:2506, exported]
int SceneManagerBinding::getShowBoundingBoxes(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getShowBoundingBoxes();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getShowBoundingBoxes: %s", error.c_str());
}

// Ogre::SceneManager::setShadowColour(const Ogre::ColourValue & colour) -> void  [OgreSceneManager.h:2617, exported]
int SceneManagerBinding::setShadowColour(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ColourValue colour;
        checkColourValue(L, 2, colour);
        self->setShadowColour(colour);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setShadowColour: %s", error.c_str());
}

// Ogre::SceneManager::getShadowColour() const -> const Ogre::ColourValue &  [OgreSceneManager.h:2624, exported]
int SceneManagerBinding::getShadowColour(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::ColourValue& result = self->getShadowColour();
        pushColourValue(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getShadowColour: %s", error.c_str());
}

// Ogre::SceneManager::setShadowDirectionalLightExtrusionDistance(Ogre::Real dist) -> void  [OgreSceneManager.h:2636, exported]
int SceneManagerBinding::setShadowDirectionalLightExtrusionDistance(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real dist = (Ogre::Real)luaL_checknumber(L, 2);
        self->setShadowDirectionalLightExtrusionDistance(dist);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setShadowDirectionalLightExtrusionDistance: %s", error.c_str());
}

// Ogre::SceneManager::getShadowDirectionalLightExtrusionDistance() const -> Ogre::Real  [OgreSceneManager.h:2639, exported]
int SceneManagerBinding::getShadowDirectionalLightExtrusionDistance(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getShadowDirectionalLightExtrusionDistance();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getShadowDirectionalLightExtrusionDistance: %s", error.c_str());
}

// Ogre::SceneManager::setShadowFarDistance(Ogre::Real distance) -> void  [OgreSceneManager.h:2656, exported]
int SceneManagerBinding::setShadowFarDistance(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real distance = (Ogre::Real)luaL_checknumber(L, 2);
        self->setShadowFarDistance(distance);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setShadowFarDistance: %s", error.c_str());
}

// Ogre::SceneManager::getShadowFarDistance() const -> Ogre::Real  [OgreSceneManager.h:2660, inline]
int SceneManagerBinding::getShadowFarDistance(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getShadowFarDistance();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getShadowFarDistance: %s", error.c_str());
}

// Ogre::SceneManager::getShadowFarDistanceSquared() const -> Ogre::Real  [OgreSceneManager.h:2662, inline]
int SceneManagerBinding::getShadowFarDistanceSquared(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getShadowFarDistanceSquared();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getShadowFarDistanceSquared: %s", error.c_str());
}

// Ogre::SceneManager::setShadowDirLightTextureOffset(Ogre::Real offset) -> void  [OgreSceneManager.h:2679, inline]
int SceneManagerBinding::setShadowDirLightTextureOffset(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real offset = (Ogre::Real)luaL_checknumber(L, 2);
        self->setShadowDirLightTextureOffset(offset);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setShadowDirLightTextureOffset: %s", error.c_str());
}

// Ogre::SceneManager::getShadowDirLightTextureOffset() const -> Ogre::Real  [OgreSceneManager.h:2683, inline]
int SceneManagerBinding::getShadowDirLightTextureOffset(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getShadowDirLightTextureOffset();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getShadowDirLightTextureOffset: %s", error.c_str());
}

// Ogre::SceneManager::setShadowTextureFadeStart(Ogre::Real fadeStart) -> void  [OgreSceneManager.h:2691, inline]
int SceneManagerBinding::setShadowTextureFadeStart(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real fadeStart = (Ogre::Real)luaL_checknumber(L, 2);
        self->setShadowTextureFadeStart(fadeStart);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setShadowTextureFadeStart: %s", error.c_str());
}

// Ogre::SceneManager::setShadowTextureFadeEnd(Ogre::Real fadeEnd) -> void  [OgreSceneManager.h:2700, inline]
int SceneManagerBinding::setShadowTextureFadeEnd(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real fadeEnd = (Ogre::Real)luaL_checknumber(L, 2);
        self->setShadowTextureFadeEnd(fadeEnd);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setShadowTextureFadeEnd: %s", error.c_str());
}

// Ogre::SceneManager::setShadowTextureCasterMaterial(const Ogre::String & name) -> void  [OgreSceneManager.h:2723, exported]
int SceneManagerBinding::setShadowTextureCasterMaterial(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->setShadowTextureCasterMaterial(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setShadowTextureCasterMaterial: %s", error.c_str());
}

// Ogre::SceneManager::setShadowCasterRenderBackFaces(bool bf) -> void  [OgreSceneManager.h:2735, inline]
int SceneManagerBinding::setShadowCasterRenderBackFaces(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool bf = lua_toboolean(L, 2) != 0;
        self->setShadowCasterRenderBackFaces(bf);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setShadowCasterRenderBackFaces: %s", error.c_str());
}

// Ogre::SceneManager::getShadowCasterRenderBackFaces() const -> bool  [OgreSceneManager.h:2740, inline]
int SceneManagerBinding::getShadowCasterRenderBackFaces(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getShadowCasterRenderBackFaces();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getShadowCasterRenderBackFaces: %s", error.c_str());
}

// Ogre::SceneManager::setLateMaterialResolving(bool isLate) -> void  [OgreSceneManager.h:2754, inline]
int SceneManagerBinding::setLateMaterialResolving(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool isLate = lua_toboolean(L, 2) != 0;
        self->setLateMaterialResolving(isLate);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setLateMaterialResolving: %s", error.c_str());
}

// Ogre::SceneManager::isLateMaterialResolving() const -> bool  [OgreSceneManager.h:2758, inline]
int SceneManagerBinding::isLateMaterialResolving(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isLateMaterialResolving();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::isLateMaterialResolving: %s", error.c_str());
}

// Ogre::SceneManager::hasStaticGeometry(const Ogre::String & name) const -> bool  [OgreSceneManager.h:2785, exported]
int SceneManagerBinding::hasStaticGeometry(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        bool result = self->hasStaticGeometry(name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::hasStaticGeometry: %s", error.c_str());
}

// Ogre::SceneManager::destroyStaticGeometry(const Ogre::String & name) -> void  [OgreSceneManager.h:2789, exported]
int SceneManagerBinding::destroyStaticGeometry(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->destroyStaticGeometry(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::destroyStaticGeometry: %s", error.c_str());
}

// Ogre::SceneManager::createInstanceManager(const Ogre::String & customName, const Ogre::String & meshName, const Ogre::String & groupName, Ogre::InstanceManager::InstancingTechnique technique, size_t numInstancesPerBatch, Ogre::uint16 flags = 0, unsigned short subMeshIdx = 0) -> Ogre::InstanceManager *  [OgreSceneManager.h:2811, exported]
int SceneManagerBinding::createInstanceManager(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String customName = luaL_checkstring(L, 2);
        Ogre::String meshName = luaL_checkstring(L, 3);
        Ogre::String groupName = luaL_checkstring(L, 4);
        Ogre::InstanceManager::InstancingTechnique technique = (Ogre::InstanceManager::InstancingTechnique)luaL_checkinteger(L, 5);
        size_t numInstancesPerBatch = (size_t)luaL_checkinteger(L, 6);
        if (argc >= 6)
        {
            Ogre::uint16 flags = (Ogre::uint16)luaL_checkinteger(L, 7);
            if (argc >= 7)
            {
                unsigned short subMeshIdx = (unsigned short)luaL_checkinteger(L, 8);
                Ogre::InstanceManager* result = self->createInstanceManager(customName, meshName, groupName, technique, numInstancesPerBatch, flags, subMeshIdx);
                pushObject<Ogre::InstanceManager>(L, result, InstanceManagerBinding::getMetatableName());
                return 1;
            }
            Ogre::InstanceManager* result = self->createInstanceManager(customName, meshName, groupName, technique, numInstancesPerBatch, flags);
            pushObject<Ogre::InstanceManager>(L, result, InstanceManagerBinding::getMetatableName());
            return 1;
        }
        Ogre::InstanceManager* result = self->createInstanceManager(customName, meshName, groupName, technique, numInstancesPerBatch);
        pushObject<Ogre::InstanceManager>(L, result, InstanceManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::createInstanceManager: %s", error.c_str());
}

// Ogre::SceneManager::getInstanceManager(Ogre::IdString name) const -> Ogre::InstanceManager *  [OgreSceneManager.h:2820, exported]
int SceneManagerBinding::getInstanceManager(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::IdString name;
        if (!IdStringBinding::read(L, 2, name)) return luaL_argerror(L, 2, "Ogre.IdString or string or number expected");
        Ogre::InstanceManager* result = self->getInstanceManager(name);
        pushObject<Ogre::InstanceManager>(L, result, InstanceManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getInstanceManager: %s", error.c_str());
}

// Ogre::SceneManager::hasInstanceManager(Ogre::IdString managerName) const -> bool  [OgreSceneManager.h:2823, exported]
int SceneManagerBinding::hasInstanceManager(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::IdString managerName;
        if (!IdStringBinding::read(L, 2, managerName)) return luaL_argerror(L, 2, "Ogre.IdString or string or number expected");
        bool result = self->hasInstanceManager(managerName);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::hasInstanceManager: %s", error.c_str());
}

// Ogre::SceneManager::destroyInstanceManager(Ogre::InstanceManager * instanceManager) -> void  [OgreSceneManager.h:2832, exported]
static int SceneManager_destroyInstanceManager_0(lua_State* L, Ogre::SceneManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::InstanceManager* instanceManager = checkObject<Ogre::InstanceManager>(L, 2, InstanceManagerBinding::getMetatableName());
        self->destroyInstanceManager(instanceManager);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::destroyInstanceManager: %s", error.c_str());
}

// Ogre::SceneManager::destroyInstanceManager(Ogre::IdString name) -> void  [OgreSceneManager.h:2831, exported]
static int SceneManager_destroyInstanceManager_1(lua_State* L, Ogre::SceneManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::IdString name;
        if (!IdStringBinding::read(L, 2, name)) return luaL_argerror(L, 2, "Ogre.IdString or string or number expected");
        self->destroyInstanceManager(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::destroyInstanceManager: %s", error.c_str());
}

// Overloads: destroyInstanceManager(Ogre.InstanceManager instanceManager) and destroyInstanceManager(IdString name).
int SceneManagerBinding::destroyInstanceManager(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::InstanceManager>(L, 2, InstanceManagerBinding::getMetatableName()) != nullptr) return SceneManager_destroyInstanceManager_0(L, self, argc);
    if (argc == 1 && testObject<Ogre::IdString>(L, 2, IdStringBinding::getMetatableName()) != nullptr) return SceneManager_destroyInstanceManager_1(L, self, argc);
    if (argc == 1 && (testObject<Ogre::IdString>(L, 2, IdStringBinding::getMetatableName()) != nullptr || lua_type(L, 2) == LUA_TSTRING || lua_type(L, 2) == LUA_TNUMBER)) return SceneManager_destroyInstanceManager_1(L, self, argc);
    return luaL_error(L, "Ogre::SceneManager::destroyInstanceManager: no matching overload; expected destroyInstanceManager(Ogre.InstanceManager instanceManager) or destroyInstanceManager(IdString name)");
}

// Ogre::SceneManager::getNumInstancesPerBatch(const Ogre::String & meshName, const Ogre::String & groupName, const Ogre::String & materialName, Ogre::InstanceManager::InstancingTechnique technique, size_t numInstancesPerBatch, Ogre::uint16 flags = 0, unsigned short subMeshIdx = 0) -> size_t  [OgreSceneManager.h:2848, exported]
int SceneManagerBinding::getNumInstancesPerBatch(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String meshName = luaL_checkstring(L, 2);
        Ogre::String groupName = luaL_checkstring(L, 3);
        Ogre::String materialName = luaL_checkstring(L, 4);
        Ogre::InstanceManager::InstancingTechnique technique = (Ogre::InstanceManager::InstancingTechnique)luaL_checkinteger(L, 5);
        size_t numInstancesPerBatch = (size_t)luaL_checkinteger(L, 6);
        if (argc >= 6)
        {
            Ogre::uint16 flags = (Ogre::uint16)luaL_checkinteger(L, 7);
            if (argc >= 7)
            {
                unsigned short subMeshIdx = (unsigned short)luaL_checkinteger(L, 8);
                size_t result = self->getNumInstancesPerBatch(meshName, groupName, materialName, technique, numInstancesPerBatch, flags, subMeshIdx);
                lua_pushinteger(L, (lua_Integer)result);
                return 1;
            }
            size_t result = self->getNumInstancesPerBatch(meshName, groupName, materialName, technique, numInstancesPerBatch, flags);
            lua_pushinteger(L, (lua_Integer)result);
            return 1;
        }
        size_t result = self->getNumInstancesPerBatch(meshName, groupName, materialName, technique, numInstancesPerBatch);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getNumInstancesPerBatch: %s", error.c_str());
}

// Ogre::SceneManager::createInstancedEntity(const Ogre::String & materialName, const Ogre::String & managerName) -> Ogre::InstancedEntity *  [OgreSceneManager.h:2865, exported]
int SceneManagerBinding::createInstancedEntity(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String materialName = luaL_checkstring(L, 2);
        Ogre::String managerName = luaL_checkstring(L, 3);
        Ogre::InstancedEntity* result = self->createInstancedEntity(materialName, managerName);
        pushObject<Ogre::InstancedEntity>(L, result, InstancedEntityBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::createInstancedEntity: %s", error.c_str());
}

// Ogre::SceneManager::destroyInstancedEntity(Ogre::InstancedEntity * instancedEntity) -> void  [OgreSceneManager.h:2872, exported]
int SceneManagerBinding::destroyInstancedEntity(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::InstancedEntity* instancedEntity = checkObject<Ogre::InstancedEntity>(L, 2, InstancedEntityBinding::getMetatableName());
        self->destroyInstancedEntity(instancedEntity);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::destroyInstancedEntity: %s", error.c_str());
}

// Ogre::SceneManager::createMovableObject(const Ogre::String & typeName, Ogre::ObjectMemoryManager * objectMemMgr, const Ogre::NameValuePairList * params = 0) -> Ogre::MovableObject *  [OgreSceneManager.h:2884, exported, args 2]
int SceneManagerBinding::createMovableObject(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String typeName = luaL_checkstring(L, 2);
        Ogre::ObjectMemoryManager* objectMemMgr = checkObject<Ogre::ObjectMemoryManager>(L, 3, ObjectMemoryManagerBinding::getMetatableName());
        Ogre::MovableObject* result = self->createMovableObject(typeName, objectMemMgr);
        OgreBindings::pushMovableObject(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::createMovableObject: %s", error.c_str());
}

// Ogre::SceneManager::hasMovableObject(Ogre::MovableObject * m) -> bool  [OgreSceneManager.h:2890, exported]
int SceneManagerBinding::hasMovableObject(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::MovableObject* m = checkObject<Ogre::MovableObject>(L, 2, MovableObjectBinding::getMetatableName());
        bool result = self->hasMovableObject(m);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::hasMovableObject: %s", error.c_str());
}

// Ogre::SceneManager::destroyMovableObject(Ogre::MovableObject * m) -> void  [OgreSceneManager.h:2902, exported]
static int SceneManager_destroyMovableObject_0(lua_State* L, Ogre::SceneManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::MovableObject* m = checkObject<Ogre::MovableObject>(L, 2, MovableObjectBinding::getMetatableName());
        self->destroyMovableObject(m);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::destroyMovableObject: %s", error.c_str());
}

// Ogre::SceneManager::destroyMovableObject(Ogre::MovableObject * m, const Ogre::String & typeName) -> void  [OgreSceneManager.h:2896, exported]
static int SceneManager_destroyMovableObject_1(lua_State* L, Ogre::SceneManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::MovableObject* m = checkObject<Ogre::MovableObject>(L, 2, MovableObjectBinding::getMetatableName());
        Ogre::String typeName = luaL_checkstring(L, 3);
        self->destroyMovableObject(m, typeName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::destroyMovableObject: %s", error.c_str());
}

// Overloads: destroyMovableObject(Ogre.MovableObject m) and destroyMovableObject(Ogre.MovableObject m, string typeName).
int SceneManagerBinding::destroyMovableObject(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::MovableObject>(L, 2, MovableObjectBinding::getMetatableName()) != nullptr) return SceneManager_destroyMovableObject_0(L, self, argc);
    if (argc == 2 && testObject<Ogre::MovableObject>(L, 2, MovableObjectBinding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TSTRING) return SceneManager_destroyMovableObject_1(L, self, argc);
    return luaL_error(L, "Ogre::SceneManager::destroyMovableObject: no matching overload; expected destroyMovableObject(Ogre.MovableObject m) or destroyMovableObject(Ogre.MovableObject m, string typeName)");
}

// Ogre::SceneManager::injectMovableObject(Ogre::MovableObject * m) -> void  [OgreSceneManager.h:2925, exported]
int SceneManagerBinding::injectMovableObject(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::MovableObject* m = checkObject<Ogre::MovableObject>(L, 2, MovableObjectBinding::getMetatableName());
        self->injectMovableObject(m);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::injectMovableObject: %s", error.c_str());
}

// Ogre::SceneManager::extractMovableObject(Ogre::MovableObject * m) -> void  [OgreSceneManager.h:2932, exported]
int SceneManagerBinding::extractMovableObject(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::MovableObject* m = checkObject<Ogre::MovableObject>(L, 2, MovableObjectBinding::getMetatableName());
        self->extractMovableObject(m);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::extractMovableObject: %s", error.c_str());
}

// Ogre::SceneManager::extractAllMovableObjectsByType(const Ogre::String & typeName) -> void  [OgreSceneManager.h:2939, exported]
int SceneManagerBinding::extractAllMovableObjectsByType(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String typeName = luaL_checkstring(L, 2);
        self->extractAllMovableObjectsByType(typeName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::extractAllMovableObjectsByType: %s", error.c_str());
}

// Ogre::SceneManager::setVisibilityMask(Ogre::uint32 vmask) -> void  [OgreSceneManager.h:2947, inline]
int SceneManagerBinding::setVisibilityMask(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 vmask = (Ogre::uint32)luaL_checkinteger(L, 2);
        self->setVisibilityMask(vmask);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setVisibilityMask: %s", error.c_str());
}

// Ogre::SceneManager::getVisibilityMask() const -> Ogre::uint32  [OgreSceneManager.h:2953, inline]
int SceneManagerBinding::getVisibilityMask(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getVisibilityMask();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getVisibilityMask: %s", error.c_str());
}

// Ogre::SceneManager::setFindVisibleObjects(bool find) -> void  [OgreSceneManager.h:2966, inline]
int SceneManagerBinding::setFindVisibleObjects(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool find = lua_toboolean(L, 2) != 0;
        self->setFindVisibleObjects(find);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setFindVisibleObjects: %s", error.c_str());
}

// Ogre::SceneManager::getFindVisibleObjects() -> bool  [OgreSceneManager.h:2971, inline]
int SceneManagerBinding::getFindVisibleObjects(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getFindVisibleObjects();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getFindVisibleObjects: %s", error.c_str());
}

// Ogre::SceneManager::setNormaliseNormalsOnScale(bool n) -> void  [OgreSceneManager.h:2981, inline]
int SceneManagerBinding::setNormaliseNormalsOnScale(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool n = lua_toboolean(L, 2) != 0;
        self->setNormaliseNormalsOnScale(n);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setNormaliseNormalsOnScale: %s", error.c_str());
}

// Ogre::SceneManager::getNormaliseNormalsOnScale() const -> bool  [OgreSceneManager.h:2986, inline]
int SceneManagerBinding::getNormaliseNormalsOnScale(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getNormaliseNormalsOnScale();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getNormaliseNormalsOnScale: %s", error.c_str());
}

// Ogre::SceneManager::setFlipCullingOnNegativeScale(bool n) -> void  [OgreSceneManager.h:2996, inline]
int SceneManagerBinding::setFlipCullingOnNegativeScale(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool n = lua_toboolean(L, 2) != 0;
        self->setFlipCullingOnNegativeScale(n);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setFlipCullingOnNegativeScale: %s", error.c_str());
}

// Ogre::SceneManager::getFlipCullingOnNegativeScale() const -> bool  [OgreSceneManager.h:3001, inline]
int SceneManagerBinding::getFlipCullingOnNegativeScale(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getFlipCullingOnNegativeScale();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getFlipCullingOnNegativeScale: %s", error.c_str());
}

// Ogre::SceneManager::getDestinationRenderSystem() -> Ogre::RenderSystem *  [OgreSceneManager.h:3095, exported]
int SceneManagerBinding::getDestinationRenderSystem(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::RenderSystem* result = self->getDestinationRenderSystem();
        pushObject<Ogre::RenderSystem>(L, result, RenderSystemBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getDestinationRenderSystem: %s", error.c_str());
}

// Ogre::SceneManager::getCurrentViewport() const -> Ogre::Viewport *  [OgreSceneManager.h:3099, inline]
int SceneManagerBinding::getCurrentViewport(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Viewport* result = self->getCurrentViewport();
        pushObject<Ogre::Viewport>(L, result, ViewportBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getCurrentViewport: %s", error.c_str());
}

// Ogre::SceneManager::getCameraInProgress() const -> Ogre::Camera *  [OgreSceneManager.h:3103, inline]
int SceneManagerBinding::getCameraInProgress(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Camera* result = self->getCameraInProgress();
        pushObject<Ogre::Camera>(L, result, CameraBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getCameraInProgress: %s", error.c_str());
}

// Ogre::SceneManager::getCurrentCastersBox() const -> const Ogre::AxisAlignedBox &  [OgreSceneManager.h:3112, exported]
int SceneManagerBinding::getCurrentCastersBox(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::AxisAlignedBox& result = self->getCurrentCastersBox();
        pushValue<Ogre::AxisAlignedBox>(L, result, AxisAlignedBoxBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getCurrentCastersBox: %s", error.c_str());
}

// Ogre::SceneManager::getMinMaxDepthRange(const Ogre::Frustum * shadowMapCamera, Ogre::Real & outMin, Ogre::Real & outMax) const -> void  [OgreSceneManager.h:3118, exported]
int SceneManagerBinding::getMinMaxDepthRange(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Frustum* shadowMapCamera = checkObject<Ogre::Frustum>(L, 2, FrustumBinding::getMetatableName());
        Ogre::Real outMin = 0;
        Ogre::Real outMax = 0;
        self->getMinMaxDepthRange(shadowMapCamera, outMin, outMax);
        lua_pushnumber(L, (lua_Number)outMin);
        lua_pushnumber(L, (lua_Number)outMax);
        return 2;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getMinMaxDepthRange: %s", error.c_str());
}

// Ogre::SceneManager::setRelativeOrigin(const Ogre::Vector3 & relativeOrigin, bool bPermanent) -> void  [OgreSceneManager.h:3152, exported]
int SceneManagerBinding::setRelativeOrigin(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 relativeOrigin;
        checkVector3(L, 2, relativeOrigin);
        bool bPermanent = lua_toboolean(L, 3) != 0;
        self->setRelativeOrigin(relativeOrigin, bPermanent);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::setRelativeOrigin: %s", error.c_str());
}

// Ogre::SceneManager::getRelativeOrigin() const -> Ogre::Vector3  [OgreSceneManager.h:3155, exported]
int SceneManagerBinding::getRelativeOrigin(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Vector3 result = self->getRelativeOrigin();
        pushVector3(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::getRelativeOrigin: %s", error.c_str());
}

// Ogre::SceneManager::waitForPendingUserScalableTask() -> void  [OgreSceneManager.h:3225, exported]
int SceneManagerBinding::waitForPendingUserScalableTask(lua_State* L)
{
    Ogre::SceneManager* self = SceneManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->waitForPendingUserScalableTask();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SceneManager::waitForPendingUserScalableTask: %s", error.c_str());
}

// Statics and constructors

static int SceneManager_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "QUERY_ENTITY_DEFAULT_MASK") == 0)
    {
        lua_pushinteger(L, (lua_Integer)Ogre::SceneManager::QUERY_ENTITY_DEFAULT_MASK);
        return 1;
    }
    if (strcmp(key, "QUERY_FX_DEFAULT_MASK") == 0)
    {
        lua_pushinteger(L, (lua_Integer)Ogre::SceneManager::QUERY_FX_DEFAULT_MASK);
        return 1;
    }
    if (strcmp(key, "QUERY_STATICGEOMETRY_DEFAULT_MASK") == 0)
    {
        lua_pushinteger(L, (lua_Integer)Ogre::SceneManager::QUERY_STATICGEOMETRY_DEFAULT_MASK);
        return 1;
    }
    if (strcmp(key, "QUERY_LIGHT_DEFAULT_MASK") == 0)
    {
        lua_pushinteger(L, (lua_Integer)Ogre::SceneManager::QUERY_LIGHT_DEFAULT_MASK);
        return 1;
    }
    if (strcmp(key, "QUERY_FRUSTUM_DEFAULT_MASK") == 0)
    {
        lua_pushinteger(L, (lua_Integer)Ogre::SceneManager::QUERY_FRUSTUM_DEFAULT_MASK);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 917: Ogre::SceneManager::RenderContext * _pauseRendering(...) - internal API (underscore prefix)
  line 921: void _resumeRendering(...) - internal API (underscore prefix)
  line 1231: void destroyAllCameras(...) - owned by the game's startup and shutdown
  line 1245: const Ogre::LightListInfo & getGlobalLightList(...) - returns unbound Ogre type Ogre::LightListInfo (tier 3)
  line 1249: const Ogre::PlaneList & getLightClippingPlanes(...) - unsupported return type (Ogre::PlaneList)
  line 1253: const Ogre::RealRect & getLightScissorRect(...) - returns unbound Ogre type Ogre::RealRect (tier 3)
  line 1262: void destroyAllLights(...) - owned by the game's startup and shutdown
  line 1269: Ogre::SceneNode * _createSceneNode(...) - internal API (underscore prefix)
  line 1344: Ogre::ObjectMemoryManager & _getEntityMemoryManager(...) - internal API (underscore prefix)
  line 1397: void destroyAllEntities(...) - owned by the game's startup and shutdown
  line 1407: void _addCompositorTexture(...) - internal API (underscore prefix)
  line 1413: void _removeCompositorTextures(...) - internal API (underscore prefix)
  line 1416: Ogre::SkeletonInstance * createSkeletonInstance(...) - returns unbound Ogre type Ogre::SkeletonInstance (tier 3)
  line 1418: void destroySkeletonInstance(...) - returns unbound Ogre type Ogre::SkeletonInstance (tier 3)
  line 1429: void destroyAllManualObjects(...) - owned by the game's startup and shutdown
  line 1433: Ogre::BillboardChain * createBillboardChain(...) - returns unbound Ogre type Ogre::BillboardChain (tier 3)
  line 1436: void destroyBillboardChain(...) - returns unbound Ogre type Ogre::BillboardChain (tier 3)
  line 1439: void destroyAllBillboardChains(...) - owned by the game's startup and shutdown
  line 1443: Ogre::RibbonTrail * createRibbonTrail(...) - returns unbound Ogre type Ogre::RibbonTrail (tier 3)
  line 1446: void destroyRibbonTrail(...) - returns unbound Ogre type Ogre::RibbonTrail (tier 3)
  line 1449: void destroyAllRibbonTrails(...) - owned by the game's startup and shutdown
  line 1469: Ogre::ParticleSystem * createParticleSystem(...) - returns unbound Ogre type Ogre::ParticleSystem (tier 3)
  line 1487: Ogre::ParticleSystem * createParticleSystem(...) - returns unbound Ogre type Ogre::ParticleSystem (tier 3)
  line 1492: void destroyParticleSystem(...) - returns unbound Ogre type Ogre::ParticleSystem (tier 3)
  line 1495: void destroyAllParticleSystems(...) - owned by the game's startup and shutdown
  line 1502: void clearScene(...) - owned by the game's startup and shutdown
  line 1556: void prepareWorldGeometry(...) - unsupported arg type (Ogre::DataStreamPtr)
  line 1588: void setWorldGeometry(...) - unsupported arg type (Ogre::DataStreamPtr)
  line 1618: size_t estimateWorldGeometry(...) - unsupported arg type (Ogre::DataStreamPtr)
  line 1636: Ogre::ViewPoint getSuggestedViewpoint(...) - returns unbound Ogre type Ogre::ViewPoint (tier 3)
  line 1651: bool setOption(...) - raw pointer argument or return
  line 1667: bool getOption(...) - raw pointer argument or return
  line 1696: bool getOptionValues(...) - unsupported arg type (Ogre::StringVector)
  line 1705: bool getOptionKeys(...) - unsupported arg type (Ogre::StringVector)
  line 1709: Ogre::VisibleObjectsPerThreadArray & _getTmpVisibleObjectsList(...) - internal API (underscore prefix)
  line 1761: void updateAllBounds(...) - unsupported arg type (Ogre::SceneManager::ObjectMemoryManagerVec)
  line 1769: void updateSceneGraph(...) - re-enters render loop
  line 1775: void _applySceneAnimations(...) - internal API (underscore prefix)
  line 1779: void _renderVisibleObjects(...) - internal API (underscore prefix)
  line 1790: void _cullPhase01(...) - internal API (underscore prefix)
  line 1811: void _renderPhase02(...) - re-enters render loop
  line 1817: void _queueSkiesForRendering(...) - internal API (underscore prefix)
  line 1829: void _setDestinationRenderSystem(...) - internal API (underscore prefix)
  line 1831: void _setViewport(...) - internal API (underscore prefix)
  line 1935: void _setSkyPlane(...) - internal API (underscore prefix)
  line 1952: const Ogre::SceneManager::SkyPlaneGenParameters & getSkyPlaneGenParameters(...) - returns unbound Ogre type Ogre::SceneManager::SkyPlaneGenParameters (tier 3)
  line 2032: void _setSkyBox(...) - internal API (underscore prefix)
  line 2047: const Ogre::SceneManager::SkyBoxGenParameters & getSkyBoxGenParameters(...) - returns unbound Ogre type Ogre::SceneManager::SkyBoxGenParameters (tier 3)
  line 2157: void _setSkyDome(...) - internal API (underscore prefix)
  line 2174: const Ogre::SceneManager::SkyDomeGenParameters & getSkyDomeGenParameters(...) - returns unbound Ogre type Ogre::SceneManager::SkyDomeGenParameters (tier 3)
  line 2240: Ogre::BillboardSet * createBillboardSet(...) - returns unbound Ogre type Ogre::BillboardSet (tier 3)
  line 2248: void destroyBillboardSet(...) - returns unbound Ogre type Ogre::BillboardSet (tier 3)
  line 2259: void destroyAllBillboardSets(...) - owned by the game's startup and shutdown
  line 2310: void destroyAllAnimations(...) - owned by the game's startup and shutdown
  line 2357: void destroyAllAnimationStates(...) - owned by the game's startup and shutdown
  line 2382: void manualRender(...) - returns unbound Ogre type Ogre::RenderOperation (tier 3)
  line 2405: void manualRender(...) - returns unbound Ogre type Ogre::Renderable (tier 3)
  line 2424: void addRenderQueueListener(...) - requires a C++ listener implementation
  line 2427: void removeRenderQueueListener(...) - requires a C++ listener implementation
  line 2431: void addRenderObjectListener(...) - requires a C++ listener implementation
  line 2433: void removeRenderObjectListener(...) - requires a C++ listener implementation
  line 2509: void _addAutotrackingSceneNode(...) - internal API (underscore prefix)
  line 2511: void _removeAutotrackingSceneNode(...) - internal API (underscore prefix)
  line 2527: Ogre::AxisAlignedBoxSceneQuery * createAABBQuery(...) - returns unbound Ogre type Ogre::AxisAlignedBoxSceneQuery (tier 3)
  line 2541: Ogre::SphereSceneQuery * createSphereQuery(...) - returns unbound Ogre type Ogre::SphereSceneQuery (tier 3)
  line 2554: Ogre::PlaneBoundedVolumeListSceneQuery * createPlaneBoundedVolumeQuery(...) - returns unbound Ogre type Ogre::PlaneBoundedVolumeListSceneQuery (tier 3)
  line 2570: Ogre::RaySceneQuery * createRayQuery(...) - returns unbound Ogre type Ogre::RaySceneQuery (tier 3)
  line 2583: Ogre::IntersectionSceneQuery * createIntersectionQuery(...) - returns unbound Ogre type Ogre::IntersectionSceneQuery (tier 3)
  line 2586: void destroyQuery(...) - returns unbound Ogre type Ogre::SceneQuery (tier 3)
  line 2593: Ogre::SceneManager::CameraIterator getCameraIterator(...) - Ogre iterator type
  line 2598: const Ogre::SceneManager::CameraList & getCameras(...) - unsupported return type (Ogre::SceneManager::CameraList)
  line 2600: Ogre::SceneManager::AnimationIterator getAnimationIterator(...) - Ogre iterator type
  line 2605: const Ogre::SceneManager::AnimationList & getAnimations(...) - unsupported return type (Ogre::SceneManager::AnimationList)
  line 2607: Ogre::AnimationStateIterator getAnimationStateIterator(...) - Ogre iterator type
  line 2742: void _setCurrentShadowNode(...) - internal API (underscore prefix)
  line 2747: void _setActiveCompositorChain(...) - internal API (underscore prefix)
  line 2761: CompositorChain * _getActiveCompositorChain(...) - internal API (underscore prefix)
  line 2765: void addListener(...) - requires a C++ listener implementation
  line 2768: void removeListener(...) - requires a C++ listener implementation
  line 2779: Ogre::StaticGeometry * createStaticGeometry(...) - returns unbound Ogre type Ogre::StaticGeometry (tier 3)
  line 2783: Ogre::StaticGeometry * getStaticGeometry(...) - returns unbound Ogre type Ogre::StaticGeometry (tier 3)
  line 2787: void destroyStaticGeometry(...) - returns unbound Ogre type Ogre::StaticGeometry (tier 3)
  line 2791: void destroyAllStaticGeometry(...) - owned by the game's startup and shutdown
  line 2834: void destroyAllInstanceManagers(...) - owned by the game's startup and shutdown
  line 2904: void destroyAllMovableObjectsByType(...) - owned by the game's startup and shutdown
  line 2906: void destroyAllMovableObjects(...) - owned by the game's startup and shutdown
  line 2913: Ogre::SceneManager::MovableObjectIterator getMovableObjectIterator(...) - Ogre iterator type
  line 2958: Ogre::uint32 _getCombinedVisibilityMask(...) - internal API (underscore prefix)
  line 3011: void _injectRenderWithPass(...) - internal API (underscore prefix)
  line 3033: void _suppressRenderStateChanges(...) - internal API (underscore prefix)
  line 3038: bool _areRenderStateChangesSuppressed(...) - internal API (underscore prefix)
  line 3053: const Ogre::Pass * _setPass(...) - internal API (underscore prefix)
  line 3063: void _markGpuParamsDirty(...) - internal API (underscore prefix)
  line 3068: void _renderQueueGroupObjects(...) - internal API (underscore prefix)
  line 3086: void setQueuedRenderableVisitor(...) - returns unbound Ogre type Ogre::SceneManager::SceneMgrQueuedRenderableVisitor (tier 3)
  line 3089: Ogre::SceneManager::SceneMgrQueuedRenderableVisitor * getQueuedRenderableVisitor(...) - returns unbound Ogre type Ogre::SceneManager::SceneMgrQueuedRenderableVisitor (tier 3)
  line 3105: Ogre::AxisAlignedBox _calculateCurrentCastersBox(...) - internal API (underscore prefix)
  line 3170: void addLodListener(...) - requires a C++ listener implementation
  line 3177: void removeLodListener(...) - requires a C++ listener implementation
  line 3180: void _notifyMovableObjectLodChanged(...) - internal API (underscore prefix)
  line 3183: void _notifyEntityMeshLodChanged(...) - internal API (underscore prefix)
  line 3186: void _notifyEntityMaterialLodChanged(...) - internal API (underscore prefix)
  line 3189: void _handleLodEvents(...) - internal API (underscore prefix)
  line 3191: void _setCurrentRenderStage(...) - internal API (underscore prefix)
  line 3192: Ogre::SceneManager::IlluminationRenderStage _getCurrentRenderStage(...) - internal API (underscore prefix)
  line 3219: void executeUserScalableTask(...) - returns unbound Ogre type UniformScalableTask (tier 3)
  line 3230: unsigned long _updateWorkerThread(...) - internal API (underscore prefix)
  line 2884: Ogre::MovableObject * createMovableObject(...) - unsupported arg type (Ogre::NameValuePairList)
*/

/*
Skipped properties needing manual binding:
  line 1166: sceneGraphMutex (boost::recursive_mutex) - unsupported type
*/

// Registration

int SceneManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.SceneManager", (void*)getInstance(L, 1));
}

void SceneManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", SceneManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getName", SceneManagerBinding::getName },
        { "getTypeName", SceneManagerBinding::getTypeName },
        { "getNumWorkerThreads", SceneManagerBinding::getNumWorkerThreads },
        { "createCamera", SceneManagerBinding::createCamera },
        { "findCamera", SceneManagerBinding::findCamera },
        { "findCameraNoThrow", SceneManagerBinding::findCameraNoThrow },
        { "destroyCamera", SceneManagerBinding::destroyCamera },
        { "createLight", SceneManagerBinding::createLight },
        { "clearFrameData", SceneManagerBinding::clearFrameData },
        { "destroyLight", SceneManagerBinding::destroyLight },
        { "createSceneNode", SceneManagerBinding::createSceneNode },
        { "destroySceneNode", SceneManagerBinding::destroySceneNode },
        { "getRootSceneNode", SceneManagerBinding::getRootSceneNode },
        { "getSceneNode", SceneManagerBinding::getSceneNode },
        { "registerSceneNodeListener", SceneManagerBinding::registerSceneNodeListener },
        { "unregisterSceneNodeListener", SceneManagerBinding::unregisterSceneNodeListener },
        { "createEntity", SceneManagerBinding::createEntity },
        { "destroyEntity", SceneManagerBinding::destroyEntity },
        { "getNumCompositorTextures", SceneManagerBinding::getNumCompositorTextures },
        { "createManualObject", SceneManagerBinding::createManualObject },
        { "destroyManualObject", SceneManagerBinding::destroyManualObject },
        { "setAmbientLight", SceneManagerBinding::setAmbientLight },
        { "getAmbientLight", SceneManagerBinding::getAmbientLight },
        { "prepareWorldGeometry", SceneManagerBinding::prepareWorldGeometry },
        { "setWorldGeometry", SceneManagerBinding::setWorldGeometry },
        { "estimateWorldGeometry", SceneManagerBinding::estimateWorldGeometry },
        { "hasOption", SceneManagerBinding::hasOption },
        { "getInstancingThreadedCullingMethod", SceneManagerBinding::getInstancingThreadedCullingMethod },
        { "notifyStaticAabbDirty", SceneManagerBinding::notifyStaticAabbDirty },
        { "notifyStaticDirty", SceneManagerBinding::notifyStaticDirty },
        { "updateAllAnimations", SceneManagerBinding::updateAllAnimations },
        { "updateAllTransforms", SceneManagerBinding::updateAllTransforms },
        { "updateAllLods", SceneManagerBinding::updateAllLods },
        { "setSkyPlane", SceneManagerBinding::setSkyPlane },
        { "setSkyPlaneEnabled", SceneManagerBinding::setSkyPlaneEnabled },
        { "isSkyPlaneEnabled", SceneManagerBinding::isSkyPlaneEnabled },
        { "getSkyPlaneNode", SceneManagerBinding::getSkyPlaneNode },
        { "setSkyBox", SceneManagerBinding::setSkyBox },
        { "setSkyBoxEnabled", SceneManagerBinding::setSkyBoxEnabled },
        { "isSkyBoxEnabled", SceneManagerBinding::isSkyBoxEnabled },
        { "getSkyBoxNode", SceneManagerBinding::getSkyBoxNode },
        { "setSkyDome", SceneManagerBinding::setSkyDome },
        { "setSkyDomeEnabled", SceneManagerBinding::setSkyDomeEnabled },
        { "isSkyDomeEnabled", SceneManagerBinding::isSkyDomeEnabled },
        { "getSkyDomeNode", SceneManagerBinding::getSkyDomeNode },
        { "setFog", SceneManagerBinding::setFog },
        { "getFogMode", SceneManagerBinding::getFogMode },
        { "getFogColour", SceneManagerBinding::getFogColour },
        { "getFogStart", SceneManagerBinding::getFogStart },
        { "getFogEnd", SceneManagerBinding::getFogEnd },
        { "getFogDensity", SceneManagerBinding::getFogDensity },
        { "setDisplaySceneNodes", SceneManagerBinding::setDisplaySceneNodes },
        { "getDisplaySceneNodes", SceneManagerBinding::getDisplaySceneNodes },
        { "createAnimation", SceneManagerBinding::createAnimation },
        { "getAnimation", SceneManagerBinding::getAnimation },
        { "hasAnimation", SceneManagerBinding::hasAnimation },
        { "destroyAnimation", SceneManagerBinding::destroyAnimation },
        { "createAnimationState", SceneManagerBinding::createAnimationState },
        { "getAnimationState", SceneManagerBinding::getAnimationState },
        { "hasAnimationState", SceneManagerBinding::hasAnimationState },
        { "destroyAnimationState", SceneManagerBinding::destroyAnimationState },
        { "getRenderQueue", SceneManagerBinding::getRenderQueue },
        { "addSpecialCaseRenderQueue", SceneManagerBinding::addSpecialCaseRenderQueue },
        { "removeSpecialCaseRenderQueue", SceneManagerBinding::removeSpecialCaseRenderQueue },
        { "clearSpecialCaseRenderQueues", SceneManagerBinding::clearSpecialCaseRenderQueues },
        { "setSpecialCaseRenderQueueMode", SceneManagerBinding::setSpecialCaseRenderQueueMode },
        { "getSpecialCaseRenderQueueMode", SceneManagerBinding::getSpecialCaseRenderQueueMode },
        { "isRenderQueueToBeProcessed", SceneManagerBinding::isRenderQueueToBeProcessed },
        { "setWorldGeometryRenderQueue", SceneManagerBinding::setWorldGeometryRenderQueue },
        { "getWorldGeometryRenderQueue", SceneManagerBinding::getWorldGeometryRenderQueue },
        { "showBoundingBoxes", SceneManagerBinding::showBoundingBoxes },
        { "getShowBoundingBoxes", SceneManagerBinding::getShowBoundingBoxes },
        { "setShadowColour", SceneManagerBinding::setShadowColour },
        { "getShadowColour", SceneManagerBinding::getShadowColour },
        { "setShadowDirectionalLightExtrusionDistance", SceneManagerBinding::setShadowDirectionalLightExtrusionDistance },
        { "getShadowDirectionalLightExtrusionDistance", SceneManagerBinding::getShadowDirectionalLightExtrusionDistance },
        { "setShadowFarDistance", SceneManagerBinding::setShadowFarDistance },
        { "getShadowFarDistance", SceneManagerBinding::getShadowFarDistance },
        { "getShadowFarDistanceSquared", SceneManagerBinding::getShadowFarDistanceSquared },
        { "setShadowDirLightTextureOffset", SceneManagerBinding::setShadowDirLightTextureOffset },
        { "getShadowDirLightTextureOffset", SceneManagerBinding::getShadowDirLightTextureOffset },
        { "setShadowTextureFadeStart", SceneManagerBinding::setShadowTextureFadeStart },
        { "setShadowTextureFadeEnd", SceneManagerBinding::setShadowTextureFadeEnd },
        { "setShadowTextureCasterMaterial", SceneManagerBinding::setShadowTextureCasterMaterial },
        { "setShadowCasterRenderBackFaces", SceneManagerBinding::setShadowCasterRenderBackFaces },
        { "getShadowCasterRenderBackFaces", SceneManagerBinding::getShadowCasterRenderBackFaces },
        { "setLateMaterialResolving", SceneManagerBinding::setLateMaterialResolving },
        { "isLateMaterialResolving", SceneManagerBinding::isLateMaterialResolving },
        { "hasStaticGeometry", SceneManagerBinding::hasStaticGeometry },
        { "destroyStaticGeometry", SceneManagerBinding::destroyStaticGeometry },
        { "createInstanceManager", SceneManagerBinding::createInstanceManager },
        { "getInstanceManager", SceneManagerBinding::getInstanceManager },
        { "hasInstanceManager", SceneManagerBinding::hasInstanceManager },
        { "destroyInstanceManager", SceneManagerBinding::destroyInstanceManager },
        { "getNumInstancesPerBatch", SceneManagerBinding::getNumInstancesPerBatch },
        { "createInstancedEntity", SceneManagerBinding::createInstancedEntity },
        { "destroyInstancedEntity", SceneManagerBinding::destroyInstancedEntity },
        { "createMovableObject", SceneManagerBinding::createMovableObject },
        { "hasMovableObject", SceneManagerBinding::hasMovableObject },
        { "destroyMovableObject", SceneManagerBinding::destroyMovableObject },
        { "injectMovableObject", SceneManagerBinding::injectMovableObject },
        { "extractMovableObject", SceneManagerBinding::extractMovableObject },
        { "extractAllMovableObjectsByType", SceneManagerBinding::extractAllMovableObjectsByType },
        { "setVisibilityMask", SceneManagerBinding::setVisibilityMask },
        { "getVisibilityMask", SceneManagerBinding::getVisibilityMask },
        { "setFindVisibleObjects", SceneManagerBinding::setFindVisibleObjects },
        { "getFindVisibleObjects", SceneManagerBinding::getFindVisibleObjects },
        { "setNormaliseNormalsOnScale", SceneManagerBinding::setNormaliseNormalsOnScale },
        { "getNormaliseNormalsOnScale", SceneManagerBinding::getNormaliseNormalsOnScale },
        { "setFlipCullingOnNegativeScale", SceneManagerBinding::setFlipCullingOnNegativeScale },
        { "getFlipCullingOnNegativeScale", SceneManagerBinding::getFlipCullingOnNegativeScale },
        { "getDestinationRenderSystem", SceneManagerBinding::getDestinationRenderSystem },
        { "getCurrentViewport", SceneManagerBinding::getCurrentViewport },
        { "getCameraInProgress", SceneManagerBinding::getCameraInProgress },
        { "getCurrentCastersBox", SceneManagerBinding::getCurrentCastersBox },
        { "getMinMaxDepthRange", SceneManagerBinding::getMinMaxDepthRange },
        { "setRelativeOrigin", SceneManagerBinding::setRelativeOrigin },
        { "getRelativeOrigin", SceneManagerBinding::getRelativeOrigin },
        { "waitForPendingUserScalableTask", SceneManagerBinding::waitForPendingUserScalableTask },
        { 0, 0 }
    };

    registerClass(
        L,
        SceneManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, SceneManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.SceneManager");
    lua_newtable(L);
    lua_pushcfunction(L, SceneManager_class_index);
    lua_setfield(L, -2, "__index");
    lua_setmetatable(L, -2);
    lua_pop(L, 1);
}

} // namespace KenshiLua
