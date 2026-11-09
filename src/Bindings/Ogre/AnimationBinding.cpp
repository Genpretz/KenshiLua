// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Animation
// Source: ogre/OgreAnimation.h class Ogre::Animation
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreAnimation.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/AnimationBinding.h"
#include "Bindings/Ogre/EntityBinding.h"
#include "Bindings/Ogre/OldNodeBinding.h"
#include "Bindings/Ogre/SkeletonBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Animation* AnimationBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Animation>(L, idx, AnimationBinding::getMetatableName());
}

// Methods

// Ogre::Animation::getName() const -> const Ogre::String &  [OgreAnimation.h:123, exported]
int AnimationBinding::getName(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Animation::getName: %s", error.c_str());
}

// Ogre::Animation::getLength() const -> Ogre::Real  [OgreAnimation.h:126, exported]
int AnimationBinding::getLength(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getLength();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::getLength: %s", error.c_str());
}

// Ogre::Animation::setLength(Ogre::Real len) -> void  [OgreAnimation.h:132, exported]
int AnimationBinding::setLength(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real len = (Ogre::Real)luaL_checknumber(L, 2);
        self->setLength(len);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::setLength: %s", error.c_str());
}

// Ogre::Animation::getNumNodeTracks() const -> size_t  [OgreAnimation.h:199, exported]
int AnimationBinding::getNumNodeTracks(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getNumNodeTracks();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::getNumNodeTracks: %s", error.c_str());
}

// Ogre::Animation::getNumOldNodeTracks() const -> size_t  [OgreAnimation.h:205, exported]
int AnimationBinding::getNumOldNodeTracks(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getNumOldNodeTracks();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::getNumOldNodeTracks: %s", error.c_str());
}

// Ogre::Animation::hasOldNodeTrack(unsigned short handle) const -> bool  [OgreAnimation.h:211, exported]
int AnimationBinding::hasOldNodeTrack(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short handle = (unsigned short)luaL_checkinteger(L, 2);
        bool result = self->hasOldNodeTrack(handle);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::hasOldNodeTrack: %s", error.c_str());
}

// Ogre::Animation::getNumNumericTracks() const -> unsigned short  [OgreAnimation.h:214, exported]
int AnimationBinding::getNumNumericTracks(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short result = self->getNumNumericTracks();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::getNumNumericTracks: %s", error.c_str());
}

// Ogre::Animation::hasNumericTrack(unsigned short handle) const -> bool  [OgreAnimation.h:220, exported]
int AnimationBinding::hasNumericTrack(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short handle = (unsigned short)luaL_checkinteger(L, 2);
        bool result = self->hasNumericTrack(handle);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::hasNumericTrack: %s", error.c_str());
}

// Ogre::Animation::getNumVertexTracks() const -> unsigned short  [OgreAnimation.h:223, exported]
int AnimationBinding::getNumVertexTracks(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short result = self->getNumVertexTracks();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::getNumVertexTracks: %s", error.c_str());
}

// Ogre::Animation::hasVertexTrack(unsigned short handle) const -> bool  [OgreAnimation.h:229, exported]
int AnimationBinding::hasVertexTrack(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short handle = (unsigned short)luaL_checkinteger(L, 2);
        bool result = self->hasVertexTrack(handle);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::hasVertexTrack: %s", error.c_str());
}

