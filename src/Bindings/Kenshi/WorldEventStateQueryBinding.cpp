#include "pch.h"
#include "WorldEventStateQueryBinding.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Kenshi/GameDataBinding.h"
#include "Bindings/Kenshi/FactionBinding.h"
#include "Bindings/Kenshi/Util/OgreUnorderedBinding.h"
#include "Lua/Containers/OgreUnorderedTypes.h"
#include "Logger.h"

namespace KenshiLua
{

typedef Containers::OgreUnorderedMap_GameDataPtr_WorldEventStateQueryPtrBinding StatesDataMapBinding;

static WorldEventStateQuery* getInstance(lua_State* L, int idx)
{
    return checkObject<WorldEventStateQuery>(L, idx, WorldEventStateQueryBinding::getMetatableName());
}

// KenshiLib does not export WorldEventStateQuery::statesData. getFromData loads
// its address with `lea rcx, [rip+disp32]` at entry+0xFB (cache lookup) and
// entry+0x4BD (cache insert) in both supported executables, where it decodes
// to GOG RVA 0x2094420 and Steam RVA 0x2096410. The address is used only when
// both instructions decode to the same target; otherwise statesData is nil.
static StatesDataMapBinding::ContainerType* findStatesData()
{
    static const size_t leaOffsets[] = { 0xFB, 0x4BD };
    const unsigned char* entry = reinterpret_cast<const unsigned char*>(
        KenshiLib::GetRealAddress(&WorldEventStateQuery::getFromData));
    if (!entry)
        return NULL;

    uintptr_t target = 0;
    for (size_t i = 0; i < sizeof(leaOffsets) / sizeof(leaOffsets[0]); ++i)
    {
        const unsigned char* lea = entry + leaOffsets[i];
        if (lea[0] != 0x48 || lea[1] != 0x8D || lea[2] != 0x0D)
            return NULL;
        int displacement;
        memcpy(&displacement, lea + 3, sizeof(displacement));
        uintptr_t decoded = reinterpret_cast<uintptr_t>(lea) + 7 + (intptr_t)displacement;
        if (target != 0 && decoded != target)
            return NULL;
        target = decoded;
    }
    return reinterpret_cast<StatesDataMapBinding::ContainerType*>(target);
}

// --- Getters for WorldEventStateQuery ---
static int WorldEventStateQuery_get_playerInvolvement(lua_State* L)
{
    WorldEventStateQuery* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "WorldEventStateQuery is nil");
    lua_pushboolean(L, instance->playerInvolvement ? 1 : 0);
    return 1;
}

// --- Setters for WorldEventStateQuery ---
static int WorldEventStateQuery_set_playerInvolvement(lua_State* L)
{
    WorldEventStateQuery* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "WorldEventStateQuery is nil");
    instance->playerInvolvement = lua_toboolean(L, 2) != 0;
    return 0;
}

int WorldEventStateQueryBinding::isTrue(lua_State* L)
{
    WorldEventStateQuery* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "WorldEventStateQuery is nil");

    bool result = instance->isTrue();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int WorldEventStateQueryBinding::checkAllStatesInObject(lua_State* L)
{
    int idx = (testObject<WorldEventStateQuery>(L, 1, WorldEventStateQueryBinding::getMetatableName()) != nullptr) ? 2 : 1;
    GameData* what = checkObject<GameData>(L, idx, GameDataBinding::getMetatableName());
    if (!what) return luaL_error(L, "Argument %d to checkAllStatesInObject must be a GameData", idx);
    std::string listname = luaL_checkstring(L, idx + 1);

    bool result = WorldEventStateQuery::checkAllStatesInObject(what, listname);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int WorldEventStateQueryBinding::getFromData(lua_State* L)
{
    int idx = (testObject<WorldEventStateQuery>(L, 1, WorldEventStateQueryBinding::getMetatableName()) != nullptr) ? 2 : 1;
    GameData* d = checkObject<GameData>(L, idx, GameDataBinding::getMetatableName());
    if (!d) return luaL_error(L, "Argument %d to getFromData must be a GameData", idx);

    WorldEventStateQuery* result = WorldEventStateQuery::getFromData(d);
    return pushObject<WorldEventStateQuery>(L, result, WorldEventStateQueryBinding::getMetatableName());
}

int WorldEventStateQueryBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int WorldEventStateQueryBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.WorldEventStateQuery object");
    return 1;
}



