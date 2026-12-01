// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class RenderTarget
// Source: ogre/OgreRenderTarget.h class Ogre::RenderTarget
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreRenderTarget.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/RenderTargetBinding.h"
#include "Bindings/Ogre/RenderTarget_FrameStatsBinding.h"
#include "Bindings/Ogre/ViewportBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::RenderTarget* RenderTargetBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::RenderTarget>(L, idx, RenderTargetBinding::getMetatableName());
}

// Methods

// Ogre::RenderTarget::getName() const -> const Ogre::String &  [OgreRenderTarget.h:94, exported]
int RenderTargetBinding::getName(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::RenderTarget::getName: %s", error.c_str());
}

// Ogre::RenderTarget::getMetrics(unsigned int & width, unsigned int & height, unsigned int & colourDepth) -> void  [OgreRenderTarget.h:97, exported]
int RenderTargetBinding::getMetrics(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned int width = (unsigned int)0;
        unsigned int height = (unsigned int)0;
        unsigned int colourDepth = (unsigned int)0;
        self->getMetrics(width, height, colourDepth);
        lua_pushinteger(L, (lua_Integer)width);
        lua_pushinteger(L, (lua_Integer)height);
        lua_pushinteger(L, (lua_Integer)colourDepth);
        return 3;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::getMetrics: %s", error.c_str());
}

// Ogre::RenderTarget::getWidth() const -> Ogre::uint32  [OgreRenderTarget.h:99, exported]
int RenderTargetBinding::getWidth(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getWidth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::getWidth: %s", error.c_str());
}

// Ogre::RenderTarget::getHeight() const -> Ogre::uint32  [OgreRenderTarget.h:100, exported]
int RenderTargetBinding::getHeight(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getHeight();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::getHeight: %s", error.c_str());
}

// Ogre::RenderTarget::getColourDepth() const -> Ogre::uint32  [OgreRenderTarget.h:101, exported]
int RenderTargetBinding::getColourDepth(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint32 result = self->getColourDepth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::getColourDepth: %s", error.c_str());
}

// Ogre::RenderTarget::setDepthBufferPool(Ogre::uint16 poolId) -> void  [OgreRenderTarget.h:110, exported]
int RenderTargetBinding::setDepthBufferPool(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint16 poolId = (Ogre::uint16)luaL_checkinteger(L, 2);
        self->setDepthBufferPool(poolId);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::setDepthBufferPool: %s", error.c_str());
}

// Ogre::RenderTarget::getDepthBufferPool() const -> Ogre::uint16  [OgreRenderTarget.h:113, exported]
int RenderTargetBinding::getDepthBufferPool(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint16 result = self->getDepthBufferPool();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::getDepthBufferPool: %s", error.c_str());
}

// Ogre::RenderTarget::detachDepthBuffer() -> void  [OgreRenderTarget.h:120, exported]
int RenderTargetBinding::detachDepthBuffer(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->detachDepthBuffer();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::detachDepthBuffer: %s", error.c_str());
}

// Ogre::RenderTarget::setFsaaResolveDirty() -> void  [OgreRenderTarget.h:138, inline]
int RenderTargetBinding::setFsaaResolveDirty(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->setFsaaResolveDirty();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::setFsaaResolveDirty: %s", error.c_str());
}