// Ogre::Animation::destroyOldNodeTrack(unsigned short handle) -> void  [OgreAnimation.h:232, exported]
int AnimationBinding::destroyOldNodeTrack(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short handle = (unsigned short)luaL_checkinteger(L, 2);
        self->destroyOldNodeTrack(handle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::destroyOldNodeTrack: %s", error.c_str());
}

// Ogre::Animation::destroyNumericTrack(unsigned short handle) -> void  [OgreAnimation.h:235, exported]
int AnimationBinding::destroyNumericTrack(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short handle = (unsigned short)luaL_checkinteger(L, 2);
        self->destroyNumericTrack(handle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::destroyNumericTrack: %s", error.c_str());
}

// Ogre::Animation::destroyVertexTrack(unsigned short handle) -> void  [OgreAnimation.h:238, exported]
int AnimationBinding::destroyVertexTrack(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short handle = (unsigned short)luaL_checkinteger(L, 2);
        self->destroyVertexTrack(handle);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::destroyVertexTrack: %s", error.c_str());
}

// Ogre::Animation::destroyAllTracks() -> void  [OgreAnimation.h:241, exported]
int AnimationBinding::destroyAllTracks(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->destroyAllTracks();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::destroyAllTracks: %s", error.c_str());
}

// Ogre::Animation::destroyAllNodeTracks() -> void  [OgreAnimation.h:244, exported]
int AnimationBinding::destroyAllNodeTracks(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->destroyAllNodeTracks();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::destroyAllNodeTracks: %s", error.c_str());
}

// Ogre::Animation::destroyAllOldNodeTracks() -> void  [OgreAnimation.h:245, exported]
int AnimationBinding::destroyAllOldNodeTracks(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->destroyAllOldNodeTracks();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::destroyAllOldNodeTracks: %s", error.c_str());
}

// Ogre::Animation::destroyAllNumericTracks() -> void  [OgreAnimation.h:247, exported]
int AnimationBinding::destroyAllNumericTracks(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->destroyAllNumericTracks();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::destroyAllNumericTracks: %s", error.c_str());
}

// Ogre::Animation::destroyAllVertexTracks() -> void  [OgreAnimation.h:249, exported]
int AnimationBinding::destroyAllVertexTracks(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->destroyAllVertexTracks();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::destroyAllVertexTracks: %s", error.c_str());
}

// Ogre::Animation::apply(Ogre::Real timePos, Ogre::Real weight = 1.0, Ogre::Real scale = 1.0f) -> void  [OgreAnimation.h:261, exported]
static int Animation_apply_0(lua_State* L, Ogre::Animation* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Real timePos = (Ogre::Real)luaL_checknumber(L, 2);
        if (argc >= 2)
        {
            Ogre::Real weight = (Ogre::Real)luaL_checknumber(L, 3);
            if (argc >= 3)
            {
                Ogre::Real scale = (Ogre::Real)luaL_checknumber(L, 4);
                self->apply(timePos, weight, scale);
                return 0;
            }
            self->apply(timePos, weight);
            return 0;
        }
        self->apply(timePos);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::apply: %s", error.c_str());
}

// Ogre::Animation::apply(Ogre::Skeleton * skeleton, Ogre::Real timePos, Ogre::Real weight = 1.0, Ogre::Real scale = 1.0f) -> void  [OgreAnimation.h:285, exported]
static int Animation_apply_1(lua_State* L, Ogre::Animation* self, int argc)
{
    std::string error;
    try
    {
        Ogre::Skeleton* skeleton = checkObject<Ogre::Skeleton>(L, 2, SkeletonBinding::getMetatableName());
        Ogre::Real timePos = (Ogre::Real)luaL_checknumber(L, 3);
        if (argc >= 3)
        {
            Ogre::Real weight = (Ogre::Real)luaL_checknumber(L, 4);
            if (argc >= 4)
            {
                Ogre::Real scale = (Ogre::Real)luaL_checknumber(L, 5);
                self->apply(skeleton, timePos, weight, scale);
                return 0;
            }
            self->apply(skeleton, timePos, weight);
            return 0;
        }
        self->apply(skeleton, timePos);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::apply: %s", error.c_str());
}

// Ogre::Animation::apply(Ogre::Entity * entity, Ogre::Real timePos, Ogre::Real weight, bool software, bool hardware) -> void  [OgreAnimation.h:310, exported]
static int Animation_apply_2(lua_State* L, Ogre::Animation* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Entity* entity = checkObject<Ogre::Entity>(L, 2, EntityBinding::getMetatableName());
        Ogre::Real timePos = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real weight = (Ogre::Real)luaL_checknumber(L, 4);
        bool software = lua_toboolean(L, 5) != 0;
        bool hardware = lua_toboolean(L, 6) != 0;
        self->apply(entity, timePos, weight, software, hardware);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::apply: %s", error.c_str());
}

// Overloads: apply(number timePos, [number weight], [number scale]), apply(Ogre.Skeleton skeleton, number timePos, [number weight], [number scale]) and apply(Ogre.Entity entity, number timePos, number weight, boolean software, boolean hardware).
int AnimationBinding::apply(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Animation_apply_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Animation_apply_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Animation_apply_0(L, self, argc);
    if (argc == 2 && testObject<Ogre::Skeleton>(L, 2, SkeletonBinding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TNUMBER) return Animation_apply_1(L, self, argc);
    if (argc == 3 && testObject<Ogre::Skeleton>(L, 2, SkeletonBinding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Animation_apply_1(L, self, argc);
    if (argc == 4 && testObject<Ogre::Skeleton>(L, 2, SkeletonBinding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Animation_apply_1(L, self, argc);
    if (argc == 5 && testObject<Ogre::Entity>(L, 2, EntityBinding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TBOOLEAN && lua_type(L, 6) == LUA_TBOOLEAN) return Animation_apply_2(L, self, argc);
    return luaL_error(L, "Ogre::Animation::apply: no matching overload; expected apply(number timePos, [number weight], [number scale]) or apply(Ogre.Skeleton skeleton, number timePos, [number weight], [number scale]) or apply(Ogre.Entity entity, number timePos, number weight, boolean software, boolean hardware)");
}

// Ogre::Animation::applyToNode(Ogre::OldNode * node, Ogre::Real timePos, Ogre::Real weight = 1.0, Ogre::Real scale = 1.0f) -> void  [OgreAnimation.h:273, exported]
int AnimationBinding::applyToNode(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::OldNode* node = checkObject<Ogre::OldNode>(L, 2, OldNodeBinding::getMetatableName());
        Ogre::Real timePos = (Ogre::Real)luaL_checknumber(L, 3);
        if (argc >= 3)
        {
            Ogre::Real weight = (Ogre::Real)luaL_checknumber(L, 4);
            if (argc >= 4)
            {
                Ogre::Real scale = (Ogre::Real)luaL_checknumber(L, 5);
                self->applyToNode(node, timePos, weight, scale);
                return 0;
            }
            self->applyToNode(node, timePos, weight);
            return 0;
        }
        self->applyToNode(node, timePos);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::applyToNode: %s", error.c_str());
}

// Ogre::Animation::setInterpolationMode(Ogre::Animation::InterpolationMode im) -> void  [OgreAnimation.h:345, exported]
int AnimationBinding::setInterpolationMode(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Animation::InterpolationMode im = (Ogre::Animation::InterpolationMode)luaL_checkinteger(L, 2);
        self->setInterpolationMode(im);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::setInterpolationMode: %s", error.c_str());
}

// Ogre::Animation::getInterpolationMode() const -> Ogre::Animation::InterpolationMode  [OgreAnimation.h:351, exported]
int AnimationBinding::getInterpolationMode(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Animation::InterpolationMode result = self->getInterpolationMode();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::getInterpolationMode: %s", error.c_str());
}

// Ogre::Animation::setRotationInterpolationMode(Ogre::Animation::RotationInterpolationMode im) -> void  [OgreAnimation.h:362, exported]
int AnimationBinding::setRotationInterpolationMode(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Animation::RotationInterpolationMode im = (Ogre::Animation::RotationInterpolationMode)luaL_checkinteger(L, 2);
        self->setRotationInterpolationMode(im);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::setRotationInterpolationMode: %s", error.c_str());
}

// Ogre::Animation::getRotationInterpolationMode() const -> Ogre::Animation::RotationInterpolationMode  [OgreAnimation.h:368, exported]
int AnimationBinding::getRotationInterpolationMode(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Animation::RotationInterpolationMode result = self->getRotationInterpolationMode();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::getRotationInterpolationMode: %s", error.c_str());
}

// Ogre::Animation::optimise(bool discardIdentityNodeTracks = true) -> void  [OgreAnimation.h:451, exported]
int AnimationBinding::optimise(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool discardIdentityNodeTracks = lua_toboolean(L, 2) != 0;
            self->optimise(discardIdentityNodeTracks);
            return 0;
        }
        self->optimise();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::optimise: %s", error.c_str());
}

// Ogre::Animation::getUseBaseKeyFrame() const -> bool  [OgreAnimation.h:522, exported]
int AnimationBinding::getUseBaseKeyFrame(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getUseBaseKeyFrame();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::getUseBaseKeyFrame: %s", error.c_str());
}

// Ogre::Animation::getBaseKeyFrameTime() const -> Ogre::Real  [OgreAnimation.h:524, exported]
int AnimationBinding::getBaseKeyFrameTime(lua_State* L)
{
    Ogre::Animation* self = AnimationBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getBaseKeyFrameTime();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::getBaseKeyFrameTime: %s", error.c_str());
}

// Statics and constructors

// Ogre::Animation::setDefaultInterpolationMode(Ogre::Animation::InterpolationMode im) -> void  [OgreAnimation.h:377, exported]
int AnimationBinding::setDefaultInterpolationMode(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Animation::InterpolationMode im = (Ogre::Animation::InterpolationMode)luaL_checkinteger(L, 1);
        Ogre::Animation::setDefaultInterpolationMode(im);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::setDefaultInterpolationMode: %s", error.c_str());
}

// Ogre::Animation::getDefaultInterpolationMode() -> Ogre::Animation::InterpolationMode  [OgreAnimation.h:380, exported]
int AnimationBinding::getDefaultInterpolationMode(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Animation::InterpolationMode result = Ogre::Animation::getDefaultInterpolationMode();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::getDefaultInterpolationMode: %s", error.c_str());
}

// Ogre::Animation::setDefaultRotationInterpolationMode(Ogre::Animation::RotationInterpolationMode im) -> void  [OgreAnimation.h:388, exported]
int AnimationBinding::setDefaultRotationInterpolationMode(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Animation::RotationInterpolationMode im = (Ogre::Animation::RotationInterpolationMode)luaL_checkinteger(L, 1);
        Ogre::Animation::setDefaultRotationInterpolationMode(im);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::setDefaultRotationInterpolationMode: %s", error.c_str());
}

// Ogre::Animation::getDefaultRotationInterpolationMode() -> Ogre::Animation::RotationInterpolationMode  [OgreAnimation.h:391, exported]
int AnimationBinding::getDefaultRotationInterpolationMode(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Animation::RotationInterpolationMode result = Ogre::Animation::getDefaultRotationInterpolationMode();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Animation::getDefaultRotationInterpolationMode: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 138: Ogre::NodeAnimationTrack * createNodeTrack(...) - returns unbound Ogre type Ogre::NodeAnimationTrack (tier 3)
  line 144: Ogre::OldNodeAnimationTrack * createOldNodeTrack(...) - returns unbound Ogre type Ogre::OldNodeAnimationTrack (tier 3)
  line 150: Ogre::NumericAnimationTrack * createNumericTrack(...) - returns unbound Ogre type Ogre::NumericAnimationTrack (tier 3)
  line 159: Ogre::VertexAnimationTrack * createVertexTrack(...) - returns unbound Ogre type Ogre::VertexAnimationTrack (tier 3)
  line 169: Ogre::NodeAnimationTrack * createNodeTrack(...) - returns unbound Ogre type Ogre::NodeAnimationTrack (tier 3)
  line 179: Ogre::OldNodeAnimationTrack * createOldNodeTrack(...) - returns unbound Ogre type Ogre::OldNodeAnimationTrack (tier 3)
  line 186: Ogre::NumericAnimationTrack * createNumericTrack(...) - returns unbound Ogre type Ogre::NumericAnimationTrack (tier 3)
  line 195: Ogre::VertexAnimationTrack * createVertexTrack(...) - returns unbound Ogre type Ogre::VertexAnimationTrack (tier 3)
  line 202: Ogre::NodeAnimationTrack * getNodeTrack(...) - returns unbound Ogre type Ogre::NodeAnimationTrack (tier 3)
  line 208: Ogre::OldNodeAnimationTrack * getOldNodeTrack(...) - returns unbound Ogre type Ogre::OldNodeAnimationTrack (tier 3)
  line 217: Ogre::NumericAnimationTrack * getNumericTrack(...) - returns unbound Ogre type Ogre::NumericAnimationTrack (tier 3)
  line 226: Ogre::VertexAnimationTrack * getVertexTrack(...) - returns unbound Ogre type Ogre::VertexAnimationTrack (tier 3)
  line 299: void apply(...) - unsupported arg type (Ogre::AnimationState::BoneBlendMask)
  line 322: void applyToAnimable(...) - unsupported arg type (Ogre::AnimableValuePtr)
  line 331: void applyToVertexData(...) - returns unbound Ogre type Ogre::VertexData (tier 3)
  line 406: const Ogre::Animation::NodeTrackList & _getNodeTrackList(...) - internal API (underscore prefix)
  line 408: const Ogre::Animation::OldNodeTrackList & _getOldNodeTrackList(...) - internal API (underscore prefix)
  line 411: Ogre::Animation::NodeTrackIterator getNodeTrackIterator(...) - Ogre iterator type
  line 415: Ogre::Animation::OldNodeTrackIterator getOldNodeTrackIterator(...) - Ogre iterator type
  line 419: const Ogre::Animation::NumericTrackList & _getNumericTrackList(...) - internal API (underscore prefix)
  line 422: Ogre::Animation::NumericTrackIterator getNumericTrackIterator(...) - Ogre iterator type
  line 426: const Ogre::Animation::VertexTrackList & _getVertexTrackList(...) - internal API (underscore prefix)
  line 429: Ogre::Animation::VertexTrackIterator getVertexTrackIterator(...) - Ogre iterator type
  line 463: void _collectIdentityOldNodeTracks(...) - internal API (underscore prefix)
  line 467: void _destroyOldNodeTracks(...) - internal API (underscore prefix)
  line 475: Ogre::Animation * clone(...) - not exported from OgreMain_x64
  line 479: void _keyFrameListChanged(...) - internal API (underscore prefix)
  line 491: Ogre::TimeIndex _getTimeIndex(...) - internal API (underscore prefix)
  line 520: void setUseBaseKeyFrame(...) - not exported from OgreMain_x64
  line 526: const Ogre::String & getBaseKeyFrameAnimationName(...) - not exported from OgreMain_x64
  line 529: void _applyBaseKeyFrame(...) - internal API (underscore prefix)
  line 531: void _notifyContainer(...) - internal API (underscore prefix)
  line 533: Ogre::AnimationContainer * getContainer(...) - returns unbound Ogre type Ogre::AnimationContainer (tier 3)
*/

// Registration

int AnimationBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Animation", (void*)getInstance(L, 1));
}

void AnimationBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", AnimationBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getName", AnimationBinding::getName },
        { "getLength", AnimationBinding::getLength },
        { "setLength", AnimationBinding::setLength },
        { "getNumNodeTracks", AnimationBinding::getNumNodeTracks },
        { "getNumOldNodeTracks", AnimationBinding::getNumOldNodeTracks },
        { "hasOldNodeTrack", AnimationBinding::hasOldNodeTrack },
        { "getNumNumericTracks", AnimationBinding::getNumNumericTracks },
        { "hasNumericTrack", AnimationBinding::hasNumericTrack },
        { "getNumVertexTracks", AnimationBinding::getNumVertexTracks },
        { "hasVertexTrack", AnimationBinding::hasVertexTrack },
        { "destroyOldNodeTrack", AnimationBinding::destroyOldNodeTrack },
        { "destroyNumericTrack", AnimationBinding::destroyNumericTrack },
        { "destroyVertexTrack", AnimationBinding::destroyVertexTrack },
        { "destroyAllTracks", AnimationBinding::destroyAllTracks },
        { "destroyAllNodeTracks", AnimationBinding::destroyAllNodeTracks },
        { "destroyAllOldNodeTracks", AnimationBinding::destroyAllOldNodeTracks },
        { "destroyAllNumericTracks", AnimationBinding::destroyAllNumericTracks },
        { "destroyAllVertexTracks", AnimationBinding::destroyAllVertexTracks },
        { "apply", AnimationBinding::apply },
        { "applyToNode", AnimationBinding::applyToNode },
        { "setInterpolationMode", AnimationBinding::setInterpolationMode },
        { "getInterpolationMode", AnimationBinding::getInterpolationMode },
        { "setRotationInterpolationMode", AnimationBinding::setRotationInterpolationMode },
        { "getRotationInterpolationMode", AnimationBinding::getRotationInterpolationMode },
        { "optimise", AnimationBinding::optimise },
        { "getUseBaseKeyFrame", AnimationBinding::getUseBaseKeyFrame },
        { "getBaseKeyFrameTime", AnimationBinding::getBaseKeyFrameTime },
        { 0, 0 }
    };

    registerClass(
        L,
        AnimationBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, AnimationBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Animation");
    registerStaticMethod(L, "setDefaultInterpolationMode", AnimationBinding::setDefaultInterpolationMode);
    registerStaticMethod(L, "getDefaultInterpolationMode", AnimationBinding::getDefaultInterpolationMode);
    registerStaticMethod(L, "setDefaultRotationInterpolationMode", AnimationBinding::setDefaultRotationInterpolationMode);
    registerStaticMethod(L, "getDefaultRotationInterpolationMode", AnimationBinding::getDefaultRotationInterpolationMode);
    lua_pop(L, 1);
}

} // namespace KenshiLua
