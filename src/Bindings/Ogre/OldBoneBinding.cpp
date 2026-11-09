// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class OldBone
// Source: ogre/OgreOldBone.h class Ogre::OldBone
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreOldBone.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/OldBoneBinding.h"
#include "Bindings/Ogre/OldNodeBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::OldBone* OldBoneBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::OldBone>(L, idx, OldBoneBinding::getMetatableName());
}

// Methods

// Ogre::OldBone::createChild(unsigned short handle, const Ogre::Vector3 & translate = Vector3::ZERO, const Ogre::Quaternion & rotate = Quaternion::IDENTITY) -> Ogre::OldBone *  [OgreOldBone.h:71, exported]
int OldBoneBinding::createChild(lua_State* L)
{
    Ogre::OldBone* self = OldBoneBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        unsigned short handle = (unsigned short)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            Ogre::Vector3 translate;
            checkVector3(L, 3, translate);
            if (argc >= 3)
            {
                Ogre::Quaternion rotate;
                checkQuaternion(L, 4, rotate);
                Ogre::OldBone* result = self->createChild(handle, translate, rotate);
                pushObject<Ogre::OldBone>(L, result, OldBoneBinding::getMetatableName());
                return 1;
            }
            Ogre::OldBone* result = self->createChild(handle, translate);
            pushObject<Ogre::OldBone>(L, result, OldBoneBinding::getMetatableName());
            return 1;
        }
        Ogre::OldBone* result = self->createChild(handle);
        pushObject<Ogre::OldBone>(L, result, OldBoneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldBone::createChild: %s", error.c_str());
}

// Ogre::OldBone::getHandle() const -> unsigned short  [OgreOldBone.h:76, exported]
int OldBoneBinding::getHandle(lua_State* L)
{
    Ogre::OldBone* self = OldBoneBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short result = self->getHandle();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldBone::getHandle: %s", error.c_str());
}

// Ogre::OldBone::setBindingPose() -> void  [OgreOldBone.h:81, exported]
int OldBoneBinding::setBindingPose(lua_State* L)
{
    Ogre::OldBone* self = OldBoneBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->setBindingPose();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldBone::setBindingPose: %s", error.c_str());
}

// Ogre::OldBone::reset() -> void  [OgreOldBone.h:89, exported]
int OldBoneBinding::reset(lua_State* L)
{
    Ogre::OldBone* self = OldBoneBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->reset();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldBone::reset: %s", error.c_str());
}

// Ogre::OldBone::setManuallyControlled(bool manuallyControlled) -> void  [OgreOldBone.h:103, exported]
int OldBoneBinding::setManuallyControlled(lua_State* L)
{
    Ogre::OldBone* self = OldBoneBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool manuallyControlled = lua_toboolean(L, 2) != 0;
        self->setManuallyControlled(manuallyControlled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldBone::setManuallyControlled: %s", error.c_str());
}

// Ogre::OldBone::isManuallyControlled() const -> bool  [OgreOldBone.h:106, exported]
int OldBoneBinding::isManuallyControlled(lua_State* L)
{
    Ogre::OldBone* self = OldBoneBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isManuallyControlled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldBone::isManuallyControlled: %s", error.c_str());
}

// Ogre::OldBone::needUpdate(bool forceParentUpdate = false) -> void  [OgreOldBone.h:123, exported]
int OldBoneBinding::needUpdate(lua_State* L)
{
    Ogre::OldBone* self = OldBoneBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool forceParentUpdate = lua_toboolean(L, 2) != 0;
            self->needUpdate(forceParentUpdate);
            return 0;
        }
        self->needUpdate();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldBone::needUpdate: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 113: void _getOffsetTransform(...) - internal API (underscore prefix)
  line 116: const Ogre::Vector3 & _getBindingPoseInverseScale(...) - internal API (underscore prefix)
  line 118: const Ogre::Vector3 & _getBindingPoseInversePosition(...) - internal API (underscore prefix)
  line 120: const Ogre::Quaternion & _getBindingPoseInverseOrientation(...) - internal API (underscore prefix)
*/

// Registration

int OldBoneBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.OldBone", (void*)getInstance(L, 1));
}

void OldBoneBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", OldBoneBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "createChild", OldBoneBinding::createChild },
        { "getHandle", OldBoneBinding::getHandle },
        { "setBindingPose", OldBoneBinding::setBindingPose },
        { "reset", OldBoneBinding::reset },
        { "setManuallyControlled", OldBoneBinding::setManuallyControlled },
        { "isManuallyControlled", OldBoneBinding::isManuallyControlled },
        { "needUpdate", OldBoneBinding::needUpdate },
        { 0, 0 }
    };

    registerClass(
        L,
        OldBoneBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, OldBoneBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.OldBone -> Ogre.OldNode) is wired in Register.cpp
    // setMetatableParent(L, OldBoneBinding::getMetatableName(), OldNodeBinding::getMetatableName());
    lua_pop(L, 1);
}

} // namespace KenshiLua
