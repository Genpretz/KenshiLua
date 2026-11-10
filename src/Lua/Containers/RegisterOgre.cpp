#include "pch.h"
#include "Bindings/Ogre/EntityBinding.h"
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/TextureUnitStateBinding.h"
#include "Lua/LuaBindings.h"

#include "Lua/ContainerBinding.h"
#include "Lua/Containers/OgreTypes.h"

namespace KenshiLua
{

static const char* const LektorPtr_OgreEntityPtrBindingFactories[] = {
    "KenshiLua.Ogre.Entity",
    "KenshiLua.Ogre.Entity*",
};

KENSHILUA_DEFINE_CONTAINER(Containers::LektorPtr_OgreEntityPtrBinding, "lektor<Ogre::Entity*>",
    EntityBinding::getMetatableName(), NULL, NULL,
    (ContainerFactoryDefinition("lektor", Containers::LektorPtr_OgreEntityPtrBinding::createNew, LektorPtr_OgreEntityPtrBindingFactories)))

static const char* const LektorPtr_OgreMovableObjectPtrBindingFactories[] = {
    "KenshiLua.Ogre.MovableObject",
    "KenshiLua.Ogre.MovableObject*",
};

KENSHILUA_DEFINE_CONTAINER(Containers::LektorPtr_OgreMovableObjectPtrBinding, "lektor<Ogre::MovableObject*>",
    MovableObjectBinding::getMetatableName(), NULL, NULL,
    (ContainerFactoryDefinition("lektor", Containers::LektorPtr_OgreMovableObjectPtrBinding::createNew, LektorPtr_OgreMovableObjectPtrBindingFactories)))

KENSHILUA_DEFINE_CONTAINER(Containers::OgreVectorPtr_OgreEntityPtrBinding, "ogre_vector<Ogre::Entity*>",
    EntityBinding::getMetatableName(), NULL, NULL,
    ContainerFactoryDefinition())

static const char* const OgreUnorderedSet_OgreMovableObjectPtrBindingFactories[] = {
    "KenshiLua.Ogre.MovableObject",
    "KenshiLua.Ogre.MovableObject*",
};

KENSHILUA_DEFINE_CONTAINER(Containers::OgreUnorderedSet_OgreMovableObjectPtrBinding, "ogre_unordered_set<Ogre::MovableObject*>",
    MovableObjectBinding::getMetatableName(), NULL, NULL,
    (ContainerFactoryDefinition("ogre_unordered_set", Containers::OgreUnorderedSet_OgreMovableObjectPtrBinding::createNew, OgreUnorderedSet_OgreMovableObjectPtrBindingFactories)))

static const char* const OgreUnorderedSet_OgreTextureUnitStatePtrBindingFactories[] = {
    "KenshiLua.Ogre.TextureUnitState",
    "KenshiLua.Ogre.TextureUnitState*",
};

KENSHILUA_DEFINE_CONTAINER(Containers::OgreUnorderedSet_OgreTextureUnitStatePtrBinding, "ogre_unordered_set<Ogre::TextureUnitState*>",
    TextureUnitStateBinding::getMetatableName(), NULL, NULL,
    (ContainerFactoryDefinition("ogre_unordered_set", Containers::OgreUnorderedSet_OgreTextureUnitStatePtrBinding::createNew, OgreUnorderedSet_OgreTextureUnitStatePtrBindingFactories)))

void LuaBindings::collectOgre(ContainerBindingList& definitions)
{
    definitions.push_back(&containerBindingDefinition<Containers::LektorPtr_OgreEntityPtrBinding::MetadataType>());
    definitions.push_back(&containerBindingDefinition<Containers::LektorPtr_OgreMovableObjectPtrBinding::MetadataType>());
    definitions.push_back(&containerBindingDefinition<Containers::OgreVectorPtr_OgreEntityPtrBinding::MetadataType>());
    definitions.push_back(&containerBindingDefinition<Containers::OgreUnorderedSet_OgreMovableObjectPtrBinding::MetadataType>());
    definitions.push_back(&containerBindingDefinition<Containers::OgreUnorderedSet_OgreTextureUnitStatePtrBinding::MetadataType>());
}

} // namespace KenshiLua
