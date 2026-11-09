// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class AnimationStateSet
// Source: ogre/OgreAnimationState.h class Ogre::AnimationStateSet
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreAnimationState.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/AnimationStateSetBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::AnimationStateSet* AnimationStateSetBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::AnimationStateSet>(L, idx, AnimationStateSetBinding::getMetatableName());
}

// Methods

// Ogre::AnimationStateSet::removeAllAnimationStates() -> void  [OgreAnimationState.h:224, exported]
int AnimationStateSetBinding::removeAllAnimationStates(lua_State* L)
{
    Ogre::AnimationStateSet* self = AnimationStateSetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeAllAnimationStates();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationStateSet::removeAllAnimationStates: %s", error.c_str());
}

// Ogre::AnimationStateSet::copyMatchingState(Ogre::AnimationStateSet * target) const -> void  [OgreAnimationState.h:241, exported]
int AnimationStateSetBinding::copyMatchingState(lua_State* L)
{
    Ogre::AnimationStateSet* self = AnimationStateSetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::AnimationStateSet* target = checkObject<Ogre::AnimationStateSet>(L, 2, AnimationStateSetBinding::getMetatableName());
        self->copyMatchingState(target);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationStateSet::copyMatchingState: %s", error.c_str());
}

// Ogre::AnimationStateSet::getDirtyFrameNumber() const -> unsigned long  [OgreAnimationState.h:245, inline]
int AnimationStateSetBinding::getDirtyFrameNumber(lua_State* L)
{
    Ogre::AnimationStateSet* self = AnimationStateSetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned long result = self->getDirtyFrameNumber();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationStateSet::getDirtyFrameNumber: %s", error.c_str());
}

// Ogre::AnimationStateSet::hasEnabledAnimationState() const -> bool  [OgreAnimationState.h:250, inline]
int AnimationStateSetBinding::hasEnabledAnimationState(lua_State* L)
{
    Ogre::AnimationStateSet* self = AnimationStateSetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasEnabledAnimationState();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationStateSet::hasEnabledAnimationState: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 215: Ogre::AnimationState * createAnimationState(...) - not exported from OgreMain_x64
  line 218: Ogre::AnimationState * getAnimationState(...) - not exported from OgreMain_x64
  line 220: bool hasAnimationState(...) - not exported from OgreMain_x64
  line 222: void removeAnimationState(...) - not exported from OgreMain_x64
  line 232: Ogre::AnimationStateIterator getAnimationStateIterator(...) - not exported from OgreMain_x64
  line 239: Ogre::ConstAnimationStateIterator getAnimationStateIterator(...) - not exported from OgreMain_x64
  line 243: void _notifyDirty(...) - internal API (underscore prefix)
  line 248: void _notifyAnimationStateEnabled(...) - internal API (underscore prefix)
  line 257: Ogre::ConstEnabledAnimationStateIterator getEnabledAnimationStateIterator(...) - Ogre iterator type
*/

/*
Skipped properties needing manual binding:
  line 200: mutex (boost::recursive_mutex) - unsupported type
*/

// Registration

int AnimationStateSetBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.AnimationStateSet", (void*)getInstance(L, 1));
}

void AnimationStateSetBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", AnimationStateSetBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "removeAllAnimationStates", AnimationStateSetBinding::removeAllAnimationStates },
        { "copyMatchingState", AnimationStateSetBinding::copyMatchingState },
        { "getDirtyFrameNumber", AnimationStateSetBinding::getDirtyFrameNumber },
        { "hasEnabledAnimationState", AnimationStateSetBinding::hasEnabledAnimationState },
        { 0, 0 }
    };

    registerClass(
        L,
        AnimationStateSetBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, AnimationStateSetBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
