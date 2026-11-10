// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class RenderWindow
// Source: ogre/OgreRenderWindow.h class Ogre::RenderWindow
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreRenderWindow.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/RenderWindowBinding.h"
#include "Bindings/Ogre/RenderTargetBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::RenderWindow* RenderWindowBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::RenderWindow>(L, idx, RenderWindowBinding::getMetatableName());
}

// Methods

// Ogre::RenderWindow::getViewPointToPixelScale() -> float  [OgreRenderWindow.h:91, inline]
int RenderWindowBinding::getViewPointToPixelScale(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        float result = self->getViewPointToPixelScale();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::getViewPointToPixelScale: %s", error.c_str());
}

// Ogre::RenderWindow::windowMovedOrResized() -> void  [OgreRenderWindow.h:130, inline]
int RenderWindowBinding::windowMovedOrResized(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->windowMovedOrResized();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::windowMovedOrResized: %s", error.c_str());
}

// Ogre::RenderWindow::isVisible() const -> bool  [OgreRenderWindow.h:138, inline]
int RenderWindowBinding::isVisible(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isVisible();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::isVisible: %s", error.c_str());
}

// Ogre::RenderWindow::setVisible(bool visible) -> void  [OgreRenderWindow.h:142, inline]
int RenderWindowBinding::setVisible(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool visible = lua_toboolean(L, 2) != 0;
        self->setVisible(visible);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::setVisible: %s", error.c_str());
}

// Ogre::RenderWindow::isHidden() const -> bool  [OgreRenderWindow.h:147, inline]
int RenderWindowBinding::isHidden(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isHidden();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::isHidden: %s", error.c_str());
}

// Ogre::RenderWindow::setHidden(bool hidden) -> void  [OgreRenderWindow.h:157, inline]
int RenderWindowBinding::setHidden(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool hidden = lua_toboolean(L, 2) != 0;
        self->setHidden(hidden);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::setHidden: %s", error.c_str());
}

// Ogre::RenderWindow::setVSyncEnabled(bool vsync) -> void  [OgreRenderWindow.h:162, inline]
int RenderWindowBinding::setVSyncEnabled(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool vsync = lua_toboolean(L, 2) != 0;
        self->setVSyncEnabled(vsync);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::setVSyncEnabled: %s", error.c_str());
}

// Ogre::RenderWindow::isVSyncEnabled() const -> bool  [OgreRenderWindow.h:167, inline]
int RenderWindowBinding::isVSyncEnabled(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isVSyncEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::isVSyncEnabled: %s", error.c_str());
}

// Ogre::RenderWindow::setVSyncInterval(unsigned int interval) -> void  [OgreRenderWindow.h:172, inline]
int RenderWindowBinding::setVSyncInterval(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned int interval = (unsigned int)luaL_checkinteger(L, 2);
        self->setVSyncInterval(interval);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::setVSyncInterval: %s", error.c_str());
}

// Ogre::RenderWindow::getVSyncInterval() const -> unsigned int  [OgreRenderWindow.h:177, inline]
int RenderWindowBinding::getVSyncInterval(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned int result = self->getVSyncInterval();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::getVSyncInterval: %s", error.c_str());
}

// Ogre::RenderWindow::isActive() const -> bool  [OgreRenderWindow.h:182, inline]
int RenderWindowBinding::isActive(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isActive();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::isActive: %s", error.c_str());
}

// Ogre::RenderWindow::isClosed() const -> bool  [OgreRenderWindow.h:186, virtual]
int RenderWindowBinding::isClosed(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isClosed();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::isClosed: %s", error.c_str());
}

// Ogre::RenderWindow::isPrimary() const -> bool  [OgreRenderWindow.h:194, exported]
int RenderWindowBinding::isPrimary(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isPrimary();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::isPrimary: %s", error.c_str());
}

// Ogre::RenderWindow::isFullScreen() const -> bool  [OgreRenderWindow.h:198, exported]
int RenderWindowBinding::isFullScreen(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isFullScreen();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::isFullScreen: %s", error.c_str());
}

