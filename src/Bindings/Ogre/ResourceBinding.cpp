// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Resource
// Source: ogre/OgreResource.h class Ogre::Resource
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreResource.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/ResourceBinding.h"
#include "Bindings/Ogre/ResourceManagerBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Resource* ResourceBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Resource>(L, idx, ResourceBinding::getMetatableName());
}

// Methods

// Ogre::Resource::prepare(bool backgroundThread = false) -> void  [OgreResource.h:247, exported]
int ResourceBinding::prepare(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool backgroundThread = lua_toboolean(L, 2) != 0;
            self->prepare(backgroundThread);
            return 0;
        }
        self->prepare();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::prepare: %s", error.c_str());
}

// Ogre::Resource::load(bool backgroundThread = false) -> void  [OgreResource.h:259, exported]
int ResourceBinding::load(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool backgroundThread = lua_toboolean(L, 2) != 0;
            self->load(backgroundThread);
            return 0;
        }
        self->load();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::load: %s", error.c_str());
}

// Ogre::Resource::reload() -> void  [OgreResource.h:266, exported]
int ResourceBinding::reload(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->reload();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::reload: %s", error.c_str());
}

// Ogre::Resource::isReloadable() const -> bool  [OgreResource.h:270, inline]
int ResourceBinding::isReloadable(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isReloadable();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::isReloadable: %s", error.c_str());
}

// Ogre::Resource::isManuallyLoaded() const -> bool  [OgreResource.h:277, inline]
int ResourceBinding::isManuallyLoaded(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isManuallyLoaded();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::isManuallyLoaded: %s", error.c_str());
}

// Ogre::Resource::setManuallyLoaded(bool isManual) -> void  [OgreResource.h:284, inline]
int ResourceBinding::setManuallyLoaded(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool isManual = lua_toboolean(L, 2) != 0;
        self->setManuallyLoaded(isManual);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::setManuallyLoaded: %s", error.c_str());
}

// Ogre::Resource::unload() -> void  [OgreResource.h:293, exported]
int ResourceBinding::unload(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->unload();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::unload: %s", error.c_str());
}

// Ogre::Resource::getSize() const -> size_t  [OgreResource.h:297, inline]
int ResourceBinding::getSize(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getSize();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::getSize: %s", error.c_str());
}

// Ogre::Resource::touch() -> void  [OgreResource.h:304, exported]
int ResourceBinding::touch(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->touch();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::touch: %s", error.c_str());
}

// Ogre::Resource::getName() const -> const Ogre::String &  [OgreResource.h:308, inline]
int ResourceBinding::getName(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::Resource::getName: %s", error.c_str());
}

// Ogre::Resource::getHandle() const -> Ogre::ResourceHandle  [OgreResource.h:313, inline]
int ResourceBinding::getHandle(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ResourceHandle result = self->getHandle();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::getHandle: %s", error.c_str());
}

// Ogre::Resource::isPrepared() const -> bool  [OgreResource.h:320, inline]
int ResourceBinding::isPrepared(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isPrepared();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::isPrepared: %s", error.c_str());
}

// Ogre::Resource::isLoaded() const -> bool  [OgreResource.h:328, inline]
int ResourceBinding::isLoaded(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isLoaded();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::isLoaded: %s", error.c_str());
}

// Ogre::Resource::setToLoaded() -> void  [OgreResource.h:336, inline]
int ResourceBinding::setToLoaded(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->setToLoaded();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::setToLoaded: %s", error.c_str());
}

// Ogre::Resource::isLoading() const -> bool  [OgreResource.h:345, inline]
int ResourceBinding::isLoading(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isLoading();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::isLoading: %s", error.c_str());
}

// Ogre::Resource::getLoadingState() const -> Ogre::Resource::LoadingState  [OgreResource.h:352, inline]
int ResourceBinding::getLoadingState(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Resource::LoadingState result = self->getLoadingState();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::getLoadingState: %s", error.c_str());
}

// Ogre::Resource::isBackgroundLoaded() const -> bool  [OgreResource.h:369, inline]
int ResourceBinding::isBackgroundLoaded(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isBackgroundLoaded();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::isBackgroundLoaded: %s", error.c_str());
}

// Ogre::Resource::setBackgroundLoaded(bool bl) -> void  [OgreResource.h:379, inline]
int ResourceBinding::setBackgroundLoaded(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool bl = lua_toboolean(L, 2) != 0;
        self->setBackgroundLoaded(bl);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::setBackgroundLoaded: %s", error.c_str());
}

// Ogre::Resource::escalateLoading() -> void  [OgreResource.h:390, exported]
int ResourceBinding::escalateLoading(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->escalateLoading();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::escalateLoading: %s", error.c_str());
}

// Ogre::Resource::getGroup() const -> const Ogre::String &  [OgreResource.h:403, inline]
int ResourceBinding::getGroup(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getGroup();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::getGroup: %s", error.c_str());
}

// Ogre::Resource::changeGroupOwnership(const Ogre::String & newGroup) -> void  [OgreResource.h:412, exported]
int ResourceBinding::changeGroupOwnership(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String newGroup = luaL_checkstring(L, 2);
        self->changeGroupOwnership(newGroup);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::changeGroupOwnership: %s", error.c_str());
}

