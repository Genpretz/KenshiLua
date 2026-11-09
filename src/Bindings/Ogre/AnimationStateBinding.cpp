// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class AnimationState
// Source: ogre/OgreAnimationState.h class Ogre::AnimationState
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreAnimationState.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/AnimationStateBinding.h"
#include "Bindings/Ogre/AnimationStateSetBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::AnimationState* AnimationStateBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::AnimationState>(L, idx, AnimationStateBinding::getMetatableName());
}

// Methods

// Ogre::AnimationState::getAnimationName() const -> const Ogre::String &  [OgreAnimationState.h:82, exported]
int AnimationStateBinding::getAnimationName(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getAnimationName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::getAnimationName: %s", error.c_str());
}

// Ogre::AnimationState::getTimePosition() const -> Ogre::Real  [OgreAnimationState.h:84, exported]
int AnimationStateBinding::getTimePosition(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getTimePosition();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::getTimePosition: %s", error.c_str());
}

// Ogre::AnimationState::setTimePosition(Ogre::Real timePos) -> void  [OgreAnimationState.h:86, exported]
int AnimationStateBinding::setTimePosition(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real timePos = (Ogre::Real)luaL_checknumber(L, 2);
        self->setTimePosition(timePos);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::setTimePosition: %s", error.c_str());
}

// Ogre::AnimationState::getLength() const -> Ogre::Real  [OgreAnimationState.h:88, exported]
int AnimationStateBinding::getLength(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::AnimationState::getLength: %s", error.c_str());
}

// Ogre::AnimationState::setLength(Ogre::Real len) -> void  [OgreAnimationState.h:90, exported]
int AnimationStateBinding::setLength(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::AnimationState::setLength: %s", error.c_str());
}

// Ogre::AnimationState::getWeight() const -> Ogre::Real  [OgreAnimationState.h:92, exported]
int AnimationStateBinding::getWeight(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getWeight();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::getWeight: %s", error.c_str());
}

// Ogre::AnimationState::setWeight(Ogre::Real weight) -> void  [OgreAnimationState.h:94, exported]
int AnimationStateBinding::setWeight(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real weight = (Ogre::Real)luaL_checknumber(L, 2);
        self->setWeight(weight);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::setWeight: %s", error.c_str());
}

// Ogre::AnimationState::addTime(Ogre::Real offset) -> void  [OgreAnimationState.h:100, exported]
int AnimationStateBinding::addTime(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real offset = (Ogre::Real)luaL_checknumber(L, 2);
        self->addTime(offset);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::addTime: %s", error.c_str());
}

// Ogre::AnimationState::hasEnded() const -> bool  [OgreAnimationState.h:103, exported]
int AnimationStateBinding::hasEnded(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasEnded();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::hasEnded: %s", error.c_str());
}

// Ogre::AnimationState::getEnabled() const -> bool  [OgreAnimationState.h:106, exported]
int AnimationStateBinding::getEnabled(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::getEnabled: %s", error.c_str());
}

