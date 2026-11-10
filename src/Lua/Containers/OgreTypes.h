#pragma once
// Containers whose element type is an Ogre engine object. Element pushes go through LuaCodec, so a
// MovableObject* appears as the registered derived type (Ogre.Entity, Ogre.Light, ...).
#include <ogre/OgreEntity.h>
#include <ogre/OgreMovableObject.h>
#include <ogre/OgreTextureUnitState.h>
#include "Bindings/Kenshi/Util/LektorBinding.h"
#include "Bindings/Kenshi/Util/OgreUnorderedBinding.h"
#include "Bindings/Kenshi/Util/OgreVectorBinding.h"

namespace KenshiLua
{
namespace Containers
{
typedef LektorPtrBinding<Ogre::Entity*> LektorPtr_OgreEntityPtrBinding;
typedef LektorPtrBinding<Ogre::MovableObject*> LektorPtr_OgreMovableObjectPtrBinding;
typedef OgreVectorPtrBinding<Ogre::Entity*> OgreVectorPtr_OgreEntityPtrBinding;
typedef OgreUnorderedSetBinding<Ogre::MovableObject*> OgreUnorderedSet_OgreMovableObjectPtrBinding;
typedef OgreUnorderedSetBinding<Ogre::TextureUnitState*> OgreUnorderedSet_OgreTextureUnitStatePtrBinding;
}
} // namespace KenshiLua
