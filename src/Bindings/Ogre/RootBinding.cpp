// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Root
// Source: ogre/OgreRoot.h class Ogre::Root
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreRoot.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/RootBinding.h"
#include "Bindings/Ogre/MeshManagerBinding.h"
#include "Bindings/Ogre/RenderSystemBinding.h"
#include "Bindings/Ogre/RenderTargetBinding.h"
#include "Bindings/Ogre/RenderWindowBinding.h"
#include "Bindings/Ogre/SceneManagerBinding.h"
#include "Bindings/Ogre/TextureManagerBinding.h"
#include "Bindings/Ogre/TimerBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Root* RootBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Root>(L, idx, RootBinding::getMetatableName());
}

// Methods

// Ogre::Root::getRenderSystemByName(const Ogre::String & name) -> Ogre::RenderSystem *  [OgreRoot.h:292, exported]
int RootBinding::getRenderSystemByName(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::RenderSystem* result = self->getRenderSystemByName(name);
        pushObject<Ogre::RenderSystem>(L, result, RenderSystemBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getRenderSystemByName: %s", error.c_str());
}

// Ogre::Root::getRenderSystem() -> Ogre::RenderSystem *  [OgreRoot.h:315, exported]
int RootBinding::getRenderSystem(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::RenderSystem* result = self->getRenderSystem();
        pushObject<Ogre::RenderSystem>(L, result, RenderSystemBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getRenderSystem: %s", error.c_str());
}

// Ogre::Root::isInitialised() const -> bool  [OgreRoot.h:338, inline]
int RootBinding::isInitialised(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isInitialised();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::isInitialised: %s", error.c_str());
}

// Ogre::Root::getRemoveRenderQueueStructuresOnClear() const -> bool  [OgreRoot.h:350, inline]
int RootBinding::getRemoveRenderQueueStructuresOnClear(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getRemoveRenderQueueStructuresOnClear();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getRemoveRenderQueueStructuresOnClear: %s", error.c_str());
}

// Ogre::Root::setRemoveRenderQueueStructuresOnClear(bool r) -> void  [OgreRoot.h:355, inline]
int RootBinding::setRemoveRenderQueueStructuresOnClear(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool r = lua_toboolean(L, 2) != 0;
        self->setRemoveRenderQueueStructuresOnClear(r);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::setRemoveRenderQueueStructuresOnClear: %s", error.c_str());
}

// Ogre::Root::createSceneManager(const Ogre::String & typeName, size_t numWorkerThreads, Ogre::InstancingThreadedCullingMethod threadedCullingMethod, const Ogre::String & instanceName = BLANKSTRING) -> Ogre::SceneManager *  [OgreRoot.h:405, exported]
static int Root_createSceneManager_0(lua_State* L, Ogre::Root* self, int argc)
{
    std::string error;
    try
    {
        Ogre::String typeName = luaL_checkstring(L, 2);
        size_t numWorkerThreads = (size_t)luaL_checkinteger(L, 3);
        Ogre::InstancingThreadedCullingMethod threadedCullingMethod = (Ogre::InstancingThreadedCullingMethod)luaL_checkinteger(L, 4);
        if (argc >= 4)
        {
            Ogre::String instanceName = luaL_checkstring(L, 5);
            Ogre::SceneManager* result = self->createSceneManager(typeName, numWorkerThreads, threadedCullingMethod, instanceName);
            pushObject<Ogre::SceneManager>(L, result, SceneManagerBinding::getMetatableName());
            return 1;
        }
        Ogre::SceneManager* result = self->createSceneManager(typeName, numWorkerThreads, threadedCullingMethod);
        pushObject<Ogre::SceneManager>(L, result, SceneManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::createSceneManager: %s", error.c_str());
}

// Ogre::Root::createSceneManager(Ogre::SceneTypeMask typeMask, size_t numWorkerThreads, Ogre::InstancingThreadedCullingMethod threadedCullingMethod, const Ogre::String & instanceName = BLANKSTRING) -> Ogre::SceneManager *  [OgreRoot.h:431, exported]
static int Root_createSceneManager_1(lua_State* L, Ogre::Root* self, int argc)
{
    std::string error;
    try
    {
        Ogre::SceneTypeMask typeMask = (Ogre::SceneTypeMask)luaL_checkinteger(L, 2);
        size_t numWorkerThreads = (size_t)luaL_checkinteger(L, 3);
        Ogre::InstancingThreadedCullingMethod threadedCullingMethod = (Ogre::InstancingThreadedCullingMethod)luaL_checkinteger(L, 4);
        if (argc >= 4)
        {
            Ogre::String instanceName = luaL_checkstring(L, 5);
            Ogre::SceneManager* result = self->createSceneManager(typeMask, numWorkerThreads, threadedCullingMethod, instanceName);
            pushObject<Ogre::SceneManager>(L, result, SceneManagerBinding::getMetatableName());
            return 1;
        }
        Ogre::SceneManager* result = self->createSceneManager(typeMask, numWorkerThreads, threadedCullingMethod);
        pushObject<Ogre::SceneManager>(L, result, SceneManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::createSceneManager: %s", error.c_str());
}

// Overloads: createSceneManager(string typeName, integer numWorkerThreads, InstancingThreadedCullingMethod threadedCullingMethod, [string instanceName]) and createSceneManager(integer typeMask, integer numWorkerThreads, InstancingThreadedCullingMethod threadedCullingMethod, [string instanceName]).
int RootBinding::createSceneManager(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 3 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Root_createSceneManager_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TSTRING) return Root_createSceneManager_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Root_createSceneManager_1(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TSTRING) return Root_createSceneManager_1(L, self, argc);
    return luaL_error(L, "Ogre::Root::createSceneManager: no matching overload; expected createSceneManager(string typeName, integer numWorkerThreads, InstancingThreadedCullingMethod threadedCullingMethod, [string instanceName]) or createSceneManager(integer typeMask, integer numWorkerThreads, InstancingThreadedCullingMethod threadedCullingMethod, [string instanceName])");
}

// Ogre::Root::destroySceneManager(Ogre::SceneManager * sm) -> void  [OgreRoot.h:436, exported]
int RootBinding::destroySceneManager(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneManager* sm = checkObject<Ogre::SceneManager>(L, 2, SceneManagerBinding::getMetatableName());
        self->destroySceneManager(sm);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::destroySceneManager: %s", error.c_str());
}

// Ogre::Root::getSceneManager(const Ogre::String & instanceName) const -> Ogre::SceneManager *  [OgreRoot.h:442, exported]
int RootBinding::getSceneManager(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String instanceName = luaL_checkstring(L, 2);
        Ogre::SceneManager* result = self->getSceneManager(instanceName);
        pushObject<Ogre::SceneManager>(L, result, SceneManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getSceneManager: %s", error.c_str());
}

// Ogre::Root::hasSceneManager(const Ogre::String & instanceName) const -> bool  [OgreRoot.h:447, exported]
int RootBinding::hasSceneManager(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String instanceName = luaL_checkstring(L, 2);
        bool result = self->hasSceneManager(instanceName);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::hasSceneManager: %s", error.c_str());
}

// Ogre::Root::getTextureManager() -> Ogre::TextureManager *  [OgreRoot.h:466, exported]
int RootBinding::getTextureManager(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::TextureManager* result = self->getTextureManager();
        pushObject<Ogre::TextureManager>(L, result, TextureManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getTextureManager: %s", error.c_str());
}

// Ogre::Root::getMeshManager() -> Ogre::MeshManager *  [OgreRoot.h:473, exported]
int RootBinding::getMeshManager(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::MeshManager* result = self->getMeshManager();
        pushObject<Ogre::MeshManager>(L, result, MeshManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getMeshManager: %s", error.c_str());
}

// Ogre::Root::getErrorDescription(long errorNumber) -> Ogre::String  [OgreRoot.h:478, exported]
int RootBinding::getErrorDescription(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        long errorNumber = (long)luaL_checkinteger(L, 2);
        Ogre::String result = self->getErrorDescription(errorNumber);
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getErrorDescription: %s", error.c_str());
}

// Ogre::Root::queueEndRendering(bool state = true) -> void  [OgreRoot.h:512, exported]
int RootBinding::queueEndRendering(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            bool state = lua_toboolean(L, 2) != 0;
            self->queueEndRendering(state);
            return 0;
        }
        self->queueEndRendering();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::queueEndRendering: %s", error.c_str());
}

// Ogre::Root::endRenderingQueued() -> bool  [OgreRoot.h:520, exported]
int RootBinding::endRenderingQueued(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->endRenderingQueued();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::endRenderingQueued: %s", error.c_str());
}

// Ogre::Root::addResourceLocation(const Ogre::String & name, const Ogre::String & locType, const Ogre::String & groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, bool recursive = false) -> void  [OgreRoot.h:623, exported]
int RootBinding::addResourceLocation(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String locType = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            Ogre::String groupName = luaL_checkstring(L, 4);
            if (argc >= 4)
            {
                bool recursive = lua_toboolean(L, 5) != 0;
                self->addResourceLocation(name, locType, groupName, recursive);
                return 0;
            }
            self->addResourceLocation(name, locType, groupName);
            return 0;
        }
        self->addResourceLocation(name, locType);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::addResourceLocation: %s", error.c_str());
}

// Ogre::Root::removeResourceLocation(const Ogre::String & name, const Ogre::String & groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME) -> void  [OgreRoot.h:633, exported]
int RootBinding::removeResourceLocation(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::String groupName = luaL_checkstring(L, 3);
            self->removeResourceLocation(name, groupName);
            return 0;
        }
        self->removeResourceLocation(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::removeResourceLocation: %s", error.c_str());
}

// Ogre::Root::convertColourValue(const Ogre::ColourValue & colour, Ogre::uint32 * pDest) -> void  [OgreRoot.h:685, exported]
int RootBinding::convertColourValue(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ColourValue colour;
        checkColourValue(L, 2, colour);
        Ogre::uint32 pDest = (Ogre::uint32)0;
        self->convertColourValue(colour, &pDest);
        lua_pushinteger(L, (lua_Integer)pDest);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::convertColourValue: %s", error.c_str());
}

// Ogre::Root::getAutoCreatedWindow() -> Ogre::RenderWindow *  [OgreRoot.h:695, exported]
int RootBinding::getAutoCreatedWindow(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::RenderWindow* result = self->getAutoCreatedWindow();
        pushObject<Ogre::RenderWindow>(L, result, RenderWindowBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getAutoCreatedWindow: %s", error.c_str());
}

// Ogre::Root::detachRenderTarget(Ogre::RenderTarget * pWin) -> Ogre::RenderTarget *  [OgreRoot.h:712, exported]
static int Root_detachRenderTarget_0(lua_State* L, Ogre::Root* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::RenderTarget* pWin = checkObject<Ogre::RenderTarget>(L, 2, RenderTargetBinding::getMetatableName());
        Ogre::RenderTarget* result = self->detachRenderTarget(pWin);
        pushObject<Ogre::RenderTarget>(L, result, RenderTargetBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::detachRenderTarget: %s", error.c_str());
}

// Ogre::Root::detachRenderTarget(const Ogre::String & name) -> Ogre::RenderTarget *  [OgreRoot.h:719, exported]
static int Root_detachRenderTarget_1(lua_State* L, Ogre::Root* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::RenderTarget* result = self->detachRenderTarget(name);
        pushObject<Ogre::RenderTarget>(L, result, RenderTargetBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::detachRenderTarget: %s", error.c_str());
}

// Overloads: detachRenderTarget(Ogre.RenderTarget pWin) and detachRenderTarget(string name).
int RootBinding::detachRenderTarget(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::RenderTarget>(L, 2, RenderTargetBinding::getMetatableName()) != nullptr) return Root_detachRenderTarget_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Root_detachRenderTarget_1(L, self, argc);
    return luaL_error(L, "Ogre::Root::detachRenderTarget: no matching overload; expected detachRenderTarget(Ogre.RenderTarget pWin) or detachRenderTarget(string name)");
}

// Ogre::Root::destroyRenderTarget(Ogre::RenderTarget * target) -> void  [OgreRoot.h:723, exported]
static int Root_destroyRenderTarget_0(lua_State* L, Ogre::Root* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::RenderTarget* target = checkObject<Ogre::RenderTarget>(L, 2, RenderTargetBinding::getMetatableName());
        self->destroyRenderTarget(target);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::destroyRenderTarget: %s", error.c_str());
}

// Ogre::Root::destroyRenderTarget(const Ogre::String & name) -> void  [OgreRoot.h:727, exported]
static int Root_destroyRenderTarget_1(lua_State* L, Ogre::Root* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->destroyRenderTarget(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::destroyRenderTarget: %s", error.c_str());
}

// Overloads: destroyRenderTarget(Ogre.RenderTarget target) and destroyRenderTarget(string name).
int RootBinding::destroyRenderTarget(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<Ogre::RenderTarget>(L, 2, RenderTargetBinding::getMetatableName()) != nullptr) return Root_destroyRenderTarget_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Root_destroyRenderTarget_1(L, self, argc);
    return luaL_error(L, "Ogre::Root::destroyRenderTarget: no matching overload; expected destroyRenderTarget(Ogre.RenderTarget target) or destroyRenderTarget(string name)");
}

// Ogre::Root::getRenderTarget(const Ogre::String & name) -> Ogre::RenderTarget *  [OgreRoot.h:731, exported]
int RootBinding::getRenderTarget(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::RenderTarget* result = self->getRenderTarget(name);
        pushObject<Ogre::RenderTarget>(L, result, RenderTargetBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getRenderTarget: %s", error.c_str());
}

// Ogre::Root::getTimer() -> Ogre::Timer *  [OgreRoot.h:782, exported]
int RootBinding::getTimer(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Timer* result = self->getTimer();
        pushObject<Ogre::Timer>(L, result, TimerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getTimer: %s", error.c_str());
}

// Ogre::Root::getNextFrameNumber() const -> unsigned long  [OgreRoot.h:885, inline]
int RootBinding::getNextFrameNumber(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned long result = self->getNextFrameNumber();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getNextFrameNumber: %s", error.c_str());
}

// Ogre::Root::destroyRenderQueueInvocationSequence(const Ogre::String & name) -> void  [OgreRoot.h:947, exported]
int RootBinding::destroyRenderQueueInvocationSequence(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->destroyRenderQueueInvocationSequence(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::destroyRenderQueueInvocationSequence: %s", error.c_str());
}

// Ogre::Root::destroyAllRenderQueueInvocationSequences() -> void  [OgreRoot.h:954, exported]
int RootBinding::destroyAllRenderQueueInvocationSequences(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->destroyAllRenderQueueInvocationSequences();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::destroyAllRenderQueueInvocationSequences: %s", error.c_str());
}

// Ogre::Root::clearEventTimes() -> void  [OgreRoot.h:997, exported]
int RootBinding::clearEventTimes(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->clearEventTimes();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::clearEventTimes: %s", error.c_str());
}

// Ogre::Root::setFrameSmoothingPeriod(Ogre::Real period) -> void  [OgreRoot.h:1011, inline]
int RootBinding::setFrameSmoothingPeriod(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real period = (Ogre::Real)luaL_checknumber(L, 2);
        self->setFrameSmoothingPeriod(period);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::setFrameSmoothingPeriod: %s", error.c_str());
}

// Ogre::Root::getFrameSmoothingPeriod() const -> Ogre::Real  [OgreRoot.h:1013, inline]
int RootBinding::getFrameSmoothingPeriod(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getFrameSmoothingPeriod();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getFrameSmoothingPeriod: %s", error.c_str());
}

// Ogre::Root::hasMovableObjectFactory(const Ogre::String & typeName) const -> bool  [OgreRoot.h:1038, exported]
int RootBinding::hasMovableObjectFactory(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String typeName = luaL_checkstring(L, 2);
        bool result = self->hasMovableObjectFactory(typeName);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::hasMovableObjectFactory: %s", error.c_str());
}

// Ogre::Root::getDisplayMonitorCount() const -> unsigned int  [OgreRoot.h:1051, exported]
int RootBinding::getDisplayMonitorCount(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned int result = self->getDisplayMonitorCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getDisplayMonitorCount: %s", error.c_str());
}

// Ogre::Root::setBlendIndicesGpuRedundant(bool redundant) -> void  [OgreRoot.h:1077, inline]
int RootBinding::setBlendIndicesGpuRedundant(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool redundant = lua_toboolean(L, 2) != 0;
        self->setBlendIndicesGpuRedundant(redundant);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::setBlendIndicesGpuRedundant: %s", error.c_str());
}

// Ogre::Root::isBlendIndicesGpuRedundant() const -> bool  [OgreRoot.h:1081, inline]
int RootBinding::isBlendIndicesGpuRedundant(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isBlendIndicesGpuRedundant();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::isBlendIndicesGpuRedundant: %s", error.c_str());
}

// Ogre::Root::setBlendWeightsGpuRedundant(bool redundant) -> void  [OgreRoot.h:1089, inline]
int RootBinding::setBlendWeightsGpuRedundant(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool redundant = lua_toboolean(L, 2) != 0;
        self->setBlendWeightsGpuRedundant(redundant);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::setBlendWeightsGpuRedundant: %s", error.c_str());
}

// Ogre::Root::isBlendWeightsGpuRedundant() const -> bool  [OgreRoot.h:1093, inline]
int RootBinding::isBlendWeightsGpuRedundant(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isBlendWeightsGpuRedundant();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::isBlendWeightsGpuRedundant: %s", error.c_str());
}

// Ogre::Root::setDefaultMinPixelSize(Ogre::Real pixelSize) -> void  [OgreRoot.h:1099, inline]
int RootBinding::setDefaultMinPixelSize(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real pixelSize = (Ogre::Real)luaL_checknumber(L, 2);
        self->setDefaultMinPixelSize(pixelSize);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::setDefaultMinPixelSize: %s", error.c_str());
}

// Ogre::Root::getDefaultMinPixelSize() -> Ogre::Real  [OgreRoot.h:1103, inline]
int RootBinding::getDefaultMinPixelSize(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getDefaultMinPixelSize();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getDefaultMinPixelSize: %s", error.c_str());
}

// Ogre::Root::setFreqUpdatedBuffersUploadOption(Ogre::HardwareBuffer::UploadOptions uploadOp) -> void  [OgreRoot.h:1110, inline]
int RootBinding::setFreqUpdatedBuffersUploadOption(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::HardwareBuffer::UploadOptions uploadOp = (Ogre::HardwareBuffer::UploadOptions)luaL_checkinteger(L, 2);
        self->setFreqUpdatedBuffersUploadOption(uploadOp);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::setFreqUpdatedBuffersUploadOption: %s", error.c_str());
}

// Ogre::Root::getFreqUpdatedBuffersUploadOption() const -> Ogre::HardwareBuffer::UploadOptions  [OgreRoot.h:1115, inline]
int RootBinding::getFreqUpdatedBuffersUploadOption(lua_State* L)
{
    Ogre::Root* self = RootBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::HardwareBuffer::UploadOptions result = self->getFreqUpdatedBuffersUploadOption();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getFreqUpdatedBuffersUploadOption: %s", error.c_str());
}

// Statics and constructors

// Ogre::Root::getSingleton() -> Ogre::Root &  [OgreRoot.h:971, exported]
int RootBinding::getSingleton(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Root& result = Ogre::Root::getSingleton();
        pushObject<Ogre::Root>(L, &result, RootBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getSingleton: %s", error.c_str());
}

// Ogre::Root::getSingletonPtr() -> Ogre::Root *  [OgreRoot.h:987, exported]
int RootBinding::getSingletonPtr(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::Root* result = Ogre::Root::getSingletonPtr();
        pushObject<Ogre::Root>(L, result, RootBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Root::getSingletonPtr: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 231: void saveConfig(...) - owned by the game's startup and shutdown
  line 245: bool restoreConfig(...) - owned by the game's startup and shutdown
  line 263: bool showConfigDialog(...) - owned by the game's startup and shutdown
  line 276: void addRenderSystem(...) - owned by the game's startup and shutdown
  line 284: const Ogre::RenderSystemList & getAvailableRenderers(...) - unsupported return type (Ogre::RenderSystemList)
  line 311: void setRenderSystem(...) - owned by the game's startup and shutdown
  line 317: CompositorManager2 * getCompositorManager2(...) - returns unbound Ogre type CompositorManager2 (tier 3)
  line 334: Ogre::RenderWindow * initialise(...) - owned by the game's startup and shutdown
  line 345: void useCustomRenderSystemCapabilities(...) - returns unbound Ogre type Ogre::RenderSystemCapabilities (tier 3)
  line 362: void addSceneManagerFactory(...) - returns unbound Ogre type Ogre::SceneManagerFactory (tier 3)
  line 366: void removeSceneManagerFactory(...) - returns unbound Ogre type Ogre::SceneManagerFactory (tier 3)
  line 377: const Ogre::SceneManagerMetaData * getSceneManagerMetaData(...) - returns unbound Ogre type Ogre::SceneManagerMetaData (tier 3)
  line 382: Ogre::SceneManagerEnumerator::MetaDataIterator getSceneManagerMetaDataIterator(...) - Ogre iterator type
  line 449: Ogre::SceneManagerEnumerator::SceneManagerIterator getSceneManagerIterator(...) - Ogre iterator type
  line 496: void addFrameListener(...) - requires a C++ listener implementation
  line 502: void removeFrameListener(...) - requires a C++ listener implementation
  line 522: const FrameStats * getFrameStats(...) - returns unbound Ogre type FrameStats (tier 3)
  line 551: void startRendering(...) - re-enters render loop
  line 558: bool renderOneFrame(...) - re-enters render loop
  line 566: bool renderOneFrame(...) - re-enters render loop
  line 575: void shutdown(...) - owned by the game's startup and shutdown
  line 657: Ogre::DataStreamPtr createFileStream(...) - unsupported return type (Ogre::DataStreamPtr)
  line 674: Ogre::DataStreamPtr openFileStream(...) - unsupported return type (Ogre::DataStreamPtr)
  line 699: Ogre::RenderWindow * createRenderWindow(...) - owned by the game's startup and shutdown
  line 704: bool createRenderWindows(...) - owned by the game's startup and shutdown
  line 743: void loadPlugin(...) - owned by the game's startup and shutdown
  line 754: void unloadPlugin(...) - owned by the game's startup and shutdown
  line 766: void installPlugin(...) - owned by the game's startup and shutdown
  line 776: void uninstallPlugin(...) - owned by the game's startup and shutdown
  line 779: const Ogre::Root::PluginInstanceList & getInstalledPlugins(...) - unsupported return type (Ogre::Root::PluginInstanceList)
  line 803: bool _fireFrameStarted(...) - internal API (underscore prefix)
  line 813: bool _fireFrameRenderingQueued(...) - internal API (underscore prefix)
  line 831: bool _fireFrameEnded(...) - internal API (underscore prefix)
  line 849: bool _fireFrameStarted(...) - internal API (underscore prefix)
  line 860: bool _fireFrameRenderingQueued(...) - internal API (underscore prefix)
  line 875: bool _fireFrameEnded(...) - internal API (underscore prefix)
  line 892: Ogre::SceneManager * _getCurrentSceneManager(...) - internal API (underscore prefix)
  line 897: void _pushCurrentSceneManager(...) - internal API (underscore prefix)
  line 902: void _popCurrentSceneManager(...) - internal API (underscore prefix)
  line 914: bool _updateAllRenderTargets(...) - internal API (underscore prefix)
  line 927: bool _updateAllRenderTargets(...) - internal API (underscore prefix)
  line 933: Ogre::RenderQueueInvocationSequence * createRenderQueueInvocationSequence(...) - returns unbound Ogre type Ogre::RenderQueueInvocationSequence (tier 3)
  line 939: Ogre::RenderQueueInvocationSequence * getRenderQueueInvocationSequence(...) - returns unbound Ogre type Ogre::RenderQueueInvocationSequence (tier 3)
  line 1027: void addMovableObjectFactory(...) - returns unbound Ogre type Ogre::MovableObjectFactory (tier 3)
  line 1036: void removeMovableObjectFactory(...) - returns unbound Ogre type Ogre::MovableObjectFactory (tier 3)
  line 1040: Ogre::MovableObjectFactory * getMovableObjectFactory(...) - returns unbound Ogre type Ogre::MovableObjectFactory (tier 3)
  line 1046: Ogre::Root::MovableObjectFactoryIterator getMovableObjectFactoryIterator(...) - Ogre iterator type
  line 1059: Ogre::WorkQueue * getWorkQueue(...) - returns unbound Ogre type Ogre::WorkQueue (tier 3)
  line 1069: void setWorkQueue(...) - returns unbound Ogre type Ogre::WorkQueue (tier 3)
*/

// Registration

int RootBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Root", (void*)getInstance(L, 1));
}

void RootBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", RootBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getRenderSystemByName", RootBinding::getRenderSystemByName },
        { "getRenderSystem", RootBinding::getRenderSystem },
        { "isInitialised", RootBinding::isInitialised },
        { "getRemoveRenderQueueStructuresOnClear", RootBinding::getRemoveRenderQueueStructuresOnClear },
        { "setRemoveRenderQueueStructuresOnClear", RootBinding::setRemoveRenderQueueStructuresOnClear },
        { "createSceneManager", RootBinding::createSceneManager },
        { "destroySceneManager", RootBinding::destroySceneManager },
        { "getSceneManager", RootBinding::getSceneManager },
        { "hasSceneManager", RootBinding::hasSceneManager },
        { "getTextureManager", RootBinding::getTextureManager },
        { "getMeshManager", RootBinding::getMeshManager },
        { "getErrorDescription", RootBinding::getErrorDescription },
        { "queueEndRendering", RootBinding::queueEndRendering },
        { "endRenderingQueued", RootBinding::endRenderingQueued },
        { "addResourceLocation", RootBinding::addResourceLocation },
        { "removeResourceLocation", RootBinding::removeResourceLocation },
        { "convertColourValue", RootBinding::convertColourValue },
        { "getAutoCreatedWindow", RootBinding::getAutoCreatedWindow },
        { "detachRenderTarget", RootBinding::detachRenderTarget },
        { "destroyRenderTarget", RootBinding::destroyRenderTarget },
        { "getRenderTarget", RootBinding::getRenderTarget },
        { "getTimer", RootBinding::getTimer },
        { "getNextFrameNumber", RootBinding::getNextFrameNumber },
        { "destroyRenderQueueInvocationSequence", RootBinding::destroyRenderQueueInvocationSequence },
        { "destroyAllRenderQueueInvocationSequences", RootBinding::destroyAllRenderQueueInvocationSequences },
        { "clearEventTimes", RootBinding::clearEventTimes },
        { "setFrameSmoothingPeriod", RootBinding::setFrameSmoothingPeriod },
        { "getFrameSmoothingPeriod", RootBinding::getFrameSmoothingPeriod },
        { "hasMovableObjectFactory", RootBinding::hasMovableObjectFactory },
        { "getDisplayMonitorCount", RootBinding::getDisplayMonitorCount },
        { "setBlendIndicesGpuRedundant", RootBinding::setBlendIndicesGpuRedundant },
        { "isBlendIndicesGpuRedundant", RootBinding::isBlendIndicesGpuRedundant },
        { "setBlendWeightsGpuRedundant", RootBinding::setBlendWeightsGpuRedundant },
        { "isBlendWeightsGpuRedundant", RootBinding::isBlendWeightsGpuRedundant },
        { "setDefaultMinPixelSize", RootBinding::setDefaultMinPixelSize },
        { "getDefaultMinPixelSize", RootBinding::getDefaultMinPixelSize },
        { "setFreqUpdatedBuffersUploadOption", RootBinding::setFreqUpdatedBuffersUploadOption },
        { "getFreqUpdatedBuffersUploadOption", RootBinding::getFreqUpdatedBuffersUploadOption },
        { 0, 0 }
    };

    registerClass(
        L,
        RootBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, RootBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Root");
    registerStaticMethod(L, "getSingleton", RootBinding::getSingleton);
    registerStaticMethod(L, "getSingletonPtr", RootBinding::getSingletonPtr);
    lua_pop(L, 1);
}

} // namespace KenshiLua
