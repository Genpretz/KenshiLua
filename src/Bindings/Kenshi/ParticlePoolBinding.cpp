#include "pch.h"
#include "kenshi\ZoneManager.h"
#include "ParticlePoolBinding.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Kenshi/GameDataBinding.h"
#include "Bindings/Ogre/SceneNodeBinding.h"
#include "Compatibility/OgreLightuserdataCompat.h"
#include <kenshi/ZoneManager.h>

namespace KenshiLua
{

static ParticlePool* getInstance(lua_State* L, int idx)
{
    return checkObject<ParticlePool>(L, idx, ParticlePoolBinding::getMetatableName());
}

// --- Getters for ParticlePool ---
static int ParticlePool_get_limit(lua_State* L)
{
    ParticlePool* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ParticlePool is nil");
    lua_pushinteger(L, instance->limit);
    return 1;
}

static int ParticlePool_get_lastIndex(lua_State* L)
{
    ParticlePool* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ParticlePool is nil");
    lua_pushinteger(L, instance->lastIndex);
    return 1;
}

static int ParticlePool_get_particles(lua_State* L)
{
    ParticlePool* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ParticlePool is nil");
    lua_pushlightuserdata(L, (void*)instance->particles);
    return 1;
}

static int ParticlePool_get_maxTTL(lua_State* L)
{
    ParticlePool* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ParticlePool is nil");
    lua_pushnumber(L, instance->maxTTL);
    return 1;
}

// --- Setters for ParticlePool ---
static int ParticlePool_set_limit(lua_State* L)
{
    ParticlePool* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ParticlePool is nil");
    instance->limit = (unsigned int)luaL_checkinteger(L, 2);
    return 0;
}

static int ParticlePool_set_lastIndex(lua_State* L)
{
    ParticlePool* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ParticlePool is nil");
    instance->lastIndex = (unsigned int)luaL_checkinteger(L, 2);
    return 0;
}

static int ParticlePool_set_maxTTL(lua_State* L)
{
    ParticlePool* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ParticlePool is nil");
    instance->maxTTL = (float)luaL_checknumber(L, 2);
    return 0;
}

int ParticlePoolBinding::init(lua_State* L)
{
    ParticlePool* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ParticlePool is nil");

    instance->init();
    return 0;
}

int ParticlePoolBinding::destroy(lua_State* L)
{
    ParticlePool* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ParticlePool is nil");

    instance->destroy();
    return 0;
}

int ParticlePoolBinding::getSize(lua_State* L)
{
    ParticlePool* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ParticlePool is nil");

    int result = instance->getSize();
    lua_pushinteger(L, result);
    return 1;
}

int ParticlePoolBinding::update(lua_State* L)
{
    ParticlePool* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ParticlePool is nil");

    instance->update();
    return 0;
}

int ParticlePoolBinding::shiftParticles(lua_State* L)
{
    ParticlePool* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ParticlePool is nil");

    Ogre::Vector3 shift;
    readVector3(L, 2, shift);
    instance->shiftParticles(shift);
    return 0;
}

// Returns false when the pool is full or data names no particle system. A nil parentNode is
// valid: the game attaches the particle under the scene's root node, as ZoneManager::addGroundEffect does.
int ParticlePoolBinding::addParticle(lua_State* L)
{
    ParticlePool* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "ParticlePool is nil");

    GameData* data = checkObject<GameData>(L, 2, GameDataBinding::getMetatableName());
    Ogre::Vector3 position;
    checkVector3(L, 3, position);
    Ogre::Quaternion rotation;
    checkQuaternion(L, 4, rotation);
    Ogre::SceneNode* parentNode = readOgreObjectCompat<Ogre::SceneNode>(L, 5, SceneNodeBinding::getMetatableName(), "ParticlePool:addParticle");
    bool result = instance->addParticle(data, position, rotation, parentNode);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

/*
LIGHTUSERDATA DEPENDENCIES:
  - ParticlePool_get_particles: ParticlePool::ParticleData* (unbound pointer)
*/

int ParticlePoolBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int ParticlePoolBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.ParticlePool object");
    return 1;
}

void ParticlePoolBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       ParticlePoolBinding::gc },
        { "__tostring", ParticlePoolBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "init", ParticlePoolBinding::init },
        { "destroy", ParticlePoolBinding::destroy },
        { "getSize", ParticlePoolBinding::getSize },
        { "update", ParticlePoolBinding::update },
        { "shiftParticles", ParticlePoolBinding::shiftParticles },
        { "addParticle", ParticlePoolBinding::addParticle },
        { 0, 0 }
    };

    registerClass(
        L, 
        ParticlePoolBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ParticlePoolBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "limit", ParticlePool_get_limit);
    registerGetter(L, "lastIndex", ParticlePool_get_lastIndex);
    registerGetter(L, "particles", ParticlePool_get_particles);
    registerGetter(L, "maxTTL", ParticlePool_get_maxTTL);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "limit", ParticlePool_set_limit);
    registerSetter(L, "lastIndex", ParticlePool_set_lastIndex);
    registerSetter(L, "maxTTL", ParticlePool_set_maxTTL);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    // Wire up inheritance to Ogre::GeneralAllocatedObject
    // setMetatableParent(L, ParticlePoolBinding::getMetatableName(), Ogre::GeneralAllocatedObjectBinding::getMetatableName());

    lua_pop(L, 1); // Pop the metatable off the stack
}

} // namespace KenshiLua