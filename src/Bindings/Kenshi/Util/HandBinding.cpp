#include "pch.h"

#include "Bindings/Kenshi/Util/HandBinding.h"

#include "Bindings/Kenshi/ActivePlatoonBinding.h"
#include "Bindings/Kenshi/Building/BuildingBinding.h"
#include "Bindings/Kenshi/CharacterBinding.h"
#include "Bindings/Kenshi/GameDataBinding.h"
#include "Bindings/Kenshi/ItemBinding.h"
#include "Bindings/Kenshi/PlatoonBinding.h"
#include "Bindings/Kenshi/RootObjectBaseBinding.h"
#include "Bindings/Kenshi/RootObjectBinding.h"
#include "Bindings/Kenshi/TownBaseBinding.h"

#include "Lua/BindingHelpers.h"

// Must match the game's own hash for hand (GOG RVA 0xD2F60), or a boost unordered container keyed by
// hand that the game filled cannot be searched from KenshiLua, and entries KenshiLua adds land in
// buckets the game never searches.
std::size_t hash_value(const hand& h)
{
    std::size_t seed = 0;
    if (h.type == NULL_ITEM)
    {
        boost::hash_combine(seed, (int)h.type);
        return seed;
    }
    boost::hash_combine(seed, h.container);
    boost::hash_combine(seed, h.index);
    boost::hash_combine(seed, h.serial);
    boost::hash_combine(seed, h.containerSerial);
    boost::hash_combine(seed, (int)h.type);
    return seed;
}

namespace KenshiLua
{

hand* HandBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<hand>(L, idx, HandBinding::getMetatableName());
}

static hand* getInstance(lua_State* L, int idx)
{
    return HandBinding::getInstance(L, idx);
}

// --- Getters for hand ---
static int hand_get_type(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");
    lua_pushinteger(L, (lua_Integer)instance->type);
    return 1;
}

static int hand_get_container(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");
    lua_pushinteger(L, instance->container);
    return 1;
}

static int hand_get_containerSerial(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");
    lua_pushinteger(L, instance->containerSerial);
    return 1;
}

static int hand_get_index(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");
    lua_pushinteger(L, instance->index);
    return 1;
}

static int hand_get_serial(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");
    lua_pushinteger(L, instance->serial);
    return 1;
}

// --- Setters for hand ---
static int hand_set_type(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");
    instance->type = (itemType)luaL_checkinteger(L, 2);
    return 0;
}

static int hand_set_container(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");
    instance->container = (unsigned int)luaL_checkinteger(L, 2);
    return 0;
}

static int hand_set_containerSerial(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");
    instance->containerSerial = (unsigned int)luaL_checkinteger(L, 2);
    return 0;
}

static int hand_set_index(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");
    instance->index = (unsigned int)luaL_checkinteger(L, 2);
    return 0;
}

static int hand_set_serial(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");
    instance->serial = (unsigned int)luaL_checkinteger(L, 2);
    return 0;
}

int HandBinding::toString(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    std::string result = instance->toString();
    lua_pushstring(L, result.c_str());
    return 1;
}

int HandBinding::fromString(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    const std::string str = luaL_checkstring(L, 2);
    instance->fromString(str);
    return 0;
}

int HandBinding::getCharacter(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    Character* result = instance->getCharacter();
    return pushObject<Character>(L, result, CharacterBinding::getMetatableName());
}

int HandBinding::getPlatoon(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    Platoon* result = instance->getPlatoon();
    return pushObject<Platoon>(L, result, PlatoonBinding::getMetatableName());
}

int HandBinding::getActivePlatoon(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    ActivePlatoon* result = instance->getActivePlatoon();
    return pushObject<ActivePlatoon>(L, result, ActivePlatoonBinding::getMetatableName());
}

int HandBinding::getBuilding(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    Building* result = instance->getBuilding();
    return pushObject<Building>(L, result, BuildingBinding::getMetatableName());
}

int HandBinding::getItem(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    Item* result = instance->getItem();
    return pushObject<Item>(L, result, ItemBinding::getMetatableName());
}

int HandBinding::getRootObject(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    RootObject* result = instance->getRootObject();
    return pushObject<RootObject>(L, result, RootObjectBinding::getMetatableName());
}

int HandBinding::getRootObjectBase(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    RootObjectBase* result = instance->getRootObjectBase();
    return pushObject<RootObjectBase>(L, result, RootObjectBaseBinding::getMetatableName());
}

int HandBinding::getTown(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    TownBase* result = instance->getTown();
    return pushObject<TownBase>(L, result, TownBaseBinding::getMetatableName());
}

int HandBinding::debugWhatHappenedToMe(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    std::string result = instance->debugWhatHappenedToMe();
    lua_pushstring(L, result.c_str());
    return 1;
}

int HandBinding::setNull(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    instance->setNull();
    return 0;
}

