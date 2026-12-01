// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Skeleton
// Source: ogre/OgreSkeleton.h class Ogre::Skeleton
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSkeleton.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/SkeletonBinding.h"
#include "Bindings/Ogre/AnimationBinding.h"
#include "Bindings/Ogre/OldBoneBinding.h"
#include "Bindings/Ogre/ResourceBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Skeleton* SkeletonBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Skeleton>(L, idx, SkeletonBinding::getMetatableName());
}

// Methods

// Ogre::Skeleton::createBone() -> Ogre::OldBone *  [OgreSkeleton.h:116, exported]
static int Skeleton_createBone_0(lua_State* L, Ogre::Skeleton* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::OldBone* result = self->createBone();
        pushObject<Ogre::OldBone>(L, result, OldBoneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::createBone: %s", error.c_str());
}

// Ogre::Skeleton::createBone(const Ogre::String & name) -> Ogre::OldBone *  [OgreSkeleton.h:146, exported]
static int Skeleton_createBone_1(lua_State* L, Ogre::Skeleton* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::OldBone* result = self->createBone(name);
        pushObject<Ogre::OldBone>(L, result, OldBoneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::createBone: %s", error.c_str());
}

// Ogre::Skeleton::createBone(unsigned short handle) -> Ogre::OldBone *  [OgreSkeleton.h:131, exported]
static int Skeleton_createBone_2(lua_State* L, Ogre::Skeleton* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        unsigned short handle = (unsigned short)luaL_checkinteger(L, 2);
        Ogre::OldBone* result = self->createBone(handle);
        pushObject<Ogre::OldBone>(L, result, OldBoneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::createBone: %s", error.c_str());
}

// Ogre::Skeleton::createBone(const Ogre::String & name, unsigned short handle) -> Ogre::OldBone *  [OgreSkeleton.h:158, exported]
static int Skeleton_createBone_3(lua_State* L, Ogre::Skeleton* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        unsigned short handle = (unsigned short)luaL_checkinteger(L, 3);
        Ogre::OldBone* result = self->createBone(name, handle);
        pushObject<Ogre::OldBone>(L, result, OldBoneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::createBone: %s", error.c_str());
}

// Overloads: createBone(), createBone(string name), createBone(integer handle) and createBone(string name, integer handle).
int SkeletonBinding::createBone(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Skeleton_createBone_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Skeleton_createBone_1(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Skeleton_createBone_2(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TNUMBER) return Skeleton_createBone_3(L, self, argc);
    return luaL_error(L, "Ogre::Skeleton::createBone: no matching overload; expected createBone() or createBone(string name) or createBone(integer handle) or createBone(string name, integer handle)");
}

// Ogre::Skeleton::getNumBones() const -> unsigned short  [OgreSkeleton.h:161, exported]
int SkeletonBinding::getNumBones(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short result = self->getNumBones();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::getNumBones: %s", error.c_str());
}

// Ogre::Skeleton::getRootBone() const -> Ogre::OldBone *  [OgreSkeleton.h:174, exported]
int SkeletonBinding::getRootBone(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::OldBone* result = self->getRootBone();
        pushObject<Ogre::OldBone>(L, result, OldBoneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::getRootBone: %s", error.c_str());
}

// Ogre::Skeleton::getBone(const Ogre::String & name) const -> Ogre::OldBone *  [OgreSkeleton.h:189, exported]
static int Skeleton_getBone_0(lua_State* L, Ogre::Skeleton* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::OldBone* result = self->getBone(name);
        pushObject<Ogre::OldBone>(L, result, OldBoneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::getBone: %s", error.c_str());
}

// Ogre::Skeleton::getBone(unsigned short handle) const -> Ogre::OldBone *  [OgreSkeleton.h:186, exported]
static int Skeleton_getBone_1(lua_State* L, Ogre::Skeleton* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        unsigned short handle = (unsigned short)luaL_checkinteger(L, 2);
        Ogre::OldBone* result = self->getBone(handle);
        pushObject<Ogre::OldBone>(L, result, OldBoneBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::getBone: %s", error.c_str());
}

// Overloads: getBone(string name) and getBone(integer handle).
int SkeletonBinding::getBone(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Skeleton_getBone_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Skeleton_getBone_1(L, self, argc);
    return luaL_error(L, "Ogre::Skeleton::getBone: no matching overload; expected getBone(string name) or getBone(integer handle)");
}

// Ogre::Skeleton::hasBone(const Ogre::String & name) const -> bool  [OgreSkeleton.h:192, exported]
int SkeletonBinding::hasBone(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        bool result = self->hasBone(name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::hasBone: %s", error.c_str());
}

// Ogre::Skeleton::setBindingPose() -> void  [OgreSkeleton.h:197, exported]
int SkeletonBinding::setBindingPose(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Skeleton::setBindingPose: %s", error.c_str());
}

// Ogre::Skeleton::reset(bool resetManualBones = false) -> void  [OgreSkeleton.h:208, exported]
int SkeletonBinding::reset(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool resetManualBones = lua_toboolean(L, 2) != 0;
            self->reset(resetManualBones);
            return 0;
        }
        self->reset();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::reset: %s", error.c_str());
}

// Ogre::Skeleton::getNumAnimations() const -> unsigned short  [OgreSkeleton.h:280, exported]
int SkeletonBinding::getNumAnimations(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Skeleton::getNumAnimations: %s", error.c_str());
}

// Ogre::AnimationContainer::getAnimation(const Ogre::String & name) const -> Ogre::Animation *  [OgreAnimation.h:68, virtual]
static int Skeleton_getAnimation_0(lua_State* L, Ogre::Skeleton* self, int argc)
{
    (void)argc;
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
    return luaL_error(L, "Ogre::AnimationContainer::getAnimation: %s", error.c_str());
}

// Ogre::Skeleton::getAnimation(unsigned short index) const -> Ogre::Animation *  [OgreSkeleton.h:287, exported]
static int Skeleton_getAnimation_1(lua_State* L, Ogre::Skeleton* self, int argc)
{
    (void)argc;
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
    return luaL_error(L, "Ogre::Skeleton::getAnimation: %s", error.c_str());
}

// Overloads: getAnimation(string name) and getAnimation(integer index).
int SkeletonBinding::getAnimation(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Skeleton_getAnimation_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Skeleton_getAnimation_1(L, self, argc);
    return luaL_error(L, "Ogre::AnimationContainer::getAnimation: no matching overload; expected getAnimation(string name) or getAnimation(integer index)");
}

// Ogre::Skeleton::getBlendMode() const -> Ogre::SkeletonAnimationBlendMode  [OgreSkeleton.h:291, exported]
int SkeletonBinding::getBlendMode(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SkeletonAnimationBlendMode result = self->getBlendMode();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::getBlendMode: %s", error.c_str());
}

// Ogre::Skeleton::setBlendMode(Ogre::SkeletonAnimationBlendMode state) -> void  [OgreSkeleton.h:293, exported]
int SkeletonBinding::setBlendMode(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SkeletonAnimationBlendMode state = (Ogre::SkeletonAnimationBlendMode)luaL_checkinteger(L, 2);
        self->setBlendMode(state);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::setBlendMode: %s", error.c_str());
}

// Ogre::Skeleton::optimiseAllAnimations(bool preservingIdentityNodeTracks = false) -> void  [OgreSkeleton.h:303, exported]
int SkeletonBinding::optimiseAllAnimations(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool preservingIdentityNodeTracks = lua_toboolean(L, 2) != 0;
            self->optimiseAllAnimations(preservingIdentityNodeTracks);
            return 0;
        }
        self->optimiseAllAnimations();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::optimiseAllAnimations: %s", error.c_str());
}

// Ogre::Skeleton::addLinkedSkeletonAnimationSource(const Ogre::String & skelName, Ogre::Real scale = 1.0f) -> void  [OgreSkeleton.h:338, exported]
int SkeletonBinding::addLinkedSkeletonAnimationSource(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Skeleton::addLinkedSkeletonAnimationSource: %s", error.c_str());
}

// Ogre::Skeleton::removeAllLinkedSkeletonAnimationSources() -> void  [OgreSkeleton.h:341, exported]
int SkeletonBinding::removeAllLinkedSkeletonAnimationSources(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Skeleton::removeAllLinkedSkeletonAnimationSources: %s", error.c_str());
}

// Ogre::Skeleton::getManualBonesDirty() const -> bool  [OgreSkeleton.h:357, inline]
int SkeletonBinding::getManualBonesDirty(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getManualBonesDirty();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::getManualBonesDirty: %s", error.c_str());
}

// Ogre::Skeleton::hasManualBones() const -> bool  [OgreSkeleton.h:359, inline]
int SkeletonBinding::hasManualBones(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasManualBones();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Skeleton::hasManualBones: %s", error.c_str());
}

// Ogre::AnimationContainer::createAnimation(const Ogre::String & name, Ogre::Real length) -> Ogre::Animation *  [OgreAnimation.h:71, virtual]
int SkeletonBinding::createAnimation(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::AnimationContainer::createAnimation: %s", error.c_str());
}

// Ogre::AnimationContainer::hasAnimation(const Ogre::String & name) const -> bool  [OgreAnimation.h:74, virtual]
int SkeletonBinding::hasAnimation(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::AnimationContainer::hasAnimation: %s", error.c_str());
}

// Ogre::AnimationContainer::removeAnimation(const Ogre::String & name) -> void  [OgreAnimation.h:77, virtual]
int SkeletonBinding::removeAnimation(lua_State* L)
{
    Ogre::Skeleton* self = SkeletonBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->removeAnimation(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationContainer::removeAnimation: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 180: Ogre::Skeleton::BoneIterator getRootBoneIterator(...) - Ogre iterator type
  line 182: Ogre::Skeleton::BoneIterator getBoneIterator(...) - Ogre iterator type
  line 183: Ogre::Skeleton::ConstBoneIterator getBoneIteratorConst(...) - Ogre iterator type
  line 214: Ogre::Animation * createAnimation(...) - not exported from OgreMain_x64
  line 224: Ogre::Animation * getAnimation(...) - not exported from OgreMain_x64
  line 233: Ogre::Animation * getAnimation(...) - not exported from OgreMain_x64
  line 236: Ogre::Animation * _getAnimationImpl(...) - internal API (underscore prefix)
  line 241: bool hasAnimation(...) - not exported from OgreMain_x64
  line 244: void removeAnimation(...) - not exported from OgreMain_x64
  line 256: void setAnimationState(...) - not exported from OgreMain_x64
  line 263: void _initAnimationState(...) - internal API (underscore prefix)
  line 269: void _refreshAnimationState(...) - internal API (underscore prefix)
  line 277: void _getBoneMatrices(...) - internal API (underscore prefix)
  line 296: void _updateTransforms(...) - internal API (underscore prefix)
  line 349: Ogre::Skeleton::LinkedSkeletonAnimSourceIterator getLinkedSkeletonAnimationSourceIterator(...) - Ogre iterator type
  line 352: void _notifyManualBonesDirty(...) - internal API (underscore prefix)
  line 354: void _notifyManualBoneStateChange(...) - internal API (underscore prefix)
  line 397: void _mergeSkeletonAnimations(...) - internal API (underscore prefix)
  line 405: void _buildMapBoneByHandle(...) - internal API (underscore prefix)
  line 412: void _buildMapBoneByName(...) - internal API (underscore prefix)
*/

// Registration

int SkeletonBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Skeleton", (void*)getInstance(L, 1));
}

void SkeletonBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", SkeletonBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "createBone", SkeletonBinding::createBone },
        { "getNumBones", SkeletonBinding::getNumBones },
        { "getRootBone", SkeletonBinding::getRootBone },
        { "getBone", SkeletonBinding::getBone },
        { "hasBone", SkeletonBinding::hasBone },
        { "setBindingPose", SkeletonBinding::setBindingPose },
        { "reset", SkeletonBinding::reset },
        { "getNumAnimations", SkeletonBinding::getNumAnimations },
        { "getAnimation", SkeletonBinding::getAnimation },
        { "getBlendMode", SkeletonBinding::getBlendMode },
        { "setBlendMode", SkeletonBinding::setBlendMode },
        { "optimiseAllAnimations", SkeletonBinding::optimiseAllAnimations },
        { "addLinkedSkeletonAnimationSource", SkeletonBinding::addLinkedSkeletonAnimationSource },
        { "removeAllLinkedSkeletonAnimationSources", SkeletonBinding::removeAllLinkedSkeletonAnimationSources },
        { "getManualBonesDirty", SkeletonBinding::getManualBonesDirty },
        { "hasManualBones", SkeletonBinding::hasManualBones },
        { "createAnimation", SkeletonBinding::createAnimation },
        { "hasAnimation", SkeletonBinding::hasAnimation },
        { "removeAnimation", SkeletonBinding::removeAnimation },
        { 0, 0 }
    };

    registerClass(
        L,
        SkeletonBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, SkeletonBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.Skeleton -> Ogre.Resource) is wired in Register.cpp
    // setMetatableParent(L, SkeletonBinding::getMetatableName(), ResourceBinding::getMetatableName());
    lua_pop(L, 1);
}

} // namespace KenshiLua
