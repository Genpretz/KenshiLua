// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class MeshPtr
// Source: ogre/OgreSharedPtr.h template Ogre::SharedPtr<Ogre::Mesh>
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSharedPtr.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/MeshPtrBinding.h"
#include "Bindings/Ogre/MeshBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::SharedPtr<Ogre::Mesh>* MeshPtrBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::SharedPtr<Ogre::Mesh> >(L, idx, MeshPtrBinding::getMetatableName());
}

// Methods

// Ogre::SharedPtr::get() const -> Ogre::Mesh *  [OgreSharedPtr.h:265, inline]
int MeshPtrBinding::get(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Mesh>* self = MeshPtrBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Mesh* result = self->get();
        pushObject<Ogre::Mesh>(L, result, MeshBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Mesh>::get: %s", error.c_str());
}

// Ogre::SharedPtr::unique() const -> bool  [OgreSharedPtr.h:280, inline]
int MeshPtrBinding::unique(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Mesh>* self = MeshPtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Mesh>::unique: %s", error.c_str());
}

// Ogre::SharedPtr::useCount() const -> unsigned int  [OgreSharedPtr.h:281, inline]
int MeshPtrBinding::useCount(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Mesh>* self = MeshPtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Mesh>::useCount: %s", error.c_str());
}

// Ogre::SharedPtr::getPointer() const -> Ogre::Mesh *  [OgreSharedPtr.h:284, inline]
int MeshPtrBinding::getPointer(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Mesh>* self = MeshPtrBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Mesh* result = self->getPointer();
        pushObject<Ogre::Mesh>(L, result, MeshBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Mesh>::getPointer: %s", error.c_str());
}

// Ogre::SharedPtr::isNull() const -> bool  [OgreSharedPtr.h:286, inline]
int MeshPtrBinding::isNull(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Mesh>* self = MeshPtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Mesh>::isNull: %s", error.c_str());
}

// Ogre::SharedPtr::setNull() -> void  [OgreSharedPtr.h:288, inline]
int MeshPtrBinding::setNull(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Mesh>* self = MeshPtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Mesh>::setNull: %s", error.c_str());
}

// Statics and constructors

// Ogre::SharedPtr::SharedPtr<T>() -> void  [OgreSharedPtr.h:145, inline]
static int MeshPtr_MeshPtr_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Mesh> constructed = Ogre::SharedPtr<Ogre::Mesh>();
        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, constructed, MeshPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.MeshPtr: %s", error.c_str());
}

// Ogre::SharedPtr::SharedPtr<T>(const Ogre::SharedPtr<Ogre::Mesh> & r) -> void  [OgreSharedPtr.h:173, inline]
static int MeshPtr_MeshPtr_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Mesh> r = *checkObject<Ogre::SharedPtr<Ogre::Mesh> >(L, 2, MeshPtrBinding::getMetatableName());
        Ogre::SharedPtr<Ogre::Mesh> constructed = Ogre::SharedPtr<Ogre::Mesh>(r);
        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, constructed, MeshPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.MeshPtr: %s", error.c_str());
}

// Overloads: MeshPtr() and MeshPtr(MeshPtr r).
int MeshPtrBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return MeshPtr_MeshPtr_0(L, argc);
    if (argc == 1 && testObject<Ogre::SharedPtr<Ogre::Mesh> >(L, 2, MeshPtrBinding::getMetatableName()) != nullptr) return MeshPtr_MeshPtr_1(L, argc);
    return luaL_error(L, "Ogre.MeshPtr: no matching constructor; expected MeshPtr() or MeshPtr(MeshPtr r)");
}

/*
Skipped methods needing manual binding:
  line 167: void SharedPtr(...) - template method
  line 183: Ogre::SharedPtr<Ogre::Mesh> & operator_assign(...) - operator
  line 208: void SharedPtr(...) - template method
  line 225: Ogre::SharedPtr<Ogre::Mesh> & operator_assign(...) - template method
  line 245: Ogre::SharedPtr<Y> staticCast(...) - template method
  line 254: Ogre::SharedPtr<Y> dynamicCast(...) - template method
  line 263: Ogre::Mesh & operator_mul(...) - use get()
  line 264: Ogre::Mesh * operator_arrow(...) - use get()
  line 274: void bind(...) - takes ownership of an engine-owned object
  line 282: void setUseCount(...) - corrupts reference counting
*/

// Registration

static int MeshPtr_eq(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Mesh>* a = testObject<Ogre::SharedPtr<Ogre::Mesh> >(L, 1, MeshPtrBinding::getMetatableName());
    Ogre::SharedPtr<Ogre::Mesh>* b = testObject<Ogre::SharedPtr<Ogre::Mesh> >(L, 2, MeshPtrBinding::getMetatableName());
    lua_pushboolean(L, (a && b && a->getPointer() == b->getPointer()) ? 1 : 0);
    return 1;
}

int MeshPtrBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.MeshPtr", (void*)getInstance(L, 1));
}

void MeshPtrBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::SharedPtr<Ogre::Mesh> > },
        { "__tostring", MeshPtrBinding::tostring },
        { "__eq",       MeshPtr_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "get", MeshPtrBinding::get },
        { "unique", MeshPtrBinding::unique },
        { "useCount", MeshPtrBinding::useCount },
        { "getPointer", MeshPtrBinding::getPointer },
        { "isNull", MeshPtrBinding::isNull },
        { "setNull", MeshPtrBinding::setNull },
        { 0, 0 }
    };

    registerClass(
        L,
        MeshPtrBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, MeshPtrBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.MeshPtr");
    registerConstructor(L, MeshPtrBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