static int WorldEventStateQuery_get_isAllyOf(lua_State* L)
{
    WorldEventStateQuery* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "WorldEventStateQuery is nil");
    return pushObject<ogre_unordered_map<Faction*, bool>::type>(
        L, &instance->isAllyOf, OgreUnorderedMapBinding<Faction*, bool>::getMetatableName());
}


static int WorldEventStateQuery_get_isEnemyOf(lua_State* L)
{
    WorldEventStateQuery* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "WorldEventStateQuery is nil");
    return pushObject<ogre_unordered_map<Faction*, bool>::type>(
        L, &instance->isEnemyOf, OgreUnorderedMapBinding<Faction*, bool>::getMetatableName());
}


static int WorldEventStateQuery_get_towns(lua_State* L)
{
    WorldEventStateQuery* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "WorldEventStateQuery is nil");
    return pushObject<ogre_unordered_map<GameData*, WorldStateEnum>::type>(
        L, &instance->towns, OgreUnorderedMapBinding<GameData*, WorldStateEnum>::getMetatableName());
}


static int WorldEventStateQuery_get_uniqueNPCsAre(lua_State* L)
{
    WorldEventStateQuery* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "WorldEventStateQuery is nil");
    return pushObject<ogre_unordered_map<GameData*, WorldStateEnum>::type>(
        L, &instance->uniqueNPCsAre, OgreUnorderedMapBinding<GameData*, WorldStateEnum>::getMetatableName());
}


static int WorldEventStateQuery_get_uniqueNPCsAreNot(lua_State* L)
{
    WorldEventStateQuery* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "WorldEventStateQuery is nil");
    return pushObject<ogre_unordered_map<GameData*, WorldStateEnum>::type>(
        L, &instance->uniqueNPCsAreNot, OgreUnorderedMapBinding<GameData*, WorldStateEnum>::getMetatableName());
}


// Static member; also stored on the class table as WorldEventStateQuery.statesData.
// No setter: replacing the whole map would detach the queries already held by
// dialogue lines and the world state bridge from the cache getFromData reads,
// and a plain class-table field cannot intercept assignment anyway.
static int WorldEventStateQuery_get_statesData(lua_State* L)
{
    WorldEventStateQuery* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "WorldEventStateQuery is nil");
    return pushObject<ogre_unordered_map<GameData*, WorldEventStateQuery*>::type>(
        L, findStatesData(), StatesDataMapBinding::getMetatableName());
}


static int WorldEventStateQuery_set_isAllyOf(lua_State* L)
{
    WorldEventStateQuery* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "WorldEventStateQuery is nil");
    ogre_unordered_map<Faction*, bool>::type* val = OgreUnorderedMapBinding<Faction*, bool>::getInstance(L, 2);
    if (!val) return luaL_error(L, "Expected ogre_unordered_map<Faction*, bool>");
    instance->isAllyOf = *val;
    return 0;
}


static int WorldEventStateQuery_set_isEnemyOf(lua_State* L)
{
    WorldEventStateQuery* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "WorldEventStateQuery is nil");
    ogre_unordered_map<Faction*, bool>::type* val = OgreUnorderedMapBinding<Faction*, bool>::getInstance(L, 2);
    if (!val) return luaL_error(L, "Expected ogre_unordered_map<Faction*, bool>");
    instance->isEnemyOf = *val;
    return 0;
}


