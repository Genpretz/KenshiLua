// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class OldSkeletonInstance
// Source: ogre/OgreOldSkeletonInstance.h class Ogre::OldSkeletonInstance
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreOldSkeletonInstance.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/OldSkeletonInstanceBinding.h"
#include "Bindings/Ogre/AnimationBinding.h"
#include "Bindings/Ogre/SkeletonBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::OldSkeletonInstance* OldSkeletonInstanceBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::OldSkeletonInstance>(L, idx, OldSkeletonInstanceBinding::getMetatableName());
}

// Methods

// Ogre::OldSkeletonInstance::getNumAnimations() const -> unsigned short  [OgreOldSkeletonInstance.h:63, exported]
int OldSkeletonInstanceBinding::getNumAnimations(lua_State* L)
{
    Ogre::OldSkeletonInstance* self = OldSkeletonInstanceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short result = self->getNumAnimations();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldSkeletonInstance::getNumAnimations: %s", error.c_str());
}

// Ogre::OldSkeletonInstance::getAnimation(unsigned short index) const -> Ogre::Animation *  [OgreOldSkeletonInstance.h:66, exported]
int OldSkeletonInstanceBinding::getAnimation(lua_State* L)
{
    Ogre::OldSkeletonInstance* self = OldSkeletonInstanceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short index = (unsigned short)luaL_checkinteger(L, 2);
        Ogre::Animation* result = self->getAnimation(index);
        pushObject<Ogre::Animation>(L, result, AnimationBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldSkeletonInstance::getAnimation: %s", error.c_str());
}

// Ogre::OldSkeletonInstance::addLinkedSkeletonAnimationSource(const Ogre::String & skelName, Ogre::Real scale = 1.0f) -> void  [OgreOldSkeletonInstance.h:99, exported]
int OldSkeletonInstanceBinding::addLinkedSkeletonAnimationSource(lua_State* L)
{
    Ogre::OldSkeletonInstance* self = OldSkeletonInstanceBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String skelName = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::Real scale = (Ogre::Real)luaL_checknumber(L, 3);
            self->addLinkedSkeletonAnimationSource(skelName, scale);
            return 0;
        }
        self->addLinkedSkeletonAnimationSource(skelName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldSkeletonInstance::addLinkedSkeletonAnimationSource: %s", error.c_str());
}

// Ogre::OldSkeletonInstance::removeAllLinkedSkeletonAnimationSources() -> void  [OgreOldSkeletonInstance.h:102, exported]
int OldSkeletonInstanceBinding::removeAllLinkedSkeletonAnimationSources(lua_State* L)
{
    Ogre::OldSkeletonInstance* self = OldSkeletonInstanceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeAllLinkedSkeletonAnimationSources();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldSkeletonInstance::removeAllLinkedSkeletonAnimationSources: %s", error.c_str());
}

// Ogre::OldSkeletonInstance::getName() const -> const Ogre::String &  [OgreOldSkeletonInstance.h:114, exported]
int OldSkeletonInstanceBinding::getName(lua_State* L)
{
    Ogre::OldSkeletonInstance* self = OldSkeletonInstanceBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::OldSkeletonInstance::getName: %s", error.c_str());
}

// Ogre::OldSkeletonInstance::getHandle() const -> Ogre::ResourceHandle  [OgreOldSkeletonInstance.h:116, exported]
int OldSkeletonInstanceBinding::getHandle(lua_State* L)
{
    Ogre::OldSkeletonInstance* self = OldSkeletonInstanceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ResourceHandle result = self->getHandle();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldSkeletonInstance::getHandle: %s", error.c_str());
}

// Ogre::OldSkeletonInstance::getGroup() const -> const Ogre::String &  [OgreOldSkeletonInstance.h:118, exported]
int OldSkeletonInstanceBinding::getGroup(lua_State* L)
{
    Ogre::OldSkeletonInstance* self = OldSkeletonInstanceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getGroup();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::OldSkeletonInstance::getGroup: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 68: Ogre::Animation * _getAnimationImpl(...) - internal API (underscore prefix)
  line 77: Ogre::Animation * createAnimation(...) - not exported from OgreMain_x64
  line 80: Ogre::Animation * getAnimation(...) - not exported from OgreMain_x64
  line 87: void removeAnimation(...) - not exported from OgreMain_x64
  line 91: TagPoint * createTagPointOnBone(...) - not exported from OgreMain_x64
  line 96: void freeTagPoint(...) - returns unbound Ogre type TagPoint (tier 3)
  line 105: Ogre::Skeleton::LinkedSkeletonAnimSourceIterator getLinkedSkeletonAnimationSourceIterator(...) - Ogre iterator type
  line 108: void _initAnimationState(...) - internal API (underscore prefix)
  line 111: void _refreshAnimationState(...) - internal API (underscore prefix)
*/

// Registration

int OldSkeletonInstanceBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.OldSkeletonInstance", (void*)getInstance(L, 1));
}

void OldSkeletonInstanceBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", OldSkeletonInstanceBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getNumAnimations", OldSkeletonInstanceBinding::getNumAnimations },
        { "getAnimation", OldSkeletonInstanceBinding::getAnimation },
        { "addLinkedSkeletonAnimationSource", OldSkeletonInstanceBinding::addLinkedSkeletonAnimationSource },
        { "removeAllLinkedSkeletonAnimationSources", OldSkeletonInstanceBinding::removeAllLinkedSkeletonAnimationSources },
        { "getName", OldSkeletonInstanceBinding::getName },
        { "getHandle", OldSkeletonInstanceBinding::getHandle },
        { "getGroup", OldSkeletonInstanceBinding::getGroup },
        { 0, 0 }
    };

    registerClass(
        L,
        OldSkeletonInstanceBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, OldSkeletonInstanceBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.OldSkeletonInstance -> Ogre.Skeleton) is wired in Register.cpp
    // setMetatableParent(L, OldSkeletonInstanceBinding::getMetatableName(), SkeletonBinding::getMetatableName());
    lua_pop(L, 1);
}

} // namespace KenshiLua
