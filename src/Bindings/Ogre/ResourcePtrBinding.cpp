// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class ResourcePtr
// Source: ogre/OgreSharedPtr.h template Ogre::SharedPtr<Ogre::Resource>
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSharedPtr.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/ResourcePtrBinding.h"
#include "Bindings/Ogre/ResourceBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::SharedPtr<Ogre::Resource>* ResourcePtrBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::SharedPtr<Ogre::Resource> >(L, idx, ResourcePtrBinding::getMetatableName());
}

// Methods

// Ogre::SharedPtr::get() const -> Ogre::Resource *  [OgreSharedPtr.h:265, inline]
int ResourcePtrBinding::get(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Resource>* self = ResourcePtrBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Resource* result = self->get();
        OgreBindings::pushResource(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Resource>::get: %s", error.c_str());
}

// Ogre::SharedPtr::unique() const -> bool  [OgreSharedPtr.h:280, inline]
int ResourcePtrBinding::unique(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Resource>* self = ResourcePtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Resource>::unique: %s", error.c_str());
}

// Ogre::SharedPtr::useCount() const -> unsigned int  [OgreSharedPtr.h:281, inline]
int ResourcePtrBinding::useCount(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Resource>* self = ResourcePtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Resource>::useCount: %s", error.c_str());
}

// Ogre::SharedPtr::getPointer() const -> Ogre::Resource *  [OgreSharedPtr.h:284, inline]
int ResourcePtrBinding::getPointer(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Resource>* self = ResourcePtrBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Resource* result = self->getPointer();
        OgreBindings::pushResource(L, result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Resource>::getPointer: %s", error.c_str());
}

// Ogre::SharedPtr::isNull() const -> bool  [OgreSharedPtr.h:286, inline]
int ResourcePtrBinding::isNull(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Resource>* self = ResourcePtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Resource>::isNull: %s", error.c_str());
}

// Ogre::SharedPtr::setNull() -> void  [OgreSharedPtr.h:288, inline]
int ResourcePtrBinding::setNull(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Resource>* self = ResourcePtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Resource>::setNull: %s", error.c_str());
}

// Statics and constructors

// Ogre::SharedPtr::SharedPtr<T>() -> void  [OgreSharedPtr.h:145, inline]
static int ResourcePtr_ResourcePtr_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Resource> constructed = Ogre::SharedPtr<Ogre::Resource>();
        pushValue<Ogre::SharedPtr<Ogre::Resource> >(L, constructed, ResourcePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.ResourcePtr: %s", error.c_str());
}

// Ogre::SharedPtr::SharedPtr<T>(const Ogre::SharedPtr<Ogre::Resource> & r) -> void  [OgreSharedPtr.h:173, inline]
static int ResourcePtr_ResourcePtr_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Resource> r = *checkObject<Ogre::SharedPtr<Ogre::Resource> >(L, 2, ResourcePtrBinding::getMetatableName());
        Ogre::SharedPtr<Ogre::Resource> constructed = Ogre::SharedPtr<Ogre::Resource>(r);
        pushValue<Ogre::SharedPtr<Ogre::Resource> >(L, constructed, ResourcePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.ResourcePtr: %s", error.c_str());
}

// Overloads: ResourcePtr() and ResourcePtr(ResourcePtr r).
int ResourcePtrBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return ResourcePtr_ResourcePtr_0(L, argc);
    if (argc == 1 && testObject<Ogre::SharedPtr<Ogre::Resource> >(L, 2, ResourcePtrBinding::getMetatableName()) != nullptr) return ResourcePtr_ResourcePtr_1(L, argc);
    return luaL_error(L, "Ogre.ResourcePtr: no matching constructor; expected ResourcePtr() or ResourcePtr(ResourcePtr r)");
}

/*
Skipped methods needing manual binding:
  line 167: void SharedPtr(...) - template method
  line 183: Ogre::SharedPtr<Ogre::Resource> & operator_assign(...) - operator
  line 208: void SharedPtr(...) - template method
  line 225: Ogre::SharedPtr<Ogre::Resource> & operator_assign(...) - template method
  line 245: Ogre::SharedPtr<Y> staticCast(...) - template method
  line 254: Ogre::SharedPtr<Y> dynamicCast(...) - template method
  line 263: Ogre::Resource & operator_mul(...) - use get()
  line 264: Ogre::Resource * operator_arrow(...) - use get()
  line 274: void bind(...) - takes ownership of an engine-owned object
  line 282: void setUseCount(...) - corrupts reference counting
*/

// Registration

static int ResourcePtr_eq(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Resource>* a = testObject<Ogre::SharedPtr<Ogre::Resource> >(L, 1, ResourcePtrBinding::getMetatableName());
    Ogre::SharedPtr<Ogre::Resource>* b = testObject<Ogre::SharedPtr<Ogre::Resource> >(L, 2, ResourcePtrBinding::getMetatableName());
    lua_pushboolean(L, (a && b && a->getPointer() == b->getPointer()) ? 1 : 0);
    return 1;
}

int ResourcePtrBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.ResourcePtr", (void*)getInstance(L, 1));
}

void ResourcePtrBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::SharedPtr<Ogre::Resource> > },
        { "__tostring", ResourcePtrBinding::tostring },
        { "__eq",       ResourcePtr_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "get", ResourcePtrBinding::get },
        { "unique", ResourcePtrBinding::unique },
        { "useCount", ResourcePtrBinding::useCount },
        { "getPointer", ResourcePtrBinding::getPointer },
        { "isNull", ResourcePtrBinding::isNull },
        { "setNull", ResourcePtrBinding::setNull },
        { 0, 0 }
    };

    registerClass(
        L,
        ResourcePtrBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ResourcePtrBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.ResourcePtr");
    registerConstructor(L, ResourcePtrBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
