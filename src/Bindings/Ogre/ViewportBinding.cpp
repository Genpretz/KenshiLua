// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Viewport
// Source: ogre/OgreViewport.h class Ogre::Viewport
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreViewport.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/ViewportBinding.h"
#include "Bindings/Ogre/RenderTargetBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Viewport* ViewportBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Viewport>(L, idx, ViewportBinding::getMetatableName());
}

// Getters and setters

// Ogre::Viewport::mGlobalIndex: size_t  [OgreViewport.h:60]
static int Viewport_get_mGlobalIndex(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->mGlobalIndex);
    return 1;
}

static int Viewport_set_mGlobalIndex(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    size_t value = (size_t)luaL_checkinteger(L, 2);
    self->mGlobalIndex = value;
    return 0;
}

// Methods

// Ogre::Viewport::clear(unsigned int buffers = FBT_COLOUR | FBT_DEPTH, const Ogre::ColourValue & colour = ColourValue::Black, Ogre::Real depth = 1.0f, unsigned short stencil = 0) -> void  [OgreViewport.h:113, exported]
int ViewportBinding::clear(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            unsigned int buffers = (unsigned int)luaL_checkinteger(L, 2);
            if (argc >= 2)
            {
                Ogre::ColourValue colour;
                checkColourValue(L, 3, colour);
                if (argc >= 3)
                {
                    Ogre::Real depth = (Ogre::Real)luaL_checknumber(L, 4);
                    if (argc >= 4)
                    {
                        unsigned short stencil = (unsigned short)luaL_checkinteger(L, 5);
                        self->clear(buffers, colour, depth, stencil);
                        return 0;
                    }
                    self->clear(buffers, colour, depth);
                    return 0;
                }
                self->clear(buffers, colour);
                return 0;
            }
            self->clear(buffers);
            return 0;
        }
        self->clear();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::clear: %s", error.c_str());
}

// Ogre::Viewport::getTarget() const -> Ogre::RenderTarget *  [OgreViewport.h:119, exported]
int ViewportBinding::getTarget(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::RenderTarget* result = self->getTarget();
        pushObject<Ogre::RenderTarget>(L, result, RenderTargetBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getTarget: %s", error.c_str());
}

// Ogre::Viewport::getLeft() const -> Ogre::Real  [OgreViewport.h:124, exported]
int ViewportBinding::getLeft(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getLeft();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getLeft: %s", error.c_str());
}

// Ogre::Viewport::getTop() const -> Ogre::Real  [OgreViewport.h:129, exported]
int ViewportBinding::getTop(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getTop();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getTop: %s", error.c_str());
}

// Ogre::Viewport::getWidth() const -> Ogre::Real  [OgreViewport.h:135, exported]
int ViewportBinding::getWidth(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getWidth();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getWidth: %s", error.c_str());
}

// Ogre::Viewport::getHeight() const -> Ogre::Real  [OgreViewport.h:140, exported]
int ViewportBinding::getHeight(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getHeight();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getHeight: %s", error.c_str());
}

// Ogre::Viewport::getActualLeft() const -> int  [OgreViewport.h:145, exported]
int ViewportBinding::getActualLeft(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getActualLeft();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getActualLeft: %s", error.c_str());
}

// Ogre::Viewport::getActualTop() const -> int  [OgreViewport.h:150, exported]
int ViewportBinding::getActualTop(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getActualTop();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getActualTop: %s", error.c_str());
}

// Ogre::Viewport::getActualWidth() const -> int  [OgreViewport.h:154, exported]
int ViewportBinding::getActualWidth(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getActualWidth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getActualWidth: %s", error.c_str());
}

// Ogre::Viewport::getActualHeight() const -> int  [OgreViewport.h:159, exported]
int ViewportBinding::getActualHeight(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getActualHeight();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getActualHeight: %s", error.c_str());
}

// Ogre::Viewport::setDimensions(Ogre::Real left, Ogre::Real top, Ogre::Real width, Ogre::Real height) -> void  [OgreViewport.h:174, exported]
int ViewportBinding::setDimensions(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real left = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real top = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Real width = (Ogre::Real)luaL_checknumber(L, 4);
        Ogre::Real height = (Ogre::Real)luaL_checknumber(L, 5);
        self->setDimensions(left, top, width, height);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::setDimensions: %s", error.c_str());
}

// Ogre::Viewport::setOrientationMode(Ogre::OrientationMode orientationMode, bool setDefault = true) -> void  [OgreViewport.h:178, exported]
int ViewportBinding::setOrientationMode(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::OrientationMode orientationMode = (Ogre::OrientationMode)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            bool setDefault = lua_toboolean(L, 3) != 0;
            self->setOrientationMode(orientationMode, setDefault);
            return 0;
        }
        self->setOrientationMode(orientationMode);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::setOrientationMode: %s", error.c_str());
}

