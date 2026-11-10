#include "pch.h"
#include "kenshi\Building\Building.h"
#include "FootprintBinding.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Kenshi/Building/BuildingBinding.h"
#include "Bindings/Kenshi/GameDataBinding.h"
#include "Bindings/Kenshi/Building/PreviewBuildingBinding.h"
#include "Bindings/Kenshi/TownBinding.h"
#include "Bindings/Ogre/AabbBinding.h"
#include "Bindings/Ogre/EntityBinding.h"
#include "Compatibility/OgreLightuserdataCompat.h"

namespace KenshiLua
{
typedef PreviewBuilding::Footprint Footprint;

static Footprint* getInstance(lua_State* L, int idx)
{
    return checkObject<Footprint>(L, idx, FootprintBinding::getMetatableName());
}

// --- Getters for Footprint ---
static int Footprint_get_wantsAboveGround(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    lua_pushboolean(L, instance->wantsAboveGround ? 1 : 0);
    return 1;
}

static int Footprint_get_lower(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    lua_pushnumber(L, instance->lower);
    return 1;
}

static int Footprint_get_space(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    lua_pushnumber(L, instance->space);
    return 1;
}

static int Footprint_get_scale(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    lua_pushnumber(L, instance->scale);
    return 1;
}

static int Footprint_get_ent(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    if (!instance->ent) { lua_pushnil(L); return 1; }
    pushObject<Ogre::Entity>(L, instance->ent, EntityBinding::getMetatableName());
    return 1;
}

static int Footprint_get_pos(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    pushVector3(L, instance->pos);
    return 1;
}

static int Footprint_get_rot(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    pushQuaternion(L, instance->rot);
    return 1;
}

static int Footprint_get_groundType(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    lua_pushinteger(L, (lua_Integer)instance->groundType);
    return 1;
}

static int Footprint_get_valid(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    lua_pushboolean(L, instance->valid ? 1 : 0);
    return 1;
}

static int Footprint_get_parent(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    return pushObject<PreviewBuilding>(L, instance->parent, PreviewBuildingBinding::getMetatableName());
}

// --- Setters for Footprint ---
static int Footprint_set_wantsAboveGround(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    instance->wantsAboveGround = lua_toboolean(L, 2) != 0;
    return 0;
}

static int Footprint_set_lower(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    instance->lower = (float)luaL_checknumber(L, 2);
    return 0;
}

static int Footprint_set_space(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    instance->space = (float)luaL_checknumber(L, 2);
    return 0;
}

static int Footprint_set_scale(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    instance->scale = (float)luaL_checknumber(L, 2);
    return 0;
}

static int Footprint_set_ent(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    instance->ent = readOgreObjectCompat<Ogre::Entity>(L, 2, EntityBinding::getMetatableName(), "Footprint.ent");
    return 0;
}

static int Footprint_set_pos(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    if (!readVector3(L, 2, instance->pos)) return luaL_argerror(L, 2, "Vector3 table expected");
    return 0;
}

static int Footprint_set_rot(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    if (!readQuaternion(L, 2, instance->rot)) return luaL_argerror(L, 2, "Quaternion table expected");
    return 0;
}

static int Footprint_set_groundType(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    instance->groundType = (BuildingPlacementGroundType::Enum)luaL_checkinteger(L, 2);
    return 0;
}

static int Footprint_set_valid(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    instance->valid = lua_toboolean(L, 2) != 0;
    return 0;
}

static int Footprint_set_parent(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");
    instance->parent = lua_isnoneornil(L, 2) ? nullptr : checkObject<PreviewBuilding>(L, 2, PreviewBuildingBinding::getMetatableName());
    return 0;
}

int FootprintBinding::getSpace(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    float result = instance->getSpace();
    lua_pushnumber(L, result);
    return 1;
}

int FootprintBinding::getMarker(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    float result = instance->getMarker();
    lua_pushnumber(L, result);
    return 1;
}

int FootprintBinding::setValid(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    bool value = lua_toboolean(L, 2) != 0;
    instance->setValid(value);
    return 0;
}

int FootprintBinding::getValid(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    bool result = instance->getValid();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int FootprintBinding::validate(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    bool result = instance->validate();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int FootprintBinding::fakeOppositeValidate(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    float gap = (float)luaL_checknumber(L, 2);
    bool result = instance->fakeOppositeValidate(gap);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int FootprintBinding::collisionTestBuildings(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    bool isFurniture = lua_toboolean(L, 2) != 0;
    Building* indoors = checkObject<Building>(L, 3, BuildingBinding::getMetatableName());
    int currentFloor = (int)luaL_checkinteger(L, 4);
    bool result = instance->collisionTestBuildings(isFurniture, indoors, currentFloor);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int FootprintBinding::collisionTestCharacters(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    bool result = instance->collisionTestCharacters();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int FootprintBinding::validFloorTest(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    bool result = instance->validFloorTest();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int FootprintBinding::isIndoorsOK(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    bool isFurniture = lua_toboolean(L, 2) != 0;
    Building* out = checkObject<Building>(L, 3, BuildingBinding::getMetatableName());
	Building** outPtr = &out;
    Town* t = checkObject<Town>(L, 4, TownBinding::getMetatableName());
    bool result = instance->isIndoorsOK(isFurniture, outPtr, t);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int FootprintBinding::isGroundValid(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    bool result = instance->isGroundValid();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int FootprintBinding::getWorldCorner(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    int corner = (int)luaL_checkinteger(L, 2);
    Ogre::Vector3 result = instance->getWorldCorner(corner);
    pushVector3(L, result);
    return 1;
}

int FootprintBinding::updateBox(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    instance->updateBox();
    return 0;
}

int FootprintBinding::_NV_updateBox(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    instance->_NV_updateBox();
    return 0;
}

int FootprintBinding::getGroundHeight(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    Ogre::Vector3 pos;
    readVector3(L, 2, pos);
    float result = instance->getGroundHeight(pos);
    lua_pushnumber(L, result);
    return 1;
}

int FootprintBinding::getWorldAABB(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    const Ogre::Aabb result = instance->getWorldAABB();
    return pushValue<Ogre::Aabb>(L, result, AabbBinding::getMetatableName());
}

int FootprintBinding::_NV_getWorldAABB(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    const Ogre::Aabb result = instance->_NV_getWorldAABB();
    return pushValue<Ogre::Aabb>(L, result, AabbBinding::getMetatableName());
}

int FootprintBinding::getLocalAABB(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    const Ogre::Aabb result = instance->getLocalAABB();
    return pushValue<Ogre::Aabb>(L, result, AabbBinding::getMetatableName());
}

int FootprintBinding::_NV_getLocalAABB(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    const Ogre::Aabb result = instance->_NV_getLocalAABB();
    return pushValue<Ogre::Aabb>(L, result, AabbBinding::getMetatableName());
}

/*
Skipped methods needing manual binding:
  line 534: bool collisionTestOK(...) - unsupported arg type (const std::map<hand, Ogre::vector<UsageNode*>::type>* nearNodes)
  line 535: bool _NV_collisionTestOK(...) - unsupported arg type
  line 540: bool blocksAnyBuildingTest(...) - unsupported arg type (const std::map<hand, Ogre::vector<UsageNode*>::type>& nearNodes)
*/

int FootprintBinding::operator_assign(lua_State* L)
{
    Footprint* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "Footprint is nil");

    Footprint* other = checkObject<Footprint>(L, 2, FootprintBinding::getMetatableName());
    if (!other) return luaL_error(L, "Argument 1 to operator_assign must be Footprint");

    *instance = *other;
    lua_settop(L, 1);
    return 1;
}

/*
Skipped properties needing manual binding:
  line 551: box (NxBox) - unsupported type
  line 557: corners (Ogre::vector<Ogre::Vector3>::type) - unsupported type
*/

int FootprintBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int FootprintBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.Footprint object");
    return 1;
}

void FootprintBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       FootprintBinding::gc },
        { "__tostring", FootprintBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getWorldAABB", FootprintBinding::getWorldAABB },
        { "_NV_getWorldAABB", FootprintBinding::_NV_getWorldAABB },
        { "getLocalAABB", FootprintBinding::getLocalAABB },
        { "_NV_getLocalAABB", FootprintBinding::_NV_getLocalAABB },
        { "getSpace", FootprintBinding::getSpace },
        { "getMarker", FootprintBinding::getMarker },
        { "setValid", FootprintBinding::setValid },
        { "getValid", FootprintBinding::getValid },
        { "validate", FootprintBinding::validate },
        { "fakeOppositeValidate", FootprintBinding::fakeOppositeValidate },
        { "collisionTestBuildings", FootprintBinding::collisionTestBuildings },
        { "collisionTestCharacters", FootprintBinding::collisionTestCharacters },
        { "validFloorTest", FootprintBinding::validFloorTest },
        { "isIndoorsOK", FootprintBinding::isIndoorsOK },
        { "isGroundValid", FootprintBinding::isGroundValid },
        { "getWorldCorner", FootprintBinding::getWorldCorner },
        { "updateBox", FootprintBinding::updateBox },
        { "_NV_updateBox", FootprintBinding::_NV_updateBox },
        { "getGroundHeight", FootprintBinding::getGroundHeight },
        { "operator_assign", FootprintBinding::operator_assign },
        { 0, 0 }
    };

    registerClass(
        L, 
        FootprintBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, FootprintBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "wantsAboveGround", Footprint_get_wantsAboveGround);
    registerGetter(L, "lower", Footprint_get_lower);
    registerGetter(L, "space", Footprint_get_space);
    registerGetter(L, "scale", Footprint_get_scale);
    registerGetter(L, "ent", Footprint_get_ent);
    registerGetter(L, "pos", Footprint_get_pos);
    registerGetter(L, "rot", Footprint_get_rot);
    registerGetter(L, "groundType", Footprint_get_groundType);
    registerGetter(L, "valid", Footprint_get_valid);
    registerGetter(L, "parent", Footprint_get_parent);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "wantsAboveGround", Footprint_set_wantsAboveGround);
    registerSetter(L, "lower", Footprint_set_lower);
    registerSetter(L, "space", Footprint_set_space);
    registerSetter(L, "scale", Footprint_set_scale);
    registerSetter(L, "ent", Footprint_set_ent);
    registerSetter(L, "pos", Footprint_set_pos);
    registerSetter(L, "rot", Footprint_set_rot);
    registerSetter(L, "groundType", Footprint_set_groundType);
    registerSetter(L, "valid", Footprint_set_valid);
    registerSetter(L, "parent", Footprint_set_parent);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    lua_pop(L, 1); // Pop the metatable off the stack
}

} // namespace KenshiLua
