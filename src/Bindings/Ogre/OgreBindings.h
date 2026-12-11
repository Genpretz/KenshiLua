#pragma once
// Hand-written support for the generated Ogre bindings in this directory: the registration entry
// point defined by the generated Register.cpp, the downcast registries used when an engine pointer
// is pushed through a base type, the index checks binding.toml's before_call entries run, and the
// hook Register.cpp calls after every generated class.

struct lua_State;

namespace Ogre
{
    class InstancedEntity;
    class MovableObject;
    class Node;
    class Resource;
}

namespace KenshiLua
{
namespace OgreBindings
{
    // Generated (Register.cpp): registers every Ogre class, the enums and the inheritance links,
    // then calls registerManual_Ogre. LuaBindings::registerAll calls it before the container
    // catalog and the Kenshi classes so their element pushes and parents can resolve Ogre metatables.
    void registerAll(lua_State* L);

    // Push an engine pointer with the most-derived registered metatable, or nil for null.
    // MovableObject* is resolved through getMovableType(), Node* through dynamic_cast to SceneNode,
    // Resource* through its creator's getResourceType(). Unknown type names fall back to the base
    // metatable and are logged once.
    void pushMovableObject(lua_State* L, Ogre::MovableObject* object);
    void pushNode(lua_State* L, Ogre::Node* node);
    void pushResource(lua_State* L, Ogre::Resource* resource);

    // Extend the downcast registries, for example for Kenshi's Terrain movable type. The metatable
    // must already be registered and must wrap a class whose first base is the pushed base type.
    void registerMovableType(const char* typeName, const char* metatableName);
    void registerResourceType(const char* resourceType, const char* metatableName);

    // Index checks for members whose index the game's OgreMain uses without a range check; each
    // raises a Lua error naming member instead of letting the call read or write past the array.
    // InstanceManager::setSetting and getSetting index BatchSettings::setting[NUM_SETTINGS] by id.
    void checkBatchSettingId(lua_State* L, int id, const char* member);
    // InstancedEntity::setCustomParam and getCustomParam index the batch's custom params at
    // instanceId * getNumCustomParams() + idx; the batch holds getNumCustomParams() values for each
    // of its instances, so idx must be below the count of the InstanceManager that built the batch.
    void checkCustomParamIndex(lua_State* L, Ogre::InstancedEntity* entity, unsigned char idx, const char* member);
}
} // namespace KenshiLua
