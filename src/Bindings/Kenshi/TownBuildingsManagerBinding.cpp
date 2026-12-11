#include "pch.h"
#include "kenshi\Town.h"
#include "TownBuildingsManagerBinding.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Kenshi/Building/BuildingBinding.h"
#include "Bindings/Kenshi/FactoryCallbackInterfaceBinding.h"
#include "Bindings/Kenshi/RootObjectBinding.h"
#include "Bindings/Kenshi/TownBaseBinding.h"
#include "Bindings/Kenshi/TownBuildingsManager_BuildingInfoBinding.h"
#include "Bindings/Kenshi/Util/OgreUnorderedBinding.h"
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Compatibility/OgreLightuserdataCompat.h"

namespace KenshiLua
{

static TownBuildingsManager* getInstance(lua_State* L, int idx)
{
    return checkObject<TownBuildingsManager>(L, idx, TownBuildingsManagerBinding::getMetatableName());
}

// Static methods are registered on the metatable and on the TownBuildingsManager class table, so
// the first argument is a TownBuildingsManager receiver only when called through an instance.
static int staticArgumentBase(lua_State* L)
{
    return testObject<TownBuildingsManager>(L, 1, TownBuildingsManagerBinding::getMetatableName()) ? 2 : 1;
}

// --- Getters for TownBuildingsManager ---
static int TownBuildingsManager_get_signsVisible(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");
    lua_pushboolean(L, instance->signsVisible ? 1 : 0);
    return 1;
}

static int TownBuildingsManager_get_town(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");
    return pushObject<TownBase>(L, instance->town, TownBaseBinding::getMetatableName());
}

// --- Setters for TownBuildingsManager ---
static int TownBuildingsManager_set_signsVisible(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");
    instance->signsVisible = lua_toboolean(L, 2) != 0;
    return 0;
}

static int TownBuildingsManager_set_town(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");
    instance->town = lua_isnoneornil(L, 2) ? nullptr : checkObject<TownBase>(L, 2, TownBaseBinding::getMetatableName());
    return 0;
}

int TownBuildingsManagerBinding::clear(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");

    instance->clear();
    return 0;
}

int TownBuildingsManagerBinding::moveBuildingsTo(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");

    TownBuildingsManager* to = checkObject<TownBuildingsManager>(L, 2, TownBuildingsManagerBinding::getMetatableName());
    instance->moveBuildingsTo(to);
    return 0;
}

int TownBuildingsManagerBinding::removeBuilding(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");

    Building* building = checkObject<Building>(L, 2, BuildingBinding::getMetatableName());
    instance->removeBuilding(building);
    return 0;
}

int TownBuildingsManagerBinding::setFloorVisible(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");

    Building* building = checkObject<Building>(L, 2, BuildingBinding::getMetatableName());
    int floor = (int)luaL_checkinteger(L, 3);
    instance->setFloorVisible(building, floor);
    return 0;
}

int TownBuildingsManagerBinding::setAllVisible(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");

    int floor = (int)luaL_checkinteger(L, 2);
    bool onlyPlayerBuildings = lua_toboolean(L, 3) != 0;
    instance->setAllVisible(floor, onlyPlayerBuildings);
    return 0;
}

int TownBuildingsManagerBinding::resetAllVisible(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");

    instance->resetAllVisible();
    return 0;
}

int TownBuildingsManagerBinding::setSignsVisible(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");

    bool value = lua_toboolean(L, 2) != 0;
    instance->setSignsVisible(value);
    return 0;
}

int TownBuildingsManagerBinding::factoryObjectCreatedCallback(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");

    RootObject* _a1 = checkObject<RootObject>(L, 2, RootObjectBinding::getMetatableName());
    instance->factoryObjectCreatedCallback(_a1);
    return 0;
}

int TownBuildingsManagerBinding::_NV_factoryObjectCreatedCallback(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");

    RootObject* _a1 = checkObject<RootObject>(L, 2, RootObjectBinding::getMetatableName());
    instance->_NV_factoryObjectCreatedCallback(_a1);
    return 0;
}

int TownBuildingsManagerBinding::getFloorVisible(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");

    Building* building = checkObject<Building>(L, 2, BuildingBinding::getMetatableName());
    if (lua_gettop(L) >= 3)
    {
        int floor = (int)luaL_checkinteger(L, 3);
        bool result = instance->getFloorVisible(building, floor);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    else
    {
        int result = instance->getFloorVisible(building);
        lua_pushinteger(L, result);
        return 1;
    }
}

int TownBuildingsManagerBinding::addEntity(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");

    Building* building = checkObject<Building>(L, 2, BuildingBinding::getMetatableName());
    Ogre::MovableObject* obj = readOgreObjectCompat<Ogre::MovableObject>(L, 3, MovableObjectBinding::getMetatableName(), "TownBuildingsManager:addEntity");
    int floor = (int)luaL_checkinteger(L, 4);
    bool isSign = lua_toboolean(L, 5) != 0;
    bool instanced = lua_toboolean(L, 6) != 0;
    Ogre::MovableObject* result = instance->addEntity(building, obj, floor, isSign, instanced);
    OgreBindings::pushMovableObject(L, result);
    return 1;
}

// The static removeEntity(FastArray<MovableObject*>&, MovableObject*) overload stays skipped; this binds
// removeEntity(Building*, MovableObject*).
int TownBuildingsManagerBinding::removeEntity(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");

    Building* building = checkObject<Building>(L, 2, BuildingBinding::getMetatableName());
    Ogre::MovableObject* entity = readOgreObjectCompat<Ogre::MovableObject>(L, 3, MovableObjectBinding::getMetatableName(), "TownBuildingsManager:removeEntity");
    instance->removeEntity(building, entity);
    return 0;
}

int TownBuildingsManagerBinding::addInteriorShell(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");

    Building* building = checkObject<Building>(L, 2, BuildingBinding::getMetatableName());
    Ogre::MovableObject* entity = readOgreObjectCompat<Ogre::MovableObject>(L, 3, MovableObjectBinding::getMetatableName(), "TownBuildingsManager:addInteriorShell");
    int floor = (int)luaL_checkinteger(L, 4);
    instance->addInteriorShell(building, entity, floor);
    return 0;
}

int TownBuildingsManagerBinding::removeInteriorShell(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");

    Building* building = checkObject<Building>(L, 2, BuildingBinding::getMetatableName());
    Ogre::MovableObject* entity = readOgreObjectCompat<Ogre::MovableObject>(L, 3, MovableObjectBinding::getMetatableName(), "TownBuildingsManager:removeInteriorShell");
    int floor = (int)luaL_checkinteger(L, 4);
    instance->removeInteriorShell(building, entity, floor);
    return 0;
}

// The game reads obj->getMovableType() without a null check, so nil is rejected.
int TownBuildingsManagerBinding::isInstanced(lua_State* L)
{
    int idx = staticArgumentBase(L);
    Ogre::MovableObject* obj = readOgreObjectCompat<Ogre::MovableObject>(L, idx, MovableObjectBinding::getMetatableName(), "TownBuildingsManager.isInstanced");
    if (!obj) return luaL_argerror(L, idx, lua_pushfstring(L, "%s expected, got nil", MovableObjectBinding::getMetatableName()));
    bool result = TownBuildingsManager::isInstanced(obj);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int TownBuildingsManagerBinding::isEntity(lua_State* L)
{
    int idx = staticArgumentBase(L);
    Ogre::MovableObject* obj = readOgreObjectCompat<Ogre::MovableObject>(L, idx, MovableObjectBinding::getMetatableName(), "TownBuildingsManager.isEntity");
    if (!obj) return luaL_argerror(L, idx, lua_pushfstring(L, "%s expected, got nil", MovableObjectBinding::getMetatableName()));
    bool result = TownBuildingsManager::isEntity(obj);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

/*
Skipped methods needing manual binding:
  line 74: bool removeEntity(...) - static method
  line 77: bool switchInstancing(...) - unsupported arg type
  line 90: bool makeInstance(...) - unsupported arg type
  line 91: bool makeEntity(...) - unsupported arg type
*/

/*
Skipped properties needing manual binding:
  line 93: instancesManagers (boost::unordered::unordered_map<std::string, Ogre::InstanceManager*, boost::hash<std::string >, std::equal_to<std::string >, Ogre::STLAllocator<std::pair<std::string const, Ogre::InstanceManager*>, Ogre::GeneralAllocPolicy > >) - unsupported type
  line 94: signs (Ogre::FastArray<std::pair<Building*, Ogre::Entity*> >) - unsupported type
*/

int TownBuildingsManagerBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int TownBuildingsManagerBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.TownBuildingsManager object");
    return 1;
}



static int TownBuildingsManager_get_buildingEntities(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");
    return pushObject<OgreUnorderedMapBinding<Building*, TownBuildingsManager::BuildingInfo>::MapType>(
        L, &instance->buildingEntities,
        OgreUnorderedMapBinding<Building*, TownBuildingsManager::BuildingInfo>::metaName
    );
}


static int TownBuildingsManager_get_instancesManagers(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");
    // TODO: Unsupported type for instancesManagers (boost::unordered::unordered_map<std::string, Ogre::InstanceManager*, boost::hash<std::string >, std::equal_to<std::string >, Ogre::STLAllocator<std::pair<std::string const, Ogre::InstanceManager*>, Ogre::GeneralAllocPolicy > >)
    return luaL_error(L, "Unsupported property 'instancesManagers' (type: boost::unordered::unordered_map<std::string, Ogre::InstanceManager*, boost::hash<std::string >, std::equal_to<std::string >, Ogre::STLAllocator<std::pair<std::string const, Ogre::InstanceManager*>, Ogre::GeneralAllocPolicy > >)");
}


static int TownBuildingsManager_get_signs(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");
    // TODO: Unsupported type for signs (Ogre::FastArray<std::pair<Building*, Ogre::Entity*> >)
    return luaL_error(L, "Unsupported property 'signs' (type: Ogre::FastArray<std::pair<Building*, Ogre::Entity*> >)");
}


static int TownBuildingsManager_set_buildingEntities(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");
    auto* val = OgreUnorderedMapBinding<Building*, TownBuildingsManager::BuildingInfo>::getInstance(L, 2);
    if (!val) return luaL_error(L, "Argument 2 to set 'buildingEntities' must be ogre_unordered_map<Building*, TownBuildingsManager::BuildingInfo>");
    instance->buildingEntities = *val;
    return 0;
}


static int TownBuildingsManager_set_instancesManagers(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");
    return luaL_error(L, "Read-only or unsupported setter type for instancesManagers");
}


static int TownBuildingsManager_set_signs(lua_State* L)
{
    TownBuildingsManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "TownBuildingsManager is nil");
    return luaL_error(L, "Read-only or unsupported setter type for signs");
}


void TownBuildingsManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       TownBuildingsManagerBinding::gc },
        { "__tostring", TownBuildingsManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "clear", TownBuildingsManagerBinding::clear },
        { "moveBuildingsTo", TownBuildingsManagerBinding::moveBuildingsTo },
        { "removeBuilding", TownBuildingsManagerBinding::removeBuilding },
        { "setFloorVisible", TownBuildingsManagerBinding::setFloorVisible },
        { "setAllVisible", TownBuildingsManagerBinding::setAllVisible },
        { "resetAllVisible", TownBuildingsManagerBinding::resetAllVisible },
        { "setSignsVisible", TownBuildingsManagerBinding::setSignsVisible },
        { "factoryObjectCreatedCallback", TownBuildingsManagerBinding::factoryObjectCreatedCallback },
        { "_NV_factoryObjectCreatedCallback", TownBuildingsManagerBinding::_NV_factoryObjectCreatedCallback },
        { "getFloorVisible", TownBuildingsManagerBinding::getFloorVisible },
        { "addEntity", TownBuildingsManagerBinding::addEntity },
        { "removeEntity", TownBuildingsManagerBinding::removeEntity },
        { "addInteriorShell", TownBuildingsManagerBinding::addInteriorShell },
        { "removeInteriorShell", TownBuildingsManagerBinding::removeInteriorShell },
        { "isInstanced", TownBuildingsManagerBinding::isInstanced },
        { "isEntity", TownBuildingsManagerBinding::isEntity },
        { 0, 0 }
    };

    registerClass(
        L, 
        TownBuildingsManagerBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, TownBuildingsManagerBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "signsVisible", TownBuildingsManager_get_signsVisible);
    registerGetter(L, "town", TownBuildingsManager_get_town);
    registerGetter(L, "buildingEntities", TownBuildingsManager_get_buildingEntities);
    registerGetter(L, "instancesManagers", TownBuildingsManager_get_instancesManagers);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "signsVisible", TownBuildingsManager_set_signsVisible);
    registerSetter(L, "town", TownBuildingsManager_set_town);
    registerSetter(L, "buildingEntities", TownBuildingsManager_set_buildingEntities);
    registerSetter(L, "instancesManagers", TownBuildingsManager_set_instancesManagers);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    // Wire up inheritance to FactoryCallbackInterface
    // Inheritance wired in RegisterBindings.cpp::registerInheritance()
    // setMetatableParent(L, TownBuildingsManagerBinding::getMetatableName(), FactoryCallbackInterfaceBinding::getMetatableName());

    lua_pop(L, 1); // Pop the metatable off the stack

    pushGlobalTable(L, "TownBuildingsManager");
    registerStaticMethod(L, "isInstanced", TownBuildingsManagerBinding::isInstanced);
    registerStaticMethod(L, "isEntity", TownBuildingsManagerBinding::isEntity);
    lua_setglobal(L, "TownBuildingsManager");
}

} // namespace KenshiLua