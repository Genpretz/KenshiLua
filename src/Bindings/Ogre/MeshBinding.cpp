// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Mesh
// Source: ogre/OgreMesh.h class Ogre::Mesh
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMesh.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/MeshBinding.h"
#include "Bindings/Ogre/AnimationBinding.h"
#include "Bindings/Ogre/AxisAlignedBoxBinding.h"
#include "Bindings/Ogre/MeshPtrBinding.h"
#include "Bindings/Ogre/PoseBinding.h"
#include "Bindings/Ogre/ResourceBinding.h"
#include "Bindings/Ogre/SkeletonPtrBinding.h"
#include "Bindings/Ogre/SubMeshBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Mesh* MeshBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Mesh>(L, idx, MeshBinding::getMetatableName());
}

// Methods

// Ogre::Mesh::createSubMesh() -> Ogre::SubMesh *  [OgreMesh.h:230, exported]
static int Mesh_createSubMesh_0(lua_State* L, Ogre::Mesh* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::SubMesh* result = self->createSubMesh();
        pushObject<Ogre::SubMesh>(L, result, SubMeshBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::createSubMesh: %s", error.c_str());
}

// Ogre::Mesh::createSubMesh(const Ogre::String & name) -> Ogre::SubMesh *  [OgreMesh.h:234, exported]
static int Mesh_createSubMesh_1(lua_State* L, Ogre::Mesh* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::SubMesh* result = self->createSubMesh(name);
        pushObject<Ogre::SubMesh>(L, result, SubMeshBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::createSubMesh: %s", error.c_str());
}

// Overloads: createSubMesh() and createSubMesh(string name).
int MeshBinding::createSubMesh(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 0) return Mesh_createSubMesh_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Mesh_createSubMesh_1(L, self, argc);
    return luaL_error(L, "Ogre::Mesh::createSubMesh: no matching overload; expected createSubMesh() or createSubMesh(string name)");
}

// Ogre::Mesh::nameSubMesh(const Ogre::String & name, Ogre::ushort index) -> void  [OgreMesh.h:238, exported]
int MeshBinding::nameSubMesh(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::ushort index = (Ogre::ushort)luaL_checkinteger(L, 3);
        self->nameSubMesh(name, index);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::nameSubMesh: %s", error.c_str());
}

// Ogre::Mesh::unnameSubMesh(const Ogre::String & name) -> void  [OgreMesh.h:242, exported]
int MeshBinding::unnameSubMesh(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->unnameSubMesh(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::unnameSubMesh: %s", error.c_str());
}

// Ogre::Mesh::getNumSubMeshes() const -> unsigned short  [OgreMesh.h:253, exported]
int MeshBinding::getNumSubMeshes(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short result = self->getNumSubMeshes();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getNumSubMeshes: %s", error.c_str());
}

// Ogre::Mesh::getSubMesh(const Ogre::String & name) const -> Ogre::SubMesh *  [OgreMesh.h:261, exported]
static int Mesh_getSubMesh_0(lua_State* L, Ogre::Mesh* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::SubMesh* result = self->getSubMesh(name);
        pushObject<Ogre::SubMesh>(L, result, SubMeshBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getSubMesh: %s", error.c_str());
}

// Ogre::Mesh::getSubMesh(unsigned short index) const -> Ogre::SubMesh *  [OgreMesh.h:257, exported]
static int Mesh_getSubMesh_1(lua_State* L, Ogre::Mesh* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        unsigned short index = (unsigned short)luaL_checkinteger(L, 2);
        Ogre::SubMesh* result = self->getSubMesh(index);
        pushObject<Ogre::SubMesh>(L, result, SubMeshBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getSubMesh: %s", error.c_str());
}

// Overloads: getSubMesh(string name) and getSubMesh(integer index).
int MeshBinding::getSubMesh(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Mesh_getSubMesh_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Mesh_getSubMesh_1(L, self, argc);
    return luaL_error(L, "Ogre::Mesh::getSubMesh: no matching overload; expected getSubMesh(string name) or getSubMesh(integer index)");
}

// Ogre::Mesh::destroySubMesh(const Ogre::String & name) -> void  [OgreMesh.h:277, exported]
static int Mesh_destroySubMesh_0(lua_State* L, Ogre::Mesh* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->destroySubMesh(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::destroySubMesh: %s", error.c_str());
}

// Ogre::Mesh::destroySubMesh(unsigned short index) -> void  [OgreMesh.h:269, exported]
static int Mesh_destroySubMesh_1(lua_State* L, Ogre::Mesh* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        unsigned short index = (unsigned short)luaL_checkinteger(L, 2);
        self->destroySubMesh(index);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::destroySubMesh: %s", error.c_str());
}

// Overloads: destroySubMesh(string name) and destroySubMesh(integer index).
int MeshBinding::destroySubMesh(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Mesh_destroySubMesh_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Mesh_destroySubMesh_1(L, self, argc);
    return luaL_error(L, "Ogre::Mesh::destroySubMesh: no matching overload; expected destroySubMesh(string name) or destroySubMesh(integer index)");
}

// Ogre::Mesh::clone(const Ogre::String & newName, const Ogre::String & newGroup = BLANKSTRING) -> Ogre::MeshPtr  [OgreMesh.h:329, exported]
int MeshBinding::clone(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String newName = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::String newGroup = luaL_checkstring(L, 3);
            Ogre::SharedPtr<Ogre::Mesh> result = self->clone(newName, newGroup);
            pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
            return 1;
        }
        Ogre::SharedPtr<Ogre::Mesh> result = self->clone(newName);
        pushValue<Ogre::SharedPtr<Ogre::Mesh> >(L, result, MeshPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::clone: %s", error.c_str());
}

// Ogre::Mesh::getBounds() const -> const Ogre::AxisAlignedBox &  [OgreMesh.h:333, exported]
int MeshBinding::getBounds(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::AxisAlignedBox& result = self->getBounds();
        pushValue<Ogre::AxisAlignedBox>(L, result, AxisAlignedBoxBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getBounds: %s", error.c_str());
}

// Ogre::Mesh::getBoundingSphereRadius() const -> Ogre::Real  [OgreMesh.h:336, exported]
int MeshBinding::getBoundingSphereRadius(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getBoundingSphereRadius();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getBoundingSphereRadius: %s", error.c_str());
}

// Ogre::Mesh::getBoneBoundingRadius() const -> Ogre::Real  [OgreMesh.h:339, exported]
int MeshBinding::getBoneBoundingRadius(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::Real result = self->getBoneBoundingRadius();
        lua_pushnumber(L, (lua_Number)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getBoneBoundingRadius: %s", error.c_str());
}

// Ogre::Mesh::setSkeletonName(const Ogre::String & skelName) -> void  [OgreMesh.h:400, exported]
int MeshBinding::setSkeletonName(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String skelName = luaL_checkstring(L, 2);
        self->setSkeletonName(skelName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::setSkeletonName: %s", error.c_str());
}

// Ogre::Mesh::hasSkeleton() const -> bool  [OgreMesh.h:403, exported]
int MeshBinding::hasSkeleton(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasSkeleton();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::hasSkeleton: %s", error.c_str());
}

// Ogre::Mesh::hasVertexAnimation() const -> bool  [OgreMesh.h:407, exported]
int MeshBinding::hasVertexAnimation(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasVertexAnimation();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::hasVertexAnimation: %s", error.c_str());
}

// Ogre::Mesh::getOldSkeleton() const -> const Ogre::SkeletonPtr &  [OgreMesh.h:413, exported]
int MeshBinding::getOldSkeleton(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::SkeletonPtr& result = self->getOldSkeleton();
        pushValue<Ogre::SharedPtr<Ogre::Skeleton> >(L, result, SkeletonPtrBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getOldSkeleton: %s", error.c_str());
}

// Ogre::Mesh::getSkeletonName() const -> const Ogre::String &  [OgreMesh.h:417, exported]
int MeshBinding::getSkeletonName(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getSkeletonName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getSkeletonName: %s", error.c_str());
}

// Ogre::Mesh::clearBoneAssignments() -> void  [OgreMesh.h:448, exported]
int MeshBinding::clearBoneAssignments(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->clearBoneAssignments();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::clearBoneAssignments: %s", error.c_str());
}

// Ogre::Mesh::setLodStrategyName(const Ogre::String & name) -> void  [OgreMesh.h:467, inline]
int MeshBinding::setLodStrategyName(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->setLodStrategyName(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::setLodStrategyName: %s", error.c_str());
}

// Ogre::Mesh::getLodStrategyName() const -> const Ogre::String &  [OgreMesh.h:470, inline]
int MeshBinding::getLodStrategyName(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getLodStrategyName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getLodStrategyName: %s", error.c_str());
}

// Ogre::Mesh::getNumLodLevels() const -> Ogre::ushort  [OgreMesh.h:476, exported]
int MeshBinding::getNumLodLevels(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ushort result = self->getNumLodLevels();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getNumLodLevels: %s", error.c_str());
}

// Ogre::Mesh::hasManualLodLevel() const -> bool  [OgreMesh.h:493, inline]
int MeshBinding::hasManualLodLevel(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasManualLodLevel();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::hasManualLodLevel: %s", error.c_str());
}

// Ogre::Mesh::updateManualLodLevel(Ogre::ushort index, const Ogre::String & meshName) -> void  [OgreMesh.h:504, exported]
int MeshBinding::updateManualLodLevel(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::ushort index = (Ogre::ushort)luaL_checkinteger(L, 2);
        Ogre::String meshName = luaL_checkstring(L, 3);
        self->updateManualLodLevel(index, meshName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::updateManualLodLevel: %s", error.c_str());
}

// Ogre::Mesh::removeLodLevels() -> void  [OgreMesh.h:516, exported]
int MeshBinding::removeLodLevels(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeLodLevels();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::removeLodLevels: %s", error.c_str());
}

// Ogre::Mesh::setVertexBufferPolicy(Ogre::HardwareBuffer::Usage usage, bool shadowBuffer = false) -> void  [OgreMesh.h:542, exported]
int MeshBinding::setVertexBufferPolicy(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::HardwareBuffer::Usage usage = (Ogre::HardwareBuffer::Usage)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            bool shadowBuffer = lua_toboolean(L, 3) != 0;
            self->setVertexBufferPolicy(usage, shadowBuffer);
            return 0;
        }
        self->setVertexBufferPolicy(usage);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::setVertexBufferPolicy: %s", error.c_str());
}

// Ogre::Mesh::setIndexBufferPolicy(Ogre::HardwareBuffer::Usage usage, bool shadowBuffer = false) -> void  [OgreMesh.h:567, exported]
int MeshBinding::setIndexBufferPolicy(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::HardwareBuffer::Usage usage = (Ogre::HardwareBuffer::Usage)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            bool shadowBuffer = lua_toboolean(L, 3) != 0;
            self->setIndexBufferPolicy(usage, shadowBuffer);
            return 0;
        }
        self->setIndexBufferPolicy(usage);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::setIndexBufferPolicy: %s", error.c_str());
}

// Ogre::Mesh::getVertexBufferUsage() const -> Ogre::HardwareBuffer::Usage  [OgreMesh.h:569, inline]
int MeshBinding::getVertexBufferUsage(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::HardwareBuffer::Usage result = self->getVertexBufferUsage();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getVertexBufferUsage: %s", error.c_str());
}

// Ogre::Mesh::getIndexBufferUsage() const -> Ogre::HardwareBuffer::Usage  [OgreMesh.h:571, inline]
int MeshBinding::getIndexBufferUsage(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::HardwareBuffer::Usage result = self->getIndexBufferUsage();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getIndexBufferUsage: %s", error.c_str());
}

// Ogre::Mesh::isVertexBufferShadowed() const -> bool  [OgreMesh.h:573, inline]
int MeshBinding::isVertexBufferShadowed(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isVertexBufferShadowed();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::isVertexBufferShadowed: %s", error.c_str());
}

// Ogre::Mesh::isIndexBufferShadowed() const -> bool  [OgreMesh.h:575, inline]
int MeshBinding::isIndexBufferShadowed(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isIndexBufferShadowed();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::isIndexBufferShadowed: %s", error.c_str());
}

// Ogre::Mesh::mergeAdjacentTexcoords(unsigned short finalTexCoordSet, unsigned short texCoordSetToDestroy) -> void  [OgreMesh.h:627, exported]
int MeshBinding::mergeAdjacentTexcoords(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short finalTexCoordSet = (unsigned short)luaL_checkinteger(L, 2);
        unsigned short texCoordSetToDestroy = (unsigned short)luaL_checkinteger(L, 3);
        self->mergeAdjacentTexcoords(finalTexCoordSet, texCoordSetToDestroy);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::mergeAdjacentTexcoords: %s", error.c_str());
}

// Ogre::Mesh::buildTangentVectors(Ogre::VertexElementSemantic targetSemantic = VES_TANGENT, unsigned short sourceTexCoordSet = 0, unsigned short index = 0, bool splitMirrored = false, bool splitRotated = false, bool storeParityInW = false) -> void  [OgreMesh.h:661, exported]
int MeshBinding::buildTangentVectors(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        if (argc >= 1)
        {
            Ogre::VertexElementSemantic targetSemantic = (Ogre::VertexElementSemantic)luaL_checkinteger(L, 2);
            if (argc >= 2)
            {
                unsigned short sourceTexCoordSet = (unsigned short)luaL_checkinteger(L, 3);
                if (argc >= 3)
                {
                    unsigned short index = (unsigned short)luaL_checkinteger(L, 4);
                    if (argc >= 4)
                    {
                        bool splitMirrored = lua_toboolean(L, 5) != 0;
                        if (argc >= 5)
                        {
                            bool splitRotated = lua_toboolean(L, 6) != 0;
                            if (argc >= 6)
                            {
                                bool storeParityInW = lua_toboolean(L, 7) != 0;
                                self->buildTangentVectors(targetSemantic, sourceTexCoordSet, index, splitMirrored, splitRotated, storeParityInW);
                                return 0;
                            }
                            self->buildTangentVectors(targetSemantic, sourceTexCoordSet, index, splitMirrored, splitRotated);
                            return 0;
                        }
                        self->buildTangentVectors(targetSemantic, sourceTexCoordSet, index, splitMirrored);
                        return 0;
                    }
                    self->buildTangentVectors(targetSemantic, sourceTexCoordSet, index);
                    return 0;
                }
                self->buildTangentVectors(targetSemantic, sourceTexCoordSet);
                return 0;
            }
            self->buildTangentVectors(targetSemantic);
            return 0;
        }
        self->buildTangentVectors();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::buildTangentVectors: %s", error.c_str());
}

// Ogre::Mesh::suggestTangentVectorBuildParams(Ogre::VertexElementSemantic targetSemantic, unsigned short & outSourceCoordSet, unsigned short & outIndex) -> bool  [OgreMesh.h:686, exported]
int MeshBinding::suggestTangentVectorBuildParams(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::VertexElementSemantic targetSemantic = (Ogre::VertexElementSemantic)luaL_checkinteger(L, 2);
        unsigned short outSourceCoordSet = (unsigned short)0;
        unsigned short outIndex = (unsigned short)0;
        bool result = self->suggestTangentVectorBuildParams(targetSemantic, outSourceCoordSet, outIndex);
        lua_pushboolean(L, result ? 1 : 0);
        lua_pushinteger(L, (lua_Integer)outSourceCoordSet);
        lua_pushinteger(L, (lua_Integer)outIndex);
        return 3;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::suggestTangentVectorBuildParams: %s", error.c_str());
}

// Ogre::Mesh::buildEdgeList() -> void  [OgreMesh.h:692, exported]
int MeshBinding::buildEdgeList(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->buildEdgeList();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::buildEdgeList: %s", error.c_str());
}

// Ogre::Mesh::freeEdgeList() -> void  [OgreMesh.h:694, exported]
int MeshBinding::freeEdgeList(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->freeEdgeList();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::freeEdgeList: %s", error.c_str());
}

// Ogre::Mesh::prepareForShadowVolume() -> void  [OgreMesh.h:714, exported]
int MeshBinding::prepareForShadowVolume(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->prepareForShadowVolume();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::prepareForShadowVolume: %s", error.c_str());
}

// Ogre::Mesh::isPreparedForShadowVolumes() const -> bool  [OgreMesh.h:736, inline]
int MeshBinding::isPreparedForShadowVolumes(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isPreparedForShadowVolumes();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::isPreparedForShadowVolumes: %s", error.c_str());
}

// Ogre::Mesh::isEdgeListBuilt() const -> bool  [OgreMesh.h:739, inline]
int MeshBinding::isEdgeListBuilt(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isEdgeListBuilt();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::isEdgeListBuilt: %s", error.c_str());
}

// Ogre::Mesh::setAutoBuildEdgeLists(bool autobuild) -> void  [OgreMesh.h:843, inline]
int MeshBinding::setAutoBuildEdgeLists(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool autobuild = lua_toboolean(L, 2) != 0;
        self->setAutoBuildEdgeLists(autobuild);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::setAutoBuildEdgeLists: %s", error.c_str());
}

// Ogre::Mesh::getAutoBuildEdgeLists() const -> bool  [OgreMesh.h:848, inline]
int MeshBinding::getAutoBuildEdgeLists(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getAutoBuildEdgeLists();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getAutoBuildEdgeLists: %s", error.c_str());
}

// Ogre::Mesh::getSharedVertexDataAnimationType() const -> Ogre::VertexAnimationType  [OgreMesh.h:852, exported]
int MeshBinding::getSharedVertexDataAnimationType(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::VertexAnimationType result = self->getSharedVertexDataAnimationType();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getSharedVertexDataAnimationType: %s", error.c_str());
}

// Ogre::Mesh::getSharedVertexDataAnimationIncludesNormals() const -> bool  [OgreMesh.h:855, inline]
int MeshBinding::getSharedVertexDataAnimationIncludesNormals(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getSharedVertexDataAnimationIncludesNormals();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getSharedVertexDataAnimationIncludesNormals: %s", error.c_str());
}

// Ogre::Mesh::getNumAnimations() const -> unsigned short  [OgreMesh.h:885, exported]
int MeshBinding::getNumAnimations(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        unsigned short result = self->getNumAnimations();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getNumAnimations: %s", error.c_str());
}

// Ogre::AnimationContainer::getAnimation(const Ogre::String & name) const -> Ogre::Animation *  [OgreAnimation.h:68, virtual]
static int Mesh_getAnimation_0(lua_State* L, Ogre::Mesh* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::Animation* result = self->getAnimation(name);
        pushObject<Ogre::Animation>(L, result, AnimationBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationContainer::getAnimation: %s", error.c_str());
}

// Ogre::Mesh::getAnimation(unsigned short index) const -> Ogre::Animation *  [OgreMesh.h:889, exported]
static int Mesh_getAnimation_1(lua_State* L, Ogre::Mesh* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        unsigned short index = (unsigned short)luaL_checkinteger(L, 2);
        Ogre::Animation* result = self->getAnimation(index);
        pushObject<Ogre::Animation>(L, result, AnimationBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getAnimation: %s", error.c_str());
}

// Overloads: getAnimation(string name) and getAnimation(integer index).
int MeshBinding::getAnimation(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Mesh_getAnimation_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Mesh_getAnimation_1(L, self, argc);
    return luaL_error(L, "Ogre::AnimationContainer::getAnimation: no matching overload; expected getAnimation(string name) or getAnimation(integer index)");
}

// Ogre::Mesh::removeAllAnimations() -> void  [OgreMesh.h:892, exported]
int MeshBinding::removeAllAnimations(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeAllAnimations();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::removeAllAnimations: %s", error.c_str());
}

// Ogre::Mesh::updateMaterialForAllSubMeshes() -> void  [OgreMesh.h:910, exported]
int MeshBinding::updateMaterialForAllSubMeshes(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->updateMaterialForAllSubMeshes();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::updateMaterialForAllSubMeshes: %s", error.c_str());
}

// Ogre::Mesh::createPose(Ogre::ushort target, const Ogre::String & name = BLANKSTRING) -> Ogre::Pose *  [OgreMesh.h:929, exported]
int MeshBinding::createPose(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::ushort target = (Ogre::ushort)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            Ogre::String name = luaL_checkstring(L, 3);
            Ogre::Pose* result = self->createPose(target, name);
            pushObject<Ogre::Pose>(L, result, PoseBinding::getMetatableName());
            return 1;
        }
        Ogre::Pose* result = self->createPose(target);
        pushObject<Ogre::Pose>(L, result, PoseBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::createPose: %s", error.c_str());
}

// Ogre::Mesh::getPoseCount() const -> size_t  [OgreMesh.h:931, inline]
int MeshBinding::getPoseCount(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getPoseCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getPoseCount: %s", error.c_str());
}

// Ogre::Mesh::getPose(const Ogre::String & name) -> Ogre::Pose *  [OgreMesh.h:935, exported]
static int Mesh_getPose_0(lua_State* L, Ogre::Mesh* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::Pose* result = self->getPose(name);
        pushObject<Ogre::Pose>(L, result, PoseBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getPose: %s", error.c_str());
}

// Ogre::Mesh::getPose(Ogre::ushort index) -> Ogre::Pose *  [OgreMesh.h:933, exported]
static int Mesh_getPose_1(lua_State* L, Ogre::Mesh* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ushort index = (Ogre::ushort)luaL_checkinteger(L, 2);
        Ogre::Pose* result = self->getPose(index);
        pushObject<Ogre::Pose>(L, result, PoseBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::getPose: %s", error.c_str());
}

// Overloads: getPose(string name) and getPose(integer index).
int MeshBinding::getPose(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Mesh_getPose_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Mesh_getPose_1(L, self, argc);
    return luaL_error(L, "Ogre::Mesh::getPose: no matching overload; expected getPose(string name) or getPose(integer index)");
}

// Ogre::Mesh::removePose(const Ogre::String & name) -> void  [OgreMesh.h:945, exported]
static int Mesh_removePose_0(lua_State* L, Ogre::Mesh* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->removePose(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::removePose: %s", error.c_str());
}

// Ogre::Mesh::removePose(Ogre::ushort index) -> void  [OgreMesh.h:940, exported]
static int Mesh_removePose_1(lua_State* L, Ogre::Mesh* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        Ogre::ushort index = (Ogre::ushort)luaL_checkinteger(L, 2);
        self->removePose(index);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::removePose: %s", error.c_str());
}

// Overloads: removePose(string name) and removePose(integer index).
int MeshBinding::removePose(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TSTRING) return Mesh_removePose_0(L, self, argc);
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Mesh_removePose_1(L, self, argc);
    return luaL_error(L, "Ogre::Mesh::removePose: no matching overload; expected removePose(string name) or removePose(integer index)");
}

// Ogre::Mesh::removeAllPoses() -> void  [OgreMesh.h:947, exported]
int MeshBinding::removeAllPoses(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeAllPoses();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::Mesh::removeAllPoses: %s", error.c_str());
}

// Ogre::AnimationContainer::createAnimation(const Ogre::String & name, Ogre::Real length) -> Ogre::Animation *  [OgreAnimation.h:71, virtual]
int MeshBinding::createAnimation(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        Ogre::Real length = (Ogre::Real)luaL_checknumber(L, 3);
        Ogre::Animation* result = self->createAnimation(name, length);
        pushObject<Ogre::Animation>(L, result, AnimationBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationContainer::createAnimation: %s", error.c_str());
}

// Ogre::AnimationContainer::hasAnimation(const Ogre::String & name) const -> bool  [OgreAnimation.h:74, virtual]
int MeshBinding::hasAnimation(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        bool result = self->hasAnimation(name);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationContainer::hasAnimation: %s", error.c_str());
}

// Ogre::AnimationContainer::removeAnimation(const Ogre::String & name) -> void  [OgreAnimation.h:77, virtual]
int MeshBinding::removeAnimation(lua_State* L)
{
    Ogre::Mesh* self = MeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String name = luaL_checkstring(L, 2);
        self->removeAnimation(name);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::AnimationContainer::removeAnimation: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 249: Ogre::ushort _getSubMeshIndex(...) - internal API (underscore prefix)
  line 281: Ogre::Mesh::SubMeshIterator getSubMeshIterator(...) - Ogre iterator type
  line 349: void _setBounds(...) - internal API (underscore prefix)
  line 358: void _setBoundingSphereRadius(...) - internal API (underscore prefix)
  line 364: void _setBoneBoundingRadius(...) - internal API (underscore prefix)
  line 371: void _computeBoneBoundingRadius(...) - internal API (underscore prefix)
  line 380: void _updateBoundsFromVertexBuffers(...) - internal API (underscore prefix)
  line 388: void _calcBoundsFromVertexBuffer(...) - internal API (underscore prefix)
  line 414: const Ogre::SkeletonDefPtr & getSkeleton(...) - unsupported return type (Ogre::SkeletonDefPtr)
  line 422: void _initAnimationState(...) - internal API (underscore prefix)
  line 428: void _refreshAnimationState(...) - internal API (underscore prefix)
  line 441: void addBoneAssignment(...) - returns unbound Ogre type Ogre::VertexBoneAssignment (tier 3)
  line 456: void _notifySkeleton(...) - internal API (underscore prefix)
  line 461: Ogre::Mesh::BoneAssignmentIterator getBoneAssignmentIterator(...) - Ogre iterator type
  line 465: const Ogre::Mesh::VertexBoneAssignmentList & getBoneAssignments(...) - unsupported return type (Ogre::Mesh::VertexBoneAssignmentList)
  line 478: const Ogre::MeshLodUsage & getLodLevel(...) - returns unbound Ogre type Ogre::MeshLodUsage (tier 3)
  line 486: Ogre::ushort getLodIndex(...) - not exported from OgreMain_x64
  line 507: void _setLodInfo(...) - internal API (underscore prefix)
  line 509: void _setLodUsage(...) - internal API (underscore prefix)
  line 511: void _setSubMeshLodFaceList(...) - internal API (underscore prefix)
  line 513: bool _isManualLodLevel(...) - internal API (underscore prefix)
  line 594: unsigned short _rationaliseBoneAssignments(...) - internal API (underscore prefix)
  line 603: void _compileBoneAssignments(...) - internal API (underscore prefix)
  line 610: void _updateCompiledBoneAssignments(...) - internal API (underscore prefix)
  line 723: Ogre::EdgeData * getEdgeList(...) - returns unbound Ogre type Ogre::EdgeData (tier 3)
  line 732: const Ogre::EdgeData * getEdgeList(...) - returns unbound Ogre type Ogre::EdgeData (tier 3)
  line 755: void prepareMatricesForVertexBlend(...) - raw pointer argument or return
  line 781: void softwareVertexBlend(...) - returns unbound Ogre type Ogre::VertexData (tier 3)
  line 802: void softwareVertexMorph(...) - returns unbound Ogre type Ogre::HardwareVertexBufferSharedPtr (tier 3)
  line 826: void softwareVertexPoseBlend(...) - unsupported arg type (Ogre::map<size_t, Ogre::Vector3>::type)
  line 831: const Ogre::Mesh::SubMeshNameMap & getSubMeshNameMap(...) - unsupported return type (Ogre::Mesh::SubMeshNameMap)
  line 863: Ogre::Animation * createAnimation(...) - not exported from OgreMain_x64
  line 869: Ogre::Animation * getAnimation(...) - not exported from OgreMain_x64
  line 876: Ogre::Animation * _getAnimationImpl(...) - internal API (underscore prefix)
  line 879: bool hasAnimation(...) - not exported from OgreMain_x64
  line 882: void removeAnimation(...) - not exported from OgreMain_x64
  line 898: Ogre::VertexData * getVertexDataByTrackHandle(...) - returns unbound Ogre type Ogre::VertexData (tier 3)
  line 916: void _determineAnimationTypes(...) - internal API (underscore prefix)
  line 918: bool _getAnimationTypesDirty(...) - internal API (underscore prefix)
  line 953: Ogre::Mesh::PoseIterator getPoseIterator(...) - Ogre iterator type
  line 955: Ogre::Mesh::ConstPoseIterator getPoseIterator(...) - Ogre iterator type
  line 957: const Ogre::PoseList & getPoseList(...) - unsupported return type (Ogre::PoseList)
  line 959: const Ogre::Mesh::LodValueArray * _getLodValueArray(...) - internal API (underscore prefix)
*/

/*
Skipped properties needing manual binding:
  line 294: sharedVertexData (Ogre::VertexData *) - returns unbound Ogre type Ogre::VertexData (tier 3)
  line 316: sharedBlendIndexToBoneIndexMap (Ogre::Mesh::IndexMap) - returns unbound Ogre type Ogre::Mesh::IndexMap (tier 3)
*/

// Registration

int MeshBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Mesh", (void*)getInstance(L, 1));
}

void MeshBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", MeshBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "createSubMesh", MeshBinding::createSubMesh },
        { "nameSubMesh", MeshBinding::nameSubMesh },
        { "unnameSubMesh", MeshBinding::unnameSubMesh },
        { "getNumSubMeshes", MeshBinding::getNumSubMeshes },
        { "getSubMesh", MeshBinding::getSubMesh },
        { "destroySubMesh", MeshBinding::destroySubMesh },
        { "clone", MeshBinding::clone },
        { "getBounds", MeshBinding::getBounds },
        { "getBoundingSphereRadius", MeshBinding::getBoundingSphereRadius },
        { "getBoneBoundingRadius", MeshBinding::getBoneBoundingRadius },
        { "setSkeletonName", MeshBinding::setSkeletonName },
        { "hasSkeleton", MeshBinding::hasSkeleton },
        { "hasVertexAnimation", MeshBinding::hasVertexAnimation },
        { "getOldSkeleton", MeshBinding::getOldSkeleton },
        { "getSkeletonName", MeshBinding::getSkeletonName },
        { "clearBoneAssignments", MeshBinding::clearBoneAssignments },
        { "setLodStrategyName", MeshBinding::setLodStrategyName },
        { "getLodStrategyName", MeshBinding::getLodStrategyName },
        { "getNumLodLevels", MeshBinding::getNumLodLevels },
        { "hasManualLodLevel", MeshBinding::hasManualLodLevel },
        { "updateManualLodLevel", MeshBinding::updateManualLodLevel },
        { "removeLodLevels", MeshBinding::removeLodLevels },
        { "setVertexBufferPolicy", MeshBinding::setVertexBufferPolicy },
        { "setIndexBufferPolicy", MeshBinding::setIndexBufferPolicy },
        { "getVertexBufferUsage", MeshBinding::getVertexBufferUsage },
        { "getIndexBufferUsage", MeshBinding::getIndexBufferUsage },
        { "isVertexBufferShadowed", MeshBinding::isVertexBufferShadowed },
        { "isIndexBufferShadowed", MeshBinding::isIndexBufferShadowed },
        { "mergeAdjacentTexcoords", MeshBinding::mergeAdjacentTexcoords },
        { "buildTangentVectors", MeshBinding::buildTangentVectors },
        { "suggestTangentVectorBuildParams", MeshBinding::suggestTangentVectorBuildParams },
        { "buildEdgeList", MeshBinding::buildEdgeList },
        { "freeEdgeList", MeshBinding::freeEdgeList },
        { "prepareForShadowVolume", MeshBinding::prepareForShadowVolume },
        { "isPreparedForShadowVolumes", MeshBinding::isPreparedForShadowVolumes },
        { "isEdgeListBuilt", MeshBinding::isEdgeListBuilt },
        { "setAutoBuildEdgeLists", MeshBinding::setAutoBuildEdgeLists },
        { "getAutoBuildEdgeLists", MeshBinding::getAutoBuildEdgeLists },
        { "getSharedVertexDataAnimationType", MeshBinding::getSharedVertexDataAnimationType },
        { "getSharedVertexDataAnimationIncludesNormals", MeshBinding::getSharedVertexDataAnimationIncludesNormals },
        { "getNumAnimations", MeshBinding::getNumAnimations },
        { "getAnimation", MeshBinding::getAnimation },
        { "removeAllAnimations", MeshBinding::removeAllAnimations },
        { "updateMaterialForAllSubMeshes", MeshBinding::updateMaterialForAllSubMeshes },
        { "createPose", MeshBinding::createPose },
        { "getPoseCount", MeshBinding::getPoseCount },
        { "getPose", MeshBinding::getPose },
        { "removePose", MeshBinding::removePose },
        { "removeAllPoses", MeshBinding::removeAllPoses },
        { "createAnimation", MeshBinding::createAnimation },
        { "hasAnimation", MeshBinding::hasAnimation },
        { "removeAnimation", MeshBinding::removeAnimation },
        { 0, 0 }
    };

    registerClass(
        L,
        MeshBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, MeshBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (Ogre.Mesh -> Ogre.Resource) is wired in Register.cpp
    // setMetatableParent(L, MeshBinding::getMetatableName(), ResourceBinding::getMetatableName());
    lua_pop(L, 1);
}

} // namespace KenshiLua
