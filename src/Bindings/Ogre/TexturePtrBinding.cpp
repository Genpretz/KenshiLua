// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class TexturePtr
// Source: ogre/OgreSharedPtr.h template Ogre::SharedPtr<Ogre::Texture>
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSharedPtr.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/TexturePtrBinding.h"
#include "Bindings/Ogre/TextureBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::SharedPtr<Ogre::Texture>* TexturePtrBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::SharedPtr<Ogre::Texture> >(L, idx, TexturePtrBinding::getMetatableName());
}

// Methods

// Ogre::SharedPtr::get() const -> Ogre::Texture *  [OgreSharedPtr.h:265, inline]
int TexturePtrBinding::get(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Texture>* self = TexturePtrBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Texture* result = self->get();
        pushObject<Ogre::Texture>(L, result, TextureBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Texture>::get: %s", error.c_str());
}

// Ogre::SharedPtr::unique() const -> bool  [OgreSharedPtr.h:280, inline]
int TexturePtrBinding::unique(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Texture>* self = TexturePtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Texture>::unique: %s", error.c_str());
}

// Ogre::SharedPtr::useCount() const -> unsigned int  [OgreSharedPtr.h:281, inline]
int TexturePtrBinding::useCount(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Texture>* self = TexturePtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Texture>::useCount: %s", error.c_str());
}

// Ogre::SharedPtr::getPointer() const -> Ogre::Texture *  [OgreSharedPtr.h:284, inline]
int TexturePtrBinding::getPointer(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Texture>* self = TexturePtrBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Texture* result = self->getPointer();
        pushObject<Ogre::Texture>(L, result, TextureBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Texture>::getPointer: %s", error.c_str());
}

// Ogre::SharedPtr::isNull() const -> bool  [OgreSharedPtr.h:286, inline]
int TexturePtrBinding::isNull(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Texture>* self = TexturePtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Texture>::isNull: %s", error.c_str());
}

// Ogre::SharedPtr::setNull() -> void  [OgreSharedPtr.h:288, inline]
int TexturePtrBinding::setNull(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Texture>* self = TexturePtrBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SharedPtr<Ogre::Texture>::setNull: %s", error.c_str());
}

// Statics and constructors

// Ogre::SharedPtr::SharedPtr<T>() -> void  [OgreSharedPtr.h:145, inline]
static int TexturePtr_TexturePtr_0(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Texture> constructed = Ogre::SharedPtr<Ogre::Texture>();
        pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, constructed, TexturePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.TexturePtr: %s", error.c_str());
}

// Ogre::SharedPtr::SharedPtr<T>(const Ogre::SharedPtr<Ogre::Texture> & r) -> void  [OgreSharedPtr.h:173, inline]
static int TexturePtr_TexturePtr_1(lua_State* L, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Texture> r = *checkObject<Ogre::SharedPtr<Ogre::Texture> >(L, 2, TexturePtrBinding::getMetatableName());
        Ogre::SharedPtr<Ogre::Texture> constructed = Ogre::SharedPtr<Ogre::Texture>(r);
        pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, constructed, TexturePtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.TexturePtr: %s", error.c_str());
}

// Overloads: TexturePtr() and TexturePtr(TexturePtr r).
int TexturePtrBinding::construct(lua_State* L)
{
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return TexturePtr_TexturePtr_0(L, argc);
    if (argc == 1 && testObject<Ogre::SharedPtr<Ogre::Texture> >(L, 2, TexturePtrBinding::getMetatableName()) != nullptr) return TexturePtr_TexturePtr_1(L, argc);
    return luaL_error(L, "Ogre.TexturePtr: no matching constructor; expected TexturePtr() or TexturePtr(TexturePtr r)");
}

/*
Skipped methods needing manual binding:
  line 167: void SharedPtr(...) - template method
  line 183: Ogre::SharedPtr<Ogre::Texture> & operator_assign(...) - operator
  line 208: void SharedPtr(...) - template method
  line 225: Ogre::SharedPtr<Ogre::Texture> & operator_assign(...) - template method
  line 245: Ogre::SharedPtr<Y> staticCast(...) - template method
  line 254: Ogre::SharedPtr<Y> dynamicCast(...) - template method
  line 263: Ogre::Texture & operator_mul(...) - use get()
  line 264: Ogre::Texture * operator_arrow(...) - use get()
  line 274: void bind(...) - takes ownership of an engine-owned object
  line 282: void setUseCount(...) - corrupts reference counting
*/

// Registration

static int TexturePtr_eq(lua_State* L)
{
    Ogre::SharedPtr<Ogre::Texture>* a = testObject<Ogre::SharedPtr<Ogre::Texture> >(L, 1, TexturePtrBinding::getMetatableName());
    Ogre::SharedPtr<Ogre::Texture>* b = testObject<Ogre::SharedPtr<Ogre::Texture> >(L, 2, TexturePtrBinding::getMetatableName());
    lua_pushboolean(L, (a && b && a->getPointer() == b->getPointer()) ? 1 : 0);
    return 1;
}

int TexturePtrBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.TexturePtr", (void*)getInstance(L, 1));
}

void TexturePtrBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::SharedPtr<Ogre::Texture> > },
        { "__tostring", TexturePtrBinding::tostring },
        { "__eq",       TexturePtr_eq },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "get", TexturePtrBinding::get },
        { "unique", TexturePtrBinding::unique },
        { "useCount", TexturePtrBinding::useCount },
        { "getPointer", TexturePtrBinding::getPointer },
        { "isNull", TexturePtrBinding::isNull },
        { "setNull", TexturePtrBinding::setNull },
        { 0, 0 }
    };

    registerClass(
        L,
        TexturePtrBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, TexturePtrBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.TexturePtr");
    registerConstructor(L, TexturePtrBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
