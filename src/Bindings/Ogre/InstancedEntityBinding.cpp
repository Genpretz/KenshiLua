// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class InstancedEntity
// Source: ogre/OgreInstancedEntity.h class Ogre::InstancedEntity
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreInstancedEntity.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/InstancedEntityBinding.h"
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::InstancedEntity* InstancedEntityBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::InstancedEntity>(L, idx, InstancedEntityBinding::getMetatableName());
}

// Methods

// Ogre::InstancedEntity::setCustomParam(unsigned char idx, const Ogre::Vector4 & newParam) -> void  [OgreInstancedEntity.h:296, exported]
int InstancedEntityBinding::setCustomParam(lua_State* L)
{
    Ogre::InstancedEntity* self = InstancedEntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned char idx_ = (unsigned char)luaL_checkinteger(L, 2);
        Ogre::Vector4 newParam;
        checkVector4(L, 3, newParam);
        OgreBindings::checkCustomParamIndex(L, self, idx_, "Ogre::InstancedEntity::setCustomParam");
        self->setCustomParam(idx_, newParam);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstancedEntity::setCustomParam: %s", error.c_str());
}

// Ogre::InstancedEntity::getCustomParam(unsigned char idx) -> const Ogre::Vector4 &  [OgreInstancedEntity.h:297, exported]
int InstancedEntityBinding::getCustomParam(lua_State* L)
{
    Ogre::InstancedEntity* self = InstancedEntityBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned char idx_ = (unsigned char)luaL_checkinteger(L, 2);
        OgreBindings::checkCustomParamIndex(L, self, idx_, "Ogre::InstancedEntity::getCustomParam");
        const Ogre::Vector4& result = self->getCustomParam(idx_);
        pushVector4(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::InstancedEntity::getCustomParam: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 212: bool shareTransformWith(...) - not in allow list
  line 221: void stopSharingTransform(...) - not in allow list
  line 223: Ogre::InstanceBatch * _getOwner(...) - internal API (underscore prefix)
  line 225: const Ogre::String & getMovableType(...) - not in allow list
  line 227: const Ogre::AxisAlignedBox & getBoundingBox(...) - not in allow list
  line 231: Ogre::Real getSquaredViewDepth(...) - not in allow list
  line 234: void _notifyStaticDirty(...) - internal API (underscore prefix)
  line 237: void _notifyAttached(...) - internal API (underscore prefix)
  line 244: void _updateRenderQueue(...) - internal API (underscore prefix)
  line 245: void visitRenderables(...) - not in allow list
  line 248: bool hasSkeleton(...) - not in allow list
  line 252: Ogre::OldSkeletonInstance * getSkeleton(...) - not in allow list
  line 259: Ogre::AnimationState * getAnimationState(...) - not in allow list
  line 261: Ogre::AnimationStateSet * getAllAnimationStates(...) - not in allow list
  line 268: bool _updateAnimation(...) - internal API (underscore prefix)
  line 272: void setTransformLookupNumber(...) - not in allow list
  line 275: bool isInUse(...) - not in allow list
  line 278: bool isInScene(...) - not in allow list
*/

// Registration

int InstancedEntityBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.InstancedEntity", (void*)getInstance(L, 1));
}

void InstancedEntityBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", InstancedEntityBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setCustomParam", InstancedEntityBinding::setCustomParam },
        { "getCustomParam", InstancedEntityBinding::getCustomParam },
        { 0, 0 }
    };

    registerClass(
        L,
        InstancedEntityBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, InstancedEntityBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.InstancedEntity -> Ogre.MovableObject) is wired in Register.cpp
    // setMetatableParent(L, InstancedEntityBinding::getMetatableName(), MovableObjectBinding::getMetatableName());
    lua_pop(L, 1);
}

} // namespace KenshiLua