int HandBinding::isNull(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    bool result = instance->isNull();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int HandBinding::operator_bool(lua_State* L)
{
    if (lua_gettop(L) != 1)
        return luaL_error(L, "hand:operator_bool() expects only self (no arguments)");
    hand* instance = getInstance(L, 1);
    bool result = instance->operator bool();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int HandBinding::isValid(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    bool result = instance->isValid();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int HandBinding::canCastToRootObject(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    bool result = instance->canCastToRootObject();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int HandBinding::squadMatch(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    hand* other = getInstance(L, 2);
    if (!other) return luaL_error(L, "Argument 2 to squadMatch must be a hand");

    bool result = instance->squadMatch(*other);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int HandBinding::operator_eq(lua_State* L)
{
    hand* a = getInstance(L, 1);
    if (!a) return luaL_error(L, "hand is nil");

    hand* b = testObject<hand>(L, 2, HandBinding::getMetatableName());
    if (b)
    {
        lua_pushboolean(L, (*a == *b) ? 1 : 0);
        return 1;
    }

    RootObjectBase* obj = testObject<RootObjectBase>(L, 2, RootObjectBaseBinding::getMetatableName());
    if (obj)
    {
        lua_pushboolean(L, (*a == obj) ? 1 : 0);
        return 1;
    }

    if (lua_isboolean(L, 2))
    {
        bool bVal = lua_toboolean(L, 2) != 0;
        lua_pushboolean(L, (*a == bVal) ? 1 : 0);
        return 1;
    }

    lua_pushboolean(L, 0);
    return 1;
}

int HandBinding::eq(lua_State* L)
{
    return operator_eq(L);
}

int HandBinding::operator_ne(lua_State* L)
{
    hand* a = getInstance(L, 1);
    if (!a) return luaL_error(L, "hand is nil");

    hand* b = testObject<hand>(L, 2, HandBinding::getMetatableName());
    if (b)
    {
        lua_pushboolean(L, (*a != *b) ? 1 : 0);
        return 1;
    }

    RootObjectBase* obj = testObject<RootObjectBase>(L, 2, RootObjectBaseBinding::getMetatableName());
    if (obj)
    {
        lua_pushboolean(L, (*a != obj) ? 1 : 0);
        return 1;
    }

    if (lua_isboolean(L, 2))
    {
        bool bVal = lua_toboolean(L, 2) != 0;
        lua_pushboolean(L, !(*a == bVal) ? 1 : 0);
        return 1;
    }

    lua_pushboolean(L, 1);
    return 1;
}

int HandBinding::operator_lt(lua_State* L)
{
    hand* a = getInstance(L, 1);
    hand* b = getInstance(L, 2);
    if (!a || !b) return luaL_error(L, "Both operands must be hand");
    lua_pushboolean(L, (*a < *b) ? 1 : 0);
    return 1;
}

int HandBinding::operator_assign(lua_State* L)
{
    hand* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "hand is nil");

    hand* otherHand = testObject<hand>(L, 2, HandBinding::getMetatableName());
    if (otherHand)
    {
        *instance = *otherHand;
        lua_settop(L, 1);
        return 1;
    }

    RootObjectBase* obj = testObject<RootObjectBase>(L, 2, RootObjectBaseBinding::getMetatableName());
    if (obj)
    {
        *instance = obj;
        lua_settop(L, 1);
        return 1;
    }

    if (lua_isnumber(L, 2))
    {
        int val = (int)lua_tointeger(L, 2);
        *instance = val;
        lua_settop(L, 1);
        return 1;
    }

    return luaL_error(L, "Argument 1 to operator_assign must be hand, RootObjectBase, or integer");
}

int HandBinding::push(lua_State* L, const hand& h)
{
    return pushValue<hand>(L, h, HandBinding::getMetatableName());
}

int HandBinding::gc(lua_State* L)
{
    // Base metatable wraps borrowed engine pointers; owned copies from
    // HandBinding::push or pushValue use the owned metatable and its cleanup.
    return 0;
}

int HandBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.hand object");
    return 1;
}

void HandBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       HandBinding::gc },
        { "__tostring", HandBinding::tostring },
        { "__eq",       HandBinding::operator_eq },
        { "__lt",       HandBinding::operator_lt },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "operator_bool", HandBinding::operator_bool },
        { "operator_eq", HandBinding::operator_eq },
        { "operator_ne", HandBinding::operator_ne },
        { "operator_lt", HandBinding::operator_lt },
        { "operator_assign", HandBinding::operator_assign },
        { "toString", HandBinding::toString },
        { "fromString", HandBinding::fromString },
        { "getCharacter", HandBinding::getCharacter },
        { "getPlatoon", HandBinding::getPlatoon },
        { "getActivePlatoon", HandBinding::getActivePlatoon },
        { "getBuilding", HandBinding::getBuilding },
        { "getItem", HandBinding::getItem },
        { "getRootObject", HandBinding::getRootObject },
        { "getRootObjectBase", HandBinding::getRootObjectBase },
        { "getTown", HandBinding::getTown },
        { "debugWhatHappenedToMe", HandBinding::debugWhatHappenedToMe },
        { "setNull", HandBinding::setNull },
        { "isNull", HandBinding::isNull },
        { "isValid", HandBinding::isValid },
        { "canCastToRootObject", HandBinding::canCastToRootObject },
        { "squadMatch", HandBinding::squadMatch },
        { 0, 0 }
    };

    registerClass(
        L, 
        HandBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, HandBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "type", hand_get_type);
    registerGetter(L, "container", hand_get_container);
    registerGetter(L, "containerSerial", hand_get_containerSerial);
    registerGetter(L, "index", hand_get_index);
    registerGetter(L, "serial", hand_get_serial);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "type", hand_set_type);
    registerSetter(L, "container", hand_set_container);
    registerSetter(L, "containerSerial", hand_set_containerSerial);
    registerSetter(L, "index", hand_set_index);
    registerSetter(L, "serial", hand_set_serial);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    lua_pop(L, 1); // Pop the metatable off the stack
}

} // namespace KenshiLua
