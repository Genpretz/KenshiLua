// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class MeshManager
// Source: ogre/OgreMeshManager.h class Ogre::MeshManager
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMeshManager.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/MeshManagerBinding.h"
#include "Bindings/Ogre/MeshPtrBinding.h"
#include "Bindings/Ogre/PlaneBinding.h"
#include "Bindings/Ogre/ResourceBinding.h"
#include "Bindings/Ogre/ResourceManagerBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::MeshManager* MeshManagerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::MeshManager>(L, idx, MeshManagerBinding::getMetatableName());
}

// Methods

// Ogre::MeshManager::getByName(const Ogre::String & name, const Ogre::String & groupName = ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME) -> Ogre::MeshPtr  [OgreMeshManager.h:69, exported]
int MeshManagerBinding::getByName(lua_State* L)
{
    Ogre::MeshManager* self = MeshManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::String groupName = luaL_checkstring(L, 3);
            Ogre::SharedPtr<Ogre::Mesh> result = self->getByName(name, groupName);
            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Mesh> result = self->getByName(name);
        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::getByName: %s", error.c_str());
}

// Ogre::MeshManager::create(const Ogre::String & name, const Ogre::String & group, bool isManual = false, Ogre::ManualResourceLoader * loader = 0, const Ogre::NameValuePairList * createParams = 0) -> Ogre::MeshPtr  [OgreMeshManager.h:74, exported, args 3]
int MeshManagerBinding::create(lua_State* L)
{
    Ogre::MeshManager* self = MeshManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String group = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            bool isManual = lua_toboolean(L, 4) != 0;
            Ogre::SharedPtr<Ogre::Mesh> result = self->create(name, group, isManual);
            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Mesh> result = self->create(name, group);
        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::create: %s", error.c_str());
}

// Ogre::MeshManager::prepare(const Ogre::String & filename, const Ogre::String & groupName, Ogre::HardwareBuffer::Usage vertexBufferUsage = HardwareBuffer::HBU_STATIC_WRITE_ONLY, Ogre::HardwareBuffer::Usage indexBufferUsage = HardwareBuffer::HBU_STATIC_WRITE_ONLY, bool vertexBufferShadowed = true, bool indexBufferShadowed = true) -> Ogre::MeshPtr  [OgreMeshManager.h:120, exported]
int MeshManagerBinding::prepare(lua_State* L)
{
    Ogre::MeshManager* self = MeshManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String filename = luaL_checkstring(L, 2);
        Ogre::String groupName = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            Ogre::HardwareBuffer::Usage vertexBufferUsage = (Ogre::HardwareBuffer::Usage)luaL_checkinteger(L, 4);
            if (argc >= 4)
            {
                Ogre::HardwareBuffer::Usage indexBufferUsage = (Ogre::HardwareBuffer::Usage)luaL_checkinteger(L, 5);
                if (argc >= 5)
                {
                    bool vertexBufferShadowed = lua_toboolean(L, 6) != 0;
                    if (argc >= 6)
                    {
                        bool indexBufferShadowed = lua_toboolean(L, 7) != 0;
                        Ogre::SharedPtr<Ogre::Mesh> result = self->prepare(filename, groupName, vertexBufferUsage, indexBufferUsage, vertexBufferShadowed, indexBufferShadowed);
                        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                        return 1;
                    }
                    Ogre::SharedPtr<Ogre::Mesh> result = self->prepare(filename, groupName, vertexBufferUsage, indexBufferUsage, vertexBufferShadowed);
                    pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                    return 1;
                }
                Ogre::SharedPtr<Ogre::Mesh> result = self->prepare(filename, groupName, vertexBufferUsage, indexBufferUsage);
                pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                return 1;
            }
            Ogre::SharedPtr<Ogre::Mesh> result = self->prepare(filename, groupName, vertexBufferUsage);
            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Mesh> result = self->prepare(filename, groupName);
        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::prepare: %s", error.c_str());
}

