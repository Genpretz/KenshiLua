// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class MaterialManager
// Source: ogre/OgreMaterialManager.h class Ogre::MaterialManager
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMaterialManager.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/MaterialManagerBinding.h"
#include "Bindings/Ogre/MaterialPtrBinding.h"
#include "Bindings/Ogre/ResourceManagerBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::MaterialManager* MaterialManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::MaterialManager>(L, idx, MaterialManagerBinding::getMetatableName());
}

// Methods

// Ogre::MaterialManager::create(const Ogre::String & name, const Ogre::String & group, bool isManual = false, Ogre::ManualResourceLoader * loader = 0, const Ogre::NameValuePairList * createParams = 0) -> Ogre::MaterialPtr  [OgreMaterialManager.h:166, exported, args 3]
int MaterialManagerBinding::create(lua_State* L)
{
    Ogre::MaterialManager* self = MaterialManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String group = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            bool isManual = lua_toboolean(L, 4) != 0;
            Ogre::SharedPtr<Ogre::Material> result = self->create(name, group, isManual);
            pushValue<Ogre::SharedPtr<Ogre::Material> >(L, result, MaterialPtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Material> result = self->create(name, group);
        pushValue<Ogre::SharedPtr<Ogre::Material> >(L, result, MaterialPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MaterialManager::create: %s", error.c_str());
}

// Ogre::MaterialManager::getByName(const Ogre::String & name, const Ogre::String & groupName = ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME) -> Ogre::MaterialPtr  [OgreMaterialManager.h:172, exported]
int MaterialManagerBinding::getByName(lua_State* L)
{
    Ogre::MaterialManager* self = MaterialManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::String groupName = luaL_checkstring(L, 3);
            Ogre::SharedPtr<Ogre::Material> result = self->getByName(name, groupName);
            pushValue<Ogre::SharedPtr<Ogre::Material> >(L, result, MaterialPtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Material> result = self->getByName(name);
        pushValue<Ogre::SharedPtr<Ogre::Material> >(L, result, MaterialPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MaterialManager::getByName: %s", error.c_str());
}

// Ogre::MaterialManager::initialise() -> void  [OgreMaterialManager.h:184, exported]
int MaterialManagerBinding::initialise(lua_State* L)
{
    Ogre::MaterialManager* self = MaterialManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->initialise();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MaterialManager::initialise: %s", error.c_str());
}

// Ogre::MaterialManager::setDefaultTextureFiltering(Ogre::TextureFilterOptions fo) -> void  [OgreMaterialManager.h:197, exported]
static int MaterialManager_setDefaultTextureFiltering_0(lua_State* L, Ogre::MaterialManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::TextureFilterOptions fo = (Ogre::TextureFilterOptions)luaL_checkinteger(L, 2);
        self->setDefaultTextureFiltering(fo);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MaterialManager::setDefaultTextureFiltering: %s", error.c_str());
}

// Ogre::MaterialManager::setDefaultTextureFiltering(Ogre::FilterType ftype, Ogre::FilterOptions opts) -> void  [OgreMaterialManager.h:202, exported]
static int MaterialManager_setDefaultTextureFiltering_1(lua_State* L, Ogre::MaterialManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::FilterType ftype = (Ogre::FilterType)luaL_checkinteger(L, 2);
        Ogre::FilterOptions opts = (Ogre::FilterOptions)luaL_checkinteger(L, 3);
        self->setDefaultTextureFiltering(ftype, opts);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MaterialManager::setDefaultTextureFiltering: %s", error.c_str());
}

// Ogre::MaterialManager::setDefaultTextureFiltering(Ogre::FilterOptions minFilter, Ogre::FilterOptions magFilter, Ogre::FilterOptions mipFilter) -> void  [OgreMaterialManager.h:207, exported]
static int MaterialManager_setDefaultTextureFiltering_2(lua_State* L, Ogre::MaterialManager* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::FilterOptions minFilter = (Ogre::FilterOptions)luaL_checkinteger(L, 2);
        Ogre::FilterOptions magFilter = (Ogre::FilterOptions)luaL_checkinteger(L, 3);
        Ogre::FilterOptions mipFilter = (Ogre::FilterOptions)luaL_checkinteger(L, 4);
        self->setDefaultTextureFiltering(minFilter, magFilter, mipFilter);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MaterialManager::setDefaultTextureFiltering: %s", error.c_str());
}

// Overloads: setDefaultTextureFiltering(TextureFilterOptions fo), setDefaultTextureFiltering(FilterType ftype, FilterOptions opts) and setDefaultTextureFiltering(FilterOptions minFilter, FilterOptions magFilter, FilterOptions mipFilter).
int MaterialManagerBinding::setDefaultTextureFiltering(lua_State* L)
{
    Ogre::MaterialManager* self = MaterialManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return MaterialManager_setDefaultTextureFiltering_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return MaterialManager_setDefaultTextureFiltering_1(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return MaterialManager_setDefaultTextureFiltering_2(L, self, argc);
    return luaL_error(L, "Ogre::MaterialManager::setDefaultTextureFiltering: no matching overload; expected setDefaultTextureFiltering(TextureFilterOptions fo) or setDefaultTextureFiltering(FilterType ftype, FilterOptions opts) or setDefaultTextureFiltering(FilterOptions minFilter, FilterOptions magFilter, FilterOptions mipFilter)");
}

// Ogre::MaterialManager::getDefaultTextureFiltering(Ogre::FilterType ftype) const -> Ogre::FilterOptions  [OgreMaterialManager.h:210, exported]
int MaterialManagerBinding::getDefaultTextureFiltering(lua_State* L)
{
    Ogre::MaterialManager* self = MaterialManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::FilterType ftype = (Ogre::FilterType)luaL_checkinteger(L, 2);
        Ogre::FilterOptions result = self->getDefaultTextureFiltering(ftype);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MaterialManager::getDefaultTextureFiltering: %s", error.c_str());
}

// Ogre::MaterialManager::setDefaultAnisotropy(unsigned int maxAniso) -> void  [OgreMaterialManager.h:218, exported]
int MaterialManagerBinding::setDefaultAnisotropy(lua_State* L)
{
    Ogre::MaterialManager* self = MaterialManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned int maxAniso = (unsigned int)luaL_checkinteger(L, 2);
        self->setDefaultAnisotropy(maxAniso);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MaterialManager::setDefaultAnisotropy: %s", error.c_str());
}

// Ogre::MaterialManager::getDefaultAnisotropy() const -> unsigned int  [OgreMaterialManager.h:220, exported]
int MaterialManagerBinding::getDefaultAnisotropy(lua_State* L)
{
    Ogre::MaterialManager* self = MaterialManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned int result = self->getDefaultAnisotropy();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MaterialManager::getDefaultAnisotropy: %s", error.c_str());
}

// Ogre::MaterialManager::getDefaultSettings() const -> Ogre::MaterialPtr  [OgreMaterialManager.h:252, inline]
int MaterialManagerBinding::getDefaultSettings(lua_State* L)
{
    Ogre::MaterialManager* self = MaterialManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SharedPtr<Ogre::Material> result = self->getDefaultSettings();
        pushValue<Ogre::SharedPtr<Ogre::Material> >(L, result, MaterialPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MaterialManager::getDefaultSettings: %s", error.c_str());
}

// Ogre::MaterialManager::getActiveScheme() const -> const Ogre::String &  [OgreMaterialManager.h:270, exported]
int MaterialManagerBinding::getActiveScheme(lua_State* L)
{
    Ogre::MaterialManager* self = MaterialManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getActiveScheme();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MaterialManager::getActiveScheme: %s", error.c_str());
}

// Ogre::MaterialManager::setActiveScheme(const Ogre::String & schemeName) -> void  [OgreMaterialManager.h:275, exported]
int MaterialManagerBinding::setActiveScheme(lua_State* L)
{
    Ogre::MaterialManager* self = MaterialManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String schemeName = luaL_checkstring(L, 2);
        self->setActiveScheme(schemeName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MaterialManager::setActiveScheme: %s", error.c_str());
}

// Statics and constructors

// Ogre::MaterialManager::getSingleton() -> Ogre::MaterialManager &  [OgreMaterialManager.h:315, exported]
int MaterialManagerBinding::getSingleton(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::MaterialManager& result = Ogre::MaterialManager::getSingleton();
        pushObject<Ogre::MaterialManager>(L, &result, MaterialManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MaterialManager::getSingleton: %s", error.c_str());
}

// Ogre::MaterialManager::getSingletonPtr() -> Ogre::MaterialManager *  [OgreMaterialManager.h:331, exported]
int MaterialManagerBinding::getSingletonPtr(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::MaterialManager* result = Ogre::MaterialManager::getSingletonPtr();
        pushObject<Ogre::MaterialManager>(L, result, MaterialManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MaterialManager::getSingletonPtr: %s", error.c_str());
}

static int MaterialManager_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "DEFAULT_SCHEME_NAME") == 0)
    {
        lua_pushlstring(L, Ogre::MaterialManager::DEFAULT_SCHEME_NAME.c_str(), Ogre::MaterialManager::DEFAULT_SCHEME_NAME.size());
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 188: void parseScript(...) - unsupported arg type (Ogre::DataStreamPtr)
  line 257: unsigned short _getSchemeIndex(...) - internal API (underscore prefix)
  line 261: const Ogre::String & _getSchemeName(...) - internal API (underscore prefix)
  line 265: unsigned short _getActiveSchemeIndex(...) - internal API (underscore prefix)
  line 281: void addListener(...) - requires a C++ listener implementation
  line 287: void removeListener(...) - requires a C++ listener implementation
  line 290: Ogre::Technique * _arbitrateMissingTechniqueForActiveScheme(...) - internal API (underscore prefix)
  line 294: void _notifyAfterIlluminationPassesCreated(...) - internal API (underscore prefix)
  line 297: void _notifyBeforeIlluminationPassesCleared(...) - internal API (underscore prefix)
  line 166: Ogre::MaterialPtr create(...) - returns unbound Ogre type Ogre::ManualResourceLoader (tier 3)
*/

// Registration

int MaterialManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.MaterialManager", (void*)getInstance(L, 1));
}

void MaterialManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", MaterialManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "create", MaterialManagerBinding::create },
        { "getByName", MaterialManagerBinding::getByName },
        { "initialise", MaterialManagerBinding::initialise },
        { "setDefaultTextureFiltering", MaterialManagerBinding::setDefaultTextureFiltering },
        { "getDefaultTextureFiltering", MaterialManagerBinding::getDefaultTextureFiltering },
        { "setDefaultAnisotropy", MaterialManagerBinding::setDefaultAnisotropy },
        { "getDefaultAnisotropy", MaterialManagerBinding::getDefaultAnisotropy },
        { "getDefaultSettings", MaterialManagerBinding::getDefaultSettings },
        { "getActiveScheme", MaterialManagerBinding::getActiveScheme },
        { "setActiveScheme", MaterialManagerBinding::setActiveScheme },
        { 0, 0 }
    };

    registerClass(
        L,
        MaterialManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, MaterialManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.MaterialManager -> Ogre.ResourceManager) is wired in Register.cpp
    // setMetatableParent(L, MaterialManagerBinding::getMetatableName(), ResourceManagerBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.MaterialManager");
    registerStaticMethod(L, "getSingleton", MaterialManagerBinding::getSingleton);
    registerStaticMethod(L, "getSingletonPtr", MaterialManagerBinding::getSingletonPtr);
    lua_newtable(L);
    lua_pushcfunction(L, MaterialManager_class_index);
    lua_setfield(L, -2, "__index");
    lua_setmetatable(L, -2);
    lua_pop(L, 1);
}

} // namespace KenshiLua
