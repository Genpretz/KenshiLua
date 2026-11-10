#pragma once

#include "kenshi/NavMesh.h"

extern "C" {
#include <lua.h>
#include <lauxlib.h>
}

namespace KenshiLua
{
class NavMeshBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.NavMesh"; }
    static void registerBinding(lua_State* L);

    static int gc(lua_State* L);
    static int tostring(lua_State* L);

    static int initialise(lua_State* L);
    static int shutdown(lua_State* L);
    static int create(lua_State* L);
    static int unload(lua_State* L);
    static int destroy(lua_State* L);
    static int getZoneEdge(lua_State* L);
    static int getClosestExteriorPoint(lua_State* L);
    static int setDoorState(lua_State* L);
    static int isInterior(lua_State* L);
    static int getHandle(lua_State* L);
    static int getPositionValid(lua_State* L);
    static int processCompletedCharacterMessages(lua_State* L);
    static int processDoorRequests(lua_State* L);
    static int getPolygonID(lua_State* L);
    static int validateFaceKey(lua_State* L);
    static int isGenerating(lua_State* L);
    static int getSeedData(lua_State* L);
    static int getWorldShift(lua_State* L);
    static int threadProc(lua_State* L);
    static int _NV_threadProc(lua_State* L);
    static int update(lua_State* L);
    static int setupHavok(lua_State* L);
    static int shutdownHavok(lua_State* L);
    static int loadZone(lua_State* L);
    static int unloadZone(lua_State* L);
    static int unloadBuilding(lua_State* L);
    static int countInteriors(lua_State* L);
    static int getUID(lua_State* L);
    static int hashBuilding(lua_State* L);
    static int hashInterior(lua_State* L);
    static int hashZone(lua_State* L);
    static int getFilename(lua_State* L);
    static int isLoaded(lua_State* L);
    static int getGateCode(lua_State* L);
    static int getFaceKey(lua_State* L);
    static int checkLineOfSight(lua_State* L);
    static int pathExists(lua_State* L);
    static int getInterior(lua_State* L);
    static int generate(lua_State* L);
    static int changeDoorState(lua_State* L);
    static int getClosestPoint(lua_State* L);
    static int getClosestBoundary(lua_State* L);
    static int projectToNavMesh(lua_State* L);
    static int areEdgesConnected(lua_State* L);
    static int checkCollision(lua_State* L);
    static int fillEdgeCache(lua_State* L);
    static int isCharacterStuck(lua_State* L);
    static int deleteMesh(lua_State* L);
    static int createZone(lua_State* L);
    static int shiftWorld(lua_State* L);
    static int validateStreamingData(lua_State* L);
    static int resolvePoint(lua_State* L);
    static int getClearance(lua_State* L);
};
}