// Ogre::MeshManager::load(const Ogre::String & filename, const Ogre::String & groupName, Ogre::HardwareBuffer::Usage vertexBufferUsage = HardwareBuffer::HBU_STATIC_WRITE_ONLY, Ogre::HardwareBuffer::Usage indexBufferUsage = HardwareBuffer::HBU_STATIC_WRITE_ONLY, bool vertexBufferShadowed = true, bool indexBufferShadowed = true) -> Ogre::MeshPtr  [OgreMeshManager.h:146, exported]
int MeshManagerBinding::load(lua_State* L)
{
    Ogre::MeshManager* self = MeshManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String filename = luaL_checkstring(L, 2);
        Ogre::String groupName = luaL_checkstring(L, 3);
        if (argc >= 3)
        {
            Ogre::HardwareBuffer::Usage vertexBufferUsage = (Ogre::HardwareBuffer::Usage)luaL_checkinteger(L, 4);
            if (argc >= 4)
            {
                Ogre::HardwareBuffer::Usage indexBufferUsage = (Ogre::HardwareBuffer::Usage)luaL_checkinteger(L, 5);
                if (argc >= 5)
                {
                    bool vertexBufferShadowed = lua_toboolean(L, 6) != 0;
                    if (argc >= 6)
                    {
                        bool indexBufferShadowed = lua_toboolean(L, 7) != 0;
                        Ogre::SharedPtr<Ogre::Mesh> result = self->load(filename, groupName, vertexBufferUsage, indexBufferUsage, vertexBufferShadowed, indexBufferShadowed);
                        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                        return 1;
                    }
                    Ogre::SharedPtr<Ogre::Mesh> result = self->load(filename, groupName, vertexBufferUsage, indexBufferUsage, vertexBufferShadowed);
                    pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                    return 1;
                }
                Ogre::SharedPtr<Ogre::Mesh> result = self->load(filename, groupName, vertexBufferUsage, indexBufferUsage);
                pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                return 1;
            }
            Ogre::SharedPtr<Ogre::Mesh> result = self->load(filename, groupName, vertexBufferUsage);
            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Mesh> result = self->load(filename, groupName);
        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::load: %s", error.c_str());
}

// Ogre::MeshManager::createManual(const Ogre::String & name, const Ogre::String & groupName, Ogre::ManualResourceLoader * loader = 0) -> Ogre::MeshPtr  [OgreMeshManager.h:165, exported, args 2]
int MeshManagerBinding::createManual(lua_State* L)
{
    Ogre::MeshManager* self = MeshManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String groupName = luaL_checkstring(L, 3);
        Ogre::SharedPtr<Ogre::Mesh> result = self->createManual(name, groupName);
        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::createManual: %s", error.c_str());
}

// Ogre::MeshManager::createPlane(const Ogre::String & name, const Ogre::String & groupName, const Ogre::Plane & plane, Ogre::Real width, Ogre::Real height, int xsegments = 1, int ysegments = 1, bool normals = true, unsigned short numTexCoordSets = 1, Ogre::Real uTile = 1.0f, Ogre::Real vTile = 1.0f, const Ogre::Vector3 & upVector = Vector3::UNIT_Y, Ogre::HardwareBuffer::Usage vertexBufferUsage = HardwareBuffer::HBU_STATIC_WRITE_ONLY, Ogre::HardwareBuffer::Usage indexBufferUsage = HardwareBuffer::HBU_STATIC_WRITE_ONLY, bool vertexShadowBuffer = true, bool indexShadowBuffer = true) -> Ogre::MeshPtr  [OgreMeshManager.h:207, exported]
int MeshManagerBinding::createPlane(lua_State* L)
{
    Ogre::MeshManager* self = MeshManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String groupName = luaL_checkstring(L, 3);
        Ogre::Plane plane = *checkObject<Ogre::Plane>(L, 4, PlaneBinding::getMetatableName());
        Ogre::Real width = (Ogre::Real)luaL_checknumber(L, 5);
        Ogre::Real height = (Ogre::Real)luaL_checknumber(L, 6);
        if (argc >= 6)
        {
            int xsegments = (int)luaL_checkinteger(L, 7);
            if (argc >= 7)
            {
                int ysegments = (int)luaL_checkinteger(L, 8);
                if (argc >= 8)
                {
                    bool normals = lua_toboolean(L, 9) != 0;
                    if (argc >= 9)
                    {
                        unsigned short numTexCoordSets = (unsigned short)luaL_checkinteger(L, 10);
                        if (argc >= 10)
                        {
                            Ogre::Real uTile = (Ogre::Real)luaL_checknumber(L, 11);
                            if (argc >= 11)
                            {
                                Ogre::Real vTile = (Ogre::Real)luaL_checknumber(L, 12);
                                if (argc >= 12)
                                {
                                    Ogre::Vector3 upVector;
                                    checkVector3(L, 13, upVector);
                                    if (argc >= 13)
                                    {
                                        Ogre::HardwareBuffer::Usage vertexBufferUsage = (Ogre::HardwareBuffer::Usage)luaL_checkinteger(L, 14);
                                        if (argc >= 14)
                                        {
                                            Ogre::HardwareBuffer::Usage indexBufferUsage = (Ogre::HardwareBuffer::Usage)luaL_checkinteger(L, 15);
                                            if (argc >= 15)
                                            {
                                                bool vertexShadowBuffer = lua_toboolean(L, 16) != 0;
                                                if (argc >= 16)
                                                {
                                                    bool indexShadowBuffer = lua_toboolean(L, 17) != 0;
                                                    Ogre::SharedPtr<Ogre::Mesh> result = self->createPlane(name, groupName, plane, width, height, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector, vertexBufferUsage, indexBufferUsage, vertexShadowBuffer, indexShadowBuffer);
                                                    pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                                    return 1;
                                                }
                                                Ogre::SharedPtr<Ogre::Mesh> result = self->createPlane(name, groupName, plane, width, height, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector, vertexBufferUsage, indexBufferUsage, vertexShadowBuffer);
                                                pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                                return 1;
                                            }
                                            Ogre::SharedPtr<Ogre::Mesh> result = self->createPlane(name, groupName, plane, width, height, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector, vertexBufferUsage, indexBufferUsage);
                                            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                            return 1;
                                        }
                                        Ogre::SharedPtr<Ogre::Mesh> result = self->createPlane(name, groupName, plane, width, height, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector, vertexBufferUsage);
                                        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                        return 1;
                                    }
                                    Ogre::SharedPtr<Ogre::Mesh> result = self->createPlane(name, groupName, plane, width, height, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector);
                                    pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                    return 1;
                                }
                                Ogre::SharedPtr<Ogre::Mesh> result = self->createPlane(name, groupName, plane, width, height, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile);
                                pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                return 1;
                            }
                            Ogre::SharedPtr<Ogre::Mesh> result = self->createPlane(name, groupName, plane, width, height, xsegments, ysegments, normals, numTexCoordSets, uTile);
                            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                            return 1;
                        }
                        Ogre::SharedPtr<Ogre::Mesh> result = self->createPlane(name, groupName, plane, width, height, xsegments, ysegments, normals, numTexCoordSets);
                        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                        return 1;
                    }
                    Ogre::SharedPtr<Ogre::Mesh> result = self->createPlane(name, groupName, plane, width, height, xsegments, ysegments, normals);
                    pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                    return 1;
                }
                Ogre::SharedPtr<Ogre::Mesh> result = self->createPlane(name, groupName, plane, width, height, xsegments, ysegments);
                pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                return 1;
            }
            Ogre::SharedPtr<Ogre::Mesh> result = self->createPlane(name, groupName, plane, width, height, xsegments);
            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Mesh> result = self->createPlane(name, groupName, plane, width, height);
        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::createPlane: %s", error.c_str());
}

// Ogre::MeshManager::createCurvedIllusionPlane(const Ogre::String & name, const Ogre::String & groupName, const Ogre::Plane & plane, Ogre::Real width, Ogre::Real height, Ogre::Real curvature, int xsegments = 1, int ysegments = 1, bool normals = true, unsigned short numTexCoordSets = 1, Ogre::Real uTile = 1.0f, Ogre::Real vTile = 1.0f, const Ogre::Vector3 & upVector = Vector3::UNIT_Y, const Ogre::Quaternion & orientation = Quaternion::IDENTITY, Ogre::HardwareBuffer::Usage vertexBufferUsage = HardwareBuffer::HBU_STATIC_WRITE_ONLY, Ogre::HardwareBuffer::Usage indexBufferUsage = HardwareBuffer::HBU_STATIC_WRITE_ONLY, bool vertexShadowBuffer = true, bool indexShadowBuffer = true, int ySegmentsToKeep = - 1) -> Ogre::MeshPtr  [OgreMeshManager.h:268, exported]
int MeshManagerBinding::createCurvedIllusionPlane(lua_State* L)
{
    Ogre::MeshManager* self = MeshManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String groupName = luaL_checkstring(L, 3);
        Ogre::Plane plane = *checkObject<Ogre::Plane>(L, 4, PlaneBinding::getMetatableName());
        Ogre::Real width = (Ogre::Real)luaL_checknumber(L, 5);
        Ogre::Real height = (Ogre::Real)luaL_checknumber(L, 6);
        Ogre::Real curvature = (Ogre::Real)luaL_checknumber(L, 7);
        if (argc >= 7)
        {
            int xsegments = (int)luaL_checkinteger(L, 8);
            if (argc >= 8)
            {
                int ysegments = (int)luaL_checkinteger(L, 9);
                if (argc >= 9)
                {
                    bool normals = lua_toboolean(L, 10) != 0;
                    if (argc >= 10)
                    {
                        unsigned short numTexCoordSets = (unsigned short)luaL_checkinteger(L, 11);
                        if (argc >= 11)
                        {
                            Ogre::Real uTile = (Ogre::Real)luaL_checknumber(L, 12);
                            if (argc >= 12)
                            {
                                Ogre::Real vTile = (Ogre::Real)luaL_checknumber(L, 13);
                                if (argc >= 13)
                                {
                                    Ogre::Vector3 upVector;
                                    checkVector3(L, 14, upVector);
                                    if (argc >= 14)
                                    {
                                        Ogre::Quaternion orientation;
                                        checkQuaternion(L, 15, orientation);
                                        if (argc >= 15)
                                        {
                                            Ogre::HardwareBuffer::Usage vertexBufferUsage = (Ogre::HardwareBuffer::Usage)luaL_checkinteger(L, 16);
                                            if (argc >= 16)
                                            {
                                                Ogre::HardwareBuffer::Usage indexBufferUsage = (Ogre::HardwareBuffer::Usage)luaL_checkinteger(L, 17);
                                                if (argc >= 17)
                                                {
                                                    bool vertexShadowBuffer = lua_toboolean(L, 18) != 0;
                                                    if (argc >= 18)
                                                    {
                                                        bool indexShadowBuffer = lua_toboolean(L, 19) != 0;
                                                        if (argc >= 19)
                                                        {
                                                            int ySegmentsToKeep = (int)luaL_checkinteger(L, 20);
                                                            Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedIllusionPlane(name, groupName, plane, width, height, curvature, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector, orientation, vertexBufferUsage, indexBufferUsage, vertexShadowBuffer, indexShadowBuffer, ySegmentsToKeep);
                                                            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                                            return 1;
                                                        }
                                                        Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedIllusionPlane(name, groupName, plane, width, height, curvature, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector, orientation, vertexBufferUsage, indexBufferUsage, vertexShadowBuffer, indexShadowBuffer);
                                                        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                                        return 1;
                                                    }
                                                    Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedIllusionPlane(name, groupName, plane, width, height, curvature, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector, orientation, vertexBufferUsage, indexBufferUsage, vertexShadowBuffer);
                                                    pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                                    return 1;
                                                }
                                                Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedIllusionPlane(name, groupName, plane, width, height, curvature, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector, orientation, vertexBufferUsage, indexBufferUsage);
                                                pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                                return 1;
                                            }
                                            Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedIllusionPlane(name, groupName, plane, width, height, curvature, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector, orientation, vertexBufferUsage);
                                            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                            return 1;
                                        }
                                        Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedIllusionPlane(name, groupName, plane, width, height, curvature, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector, orientation);
                                        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                        return 1;
                                    }
                                    Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedIllusionPlane(name, groupName, plane, width, height, curvature, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector);
                                    pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                    return 1;
                                }
                                Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedIllusionPlane(name, groupName, plane, width, height, curvature, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile);
                                pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                return 1;
                            }
                            Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedIllusionPlane(name, groupName, plane, width, height, curvature, xsegments, ysegments, normals, numTexCoordSets, uTile);
                            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                            return 1;
                        }
                        Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedIllusionPlane(name, groupName, plane, width, height, curvature, xsegments, ysegments, normals, numTexCoordSets);
                        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                        return 1;
                    }
                    Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedIllusionPlane(name, groupName, plane, width, height, curvature, xsegments, ysegments, normals);
                    pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                    return 1;
                }
                Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedIllusionPlane(name, groupName, plane, width, height, curvature, xsegments, ysegments);
                pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                return 1;
            }
            Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedIllusionPlane(name, groupName, plane, width, height, curvature, xsegments);
            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedIllusionPlane(name, groupName, plane, width, height, curvature);
        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::createCurvedIllusionPlane: %s", error.c_str());
}

// Ogre::MeshManager::createCurvedPlane(const Ogre::String & name, const Ogre::String & groupName, const Ogre::Plane & plane, Ogre::Real width, Ogre::Real height, Ogre::Real bow = 0.5f, int xsegments = 1, int ysegments = 1, bool normals = false, unsigned short numTexCoordSets = 1, Ogre::Real uTile = 1.0f, Ogre::Real vTile = 1.0f, const Ogre::Vector3 & upVector = Vector3::UNIT_Y, Ogre::HardwareBuffer::Usage vertexBufferUsage = HardwareBuffer::HBU_STATIC_WRITE_ONLY, Ogre::HardwareBuffer::Usage indexBufferUsage = HardwareBuffer::HBU_STATIC_WRITE_ONLY, bool vertexShadowBuffer = true, bool indexShadowBuffer = true) -> Ogre::MeshPtr  [OgreMeshManager.h:321, exported]
int MeshManagerBinding::createCurvedPlane(lua_State* L)
{
    Ogre::MeshManager* self = MeshManagerBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::String groupName = luaL_checkstring(L, 3);
        Ogre::Plane plane = *checkObject<Ogre::Plane>(L, 4, PlaneBinding::getMetatableName());
        Ogre::Real width = (Ogre::Real)luaL_checknumber(L, 5);
        Ogre::Real height = (Ogre::Real)luaL_checknumber(L, 6);
        if (argc >= 6)
        {
            Ogre::Real bow = (Ogre::Real)luaL_checknumber(L, 7);
            if (argc >= 7)
            {
                int xsegments = (int)luaL_checkinteger(L, 8);
                if (argc >= 8)
                {
                    int ysegments = (int)luaL_checkinteger(L, 9);
                    if (argc >= 9)
                    {
                        bool normals = lua_toboolean(L, 10) != 0;
                        if (argc >= 10)
                        {
                            unsigned short numTexCoordSets = (unsigned short)luaL_checkinteger(L, 11);
                            if (argc >= 11)
                            {
                                Ogre::Real uTile = (Ogre::Real)luaL_checknumber(L, 12);
                                if (argc >= 12)
                                {
                                    Ogre::Real vTile = (Ogre::Real)luaL_checknumber(L, 13);
                                    if (argc >= 13)
                                    {
                                        Ogre::Vector3 upVector;
                                        checkVector3(L, 14, upVector);
                                        if (argc >= 14)
                                        {
                                            Ogre::HardwareBuffer::Usage vertexBufferUsage = (Ogre::HardwareBuffer::Usage)luaL_checkinteger(L, 15);
                                            if (argc >= 15)
                                            {
                                                Ogre::HardwareBuffer::Usage indexBufferUsage = (Ogre::HardwareBuffer::Usage)luaL_checkinteger(L, 16);
                                                if (argc >= 16)
                                                {
                                                    bool vertexShadowBuffer = lua_toboolean(L, 17) != 0;
                                                    if (argc >= 17)
                                                    {
                                                        bool indexShadowBuffer = lua_toboolean(L, 18) != 0;
                                                        Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedPlane(name, groupName, plane, width, height, bow, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector, vertexBufferUsage, indexBufferUsage, vertexShadowBuffer, indexShadowBuffer);
                                                        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                                        return 1;
                                                    }
                                                    Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedPlane(name, groupName, plane, width, height, bow, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector, vertexBufferUsage, indexBufferUsage, vertexShadowBuffer);
                                                    pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                                    return 1;
                                                }
                                                Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedPlane(name, groupName, plane, width, height, bow, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector, vertexBufferUsage, indexBufferUsage);
                                                pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                                return 1;
                                            }
                                            Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedPlane(name, groupName, plane, width, height, bow, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector, vertexBufferUsage);
                                            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                            return 1;
                                        }
                                        Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedPlane(name, groupName, plane, width, height, bow, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile, upVector);
                                        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                        return 1;
                                    }
                                    Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedPlane(name, groupName, plane, width, height, bow, xsegments, ysegments, normals, numTexCoordSets, uTile, vTile);
                                    pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                    return 1;
                                }
                                Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedPlane(name, groupName, plane, width, height, bow, xsegments, ysegments, normals, numTexCoordSets, uTile);
                                pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                                return 1;
                            }
                            Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedPlane(name, groupName, plane, width, height, bow, xsegments, ysegments, normals, numTexCoordSets);
                            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                            return 1;
                        }
                        Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedPlane(name, groupName, plane, width, height, bow, xsegments, ysegments, normals);
                        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                        return 1;
                    }
                    Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedPlane(name, groupName, plane, width, height, bow, xsegments, ysegments);
                    pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                    return 1;
                }
                Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedPlane(name, groupName, plane, width, height, bow, xsegments);
                pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
                return 1;
            }
            Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedPlane(name, groupName, plane, width, height, bow);
            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Mesh> result = self->createCurvedPlane(name, groupName, plane, width, height);
        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::createCurvedPlane: %s", error.c_str());
}

// Ogre::MeshManager::setPrepareAllMeshesForShadowVolumes(bool enable) -> void  [OgreMeshManager.h:380, exported]
int MeshManagerBinding::setPrepareAllMeshesForShadowVolumes(lua_State* L)
{
    Ogre::MeshManager* self = MeshManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool enable = lua_toboolean(L, 2) != 0;
        self->setPrepareAllMeshesForShadowVolumes(enable);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::setPrepareAllMeshesForShadowVolumes: %s", error.c_str());
}

// Ogre::MeshManager::getPrepareAllMeshesForShadowVolumes() -> bool  [OgreMeshManager.h:382, exported]
int MeshManagerBinding::getPrepareAllMeshesForShadowVolumes(lua_State* L)
{
    Ogre::MeshManager* self = MeshManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getPrepareAllMeshesForShadowVolumes();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::getPrepareAllMeshesForShadowVolumes: %s", error.c_str());
}

// Ogre::MeshManager::getBoundsPaddingFactor() -> Ogre::Real  [OgreMeshManager.h:420, exported]
int MeshManagerBinding::getBoundsPaddingFactor(lua_State* L)
{
    Ogre::MeshManager* self = MeshManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getBoundsPaddingFactor();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::getBoundsPaddingFactor: %s", error.c_str());
}

// Ogre::MeshManager::setBoundsPaddingFactor(Ogre::Real paddingFactor) -> void  [OgreMeshManager.h:424, exported]
int MeshManagerBinding::setBoundsPaddingFactor(lua_State* L)
{
    Ogre::MeshManager* self = MeshManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real paddingFactor = (Ogre::Real)luaL_checknumber(L, 2);
        self->setBoundsPaddingFactor(paddingFactor);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::setBoundsPaddingFactor: %s", error.c_str());
}

// Ogre::MeshManager::loadResource(Ogre::Resource * res) -> void  [OgreMeshManager.h:435, exported]
int MeshManagerBinding::loadResource(lua_State* L)
{
    Ogre::MeshManager* self = MeshManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Resource* res = checkObject<Ogre::Resource>(L, 2, ResourceBinding::getMetatableName());
        self->loadResource(res);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::loadResource: %s", error.c_str());
}

// Ogre::ManualResourceLoader::prepareResource(Ogre::Resource * resource) -> void  [OgreResource.h:510, inline]
int MeshManagerBinding::prepareResource(lua_State* L)
{
    Ogre::MeshManager* self = MeshManagerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Resource* resource = checkObject<Ogre::Resource>(L, 2, ResourceBinding::getMetatableName());
        self->prepareResource(resource);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::ManualResourceLoader::prepareResource: %s", error.c_str());
}

// Statics and constructors

// Ogre::MeshManager::getSingleton() -> Ogre::MeshManager &  [OgreMeshManager.h:399, exported]
int MeshManagerBinding::getSingleton(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::MeshManager& result = Ogre::MeshManager::getSingleton();
        pushObject<Ogre::MeshManager>(L, &result, MeshManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::getSingleton: %s", error.c_str());
}

// Ogre::MeshManager::getSingletonPtr() -> Ogre::MeshManager *  [OgreMeshManager.h:415, exported]
int MeshManagerBinding::getSingletonPtr(lua_State* L)
{
    std::string error;
    try
    {
        Ogre::MeshManager* result = Ogre::MeshManager::getSingletonPtr();
        pushObject<Ogre::MeshManager>(L, result, MeshManagerBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::MeshManager::getSingletonPtr: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 65: void _initialise(...) - internal API (underscore prefix)
  line 90: Ogre::ResourceManager::ResourceCreateOrRetrieveResult createOrRetrieve(...) - unsupported return type (Ogre::ResourceManager::ResourceCreateOrRetrieveResult)
  line 367: Ogre::PatchMeshPtr createBezierPatch(...) - unsupported return type (Ogre::PatchMeshPtr)
  line 428: void setListener(...) - requires a C++ listener implementation
  line 432: Ogre::MeshSerializerListener * getListener(...) - requires a C++ listener implementation
  line 74: Ogre::MeshPtr create(...) - returns unbound Ogre type Ogre::ManualResourceLoader (tier 3)
  line 165: Ogre::MeshPtr createManual(...) - returns unbound Ogre type Ogre::ManualResourceLoader (tier 3)
*/

// Registration

int MeshManagerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.MeshManager", (void*)getInstance(L, 1));
}

void MeshManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", MeshManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getByName", MeshManagerBinding::getByName },
        { "create", MeshManagerBinding::create },
        { "prepare", MeshManagerBinding::prepare },
        { "load", MeshManagerBinding::load },
        { "createManual", MeshManagerBinding::createManual },
        { "createPlane", MeshManagerBinding::createPlane },
        { "createCurvedIllusionPlane", MeshManagerBinding::createCurvedIllusionPlane },
        { "createCurvedPlane", MeshManagerBinding::createCurvedPlane },
        { "setPrepareAllMeshesForShadowVolumes", MeshManagerBinding::setPrepareAllMeshesForShadowVolumes },
        { "getPrepareAllMeshesForShadowVolumes", MeshManagerBinding::getPrepareAllMeshesForShadowVolumes },
        { "getBoundsPaddingFactor", MeshManagerBinding::getBoundsPaddingFactor },
        { "setBoundsPaddingFactor", MeshManagerBinding::setBoundsPaddingFactor },
        { "loadResource", MeshManagerBinding::loadResource },
        { "prepareResource", MeshManagerBinding::prepareResource },
        { 0, 0 }
    };

    registerClass(
        L,
        MeshManagerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, MeshManagerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.MeshManager -> Ogre.ResourceManager) is wired in Register.cpp
    // setMetatableParent(L, MeshManagerBinding::getMetatableName(), ResourceManagerBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "Ogre.MeshManager");
    registerStaticMethod(L, "getSingleton", MeshManagerBinding::getSingleton);
    registerStaticMethod(L, "getSingletonPtr", MeshManagerBinding::getSingletonPtr);
    lua_pop(L, 1);
}

} // namespace KenshiLua