// Ogre::AnimationState::setEnabled(bool enabled) -> void  [OgreAnimationState.h:108, exported]
int AnimationStateBinding::setEnabled(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        self->setEnabled(enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::setEnabled: %s", error.c_str());
}

// Ogre::AnimationState::setLoop(bool loop) -> void  [OgreAnimationState.h:118, inline]
int AnimationStateBinding::setLoop(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool loop = lua_toboolean(L, 2) != 0;
        self->setLoop(loop);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::setLoop: %s", error.c_str());
}

// Ogre::AnimationState::getLoop() const -> bool  [OgreAnimationState.h:120, inline]
int AnimationStateBinding::getLoop(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getLoop();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::getLoop: %s", error.c_str());
}

// Ogre::AnimationState::copyStateFrom(const Ogre::AnimationState & animState) -> void  [OgreAnimationState.h:126, exported]
int AnimationStateBinding::copyStateFrom(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::AnimationState* animState = checkObject<Ogre::AnimationState>(L, 2, AnimationStateBinding::getMetatableName());
        self->copyStateFrom(*animState);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::copyStateFrom: %s", error.c_str());
}

// Ogre::AnimationState::getParent() const -> Ogre::AnimationStateSet *  [OgreAnimationState.h:129, inline]
int AnimationStateBinding::getParent(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::AnimationStateSet* result = self->getParent();
        pushObject<Ogre::AnimationStateSet>(L, result, AnimationStateSetBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::getParent: %s", error.c_str());
}

// Ogre::AnimationState::createBlendMask(size_t blendMaskSizeHint, float initialWeight = 1.0f) -> void  [OgreAnimationState.h:141, exported]
int AnimationStateBinding::createBlendMask(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        size_t blendMaskSizeHint = (size_t)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            float initialWeight = (float)luaL_checknumber(L, 3);
            self->createBlendMask(blendMaskSizeHint, initialWeight);
            return 0;
        }
        self->createBlendMask(blendMaskSizeHint);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::createBlendMask: %s", error.c_str());
}

// Ogre::AnimationState::destroyBlendMask() -> void  [OgreAnimationState.h:143, exported]
int AnimationStateBinding::destroyBlendMask(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->destroyBlendMask();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::destroyBlendMask: %s", error.c_str());
}

// Ogre::AnimationState::hasBlendMask() const -> bool  [OgreAnimationState.h:163, inline]
int AnimationStateBinding::hasBlendMask(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasBlendMask();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::hasBlendMask: %s", error.c_str());
}

// Ogre::AnimationState::setBlendMaskEntry(size_t boneHandle, float weight) -> void  [OgreAnimationState.h:165, exported]
int AnimationStateBinding::setBlendMaskEntry(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t boneHandle = (size_t)luaL_checkinteger(L, 2);
        float weight = (float)luaL_checknumber(L, 3);
        self->setBlendMaskEntry(boneHandle, weight);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::setBlendMaskEntry: %s", error.c_str());
}

// Ogre::AnimationState::getBlendMaskEntry(size_t boneHandle) const -> float  [OgreAnimationState.h:167, inline]
int AnimationStateBinding::getBlendMaskEntry(lua_State* L)
{
    Ogre::AnimationState* self = AnimationStateBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t boneHandle = (size_t)luaL_checkinteger(L, 2);
        float result = self->getBlendMaskEntry(boneHandle);
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationState::getBlendMaskEntry: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 111: bool operator_eq(...) - operator
  line 113: bool operator_ne(...) - operator
  line 151: void _setBlendMaskData(...) - internal API (underscore prefix)
  line 159: void _setBlendMask(...) - internal API (underscore prefix)
  line 161: const Ogre::AnimationState::BoneBlendMask * getBlendMask(...) - unsupported return type (Ogre::AnimationState::BoneBlendMask)
*/

// Registration

int AnimationStateBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.AnimationState", (void*)getInstance(L, 1));
}

void AnimationStateBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", AnimationStateBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getAnimationName", AnimationStateBinding::getAnimationName },
        { "getTimePosition", AnimationStateBinding::getTimePosition },
        { "setTimePosition", AnimationStateBinding::setTimePosition },
        { "getLength", AnimationStateBinding::getLength },
        { "setLength", AnimationStateBinding::setLength },
        { "getWeight", AnimationStateBinding::getWeight },
        { "setWeight", AnimationStateBinding::setWeight },
        { "addTime", AnimationStateBinding::addTime },
        { "hasEnded", AnimationStateBinding::hasEnded },
        { "getEnabled", AnimationStateBinding::getEnabled },
        { "setEnabled", AnimationStateBinding::setEnabled },
        { "setLoop", AnimationStateBinding::setLoop },
        { "getLoop", AnimationStateBinding::getLoop },
        { "copyStateFrom", AnimationStateBinding::copyStateFrom },
        { "getParent", AnimationStateBinding::getParent },
        { "createBlendMask", AnimationStateBinding::createBlendMask },
        { "destroyBlendMask", AnimationStateBinding::destroyBlendMask },
        { "hasBlendMask", AnimationStateBinding::hasBlendMask },
        { "setBlendMaskEntry", AnimationStateBinding::setBlendMaskEntry },
        { "getBlendMaskEntry", AnimationStateBinding::getBlendMaskEntry },
        { 0, 0 }
    };

    registerClass(
        L,
        AnimationStateBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, AnimationStateBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
