// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class SkeletonPtr
// Source: ogre/OgreSharedPtr.h template Ogre::SharedPtr<Ogre::Skeleton>
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSharedPtr.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/SkeletonPtrBinding.h"
#include "Bindings/Ogre/SkeletonBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::SharedPtr<Ogre::Skeleton>* SkeletonPtrBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::SharedPtr<Ogre::Skeleton> >(L, idx, SkeletonPtrBinding::getMetatableName());
}

// Methods

// Ogre::SharedPtr::get() const -> Ogre::Skeleton *  [OgreSharedPtr.h:265, inline]
int SkeletonPtrBinding::get(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Skeleton>* self = SkeletonPtrBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Skeleton* result = self->get();
        pushObject<Ogre::Skeleton>(L, result, SkeletonBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Skeleton>::get: %s", error.c_str());
}

// Ogre::SharedPtr::unique() const -> bool  [OgreSharedPtr.h:280, inline]
int SkeletonPtrBinding::unique(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Skeleton>* self = SkeletonPtrBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->unique();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Skeleton>::unique: %s", error.c_str());
}

// Ogre::SharedPtr::useCount() const -> unsigned int  [OgreSharedPtr.h:281, inline]
int SkeletonPtrBinding::useCount(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Skeleton>* self = SkeletonPtrBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned int result = self->useCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Skeleton>::useCount: %s", error.c_str());
}

// Ogre::SharedPtr::getPointer() const -> Ogre::Skeleton *  [OgreSharedPtr.h:284, inline]
int SkeletonPtrBinding::getPointer(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Skeleton>* self = SkeletonPtrBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Skeleton* result = self->getPointer();
        pushObject<Ogre::Skeleton>(L, result, SkeletonBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Skeleton>::getPointer: %s", error.c_str());
}

// Ogre::SharedPtr::isNull() const -> bool  [OgreSharedPtr.h:286, inline]
int SkeletonPtrBinding::isNull(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Skeleton>* self = SkeletonPtrBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isNull();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Skeleton>::isNull: %s", error.c_str());
}

// Ogre::SharedPtr::setNull() -> void  [OgreSharedPtr.h:288, inline]
int SkeletonPtrBinding::setNull(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Skeleton>* self = SkeletonPtrBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->setNull();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Skeleton>::setNull: %s", error.c_str());
}

// Statics and constructors

// Ogre::SharedPtr::SharedPtr<T>() -> void  [OgreSharedPtr.h:145, inline]
static int SkeletonPtr_SkeletonPtr_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Skeleton> constructed = Ogre::SharedPtr<Ogre::Skeleton>();
        pushValue<Ogre::SharedPtr<Ogre::Skeleton> >(L, constructed, SkeletonPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.SkeletonPtr: %s", error.c_str());
}

// Ogre::SharedPtr::SharedPtr<T>(const Ogre::SharedPtr<Ogre::Skeleton> & r) -> void  [OgreSharedPtr.h:173, inline]
static int SkeletonPtr_SkeletonPtr_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Skeleton> r = *checkObject<Ogre::SharedPtr<Ogre::Skeleton> >(L, 2, SkeletonPtrBinding::getMetatableName());
        Ogre::SharedPtr<Ogre::Skeleton> constructed = Ogre::SharedPtr<Ogre::Skeleton>(r);
        pushValue<Ogre::SharedPtr<Ogre::Skeleton> >(L, constructed, SkeletonPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.SkeletonPtr: %s", error.c_str());
}

// Overloads: SkeletonPtr() and SkeletonPtr(SkeletonPtr r).
int SkeletonPtrBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return SkeletonPtr_SkeletonPtr_0(L, argc);
    if (argc == 1 && testObject<Ogre::SharedPtr<Ogre::Skeleton> >(L, 2, SkeletonPtrBinding::getMetatableName()) != nullptr) return SkeletonPtr_SkeletonPtr_1(L, argc);
    return luaL_error(L, "Ogre.SkeletonPtr: no matching constructor; expected SkeletonPtr() or SkeletonPtr(SkeletonPtr r)");
}

/*
Skipped methods needing manual binding:
  line 167: void SharedPtr(...) - template method
  line 183: Ogre::SharedPtr<Ogre::Skeleton> & operator_assign(...) - operator
  line 208: void SharedPtr(...) - template method
  line 225: Ogre::SharedPtr<Ogre::Skeleton> & operator_assign(...) - template method
  line 245: Ogre::SharedPtr<Y> staticCast(...) - template method
  line 254: Ogre::SharedPtr<Y> dynamicCast(...) - template method
  line 263: Ogre::Skeleton & operator_mul(...) - use get()
  line 264: Ogre::Skeleton * operator_arrow(...) - use get()
  line 274: void bind(...) - takes ownership of an engine-owned object
  line 282: void setUseCount(...) - corrupts reference counting
*/

// Registration

static int SkeletonPtr_eq(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Skeleton>* a = testObject<Ogre::SharedPtr<Ogre::Skeleton> >(L, 1, SkeletonPtrBinding::getMetatableName());
    Ogre::SharedPtr<Ogre::Skeleton>* b = testObject<Ogre::SharedPtr<Ogre::Skeleton> >(L, 2, SkeletonPtrBinding::getMetatableName());
    lua_pushboolean(L, (a && b && a->getPointer() == b->getPointer()) ? 1 : 0);
    return 1;
}

int SkeletonPtrBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.SkeletonPtr", (void*)getInstance(L, 1));
}

void SkeletonPtrBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::SharedPtr<Ogre::Skeleton> > },
        { "__tostring", SkeletonPtrBinding::tostring },
        { "__eq",       SkeletonPtr_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "get", SkeletonPtrBinding::get },
        { "unique", SkeletonPtrBinding::unique },
        { "useCount", SkeletonPtrBinding::useCount },
        { "getPointer", SkeletonPtrBinding::getPointer },
        { "isNull", SkeletonPtrBinding::isNull },
        { "setNull", SkeletonPtrBinding::setNull },
        { 0, 0 }
    };

    registerClass(
        L,
        SkeletonPtrBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, SkeletonPtrBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.SkeletonPtr");
    registerConstructor(L, SkeletonPtrBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
