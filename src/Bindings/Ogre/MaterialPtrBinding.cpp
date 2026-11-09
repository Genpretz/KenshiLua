// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class MaterialPtr
// Source: ogre/OgreSharedPtr.h template Ogre::SharedPtr<Ogre::Material>
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSharedPtr.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/MaterialPtrBinding.h"
#include "Bindings/Ogre/MaterialBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::SharedPtr<Ogre::Material>* MaterialPtrBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::SharedPtr<Ogre::Material> >(L, idx, MaterialPtrBinding::getMetatableName());
}

// Methods

// Ogre::SharedPtr::get() const -> Ogre::Material *  [OgreSharedPtr.h:265, inline]
int MaterialPtrBinding::get(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Material>* self = MaterialPtrBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Material* result = self->get();
        pushObject<Ogre::Material>(L, result, MaterialBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Material>::get: %s", error.c_str());
}

// Ogre::SharedPtr::unique() const -> bool  [OgreSharedPtr.h:280, inline]
int MaterialPtrBinding::unique(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Material>* self = MaterialPtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Material>::unique: %s", error.c_str());
}

// Ogre::SharedPtr::useCount() const -> unsigned int  [OgreSharedPtr.h:281, inline]
int MaterialPtrBinding::useCount(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Material>* self = MaterialPtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Material>::useCount: %s", error.c_str());
}

// Ogre::SharedPtr::getPointer() const -> Ogre::Material *  [OgreSharedPtr.h:284, inline]
int MaterialPtrBinding::getPointer(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Material>* self = MaterialPtrBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Material* result = self->getPointer();
        pushObject<Ogre::Material>(L, result, MaterialBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Material>::getPointer: %s", error.c_str());
}

// Ogre::SharedPtr::isNull() const -> bool  [OgreSharedPtr.h:286, inline]
int MaterialPtrBinding::isNull(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Material>* self = MaterialPtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Material>::isNull: %s", error.c_str());
}

// Ogre::SharedPtr::setNull() -> void  [OgreSharedPtr.h:288, inline]
int MaterialPtrBinding::setNull(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Material>* self = MaterialPtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Material>::setNull: %s", error.c_str());
}

// Statics and constructors

// Ogre::SharedPtr::SharedPtr<T>() -> void  [OgreSharedPtr.h:145, inline]
static int MaterialPtr_MaterialPtr_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Material> constructed = Ogre::SharedPtr<Ogre::Material>();
        pushValue<Ogre::SharedPtr<Ogre::Material> >(L, constructed, MaterialPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.MaterialPtr: %s", error.c_str());
}

// Ogre::SharedPtr::SharedPtr<T>(const Ogre::SharedPtr<Ogre::Material> & r) -> void  [OgreSharedPtr.h:173, inline]
static int MaterialPtr_MaterialPtr_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Material> r = *checkObject<Ogre::SharedPtr<Ogre::Material> >(L, 2, MaterialPtrBinding::getMetatableName());
        Ogre::SharedPtr<Ogre::Material> constructed = Ogre::SharedPtr<Ogre::Material>(r);
        pushValue<Ogre::SharedPtr<Ogre::Material> >(L, constructed, MaterialPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.MaterialPtr: %s", error.c_str());
}

// Overloads: MaterialPtr() and MaterialPtr(MaterialPtr r).
int MaterialPtrBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return MaterialPtr_MaterialPtr_0(L, argc);
    if (argc == 1 && testObject<Ogre::SharedPtr<Ogre::Material> >(L, 2, MaterialPtrBinding::getMetatableName()) != nullptr) return MaterialPtr_MaterialPtr_1(L, argc);
    return luaL_error(L, "Ogre.MaterialPtr: no matching constructor; expected MaterialPtr() or MaterialPtr(MaterialPtr r)");
}

/*
Skipped methods needing manual binding:
  line 167: void SharedPtr(...) - template method
  line 183: Ogre::SharedPtr<Ogre::Material> & operator_assign(...) - operator
  line 208: void SharedPtr(...) - template method
  line 225: Ogre::SharedPtr<Ogre::Material> & operator_assign(...) - template method
  line 245: Ogre::SharedPtr<Y> staticCast(...) - template method
  line 254: Ogre::SharedPtr<Y> dynamicCast(...) - template method
  line 263: Ogre::Material & operator_mul(...) - use get()
  line 264: Ogre::Material * operator_arrow(...) - use get()
  line 274: void bind(...) - takes ownership of an engine-owned object
  line 282: void setUseCount(...) - corrupts reference counting
*/

// Registration

static int MaterialPtr_eq(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Material>* a = testObject<Ogre::SharedPtr<Ogre::Material> >(L, 1, MaterialPtrBinding::getMetatableName());
    Ogre::SharedPtr<Ogre::Material>* b = testObject<Ogre::SharedPtr<Ogre::Material> >(L, 2, MaterialPtrBinding::getMetatableName());
    lua_pushboolean(L, (a && b && a->getPointer() == b->getPointer()) ? 1 : 0);
    return 1;
}

int MaterialPtrBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.MaterialPtr", (void*)getInstance(L, 1));
}

void MaterialPtrBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::SharedPtr<Ogre::Material> > },
        { "__tostring", MaterialPtrBinding::tostring },
        { "__eq",       MaterialPtr_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "get", MaterialPtrBinding::get },
        { "unique", MaterialPtrBinding::unique },
        { "useCount", MaterialPtrBinding::useCount },
        { "getPointer", MaterialPtrBinding::getPointer },
        { "isNull", MaterialPtrBinding::isNull },
        { "setNull", MaterialPtrBinding::setNull },
        { 0, 0 }
    };

    registerClass(
        L,
        MaterialPtrBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, MaterialPtrBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.MaterialPtr");
    registerConstructor(L, MaterialPtrBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