// Ogre::Viewport::getOrientationMode() const -> Ogre::OrientationMode  [OgreViewport.h:182, exported]
int ViewportBinding::getOrientationMode(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::OrientationMode result = self->getOrientationMode();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getOrientationMode: %s", error.c_str());
}

// Ogre::Viewport::setMaterialScheme(const Ogre::String & schemeName) -> void  [OgreViewport.h:199, inline]
int ViewportBinding::setMaterialScheme(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String schemeName = luaL_checkstring(L, 2);
        self->setMaterialScheme(schemeName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::setMaterialScheme: %s", error.c_str());
}

// Ogre::Viewport::getMaterialScheme() const -> const Ogre::String &  [OgreViewport.h:204, inline]
int ViewportBinding::getMaterialScheme(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getMaterialScheme();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getMaterialScheme: %s", error.c_str());
}

// Ogre::Viewport::getActualDimensions(int & left, int & top, int & width, int & height) const -> void  [OgreViewport.h:209, exported]
int ViewportBinding::getActualDimensions(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int left = (int)0;
        int top = (int)0;
        int width = (int)0;
        int height = (int)0;
        self->getActualDimensions(left, top, width, height);
        lua_pushinteger(L, (lua_Integer)left);
        lua_pushinteger(L, (lua_Integer)top);
        lua_pushinteger(L, (lua_Integer)width);
        lua_pushinteger(L, (lua_Integer)height);
        return 4;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getActualDimensions: %s", error.c_str());
}

// Ogre::Viewport::setOverlaysEnabled(bool enabled) -> void  [OgreViewport.h:225, exported]
int ViewportBinding::setOverlaysEnabled(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        self->setOverlaysEnabled(enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::setOverlaysEnabled: %s", error.c_str());
}

// Ogre::Viewport::getOverlaysEnabled() const -> bool  [OgreViewport.h:229, exported]
int ViewportBinding::getOverlaysEnabled(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getOverlaysEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getOverlaysEnabled: %s", error.c_str());
}

// Ogre::Viewport::setSkiesEnabled(bool enabled) -> void  [OgreViewport.h:241, exported]
int ViewportBinding::setSkiesEnabled(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enabled = lua_toboolean(L, 2) != 0;
        self->setSkiesEnabled(enabled);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::setSkiesEnabled: %s", error.c_str());
}

// Ogre::Viewport::getSkiesEnabled() const -> bool  [OgreViewport.h:245, exported]
int ViewportBinding::getSkiesEnabled(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getSkiesEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getSkiesEnabled: %s", error.c_str());
}

// Ogre::Viewport::getVisibilityMask() const -> Ogre::uint  [OgreViewport.h:263, inline]
int ViewportBinding::getVisibilityMask(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint result = self->getVisibilityMask();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getVisibilityMask: %s", error.c_str());
}

// Ogre::Viewport::setRenderQueueInvocationSequenceName(const Ogre::String & sequenceName) -> void  [OgreViewport.h:277, exported]
int ViewportBinding::setRenderQueueInvocationSequenceName(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String sequenceName = luaL_checkstring(L, 2);
        self->setRenderQueueInvocationSequenceName(sequenceName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::setRenderQueueInvocationSequenceName: %s", error.c_str());
}

// Ogre::Viewport::getRenderQueueInvocationSequenceName() const -> const Ogre::String &  [OgreViewport.h:279, exported]
int ViewportBinding::getRenderQueueInvocationSequenceName(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getRenderQueueInvocationSequenceName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getRenderQueueInvocationSequenceName: %s", error.c_str());
}

// Ogre::Viewport::pointOrientedToScreen(const Ogre::Vector2 & v, int orientationMode, Ogre::Vector2 & outv) -> void  [OgreViewport.h:284, exported]
static int Viewport_pointOrientedToScreen_0(lua_State* L, Ogre::Viewport* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Vector2 v;
        checkVector2(L, 2, v);
        int orientationMode = (int)luaL_checkinteger(L, 3);
        Ogre::Vector2 outv;
        checkVector2(L, 4, outv);
        self->pointOrientedToScreen(v, orientationMode, outv);
        storeVector2(L, 4, outv);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::pointOrientedToScreen: %s", error.c_str());
}

// Ogre::Viewport::pointOrientedToScreen(Ogre::Real orientedX, Ogre::Real orientedY, int orientationMode, Ogre::Real & screenX, Ogre::Real & screenY) -> void  [OgreViewport.h:285, exported]
static int Viewport_pointOrientedToScreen_1(lua_State* L, Ogre::Viewport* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::Real orientedX = (Ogre::Real)luaL_checknumber(L, 2);
        Ogre::Real orientedY = (Ogre::Real)luaL_checknumber(L, 3);
        int orientationMode = (int)luaL_checkinteger(L, 4);
        Ogre::Real screenX = 0;
        Ogre::Real screenY = 0;
        self->pointOrientedToScreen(orientedX, orientedY, orientationMode, screenX, screenY);
        lua_pushnumber(L, (lua_Number)screenX);
        lua_pushnumber(L, (lua_Number)screenY);
        return 2;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::pointOrientedToScreen: %s", error.c_str());
}

// Overloads: pointOrientedToScreen(Vector2 v, integer orientationMode, Vector2 outv) and pointOrientedToScreen(number orientedX, number orientedY, integer orientationMode).
int ViewportBinding::pointOrientedToScreen(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 3 && lua_istable(L, 2) && lua_type(L, 3) == LUA_TNUMBER && lua_istable(L, 4)) return Viewport_pointOrientedToScreen_0(L, self, argc);
    if (argc == 3 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Viewport_pointOrientedToScreen_1(L, self, argc);
    return luaL_error(L, "Ogre::Viewport::pointOrientedToScreen: no matching overload; expected pointOrientedToScreen(Vector2 v, integer orientationMode, Vector2 outv) or pointOrientedToScreen(number orientedX, number orientedY, integer orientationMode)");
}

// Ogre::Viewport::setDrawBuffer(Ogre::ColourBufferType colourBuffer) -> void  [OgreViewport.h:299, exported]
int ViewportBinding::setDrawBuffer(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ColourBufferType colourBuffer = (Ogre::ColourBufferType)luaL_checkinteger(L, 2);
        self->setDrawBuffer(colourBuffer);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::setDrawBuffer: %s", error.c_str());
}

// Ogre::Viewport::getDrawBuffer() const -> Ogre::ColourBufferType  [OgreViewport.h:302, exported]
int ViewportBinding::getDrawBuffer(lua_State* L)
{
    Ogre::Viewport* self = ViewportBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ColourBufferType result = self->getDrawBuffer();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getDrawBuffer: %s", error.c_str());
}

// Statics and constructors

// Ogre::Viewport::setDefaultOrientationMode(Ogre::OrientationMode orientationMode) -> void  [OgreViewport.h:186, exported]
int ViewportBinding::setDefaultOrientationMode(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::OrientationMode orientationMode = (Ogre::OrientationMode)luaL_checkinteger(L, 1);
        Ogre::Viewport::setDefaultOrientationMode(orientationMode);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::setDefaultOrientationMode: %s", error.c_str());
}

// Ogre::Viewport::getDefaultOrientationMode() -> Ogre::OrientationMode  [OgreViewport.h:190, exported]
int ViewportBinding::getDefaultOrientationMode(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::OrientationMode result = Ogre::Viewport::getDefaultOrientationMode();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Viewport::getDefaultOrientationMode: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 93: void _updateDimensions(...) - internal API (underscore prefix)
  line 97: void _updateCullPhase01(...) - internal API (underscore prefix)
  line 98: void _updateRenderPhase02(...) - internal API (underscore prefix)
  line 212: bool _isUpdated(...) - internal API (underscore prefix)
  line 213: void _clearUpdatedFlag(...) - internal API (underscore prefix)
  line 258: void _setVisibilityMask(...) - internal API (underscore prefix)
  line 281: Ogre::RenderQueueInvocationSequence * _getRenderQueueInvocationSequence(...) - internal API (underscore prefix)
*/

// Registration

int ViewportBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Viewport", (void*)getInstance(L, 1));
}

void ViewportBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ViewportBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "clear", ViewportBinding::clear },
        { "getTarget", ViewportBinding::getTarget },
        { "getLeft", ViewportBinding::getLeft },
        { "getTop", ViewportBinding::getTop },
        { "getWidth", ViewportBinding::getWidth },
        { "getHeight", ViewportBinding::getHeight },
        { "getActualLeft", ViewportBinding::getActualLeft },
        { "getActualTop", ViewportBinding::getActualTop },
        { "getActualWidth", ViewportBinding::getActualWidth },
        { "getActualHeight", ViewportBinding::getActualHeight },
        { "setDimensions", ViewportBinding::setDimensions },
        { "setOrientationMode", ViewportBinding::setOrientationMode },
        { "getOrientationMode", ViewportBinding::getOrientationMode },
        { "setMaterialScheme", ViewportBinding::setMaterialScheme },
        { "getMaterialScheme", ViewportBinding::getMaterialScheme },
        { "getActualDimensions", ViewportBinding::getActualDimensions },
        { "setOverlaysEnabled", ViewportBinding::setOverlaysEnabled },
        { "getOverlaysEnabled", ViewportBinding::getOverlaysEnabled },
        { "setSkiesEnabled", ViewportBinding::setSkiesEnabled },
        { "getSkiesEnabled", ViewportBinding::getSkiesEnabled },
        { "getVisibilityMask", ViewportBinding::getVisibilityMask },
        { "setRenderQueueInvocationSequenceName", ViewportBinding::setRenderQueueInvocationSequenceName },
        { "getRenderQueueInvocationSequenceName", ViewportBinding::getRenderQueueInvocationSequenceName },
        { "pointOrientedToScreen", ViewportBinding::pointOrientedToScreen },
        { "setDrawBuffer", ViewportBinding::setDrawBuffer },
        { "getDrawBuffer", ViewportBinding::getDrawBuffer },
        { 0, 0 }
    };

    registerClass(
        L,
        ViewportBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ViewportBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "mGlobalIndex", Viewport_get_mGlobalIndex);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "mGlobalIndex", Viewport_set_mGlobalIndex);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.Viewport");
    registerStaticMethod(L, "setDefaultOrientationMode", ViewportBinding::setDefaultOrientationMode);
    registerStaticMethod(L, "getDefaultOrientationMode", ViewportBinding::getDefaultOrientationMode);
    lua_pop(L, 1);
}

} // namespace KenshiLua