// Ogre::RenderTarget::addViewport(float left = 0.0f, float top = 0.0f, float width = 1.0f, float height = 1.0f) -> Ogre::Viewport *  [OgreRenderTarget.h:163, exported]
int RenderTargetBinding::addViewport(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            float left = (float)luaL_checknumber(L, 2);
            if (argc >= 2)
            {
                float top = (float)luaL_checknumber(L, 3);
                if (argc >= 3)
                {
                    float width = (float)luaL_checknumber(L, 4);
                    if (argc >= 4)
                    {
                        float height = (float)luaL_checknumber(L, 5);
                        Ogre::Viewport* result = self->addViewport(left, top, width, height);
                        pushObject<Ogre::Viewport>(L, result, ViewportBinding::getMetatableName());
                        return 1;
                    }
                    Ogre::Viewport* result = self->addViewport(left, top, width);
                    pushObject<Ogre::Viewport>(L, result, ViewportBinding::getMetatableName());
                    return 1;
                }
                Ogre::Viewport* result = self->addViewport(left, top);
                pushObject<Ogre::Viewport>(L, result, ViewportBinding::getMetatableName());
                return 1;
            }
            Ogre::Viewport* result = self->addViewport(left);
            pushObject<Ogre::Viewport>(L, result, ViewportBinding::getMetatableName());
            return 1;
        }
        Ogre::Viewport* result = self->addViewport();
        pushObject<Ogre::Viewport>(L, result, ViewportBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::addViewport: %s", error.c_str());
}

// Ogre::RenderTarget::getNumViewports() const -> unsigned short  [OgreRenderTarget.h:167, exported]
int RenderTargetBinding::getNumViewports(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short result = self->getNumViewports();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::getNumViewports: %s", error.c_str());
}