// Ogre::Resource::getCreator() -> Ogre::ResourceManager *  [OgreResource.h:415, inline]
int ResourceBinding::getCreator(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ResourceManager* result = self->getCreator();
        pushObject<Ogre::ResourceManager>(L, result, ResourceManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::getCreator: %s", error.c_str());
}

// Ogre::Resource::getOrigin() const -> const Ogre::String &  [OgreResource.h:422, inline]
int ResourceBinding::getOrigin(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getOrigin();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::getOrigin: %s", error.c_str());
}

// Ogre::Resource::getStateCount() const -> size_t  [OgreResource.h:433, inline]
int ResourceBinding::getStateCount(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getStateCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::getStateCount: %s", error.c_str());
}

// Ogre::Resource::calculateSize() const -> size_t  [OgreResource.h:473, exported]
int ResourceBinding::calculateSize(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->calculateSize();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Resource::calculateSize: %s", error.c_str());
}

// Ogre::StringInterface::setParameter(const Ogre::String & name, const Ogre::String & value) -> bool  [OgreStringInterface.h:249, exported]
int ResourceBinding::setParameter(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String value = luaL_checkstring(L, 3);
        bool result = self->setParameter(name, value);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::StringInterface::setParameter: %s", error.c_str());
}

// Ogre::StringInterface::getParameter(const Ogre::String & name) const -> Ogre::String  [OgreStringInterface.h:271, inline]
int ResourceBinding::getParameter(lua_State* L)
{
    Ogre::Resource* self = ResourceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String result = self->getParameter(name);
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::StringInterface::getParameter: %s", error.c_str());
}

// Statics and constructors

// Ogre::StringInterface::cleanupDictionary() -> void  [OgreStringInterface.h:325, exported]
int ResourceBinding::cleanupDictionary(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::StringInterface::cleanupDictionary();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::StringInterface::cleanupDictionary: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 218: Ogre::ParamDictionary * getParamDictionary(...) - returns unbound Ogre type Ogre::ParamDictionary (tier 3)
  line 223: const Ogre::ParamDictionary * getParamDictionary(...) - returns unbound Ogre type Ogre::ParamDictionary (tier 3)
  line 233: const Ogre::ParameterList & getParameters(...) - unsupported return type (Ogre::ParameterList)
  line 259: void setParameterList(...) - unsupported arg type (Ogre::NameValuePairList)
  line 302: void copyParametersTo(...) - returns unbound Ogre type Ogre::StringInterface (tier 3)
  line 395: void addListener(...) - requires a C++ listener implementation
  line 400: void removeListener(...) - requires a C++ listener implementation
  line 424: void _notifyOrigin(...) - internal API (underscore prefix)
  line 440: void _dirtyState(...) - internal API (underscore prefix)
  line 451: void _fireLoadingComplete(...) - internal API (underscore prefix)
  line 461: void _firePreparingComplete(...) - internal API (underscore prefix)
  line 470: void _fireUnloadingComplete(...) - internal API (underscore prefix)
*/

/*
Skipped properties needing manual binding:
  line 80: mutex (boost::recursive_mutex) - unsupported type
*/

// Registration

int ResourceBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Resource", (void*)getInstance(L, 1));
}

void ResourceBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ResourceBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "prepare", ResourceBinding::prepare },
        { "load", ResourceBinding::load },
        { "reload", ResourceBinding::reload },
        { "isReloadable", ResourceBinding::isReloadable },
        { "isManuallyLoaded", ResourceBinding::isManuallyLoaded },
        { "setManuallyLoaded", ResourceBinding::setManuallyLoaded },
        { "unload", ResourceBinding::unload },
        { "getSize", ResourceBinding::getSize },
        { "touch", ResourceBinding::touch },
        { "getName", ResourceBinding::getName },
        { "getHandle", ResourceBinding::getHandle },
        { "isPrepared", ResourceBinding::isPrepared },
        { "isLoaded", ResourceBinding::isLoaded },
        { "setToLoaded", ResourceBinding::setToLoaded },
        { "isLoading", ResourceBinding::isLoading },
        { "getLoadingState", ResourceBinding::getLoadingState },
        { "isBackgroundLoaded", ResourceBinding::isBackgroundLoaded },
        { "setBackgroundLoaded", ResourceBinding::setBackgroundLoaded },
        { "escalateLoading", ResourceBinding::escalateLoading },
        { "getGroup", ResourceBinding::getGroup },
        { "changeGroupOwnership", ResourceBinding::changeGroupOwnership },
        { "getCreator", ResourceBinding::getCreator },
        { "getOrigin", ResourceBinding::getOrigin },
        { "getStateCount", ResourceBinding::getStateCount },
        { "calculateSize", ResourceBinding::calculateSize },
        { "setParameter", ResourceBinding::setParameter },
        { "getParameter", ResourceBinding::getParameter },
        { 0, 0 }
    };

    registerClass(
        L,
        ResourceBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ResourceBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Resource");
    registerStaticMethod(L, "cleanupDictionary", ResourceBinding::cleanupDictionary);
    lua_pop(L, 1);
}

} // namespace KenshiLua
