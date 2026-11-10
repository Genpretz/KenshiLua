// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class RenderTarget_FrameStats
// Source: ogre/OgreRenderTarget.h struct Ogre::RenderTarget::FrameStats
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreRenderTarget.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/RenderTarget_FrameStatsBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::RenderTarget::FrameStats* RenderTarget_FrameStatsBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::RenderTarget::FrameStats>(L, idx, RenderTarget_FrameStatsBinding::getMetatableName());
}

// Getters and setters

// Ogre::RenderTarget::FrameStats::triangleCount: size_t  [OgreRenderTarget.h:78]
static int RenderTarget_FrameStats_get_triangleCount(lua_State* L)
{
    Ogre::RenderTarget::FrameStats* self = RenderTarget_FrameStatsBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->triangleCount);
    return 1;
}

static int RenderTarget_FrameStats_set_triangleCount(lua_State* L)
{
    Ogre::RenderTarget::FrameStats* self = RenderTarget_FrameStatsBinding::getInstance(L, 1);
    size_t value = (size_t)luaL_checkinteger(L, 2);
    self->triangleCount = value;
    return 0;
}

// Ogre::RenderTarget::FrameStats::batchCount: size_t  [OgreRenderTarget.h:79]
static int RenderTarget_FrameStats_get_batchCount(lua_State* L)
{
    Ogre::RenderTarget::FrameStats* self = RenderTarget_FrameStatsBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->batchCount);
    return 1;
}

static int RenderTarget_FrameStats_set_batchCount(lua_State* L)
{
    Ogre::RenderTarget::FrameStats* self = RenderTarget_FrameStatsBinding::getInstance(L, 1);
    size_t value = (size_t)luaL_checkinteger(L, 2);
    self->batchCount = value;
    return 0;
}

// Ogre::RenderTarget::FrameStats::vBlankMissCount: int  [OgreRenderTarget.h:80]
static int RenderTarget_FrameStats_get_vBlankMissCount(lua_State* L)
{
    Ogre::RenderTarget::FrameStats* self = RenderTarget_FrameStatsBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->vBlankMissCount);
    return 1;
}

static int RenderTarget_FrameStats_set_vBlankMissCount(lua_State* L)
{
    Ogre::RenderTarget::FrameStats* self = RenderTarget_FrameStatsBinding::getInstance(L, 1);
    int value = (int)luaL_checkinteger(L, 2);
    self->vBlankMissCount = value;
    return 0;
}

// Statics and constructors

// Ogre::RenderTarget::FrameStats::FrameStats(const Ogre::RenderTarget::FrameStats & other) -> void  [OgreRenderTarget.h:76, inline]
int RenderTarget_FrameStatsBinding::construct(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::RenderTarget::FrameStats other = *checkObject<Ogre::RenderTarget::FrameStats>(L, 2, RenderTarget_FrameStatsBinding::getMetatableName());
        Ogre::RenderTarget::FrameStats constructed = Ogre::RenderTarget::FrameStats(other);
        pushValue<Ogre::RenderTarget::FrameStats>(L, constructed, RenderTarget_FrameStatsBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre.RenderTarget_FrameStats: %s", error.c_str());
}

// Registration

int RenderTarget_FrameStatsBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.RenderTarget_FrameStats", (void*)getInstance(L, 1));
}

void RenderTarget_FrameStatsBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ownedObjectGc<Ogre::RenderTarget::FrameStats> },
        { "__tostring", RenderTarget_FrameStatsBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { 0, 0 }
    };

    registerClass(
        L,
        RenderTarget_FrameStatsBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, RenderTarget_FrameStatsBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "triangleCount", RenderTarget_FrameStats_get_triangleCount);
    registerGetter(L, "batchCount", RenderTarget_FrameStats_get_batchCount);
    registerGetter(L, "vBlankMissCount", RenderTarget_FrameStats_get_vBlankMissCount);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "triangleCount", RenderTarget_FrameStats_set_triangleCount);
    registerSetter(L, "batchCount", RenderTarget_FrameStats_set_batchCount);
    registerSetter(L, "vBlankMissCount", RenderTarget_FrameStats_set_vBlankMissCount);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.RenderTarget_FrameStats");
    registerConstructor(L, RenderTarget_FrameStatsBinding::construct);
    lua_pop(L, 1);
}

} // namespace KenshiLua
