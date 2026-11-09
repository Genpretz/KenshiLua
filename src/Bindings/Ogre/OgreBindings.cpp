#include "pch.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Bindings/Ogre/CameraBinding.h"
#include "Bindings/Ogre/EntityBinding.h"
#include "Bindings/Ogre/FrustumBinding.h"
#include "Bindings/Ogre/InstancedEntityBinding.h"
#include "Bindings/Ogre/LightBinding.h"
#include "Bindings/Ogre/ManualObjectBinding.h"
#include "Bindings/Ogre/MaterialBinding.h"
#include "Bindings/Ogre/MeshBinding.h"
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/NodeBinding.h"
#include "Bindings/Ogre/ResourceBinding.h"
#include "Bindings/Ogre/SceneNodeBinding.h"
#include "Bindings/Ogre/SkeletonBinding.h"
#include "Bindings/Ogre/TextureBinding.h"
#include "Lua/BindingHelpers.h"
#include "Logger.h"

#include <ogre/OgreMovableObject.h>
#include <ogre/OgreNode.h>
#include <ogre/OgreSceneNode.h>
#include <ogre/OgreResource.h>
#include <ogre/OgreResourceManager.h>

#include <map>
#include <set>
#include <string>

namespace KenshiLua
{
namespace
{
    typedef std::map<std::string, const char*> TypeRegistry;

    TypeRegistry& movableTypes()
    {
        static TypeRegistry registry;
        return registry;
    }

    TypeRegistry& resourceTypes()
    {
        static TypeRegistry registry;
        return registry;
    }

    // Type names seeded from the factory names Ogre 2.0.0 registers for these classes
    // (EntityFactory, LightFactory, ManualObjectFactory, InstancedEntityFactory) and the
    // msMovableType strings of Camera and Frustum. The strings are also what
    // MovableObject::getMovableType() returns on the game's objects.
    void seedRegistries()
    {
        static bool seeded = false;
        if (seeded) return;
        seeded = true;
        movableTypes()["Entity"] = EntityBinding::getMetatableName();
        movableTypes()["Light"] = LightBinding::getMetatableName();
        movableTypes()["Camera"] = CameraBinding::getMetatableName();
        movableTypes()["Frustum"] = FrustumBinding::getMetatableName();
        movableTypes()["ManualObject"] = ManualObjectBinding::getMetatableName();
        movableTypes()["InstancedEntity"] = InstancedEntityBinding::getMetatableName();
        resourceTypes()["Material"] = MaterialBinding::getMetatableName();
        resourceTypes()["Texture"] = TextureBinding::getMetatableName();
        resourceTypes()["Mesh"] = MeshBinding::getMetatableName();
        resourceTypes()["Skeleton"] = SkeletonBinding::getMetatableName();
    }

    const char* resolveMetatable(TypeRegistry& registry, const char* kind, const std::string& typeName,
        const char* fallback)
    {
        seedRegistries();
        TypeRegistry::const_iterator it = registry.find(typeName);
        if (it != registry.end()) return it->second;

        static std::set<std::string> reported;
        if (reported.insert(std::string(kind) + ":" + typeName).second)
        {
            logToFileWarn(std::string("Ogre ") + kind + " type '" + typeName
                + "' has no registered metatable; pushing it as " + fallback);
        }
        return fallback;
    }
}

namespace OgreBindings
{
    void pushMovableObject(lua_State* L, Ogre::MovableObject* object)
    {
        if (!object)
        {
            lua_pushnil(L);
            return;
        }
        const char* metatable = resolveMetatable(movableTypes(), "movable", object->getMovableType(),
            MovableObjectBinding::getMetatableName());
        pushObject<Ogre::MovableObject>(L, object, metatable);
    }

    void pushNode(lua_State* L, Ogre::Node* node)
    {
        if (!node)
        {
            lua_pushnil(L);
            return;
        }
        Ogre::SceneNode* sceneNode = dynamic_cast<Ogre::SceneNode*>(node);
        if (sceneNode)
        {
            pushObject<Ogre::SceneNode>(L, sceneNode, SceneNodeBinding::getMetatableName());
            return;
        }
        pushObject<Ogre::Node>(L, node, NodeBinding::getMetatableName());
    }

    void pushResource(lua_State* L, Ogre::Resource* resource)
    {
        if (!resource)
        {
            lua_pushnil(L);
            return;
        }
        const char* metatable = ResourceBinding::getMetatableName();
        Ogre::ResourceManager* creator = resource->getCreator();
        if (creator)
            metatable = resolveMetatable(resourceTypes(), "resource", creator->getResourceType(), metatable);
        pushObject<Ogre::Resource>(L, resource, metatable);
    }

    void registerMovableType(const char* typeName, const char* metatableName)
    {
        seedRegistries();
        movableTypes()[typeName] = metatableName;
    }

    void registerResourceType(const char* resourceType, const char* metatableName)
    {
        seedRegistries();
        resourceTypes()[resourceType] = metatableName;
    }
}

// Called last by the generated Register.cpp. The Ogre global table normally exists by now because
// the class tables are created under it; creating it here keeps the library usable when a build
// registers no class with statics or constructors.
void registerManual_Ogre(lua_State* L)
{
    seedRegistries();
    pushGlobalTablePath(L, "Ogre");
    lua_pop(L, 1);
}
} // namespace KenshiLua