// Ogre::RenderWindow::getMetrics(unsigned int & width, unsigned int & height, unsigned int & colourDepth, int & left, int & top) const -> void  [OgreRenderWindow.h:203, exported]
int RenderWindowBinding::getMetrics(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned int width = (unsigned int)0;
        unsigned int height = (unsigned int)0;
        unsigned int colourDepth = (unsigned int)0;
        int left = (int)0;
        int top = (int)0;
        self->getMetrics(width, height, colourDepth, left, top);
        lua_pushinteger(L, (lua_Integer)width);
        lua_pushinteger(L, (lua_Integer)height);
        lua_pushinteger(L, (lua_Integer)colourDepth);
        lua_pushinteger(L, (lua_Integer)left);
        lua_pushinteger(L, (lua_Integer)top);
        return 5;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::getMetrics: %s", error.c_str());
}

// Ogre::RenderWindow::suggestPixelFormat() const -> Ogre::PixelFormat  [OgreRenderWindow.h:207, inline]
int RenderWindowBinding::suggestPixelFormat(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::PixelFormat result = self->suggestPixelFormat();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::suggestPixelFormat: %s", error.c_str());
}

// Ogre::RenderWindow::isDeactivatedOnFocusChange() const -> bool  [OgreRenderWindow.h:211, exported]
int RenderWindowBinding::isDeactivatedOnFocusChange(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isDeactivatedOnFocusChange();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::isDeactivatedOnFocusChange: %s", error.c_str());
}

// Ogre::RenderWindow::setDeactivateOnFocusChange(bool deactivate) -> void  [OgreRenderWindow.h:217, exported]
int RenderWindowBinding::setDeactivateOnFocusChange(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool deactivate = lua_toboolean(L, 2) != 0;
        self->setDeactivateOnFocusChange(deactivate);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::setDeactivateOnFocusChange: %s", error.c_str());
}

// Ogre::RenderWindow::isRenderWindow() const -> bool  [OgreRenderWindow.h:219, inline]
int RenderWindowBinding::isRenderWindow(lua_State* L)
{
    Ogre::RenderWindow* self = RenderWindowBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isRenderWindow();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderWindow::isRenderWindow: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 105: void create(...) - owned by the game's startup and shutdown
  line 115: void setFullscreen(...) - owned by the game's startup and shutdown
  line 120: void destroy(...) - owned by the game's startup and shutdown
  line 124: void resize(...) - owned by the game's startup and shutdown
  line 134: void reposition(...) - owned by the game's startup and shutdown
*/

// Registration

int RenderWindowBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.RenderWindow", (void*)getInstance(L, 1));
}

void RenderWindowBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", RenderWindowBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getViewPointToPixelScale", RenderWindowBinding::getViewPointToPixelScale },
        { "windowMovedOrResized", RenderWindowBinding::windowMovedOrResized },
        { "isVisible", RenderWindowBinding::isVisible },
        { "setVisible", RenderWindowBinding::setVisible },
        { "isHidden", RenderWindowBinding::isHidden },
        { "setHidden", RenderWindowBinding::setHidden },
        { "setVSyncEnabled", RenderWindowBinding::setVSyncEnabled },
        { "isVSyncEnabled", RenderWindowBinding::isVSyncEnabled },
        { "setVSyncInterval", RenderWindowBinding::setVSyncInterval },
        { "getVSyncInterval", RenderWindowBinding::getVSyncInterval },
        { "isActive", RenderWindowBinding::isActive },
        { "isClosed", RenderWindowBinding::isClosed },
        { "isPrimary", RenderWindowBinding::isPrimary },
        { "isFullScreen", RenderWindowBinding::isFullScreen },
        { "getMetrics", RenderWindowBinding::getMetrics },
        { "suggestPixelFormat", RenderWindowBinding::suggestPixelFormat },
        { "isDeactivatedOnFocusChange", RenderWindowBinding::isDeactivatedOnFocusChange },
        { "setDeactivateOnFocusChange", RenderWindowBinding::setDeactivateOnFocusChange },
        { "isRenderWindow", RenderWindowBinding::isRenderWindow },
        { 0, 0 }
    };

    registerClass(
        L,
        RenderWindowBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, RenderWindowBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.RenderWindow -> Ogre.RenderTarget) is wired in Register.cpp
    // setMetatableParent(L, RenderWindowBinding::getMetatableName(), RenderTargetBinding::getMetatableName());
    lua_pop(L, 1);
}

} // namespace KenshiLua
