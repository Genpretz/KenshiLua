#include "pch.h"
#include "kenshi\navmesh.h"
#include "NavMeshBinding.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Kenshi/Building/BuildingBinding.h"
#include "Bindings/Kenshi/Havok/HavokCharacterBinding.h"
#include "Bindings/Kenshi/Havok/hkVector4fBinding.h"
#include "Bindings/Kenshi/NavInstanceBinding.h"
#include "Bindings/Kenshi/ZoneMapBinding.h"
#include "Bindings/Kenshi/NavMeshGeneratorBinding.h"
#include "Bindings/Kenshi/NavMeshSeedsBinding.h"
#include "Bindings/Kenshi/EdgePathNodeBinding.h"
#include "Bindings/Kenshi/EdgeCacheBinding.h"
#include "Bindings/Kenshi/Util/iVector2Binding.h"
#include "Bindings/Kenshi/Util/HandBinding.h"
#include "Bindings/Ogre/AabbBinding.h"
#include "Bindings/Kenshi/Util/LektorBinding.h"
#include "Bindings/Kenshi/NavMesh_BuildingInfoBinding.h"

namespace KenshiLua
{

static NavMesh* getInstance(lua_State* L, int idx)
{
    return checkObject<NavMesh>(L, idx, NavMeshBinding::getMetatableName());
}

// --- Getters for NavMesh ---
static int NavMesh_get_world(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    lua_pushlightuserdata(L, (void*)instance->world);
    return 1;
}

static int NavMesh_get_shiftMutex(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    lua_pushlightuserdata(L, &instance->shiftMutex);
    return 1;
}

static int NavMesh_get_worldShiftEnabled(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    lua_pushboolean(L, instance->worldShiftEnabled ? 1 : 0);
    return 1;
}

static int NavMesh_get_running(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    lua_pushboolean(L, instance->running ? 1 : 0);
    return 1;
}

static int NavMesh_get_worldX(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    lua_pushnumber(L, instance->worldX);
    return 1;
}

static int NavMesh_get_worldY(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    lua_pushnumber(L, instance->worldY);
    return 1;
}

static int NavMesh_get_cellSize(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    lua_pushnumber(L, instance->cellSize);
    return 1;
}

static int NavMesh_get_worldShift(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    lua_pushlightuserdata(L, (void*)instance->worldShift);
    return 1;
}

static int NavMesh_get_mutex(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    lua_pushlightuserdata(L, &instance->mutex);
    return 1;
}

static int NavMesh_get_changeMutex(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    lua_pushlightuserdata(L, &instance->changeMutex);
    return 1;
}

static int NavMesh_get_edgeFilter(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    lua_pushlightuserdata(L, (void*)instance->edgeFilter);
    return 1;
}

static int NavMesh_get_generator(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    return pushObject<NavMeshGenerator>(L, instance->generator, NavMeshGeneratorBinding::getMetatableName());
}

// --- Setters for NavMesh ---
static int NavMesh_set_shiftMutex(lua_State* L)
{
    return luaL_error(L, "Property 'shiftMutex' is read-only");
}

static int NavMesh_set_worldShiftEnabled(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    instance->worldShiftEnabled = lua_toboolean(L, 2) != 0;
    return 0;
}

static int NavMesh_set_running(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    instance->running = lua_toboolean(L, 2) != 0;
    return 0;
}

static int NavMesh_set_worldX(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    instance->worldX = (float)luaL_checknumber(L, 2);
    return 0;
}

static int NavMesh_set_worldY(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    instance->worldY = (float)luaL_checknumber(L, 2);
    return 0;
}

static int NavMesh_set_cellSize(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");
    instance->cellSize = (float)luaL_checknumber(L, 2);
    return 0;
}

static int NavMesh_set_mutex(lua_State* L)
{
    return luaL_error(L, "Property 'mutex' is read-only");
}

static int NavMesh_set_changeMutex(lua_State* L)
{
    return luaL_error(L, "Property 'changeMutex' is read-only");
}

int NavMeshBinding::initialise(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    instance->initialise();
    return 0;
}

int NavMeshBinding::shutdown(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    instance->shutdown();
    return 0;
}

int NavMeshBinding::create(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    ZoneMap* zone = checkObject<ZoneMap>(L, 2, ZoneMapBinding::getMetatableName());
    instance->create(zone);
    return 0;
}

int NavMeshBinding::unload(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    ZoneMap* zone = checkObject<ZoneMap>(L, 2, ZoneMapBinding::getMetatableName());
    instance->unload(zone);
    return 0;
}

int NavMeshBinding::destroy(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    Building* b = checkObject<Building>(L, 2, BuildingBinding::getMetatableName());
    instance->destroy(b);
    return 0;
}

int NavMeshBinding::getZoneEdge(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    Ogre::Vector3 start;
    readVector3(L, 2, start);
    Ogre::Vector3 target;
    readVector3(L, 3, target);
    float offset = (float)luaL_checknumber(L, 4);
    Ogre::Vector3 result = instance->getZoneEdge(start, target, offset);
    pushVector3(L, result);
    return 1;
}

int NavMeshBinding::getClosestExteriorPoint(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    Ogre::Vector3 point;
    readVector3(L, 2, point);
    float radius = (float)luaL_checknumber(L, 3);
    float inset = (float)luaL_checknumber(L, 4);
    Ogre::Vector3 out;
    readVector3(L, 5, out);
    int result = instance->getClosestExteriorPoint(point, radius, inset, out);
    lua_pushinteger(L, result);
    return 1;
}

int NavMeshBinding::setDoorState(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    Building* door = checkObject<Building>(L, 2, BuildingBinding::getMetatableName());
    bool open = lua_toboolean(L, 3) != 0;
    instance->setDoorState(door, open);
    return 0;
}

int NavMeshBinding::isInterior(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    unsigned int key = (unsigned int)luaL_checkinteger(L, 2);
    bool result = instance->isInterior(key);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int NavMeshBinding::getHandle(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    unsigned int key = (unsigned int)luaL_checkinteger(L, 2);
    return HandBinding::push(L, instance->getHandle(key));
}

int NavMeshBinding::getPositionValid(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    Ogre::Vector3 point;
    readVector3(L, 2, point);
    bool result = instance->getPositionValid(point);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int NavMeshBinding::processCompletedCharacterMessages(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    instance->processCompletedCharacterMessages();
    return 0;
}

int NavMeshBinding::processDoorRequests(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    instance->processDoorRequests();
    return 0;
}

int NavMeshBinding::getPolygonID(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    Ogre::Vector3 p;
    readVector3(L, 2, p);
    std::string result = instance->getPolygonID(p);
    lua_pushstring(L, result.c_str());
    return 1;
}

int NavMeshBinding::validateFaceKey(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    unsigned int key = (unsigned int)luaL_checkinteger(L, 2);
    bool result = instance->validateFaceKey(key);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int NavMeshBinding::isGenerating(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    bool result = instance->isGenerating();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int NavMeshBinding::getSeedData(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    // The engine returns &generator->seedPoints without checking generator.
    if (!instance->generator) return luaL_error(L, "NavMesh.getSeedData: generator is nil");

    NavMeshSeeds& result = instance->getSeedData();
    return pushObject<NavMeshSeeds>(L, &result, NavMeshSeedsBinding::getMetatableName());
}

int NavMeshBinding::getWorldShift(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    Ogre::Vector3 result = instance->getWorldShift();
    pushVector3(L, result);
    return 1;
}

int NavMeshBinding::threadProc(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    unsigned long result = instance->threadProc();
    lua_pushinteger(L, result);
    return 1;
}

int NavMeshBinding::_NV_threadProc(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    unsigned long result = instance->_NV_threadProc();
    lua_pushinteger(L, result);
    return 1;
}

int NavMeshBinding::update(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    bool result = instance->update();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int NavMeshBinding::setupHavok(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    instance->setupHavok();
    return 0;
}

int NavMeshBinding::shutdownHavok(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    instance->shutdownHavok();
    return 0;
}

int NavMeshBinding::loadZone(lua_State* L)
{
    return luaL_error(L, "NavMesh::loadZone is not available (not exported by Kenshi)");
}

int NavMeshBinding::unloadZone(lua_State* L)
{
    return luaL_error(L, "NavMesh::unloadZone is not available (not exported by Kenshi)");
}

int NavMeshBinding::unloadBuilding(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    hand h = *checkObject<hand>(L, 2, HandBinding::getMetatableName());
    instance->unloadBuilding(h);
    return 0;
}

int NavMeshBinding::countInteriors(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    iVector2* zone = checkObject<iVector2>(L, 2, iVector2Binding::getMetatableName());
    int result = instance->countInteriors(*zone);
    lua_pushinteger(L, result);
    return 1;
}

int NavMeshBinding::getUID(lua_State* L)
{
    int idx = (lua_isuserdata(L, 1) && !testObject<hand>(L, 1, HandBinding::getMetatableName()) && !testObject<iVector2>(L, 1, iVector2Binding::getMetatableName())) ? 2 : 1;

    if (testObject<hand>(L, idx, HandBinding::getMetatableName()))
    {
        hand* h = checkObject<hand>(L, idx, HandBinding::getMetatableName());
        unsigned int result = NavMesh::getUID(*h);
        lua_pushinteger(L, result);
        return 1;
    }
    else if (testObject<iVector2>(L, idx, iVector2Binding::getMetatableName()))
    {
        iVector2* zone = checkObject<iVector2>(L, idx, iVector2Binding::getMetatableName());
        unsigned int result = NavMesh::getUID(*zone);
        lua_pushinteger(L, result);
        return 1;
    }

    return luaL_error(L, "Invalid arguments for NavMesh.getUID (expected hand or iVector2)");
}

int NavMeshBinding::hashBuilding(lua_State* L)
{
    int idx = (lua_gettop(L) >= 2 && testObject<NavMesh>(L, 1, NavMeshBinding::getMetatableName())) ? 2 : 1;
    Building* b = checkObject<Building>(L, idx, BuildingBinding::getMetatableName());
    unsigned int result = NavMesh::hashBuilding(b);
    lua_pushinteger(L, result);
    return 1;
}

int NavMeshBinding::hashInterior(lua_State* L)
{
    int idx = (lua_gettop(L) >= 2 && testObject<NavMesh>(L, 1, NavMeshBinding::getMetatableName())) ? 2 : 1;
    Building* b = checkObject<Building>(L, idx, BuildingBinding::getMetatableName());
    unsigned int result = NavMesh::hashInterior(b);
    lua_pushinteger(L, result);
    return 1;
}

int NavMeshBinding::hashZone(lua_State* L)
{
    int idx = (lua_gettop(L) >= 2 && testObject<NavMesh>(L, 1, NavMeshBinding::getMetatableName())) ? 2 : 1;
    ZoneMap* z = checkObject<ZoneMap>(L, idx, ZoneMapBinding::getMetatableName());
    unsigned int result = NavMesh::hashZone(z);
    lua_pushinteger(L, result);
    return 1;
}

int NavMeshBinding::getFilename(lua_State* L)
{
    int idx = (lua_gettop(L) >= 4 && testObject<NavMesh>(L, 1, NavMeshBinding::getMetatableName())) ? 2 : 1;
    ZoneMap* zone = checkObject<ZoneMap>(L, idx, ZoneMapBinding::getMetatableName());
    NavMesh::FileMode source = (NavMesh::FileMode)luaL_checkinteger(L, idx + 1);
    bool write = lua_toboolean(L, idx + 2) != 0;
    std::string result = NavMesh::getFilename(zone, source, write);
    lua_pushstring(L, result.c_str());
    return 1;
}

// Overloads: isLoaded(iVector2 zone) and isLoaded(ZoneMap zone).
int NavMeshBinding::isLoaded(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    iVector2* zoneKey = testObject<iVector2>(L, 2, iVector2Binding::getMetatableName());
    if (zoneKey)
    {
        bool result = instance->isLoaded(*zoneKey);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }

    ZoneMap* zone = testObject<ZoneMap>(L, 2, ZoneMapBinding::getMetatableName());
    if (!zone) return luaL_argerror(L, 2, "KenshiLua.iVector2 or KenshiLua.ZoneMap expected");
    bool result = instance->isLoaded(zone);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

// Overloads: getGateCode(HavokCharacter c) and getGateCode(Vector3 point).
int NavMeshBinding::getGateCode(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    HavokCharacter* c = testObject<HavokCharacter>(L, 2, HavokCharacterBinding::getMetatableName());
    if (c)
    {
        int result = instance->getGateCode(c);
        lua_pushinteger(L, result);
        return 1;
    }

    Ogre::Vector3 point;
    if (!readVector3(L, 2, point)) return luaL_argerror(L, 2, "KenshiLua.HavokCharacter or Vector3 table expected");
    int result = instance->getGateCode(point);
    lua_pushinteger(L, result);
    return 1;
}

// Overloads: getFaceKey(hkVector4f local, float limit) and getFaceKey(Vector3 point).
int NavMeshBinding::getFaceKey(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    hkVector4f* local = testObject<hkVector4f>(L, 2, hkVector4fBinding::getMetatableName());
    if (local)
    {
        float limit = (float)luaL_checknumber(L, 3);
        unsigned int result = instance->getFaceKey(*local, limit);
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }

    Ogre::Vector3 point;
    if (!readVector3(L, 2, point)) return luaL_argerror(L, 2, "KenshiLua.hkVector4f or Vector3 table expected");
    unsigned int result = instance->getFaceKey(point);
    lua_pushinteger(L, (lua_Integer)result);
    return 1;
}

// Overloads: checkLineOfSight(HavokCharacter a, Vector3 target) and
// checkLineOfSight(HavokCharacter a, HavokCharacter b).
int NavMeshBinding::checkLineOfSight(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    HavokCharacter* a = checkObject<HavokCharacter>(L, 2, HavokCharacterBinding::getMetatableName());
    HavokCharacter* b = testObject<HavokCharacter>(L, 3, HavokCharacterBinding::getMetatableName());
    if (b)
    {
        int result = instance->checkLineOfSight(a, b);
        lua_pushinteger(L, result);
        return 1;
    }

    Ogre::Vector3 target;
    if (!readVector3(L, 3, target)) return luaL_argerror(L, 3, "KenshiLua.HavokCharacter or Vector3 table expected");
    int result = instance->checkLineOfSight(a, target);
    lua_pushinteger(L, result);
    return 1;
}

// Overloads: pathExists(unsigned int startKey, unsigned int goalKey) returning boolean and
// pathExists(HavokCharacter c, Vector3 target) returning integer.
int NavMeshBinding::pathExists(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    if (lua_type(L, 2) == LUA_TNUMBER)
    {
        unsigned int startKey = (unsigned int)luaL_checkinteger(L, 2);
        unsigned int goalKey = (unsigned int)luaL_checkinteger(L, 3);
        bool result = instance->pathExists(startKey, goalKey);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }

    HavokCharacter* c = testObject<HavokCharacter>(L, 2, HavokCharacterBinding::getMetatableName());
    if (!c) return luaL_argerror(L, 2, "face key number or KenshiLua.HavokCharacter expected");
    Ogre::Vector3 target;
    if (!readVector3(L, 3, target)) return luaL_argerror(L, 3, "Vector3 table expected");
    int result = instance->pathExists(c, target);
    lua_pushinteger(L, result);
    return 1;
}

int NavMeshBinding::getInterior(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    hand* building = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    bool create = lua_toboolean(L, 3) != 0;
    NavInstance* result = instance->getInterior(*building, create);
    return pushObject<NavInstance>(L, result, NavInstanceBinding::getMetatableName());
}

// Overloads: generate(hand building), generate(Ogre.Aabb box) and generate(ZoneMap zone).
int NavMeshBinding::generate(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    hand* building = testObject<hand>(L, 2, HandBinding::getMetatableName());
    if (building)
    {
        instance->generate(*building);
        return 0;
    }

    Ogre::Aabb* box = testObject<Ogre::Aabb>(L, 2, AabbBinding::getMetatableName());
    if (box)
    {
        instance->generate(*box);
        return 0;
    }

    ZoneMap* zone = testObject<ZoneMap>(L, 2, ZoneMapBinding::getMetatableName());
    if (!zone) return luaL_argerror(L, 2, "KenshiLua.hand, Ogre.Aabb or KenshiLua.ZoneMap expected");
    instance->generate(zone);
    return 0;
}

int NavMeshBinding::changeDoorState(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    Ogre::Aabb* box = checkObject<Ogre::Aabb>(L, 2, AabbBinding::getMetatableName());
    bool open = lua_toboolean(L, 3) != 0;
    NavInstance* s = lua_isnoneornil(L, 4) ? nullptr : checkObject<NavInstance>(L, 4, NavInstanceBinding::getMetatableName());
    instance->changeDoorState(*box, open, s);
    return 0;
}

// Binds the (point, radius, inset, water) overloads via the 6-arg overload, returning (result, out, key).
// The hkaiSpatialQueryHitFilter* overload is unbound because hkaiSpatialQueryHitFilter is forward-declared only.
int NavMeshBinding::getClosestPoint(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    Ogre::Vector3 point;
    checkVector3(L, 2, point);
    float radius = (float)luaL_checknumber(L, 3);
    float inset = (float)luaL_checknumber(L, 4);
    bool water = lua_toboolean(L, 5) != 0;
    Ogre::Vector3 out(0.0f, 0.0f, 0.0f);
    unsigned int key = 0;
    int result = instance->getClosestPoint(point, radius, inset, water, out, key);
    lua_pushinteger(L, result);
    pushVector3(L, out);
    lua_pushinteger(L, (lua_Integer)key);
    return 3;
}

int NavMeshBinding::getClosestBoundary(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    unsigned int face = (unsigned int)luaL_checkinteger(L, 2);
    hkVector4f* point = checkObject<hkVector4f>(L, 3, hkVector4fBinding::getMetatableName());
    float radius = (float)luaL_checknumber(L, 4);
    EdgePathNode* edge = checkObject<EdgePathNode>(L, 5, EdgePathNodeBinding::getMetatableName());
    int result = instance->getClosestBoundary(face, *point, radius, *edge);
    lua_pushinteger(L, result);
    return 1;
}

int NavMeshBinding::projectToNavMesh(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    hkVector4f* point = checkObject<hkVector4f>(L, 2, hkVector4fBinding::getMetatableName());
    unsigned int key = (unsigned int)luaL_checkinteger(L, 3);
    float limit = (float)luaL_checknumber(L, 4);
    int result = instance->projectToNavMesh(*point, key, limit);
    lua_pushinteger(L, result);
    lua_pushinteger(L, (lua_Integer)key);
    return 2;
}

int NavMeshBinding::areEdgesConnected(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    EdgePathNode* a = checkObject<EdgePathNode>(L, 2, EdgePathNodeBinding::getMetatableName());
    EdgePathNode* b = checkObject<EdgePathNode>(L, 3, EdgePathNodeBinding::getMetatableName());
    int side = (int)luaL_checkinteger(L, 4);
    int result = instance->areEdgesConnected(*a, *b, side);
    lua_pushinteger(L, result);
    return 1;
}

int NavMeshBinding::checkCollision(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    unsigned int face = (unsigned int)luaL_checkinteger(L, 2);
    hkVector4f* pos = checkObject<hkVector4f>(L, 3, hkVector4fBinding::getMetatableName());
    hkVector4f* move = checkObject<hkVector4f>(L, 4, hkVector4fBinding::getMetatableName());
    float out = 0.0f;
    unsigned int outKey = 0;
    int result = instance->checkCollision(face, *pos, *move, out, outKey);
    lua_pushinteger(L, result);
    lua_pushnumber(L, out);
    lua_pushinteger(L, (lua_Integer)outKey);
    return 3;
}

int NavMeshBinding::fillEdgeCache(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    unsigned int faceKey = (unsigned int)luaL_checkinteger(L, 2);
    hkVector4f* point = checkObject<hkVector4f>(L, 3, hkVector4fBinding::getMetatableName());
    float radius = (float)luaL_checknumber(L, 4);
    EdgeCache* cache = checkObject<EdgeCache>(L, 5, EdgeCacheBinding::getMetatableName());
    int result = instance->fillEdgeCache(faceKey, *point, radius, *cache);
    lua_pushinteger(L, result);
    return 1;
}

int NavMeshBinding::isCharacterStuck(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    hkVector4f* position = checkObject<hkVector4f>(L, 2, hkVector4fBinding::getMetatableName());
    unsigned int key = (unsigned int)luaL_checkinteger(L, 3);
    float radius = (float)luaL_checknumber(L, 4);
    float threshold = (float)luaL_checknumber(L, 5);
    bool result = instance->isCharacterStuck(*position, key, radius, threshold);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

// Binds deleteMesh(NavInstance*). The NavMeshSector* overload is unbound because NavMeshSector is forward-declared only.
int NavMeshBinding::deleteMesh(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    NavInstance* s = checkObject<NavInstance>(L, 2, NavInstanceBinding::getMetatableName());
    instance->deleteMesh(s);
    return 0;
}

int NavMeshBinding::createZone(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    ZoneMap* zone = checkObject<ZoneMap>(L, 2, ZoneMapBinding::getMetatableName());
    unsigned int hash = (unsigned int)luaL_checkinteger(L, 3);
    lektor<NavMesh::BuildingInfo>* interiors = LektorValueBinding<NavMesh::BuildingInfo>::getInstance(L, 4);
    if (!interiors) return luaL_argerror(L, 4, "lektor<NavMesh::BuildingInfo> expected");
    int result = instance->createZone(zone, hash, *interiors);
    lua_pushinteger(L, result);
    return 1;
}

int NavMeshBinding::shiftWorld(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    hkVector4f* pos = checkObject<hkVector4f>(L, 2, hkVector4fBinding::getMetatableName());
    instance->shiftWorld(*pos);
    return 0;
}

int NavMeshBinding::validateStreamingData(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    NavInstance* navInst = checkObject<NavInstance>(L, 2, NavInstanceBinding::getMetatableName());
    bool result = instance->validateStreamingData(navInst);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int NavMeshBinding::resolvePoint(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    hkVector4f* point = checkObject<hkVector4f>(L, 2, hkVector4fBinding::getMetatableName());
    hand* building = checkObject<hand>(L, 3, HandBinding::getMetatableName());
    float radius = (float)luaL_checknumber(L, 4);
    float search = (float)luaL_checknumber(L, 5);
    hkVector4f* output = checkObject<hkVector4f>(L, 6, hkVector4fBinding::getMetatableName());
    unsigned int result = instance->resolvePoint(*point, *building, radius, search, *output);
    lua_pushinteger(L, (lua_Integer)result);
    return 1;
}

int NavMeshBinding::getClearance(lua_State* L)
{
    NavMesh* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "NavMesh is nil");

    unsigned int faceKey = (unsigned int)luaL_checkinteger(L, 2);
    unsigned int edgeKey = (unsigned int)luaL_checkinteger(L, 3);
    float left = 0.0f;
    float right = 0.0f;
    float mcp = 0.0f;
    int result = instance->getClearance(faceKey, edgeKey, left, right, mcp);
    lua_pushinteger(L, result);
    lua_pushnumber(L, left);
    lua_pushnumber(L, right);
    lua_pushnumber(L, mcp);
    return 4;
}

/*
Skipped methods needing manual binding:
  line 96: int getEdgesAroundPoint(...) - unsupported arg type
  line 105: int isWater(...) - unsupported arg type
  line 107: void postMessage(...) - unsupported arg type
  line 108: void cancelMessage(...) - unsupported arg type
  line 180: int saveZone(...) - unsupported arg type
  line 181: bool createZoneInstance(...) - unsupported arg type
  line 188: NavMeshSector* getSector(...) - overloaded method
  line 189: NavMeshSector* getSector(...) - overloaded method
  line 191: bool removeSector(...) - unsupported arg type
  line 192: int getSectors(...) - unsupported arg type
  line 193: void createInstance(...) - NavMesh loading step; overwrites an existing Havok instance without freeing it or removing it from the world
  line 194: void deleteInstance(...) - NavMesh unloading step; crashes on an instance never created or already deleted, leaves graphInstance dangling and the sector and interior tables unchanged
  line 205: void shiftEdgePath(...) - unsupported arg type
  line 206: bool directPath(...) - unsupported arg type
  line 207: bool findPath(...) - unsupported arg type
  line 209: int createEdgePath(...) - unsupported arg type
  line 212: int findEdges(...) - unsupported arg type
*/

/*
LIGHTUSERDATA DEPENDENCIES:
  - NavMesh_get_world: hkaiWorld* (unbound pointer)
  - NavMesh_get_worldShift: hkVector4f* (unbound pointer)
  - NavMesh_get_edgeFilter: hkaiAstarEdgeFilter* (unbound pointer)
  - NavMesh_get_generator: NavMeshGenerator* (unbound pointer)
  - NavMeshBinding::loadZone: NavMeshSector* (unbound pointer)
*/

/*
Skipped properties needing manual binding:
  line 166: characterMessages (MessageQueue<HavokCharacterMessage*>) - unsupported type
  line 167: completedMessages (MessageQueue<HavokCharacterMessage*>) - unsupported type
  line 168: navMessages (MessageQueue<NavMesh::NavMeshMessage*>) - unsupported type
  line 169: doorRequests (MessageQueue<ZoneMap*>) - unsupported type
  line 170: pathRequests (hkArray<HavokCharacterMessage*, hkContainerHeapAllocator>) - unsupported type
  line 220: sectors (std::map<iVector2, NavMeshSector*, std::less<iVector2>, Ogre::STLAllocator<std::pair<iVector2 const, NavMeshSector*>, Ogre::GeneralAllocPolicy > >) - unsupported type
  line 221: interiors (std::map<hand, NavInstance*, std::less<hand>, Ogre::STLAllocator<std::pair<hand const, NavInstance*>, Ogre::GeneralAllocPolicy > >) - unsupported type
  line 222: addList (lektor<NavInstance*>) - unsupported type
  line 225: deferredList (lektor<ZoneMap*>) - unsupported type
  line 226: removed (hkArray<int, hkContainerHeapAllocator>) - unsupported type
*/

int NavMeshBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int NavMeshBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.NavMesh object");
    return 1;
}

void NavMeshBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       NavMeshBinding::gc },
        { "__tostring", NavMeshBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "initialise", NavMeshBinding::initialise },
        { "shutdown", NavMeshBinding::shutdown },
        { "create", NavMeshBinding::create },
        { "unload", NavMeshBinding::unload },
        { "destroy", NavMeshBinding::destroy },
        { "getZoneEdge", NavMeshBinding::getZoneEdge },
        { "getClosestExteriorPoint", NavMeshBinding::getClosestExteriorPoint },
        { "setDoorState", NavMeshBinding::setDoorState },
        { "isInterior", NavMeshBinding::isInterior },
        { "getHandle", NavMeshBinding::getHandle },
        { "getPositionValid", NavMeshBinding::getPositionValid },
        { "processCompletedCharacterMessages", NavMeshBinding::processCompletedCharacterMessages },
        { "processDoorRequests", NavMeshBinding::processDoorRequests },
        { "getPolygonID", NavMeshBinding::getPolygonID },
        { "validateFaceKey", NavMeshBinding::validateFaceKey },
        { "isGenerating", NavMeshBinding::isGenerating },
        { "getSeedData", NavMeshBinding::getSeedData },
        { "getWorldShift", NavMeshBinding::getWorldShift },
        { "threadProc", NavMeshBinding::threadProc },
        { "_NV_threadProc", NavMeshBinding::_NV_threadProc },
        { "update", NavMeshBinding::update },
        { "setupHavok", NavMeshBinding::setupHavok },
        { "shutdownHavok", NavMeshBinding::shutdownHavok },
        { "loadZone", NavMeshBinding::loadZone },
        { "unloadZone", NavMeshBinding::unloadZone },
        { "unloadBuilding", NavMeshBinding::unloadBuilding },
        { "countInteriors", NavMeshBinding::countInteriors },
        { "getUID", NavMeshBinding::getUID },
        { "hashBuilding", NavMeshBinding::hashBuilding },
        { "hashInterior", NavMeshBinding::hashInterior },
        { "hashZone", NavMeshBinding::hashZone },
        { "getFilename", NavMeshBinding::getFilename },
        { "isLoaded", NavMeshBinding::isLoaded },
        { "getGateCode", NavMeshBinding::getGateCode },
        { "getFaceKey", NavMeshBinding::getFaceKey },
        { "checkLineOfSight", NavMeshBinding::checkLineOfSight },
        { "pathExists", NavMeshBinding::pathExists },
        { "getInterior", NavMeshBinding::getInterior },
        { "generate", NavMeshBinding::generate },
        { "changeDoorState", NavMeshBinding::changeDoorState },
        { "getClosestPoint", NavMeshBinding::getClosestPoint },
        { "getClosestBoundary", NavMeshBinding::getClosestBoundary },
        { "projectToNavMesh", NavMeshBinding::projectToNavMesh },
        { "areEdgesConnected", NavMeshBinding::areEdgesConnected },
        { "checkCollision", NavMeshBinding::checkCollision },
        { "fillEdgeCache", NavMeshBinding::fillEdgeCache },
        { "isCharacterStuck", NavMeshBinding::isCharacterStuck },
        { "deleteMesh", NavMeshBinding::deleteMesh },
        { "createZone", NavMeshBinding::createZone },
        { "shiftWorld", NavMeshBinding::shiftWorld },
        { "validateStreamingData", NavMeshBinding::validateStreamingData },
        { "resolvePoint", NavMeshBinding::resolvePoint },
        { "getClearance", NavMeshBinding::getClearance },
        { 0, 0 }
    };

    registerClass(
        L, 
        NavMeshBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, NavMeshBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "world", NavMesh_get_world);
    registerGetter(L, "shiftMutex", NavMesh_get_shiftMutex);
    registerGetter(L, "worldShiftEnabled", NavMesh_get_worldShiftEnabled);
    registerGetter(L, "running", NavMesh_get_running);
    registerGetter(L, "worldX", NavMesh_get_worldX);
    registerGetter(L, "worldY", NavMesh_get_worldY);
    registerGetter(L, "cellSize", NavMesh_get_cellSize);
    registerGetter(L, "worldShift", NavMesh_get_worldShift);
    registerGetter(L, "mutex", NavMesh_get_mutex);
    registerGetter(L, "changeMutex", NavMesh_get_changeMutex);
    registerGetter(L, "edgeFilter", NavMesh_get_edgeFilter);
    registerGetter(L, "generator", NavMesh_get_generator);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "shiftMutex", NavMesh_set_shiftMutex);
    registerSetter(L, "worldShiftEnabled", NavMesh_set_worldShiftEnabled);
    registerSetter(L, "running", NavMesh_set_running);
    registerSetter(L, "worldX", NavMesh_set_worldX);
    registerSetter(L, "worldY", NavMesh_set_worldY);
    registerSetter(L, "cellSize", NavMesh_set_cellSize);
    registerSetter(L, "mutex", NavMesh_set_mutex);
    registerSetter(L, "changeMutex", NavMesh_set_changeMutex);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    // Wire up inheritance to ThreadClass
    // setMetatableParent(L, NavMeshBinding::getMetatableName(), ThreadClassBinding::getMetatableName());

    lua_pop(L, 1); // Pop the metatable off the stack

    // Register global class table for static methods
    pushGlobalTable(L, "NavMesh");
    registerStaticMethod(L, "getUID", NavMeshBinding::getUID);
    registerStaticMethod(L, "hashBuilding", NavMeshBinding::hashBuilding);
    registerStaticMethod(L, "hashInterior", NavMeshBinding::hashInterior);
    registerStaticMethod(L, "hashZone", NavMeshBinding::hashZone);
    registerStaticMethod(L, "getFilename", NavMeshBinding::getFilename);
    lua_setglobal(L, "NavMesh");
}

} // namespace KenshiLua