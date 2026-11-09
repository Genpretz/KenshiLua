// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class CompositorWorkspace
// Source: ogre/Compositor/OgreCompositorWorkspace.h class Ogre::CompositorWorkspace
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/Compositor/OgreCompositorWorkspace.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/CompositorWorkspaceBinding.h"
#include "Bindings/Ogre/CameraBinding.h"
#include "Bindings/Ogre/IdStringBinding.h"
#include "Bindings/Ogre/RenderTargetBinding.h"
#include "Bindings/Ogre/SceneManagerBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::CompositorWorkspace* CompositorWorkspaceBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::CompositorWorkspace>(L, idx, CompositorWorkspaceBinding::getMetatableName());
}

// Methods

// Ogre::CompositorWorkspace::isValid() const -> bool  [Compositor/OgreCompositorWorkspace.h:135, inline]
int CompositorWorkspaceBinding::isValid(lua_State* L)
{
    Ogre::CompositorWorkspace* self = CompositorWorkspaceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isValid();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::CompositorWorkspace::isValid: %s", error.c_str());
}

// Ogre::CompositorWorkspace::setEnabled(bool bEnabled) -> void  [Compositor/OgreCompositorWorkspace.h:137, inline]
int CompositorWorkspaceBinding::setEnabled(lua_State* L)
{
    Ogre::CompositorWorkspace* self = CompositorWorkspaceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool bEnabled = lua_toboolean(L, 2) != 0;
        self->setEnabled(bEnabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::CompositorWorkspace::setEnabled: %s", error.c_str());
}

// Ogre::CompositorWorkspace::getEnabled() const -> bool  [Compositor/OgreCompositorWorkspace.h:138, inline]
int CompositorWorkspaceBinding::getEnabled(lua_State* L)
{
    Ogre::CompositorWorkspace* self = CompositorWorkspaceBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::CompositorWorkspace::getEnabled: %s", error.c_str());
}

// Ogre::CompositorWorkspace::findCamera(Ogre::IdString cameraName) const -> Ogre::Camera *  [Compositor/OgreCompositorWorkspace.h:239, exported]
int CompositorWorkspaceBinding::findCamera(lua_State* L)
{
    Ogre::CompositorWorkspace* self = CompositorWorkspaceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::IdString cameraName;
        if (!IdStringBinding::read(L, 2, cameraName)) return luaL_argerror(L, 2, "Ogre.IdString or string or number expected");
        Ogre::Camera* result = self->findCamera(cameraName);
        pushObject<Ogre::Camera>(L, result, CameraBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::CompositorWorkspace::findCamera: %s", error.c_str());
}

// Ogre::CompositorWorkspace::getDefaultCamera() const -> Ogre::Camera *  [Compositor/OgreCompositorWorkspace.h:242, inline]
int CompositorWorkspaceBinding::getDefaultCamera(lua_State* L)
{
    Ogre::CompositorWorkspace* self = CompositorWorkspaceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Camera* result = self->getDefaultCamera();
        pushObject<Ogre::Camera>(L, result, CameraBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::CompositorWorkspace::getDefaultCamera: %s", error.c_str());
}

// Ogre::CompositorWorkspace::getSceneManager() const -> Ogre::SceneManager *  [Compositor/OgreCompositorWorkspace.h:244, inline]
int CompositorWorkspaceBinding::getSceneManager(lua_State* L)
{
    Ogre::CompositorWorkspace* self = CompositorWorkspaceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::SceneManager* result = self->getSceneManager();
        pushObject<Ogre::SceneManager>(L, result, SceneManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::CompositorWorkspace::getSceneManager: %s", error.c_str());
}

// Ogre::CompositorWorkspace::getFinalTarget() const -> Ogre::RenderTarget *  [Compositor/OgreCompositorWorkspace.h:247, inline]
int CompositorWorkspaceBinding::getFinalTarget(lua_State* L)
{
    Ogre::CompositorWorkspace* self = CompositorWorkspaceBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::RenderTarget* result = self->getFinalTarget();
        pushObject<Ogre::RenderTarget>(L, result, RenderTargetBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::CompositorWorkspace::getFinalTarget: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 74: Ogre::IdType getId(...) - not in allow list
  line 76: bool operator_call(...) - not in allow list
  line 81: bool operator_call(...) - not in allow list
  line 132: const Ogre::CompositorChannel & getGlobalTexture(...) - not in allow list
  line 140: void setListener(...) - not in allow list
  line 141: CompositorWorkspaceListener * getListener(...) - not in allow list
  line 155: CompositorNode * findNode(...) - not in allow list
  line 161: void recreateAllNodes(...) - not in allow list
  line 169: void reconnectAllNodes(...) - not in allow list
  line 178: void _beginUpdate(...) - internal API (underscore prefix)
  line 181: void _update(...) - internal API (underscore prefix)
  line 191: void _endUpdate(...) - internal API (underscore prefix)
  line 199: void _swapFinalTarget(...) - internal API (underscore prefix)
  line 204: void _validateFinalTarget(...) - internal API (underscore prefix)
  line 217: CompositorShadowNode * findShadowNode(...) - not in allow list
  line 234: CompositorShadowNode * findOrCreateShadowNode(...) - not in allow list
  line 236: const Ogre::CompositorNodeVec & getNodeSequence(...) - not in allow list
  line 250: CompositorManager2 * getCompositorManager(...) - not in allow list
  line 253: const CompositorManager2 * getCompositorManager(...) - not in allow list
  line 255: size_t getFrameCount(...) - not in allow list
*/

// Registration

int CompositorWorkspaceBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.CompositorWorkspace", (void*)getInstance(L, 1));
}

void CompositorWorkspaceBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", CompositorWorkspaceBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "isValid", CompositorWorkspaceBinding::isValid },
        { "setEnabled", CompositorWorkspaceBinding::setEnabled },
        { "getEnabled", CompositorWorkspaceBinding::getEnabled },
        { "findCamera", CompositorWorkspaceBinding::findCamera },
        { "getDefaultCamera", CompositorWorkspaceBinding::getDefaultCamera },
        { "getSceneManager", CompositorWorkspaceBinding::getSceneManager },
        { "getFinalTarget", CompositorWorkspaceBinding::getFinalTarget },
        { 0, 0 }
    };

    registerClass(
        L,
        CompositorWorkspaceBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, CompositorWorkspaceBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