static int WorldEventStateQuery_set_towns(lua_State* L)
{
    WorldEventStateQuery* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "WorldEventStateQuery is nil");
    ogre_unordered_map<GameData*, WorldStateEnum>::type* val = OgreUnorderedMapBinding<GameData*, WorldStateEnum>::getInstance(L, 2);
    if (!val) return luaL_error(L, "Expected ogre_unordered_map<GameData*, WorldStateEnum>");
    instance->towns = *val;
    return 0;
}


static int WorldEventStateQuery_set_uniqueNPCsAre(lua_State* L)
{
    WorldEventStateQuery* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "WorldEventStateQuery is nil");
    ogre_unordered_map<GameData*, WorldStateEnum>::type* val = OgreUnorderedMapBinding<GameData*, WorldStateEnum>::getInstance(L, 2);
    if (!val) return luaL_error(L, "Expected ogre_unordered_map<GameData*, WorldStateEnum>");
    instance->uniqueNPCsAre = *val;
    return 0;
}


static int WorldEventStateQuery_set_uniqueNPCsAreNot(lua_State* L)
{
    WorldEventStateQuery* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "WorldEventStateQuery is nil");
    ogre_unordered_map<GameData*, WorldStateEnum>::type* val = OgreUnorderedMapBinding<GameData*, WorldStateEnum>::getInstance(L, 2);
    if (!val) return luaL_error(L, "Expected ogre_unordered_map<GameData*, WorldStateEnum>");
    instance->uniqueNPCsAreNot = *val;
    return 0;
}


void WorldEventStateQueryBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       WorldEventStateQueryBinding::gc },
        { "__tostring", WorldEventStateQueryBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "isTrue", WorldEventStateQueryBinding::isTrue },
        { "checkAllStatesInObject", WorldEventStateQueryBinding::checkAllStatesInObject },
        { "getFromData", WorldEventStateQueryBinding::getFromData },
        { 0, 0 }
    };

    registerClass(
        L, 
        WorldEventStateQueryBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, WorldEventStateQueryBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "playerInvolvement", WorldEventStateQuery_get_playerInvolvement);
    registerGetter(L, "isAllyOf", WorldEventStateQuery_get_isAllyOf);
    registerGetter(L, "isEnemyOf", WorldEventStateQuery_get_isEnemyOf);
    registerGetter(L, "towns", WorldEventStateQuery_get_towns);
    registerGetter(L, "uniqueNPCsAre", WorldEventStateQuery_get_uniqueNPCsAre);
    registerGetter(L, "uniqueNPCsAreNot", WorldEventStateQuery_get_uniqueNPCsAreNot);
    registerGetter(L, "statesData", WorldEventStateQuery_get_statesData);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "playerInvolvement", WorldEventStateQuery_set_playerInvolvement);
    registerSetter(L, "isAllyOf", WorldEventStateQuery_set_isAllyOf);
    registerSetter(L, "isEnemyOf", WorldEventStateQuery_set_isEnemyOf);
    registerSetter(L, "towns", WorldEventStateQuery_set_towns);
    registerSetter(L, "uniqueNPCsAre", WorldEventStateQuery_set_uniqueNPCsAre);
    registerSetter(L, "uniqueNPCsAreNot", WorldEventStateQuery_set_uniqueNPCsAreNot);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    lua_pop(L, 1); // Pop the metatable off the stack

    // Register global class table for static methods
    pushGlobalTable(L, "WorldEventStateQuery");
    registerStaticMethod(L, "checkAllStatesInObject", WorldEventStateQueryBinding::checkAllStatesInObject);
    registerStaticMethod(L, "getFromData", WorldEventStateQueryBinding::getFromData);
    // Static data member: the engine's map lives for the whole process, so the
    // borrowed wrapper is stored on the class table once.
    pushObject<ogre_unordered_map<GameData*, WorldEventStateQuery*>::type>(
        L, findStatesData(), StatesDataMapBinding::getMetatableName());
    lua_setfield(L, -2, "statesData");
    lua_setglobal(L, "WorldEventStateQuery");

    if (!findStatesData())
        logToFileError("WorldEventStateQuery.statesData is unavailable: getFromData does not match the supported executables");
}

} // namespace KenshiLua