// Ogre::RenderTarget::getViewport(unsigned short index) -> Ogre::Viewport *  [OgreRenderTarget.h:170, exported]
int RenderTargetBinding::getViewport(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short index = (unsigned short)luaL_checkinteger(L, 2);
        Ogre::Viewport* result = self->getViewport(index);
        pushObject<Ogre::Viewport>(L, result, ViewportBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::getViewport: %s", error.c_str());
}

// Ogre::RenderTarget::removeViewport(Ogre::Viewport * vp) -> void  [OgreRenderTarget.h:174, exported]
int RenderTargetBinding::removeViewport(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Viewport* vp = checkObject<Ogre::Viewport>(L, 2, ViewportBinding::getMetatableName());
        self->removeViewport(vp);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::removeViewport: %s", error.c_str());
}

// Ogre::RenderTarget::removeAllViewports() -> void  [OgreRenderTarget.h:178, exported]
int RenderTargetBinding::removeAllViewports(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeAllViewports();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::removeAllViewports: %s", error.c_str());
}

// Ogre::RenderTarget::getStatistics() const -> const Ogre::RenderTarget::FrameStats &  [OgreRenderTarget.h:180, exported]
int RenderTargetBinding::getStatistics(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::RenderTarget::FrameStats& result = self->getStatistics();
        pushValue<Ogre::RenderTarget::FrameStats>(L, result, RenderTarget_FrameStatsBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::getStatistics: %s", error.c_str());
}

// Ogre::RenderTarget::resetStatistics() -> void  [OgreRenderTarget.h:184, exported]
int RenderTargetBinding::resetStatistics(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->resetStatistics();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::resetStatistics: %s", error.c_str());
}

// Ogre::RenderTarget::setPriority(Ogre::uchar priority) -> void  [OgreRenderTarget.h:218, inline]
int RenderTargetBinding::setPriority(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uchar priority = (Ogre::uchar)luaL_checkinteger(L, 2);
        self->setPriority(priority);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::setPriority: %s", error.c_str());
}

// Ogre::RenderTarget::getPriority() const -> Ogre::uchar  [OgreRenderTarget.h:220, inline]
int RenderTargetBinding::getPriority(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uchar result = self->getPriority();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::getPriority: %s", error.c_str());
}

// Ogre::RenderTarget::isActive() const -> bool  [OgreRenderTarget.h:224, exported]
int RenderTargetBinding::isActive(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::RenderTarget::isActive: %s", error.c_str());
}

// Ogre::RenderTarget::setActive(bool state) -> void  [OgreRenderTarget.h:228, exported]
int RenderTargetBinding::setActive(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool state = lua_toboolean(L, 2) != 0;
        self->setActive(state);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::setActive: %s", error.c_str());
}

// Ogre::RenderTarget::suggestPixelFormat() const -> Ogre::PixelFormat  [OgreRenderTarget.h:240, inline]
int RenderTargetBinding::suggestPixelFormat(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::RenderTarget::suggestPixelFormat: %s", error.c_str());
}

// Ogre::RenderTarget::writeContentsToFile(const Ogre::String & filename) -> void  [OgreRenderTarget.h:243, exported]
int RenderTargetBinding::writeContentsToFile(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String filename = luaL_checkstring(L, 2);
        self->writeContentsToFile(filename);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::writeContentsToFile: %s", error.c_str());
}

// Ogre::RenderTarget::writeContentsToTimestampedFile(const Ogre::String & filenamePrefix, const Ogre::String & filenameSuffix) -> Ogre::String  [OgreRenderTarget.h:247, exported]
int RenderTargetBinding::writeContentsToTimestampedFile(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String filenamePrefix = luaL_checkstring(L, 2);
        Ogre::String filenameSuffix = luaL_checkstring(L, 3);
        Ogre::String result = self->writeContentsToTimestampedFile(filenamePrefix, filenameSuffix);
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::writeContentsToTimestampedFile: %s", error.c_str());
}

// Ogre::RenderTarget::requiresTextureFlipping() const -> bool  [OgreRenderTarget.h:249, virtual]
int RenderTargetBinding::requiresTextureFlipping(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->requiresTextureFlipping();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::requiresTextureFlipping: %s", error.c_str());
}

// Ogre::RenderTarget::getTriangleCount() const -> size_t  [OgreRenderTarget.h:252, exported]
int RenderTargetBinding::getTriangleCount(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getTriangleCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::getTriangleCount: %s", error.c_str());
}

// Ogre::RenderTarget::getBatchCount() const -> size_t  [OgreRenderTarget.h:254, exported]
int RenderTargetBinding::getBatchCount(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getBatchCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::getBatchCount: %s", error.c_str());
}

// Ogre::RenderTarget::isPrimary() const -> bool  [OgreRenderTarget.h:262, exported]
int RenderTargetBinding::isPrimary(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::RenderTarget::isPrimary: %s", error.c_str());
}

// Ogre::RenderTarget::isStereoEnabled() const -> bool  [OgreRenderTarget.h:265, exported]
int RenderTargetBinding::isStereoEnabled(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isStereoEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::isStereoEnabled: %s", error.c_str());
}

// Ogre::RenderTarget::isHardwareGammaEnabled() const -> bool  [OgreRenderTarget.h:274, inline]
int RenderTargetBinding::isHardwareGammaEnabled(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isHardwareGammaEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::isHardwareGammaEnabled: %s", error.c_str());
}

// Ogre::RenderTarget::getFSAA() const -> Ogre::uint  [OgreRenderTarget.h:278, inline]
int RenderTargetBinding::getFSAA(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint result = self->getFSAA();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::getFSAA: %s", error.c_str());
}

// Ogre::RenderTarget::getFSAAHint() const -> const Ogre::String &  [OgreRenderTarget.h:282, inline]
int RenderTargetBinding::getFSAAHint(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getFSAAHint();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::getFSAAHint: %s", error.c_str());
}

// Ogre::RenderTarget::isFsaaResolveDirty() const -> bool  [OgreRenderTarget.h:284, inline]
int RenderTargetBinding::isFsaaResolveDirty(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isFsaaResolveDirty();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::isFsaaResolveDirty: %s", error.c_str());
}

// Ogre::RenderTarget::setFSAA(Ogre::uint fsaa, const Ogre::String & fsaaHint) -> void  [OgreRenderTarget.h:292, inline]
int RenderTargetBinding::setFSAA(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::uint fsaa = (Ogre::uint)luaL_checkinteger(L, 2);
        Ogre::String fsaaHint = luaL_checkstring(L, 3);
        self->setFSAA(fsaa, fsaaHint);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::RenderTarget::setFSAA: %s", error.c_str());
}

// Ogre::RenderTarget::isRenderWindow() const -> bool  [OgreRenderTarget.h:352, inline]
int RenderTargetBinding::isRenderWindow(lua_State* L)
{
    Ogre::RenderTarget* self = RenderTargetBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::RenderTarget::isRenderWindow: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 115: DepthBuffer * getDepthBuffer(...) - returns unbound Ogre type DepthBuffer (tier 3)
  line 118: bool attachDepthBuffer(...) - returns unbound Ogre type DepthBuffer (tier 3)
  line 126: void _detachDepthBuffer(...) - internal API (underscore prefix)
  line 136: void swapBuffers(...) - re-enters render loop
  line 195: void getCustomAttribute(...) - raw pointer argument or return
  line 205: void addListener(...) - requires a C++ listener implementation
  line 207: void removeListener(...) - requires a C++ listener implementation
  line 209: void removeAllListeners(...) - requires a C++ listener implementation
  line 235: void copyContentsToMemory(...) - returns unbound Ogre type Ogre::PixelBox (tier 3)
  line 307: Ogre::RenderTarget::Impl * _getImpl(...) - internal API (underscore prefix)
  line 332: void _beginUpdate(...) - internal API (underscore prefix)
  line 334: void _updateViewportCullPhase01(...) - internal API (underscore prefix)
  line 347: void _updateViewportRenderPhase02(...) - internal API (underscore prefix)
  line 360: void _endUpdate(...) - internal API (underscore prefix)
*/

// Registration

int RenderTargetBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.RenderTarget", (void*)getInstance(L, 1));
}

void RenderTargetBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", RenderTargetBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getName", RenderTargetBinding::getName },
        { "getMetrics", RenderTargetBinding::getMetrics },
        { "getWidth", RenderTargetBinding::getWidth },
        { "getHeight", RenderTargetBinding::getHeight },
        { "getColourDepth", RenderTargetBinding::getColourDepth },
        { "setDepthBufferPool", RenderTargetBinding::setDepthBufferPool },
        { "getDepthBufferPool", RenderTargetBinding::getDepthBufferPool },
        { "detachDepthBuffer", RenderTargetBinding::detachDepthBuffer },
        { "setFsaaResolveDirty", RenderTargetBinding::setFsaaResolveDirty },
        { "addViewport", RenderTargetBinding::addViewport },
        { "getNumViewports", RenderTargetBinding::getNumViewports },
        { "getViewport", RenderTargetBinding::getViewport },
        { "removeViewport", RenderTargetBinding::removeViewport },
        { "removeAllViewports", RenderTargetBinding::removeAllViewports },
        { "getStatistics", RenderTargetBinding::getStatistics },
        { "resetStatistics", RenderTargetBinding::resetStatistics },
        { "setPriority", RenderTargetBinding::setPriority },
        { "getPriority", RenderTargetBinding::getPriority },
        { "isActive", RenderTargetBinding::isActive },
        { "setActive", RenderTargetBinding::setActive },
        { "suggestPixelFormat", RenderTargetBinding::suggestPixelFormat },
        { "writeContentsToFile", RenderTargetBinding::writeContentsToFile },
        { "writeContentsToTimestampedFile", RenderTargetBinding::writeContentsToTimestampedFile },
        { "requiresTextureFlipping", RenderTargetBinding::requiresTextureFlipping },
        { "getTriangleCount", RenderTargetBinding::getTriangleCount },
        { "getBatchCount", RenderTargetBinding::getBatchCount },
        { "isPrimary", RenderTargetBinding::isPrimary },
        { "isStereoEnabled", RenderTargetBinding::isStereoEnabled },
        { "isHardwareGammaEnabled", RenderTargetBinding::isHardwareGammaEnabled },
        { "getFSAA", RenderTargetBinding::getFSAA },
        { "getFSAAHint", RenderTargetBinding::getFSAAHint },
        { "isFsaaResolveDirty", RenderTargetBinding::isFsaaResolveDirty },
        { "setFSAA", RenderTargetBinding::setFSAA },
        { "isRenderWindow", RenderTargetBinding::isRenderWindow },
        { 0, 0 }
    };

    registerClass(
        L,
        RenderTargetBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, RenderTargetBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
