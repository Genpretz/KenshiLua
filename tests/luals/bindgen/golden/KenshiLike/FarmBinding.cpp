// GENERATED SCAFFOLD. Regenerate with: python tools/bindings/generate.py emit --library KenshiLike --class Farm --out tools/generated/
// Source: kl/Farm.h class Farm
// Model: tools/bindings/models/KenshiLike.json
#include "pch.h"
#include "kl/Farm.h"
#include "Bindings/KenshiLike/FarmBinding.h"
#include "Bindings/KenshiLike/BaseBinding.h"
#include "Bindings/KenshiLike/Ogre_FastArrayBinding.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

static_assert(offsetof(Farm, workers) == 0x10, "Farm::workers offset mismatch");
static_assert(offsetof(Farm, isHydroponic) == 0x5C, "Farm::isHydroponic offset mismatch");

static Farm* getInstance(lua_State* L, int idx)
{
    return checkObject<Farm>(L, idx, FarmBinding::getMetatableName());
}

// Getters and setters

// Farm::workers: Ogre::FastArray<Character *>  [Farm.h:57]
static int Farm_get_workers(lua_State* L)
{
    Farm* self = getInstance(L, 1);
    return pushObject<Ogre::FastArray<Character*> >(L, const_cast<Ogre::FastArray<Character*>*>(&(self->workers)), "Ogre::FastArray<Character*>");
}

static int Farm_set_workers(lua_State* L)
{
    Farm* self = getInstance(L, 1);
    if (lua_isnoneornil(L, 2))
    {
        self->workers.clear();
        return 0;
    }
    Ogre::FastArray<Character*>* source = checkObject<Ogre::FastArray<Character*> >(L, 2, "Ogre::FastArray<Character*>");
    self->workers = *source;
    return 0;
}

// Farm::weights: Ogre::FastArray<float>  [Farm.h:58]
static int Farm_get_weights(lua_State* L)
{
    Farm* self = getInstance(L, 1);
    return pushObject<Ogre::FastArray<float> >(L, const_cast<Ogre::FastArray<float>*>(&(self->weights)), "Ogre::FastArray<float>");
}

static int Farm_set_weights(lua_State* L)
{
    Farm* self = getInstance(L, 1);
    if (lua_isnoneornil(L, 2))
    {
        self->weights.clear();
        return 0;
    }
    Ogre::FastArray<float>* source = checkObject<Ogre::FastArray<float> >(L, 2, "Ogre::FastArray<float>");
    self->weights = *source;
    return 0;
}

// Farm::position: Ogre::Vector3  [Farm.h:59]
static int Farm_get_position(lua_State* L)
{
    Farm* self = getInstance(L, 1);
    pushVector3(L, self->position);
    return 1;
}

static int Farm_set_position(lua_State* L)
{
    Farm* self = getInstance(L, 1);
    Ogre::Vector3 value;
    checkVector3(L, 2, value);
    self->position = value;
    return 0;
}

// Farm::clickHull: StaticBoxEntity *  [Farm.h:60]
static int Farm_get_clickHull(lua_State* L)
{
    Farm* self = getInstance(L, 1);
    if (!self->clickHull) lua_pushnil(L); else lua_pushlightuserdata(L, (void*)self->clickHull);
    return 1;
}

// Farm::rate: float  [Farm.h:61]
static int Farm_get_rate(lua_State* L)
{
    Farm* self = getInstance(L, 1);
    lua_pushnumber(L, (lua_Number)self->rate);
    return 1;
}

static int Farm_set_rate(lua_State* L)
{
    Farm* self = getInstance(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    self->rate = value;
    return 0;
}

// Farm::isHydroponic: bool  [Farm.h:62]
static int Farm_get_isHydroponic(lua_State* L)
{
    Farm* self = getInstance(L, 1);
    lua_pushboolean(L, self->isHydroponic ? 1 : 0);
    return 1;
}

static int Farm_set_isHydroponic(lua_State* L)
{
    Farm* self = getInstance(L, 1);
    bool value = lua_toboolean(L, 2) != 0;
    self->isHydroponic = value;
    return 0;
}

// Methods

// Farm::update() -> void  [Farm.h:50, exported]
int FarmBinding::update(lua_State* L)
{
    Farm* self = getInstance(L, 1);
    self->update();
    return 0;
}

// Farm::destroyAPlant() -> bool  [Farm.h:53, exported]
int FarmBinding::destroyAPlant(lua_State* L)
{
    Farm* self = getInstance(L, 1);
    bool result = self->destroyAPlant();
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

// Farm::getCropMult(CropType typ) -> float  [Farm.h:54, exported]
int FarmBinding::getCropMult(lua_State* L)
{
    Farm* self = getInstance(L, 1);
    CropType typ = (CropType)luaL_checkinteger(L, 2);
    float result = self->getCropMult(typ);
    lua_pushnumber(L, (lua_Number)result);
    return 1;
}

// Statics and constructors

static int Farm_class_index(lua_State* L)
{
    const char* key = lua_tostring(L, 2);
    if (!key) { lua_pushnil(L); return 1; }
    if (strcmp(key, "farmCount") == 0)
    {
        lua_pushinteger(L, (lua_Integer)Farm::farmCount);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 47: Farm * _CONSTRUCTOR(...) - internal API (underscore prefix)
  line 49: void _DESTRUCTOR(...) - internal API (underscore prefix)
  line 51: void _NV_update(...) - internal API (underscore prefix)
  line 52: void operate(...) - unsupported arg type (Character)
  line 55: float getFertilityMultiplier(...) - unsupported arg type (GameData)
  line 56: void noAddress(...) - no RVA
*/

/*
LIGHTUSERDATA DEPENDENCIES:
  - Farm_get_clickHull: StaticBoxEntity * (unbound pointer)
*/

// Registration

int FarmBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Farm", (void*)getInstance(L, 1));
}

void FarmBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", FarmBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "update", FarmBinding::update },
        { "destroyAPlant", FarmBinding::destroyAPlant },
        { "getCropMult", FarmBinding::getCropMult },
        { 0, 0 }
    };

    registerClass(
        L,
        FarmBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, FarmBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "workers", Farm_get_workers);
    registerGetter(L, "weights", Farm_get_weights);
    registerGetter(L, "position", Farm_get_position);
    registerGetter(L, "clickHull", Farm_get_clickHull);
    registerGetter(L, "rate", Farm_get_rate);
    registerGetter(L, "isHydroponic", Farm_get_isHydroponic);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "workers", Farm_set_workers);
    registerSetter(L, "weights", Farm_set_weights);
    registerSetter(L, "position", Farm_set_position);
    registerSetter(L, "rate", Farm_set_rate);
    registerSetter(L, "isHydroponic", Farm_set_isHydroponic);
    lua_setfield(L, -2, "__setters");
    // Review src/Lua/Containers/RegisterArrays.cpp for OgreFastArrayPtrBinding<Character*>, "Ogre::FastArray<Character*>", element nullptr.
    // Review src/Lua/Containers/RegisterArrays.cpp for OgreFastArrayPrimitiveBinding<float>, "Ogre::FastArray<float>", element nullptr.

    // Inheritance (Farm -> Base) is wired in RegisterBindings.cpp::registerInheritance()
    // setMetatableParent(L, FarmBinding::getMetatableName(), BaseBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTable(L, "Farm");
    lua_newtable(L);
    lua_pushcfunction(L, Farm_class_index);
    lua_setfield(L, -2, "__index");
    lua_setmetatable(L, -2);
    lua_setglobal(L, "Farm");
}

} // namespace KenshiLua
