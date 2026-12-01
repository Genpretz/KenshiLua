// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class SubMesh
// Source: ogre/OgreSubMesh.h class Ogre::SubMesh
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreSubMesh.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/SubMeshBinding.h"
#include "Bindings/Ogre/MeshBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::SubMesh* SubMeshBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::SubMesh>(L, idx, SubMeshBinding::getMetatableName());
}

// Getters and setters

// Ogre::SubMesh::useSharedVertices: bool  [OgreSubMesh.h:72]
static int SubMesh_get_useSharedVertices(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    lua_pushboolean(L, self->useSharedVertices ? 1 : 0);
    return 1;
}

static int SubMesh_set_useSharedVertices(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    bool value = lua_toboolean(L, 2) != 0;
    self->useSharedVertices = value;
    return 0;
}

// Ogre::SubMesh::operationType: Ogre::RenderOperation::OperationType  [OgreSubMesh.h:75]
static int SubMesh_get_operationType(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    lua_pushinteger(L, (lua_Integer)self->operationType);
    return 1;
}

static int SubMesh_set_operationType(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    Ogre::RenderOperation::OperationType value = (Ogre::RenderOperation::OperationType)luaL_checkinteger(L, 2);
    self->operationType = value;
    return 0;
}

// Ogre::SubMesh::parent: Ogre::Mesh *  [OgreSubMesh.h:136]
static int SubMesh_get_parent(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    pushObject<Ogre::Mesh>(L, self->parent, MeshBinding::getMetatableName());
    return 1;
}

static int SubMesh_set_parent(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    Ogre::Mesh* value = lua_isnoneornil(L, 2) ? nullptr : checkObject<Ogre::Mesh>(L, 2, MeshBinding::getMetatableName());
    self->parent = value;
    return 0;
}

// Methods

// Ogre::SubMesh::setMaterialName(const Ogre::String & matName, const Ogre::String & groupName = ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME) -> void  [OgreSubMesh.h:139, exported]
int SubMeshBinding::setMaterialName(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String matName = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::String groupName = luaL_checkstring(L, 3);
            self->setMaterialName(matName, groupName);
            return 0;
        }
        self->setMaterialName(matName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::setMaterialName: %s", error.c_str());
}

// Ogre::SubMesh::getMaterialName() const -> const Ogre::String &  [OgreSubMesh.h:140, exported]
int SubMeshBinding::getMaterialName(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const Ogre::String& result = self->getMaterialName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::getMaterialName: %s", error.c_str());
}

// Ogre::SubMesh::isMatInitialised() const -> bool  [OgreSubMesh.h:144, exported]
int SubMeshBinding::isMatInitialised(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isMatInitialised();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::isMatInitialised: %s", error.c_str());
}

// Ogre::SubMesh::clearBoneAssignments() -> void  [OgreSubMesh.h:173, exported]
int SubMeshBinding::clearBoneAssignments(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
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
    return luaL_error(L, "Ogre::SubMesh::clearBoneAssignments: %s", error.c_str());
}

// Ogre::SubMesh::addTextureAlias(const Ogre::String & aliasName, const Ogre::String & textureName) -> void  [OgreSubMesh.h:208, exported]
int SubMeshBinding::addTextureAlias(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String aliasName = luaL_checkstring(L, 2);
        Ogre::String textureName = luaL_checkstring(L, 3);
        self->addTextureAlias(aliasName, textureName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::addTextureAlias: %s", error.c_str());
}

// Ogre::SubMesh::removeTextureAlias(const Ogre::String & aliasName) -> void  [OgreSubMesh.h:214, exported]
int SubMeshBinding::removeTextureAlias(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::String aliasName = luaL_checkstring(L, 2);
        self->removeTextureAlias(aliasName);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::removeTextureAlias: %s", error.c_str());
}

// Ogre::SubMesh::removeAllTextureAliases() -> void  [OgreSubMesh.h:217, exported]
int SubMeshBinding::removeAllTextureAliases(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->removeAllTextureAliases();
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::removeAllTextureAliases: %s", error.c_str());
}

// Ogre::SubMesh::hasTextureAliases() const -> bool  [OgreSubMesh.h:220, inline]
int SubMeshBinding::hasTextureAliases(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->hasTextureAliases();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::hasTextureAliases: %s", error.c_str());
}

// Ogre::SubMesh::getTextureAliasCount() const -> size_t  [OgreSubMesh.h:223, inline]
int SubMeshBinding::getTextureAliasCount(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getTextureAliasCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::getTextureAliasCount: %s", error.c_str());
}

// Ogre::SubMesh::updateMaterialUsingTextureAliases() -> bool  [OgreSubMesh.h:235, exported]
int SubMeshBinding::updateMaterialUsingTextureAliases(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->updateMaterialUsingTextureAliases();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::updateMaterialUsingTextureAliases: %s", error.c_str());
}

// Ogre::SubMesh::getVertexAnimationType() const -> Ogre::VertexAnimationType  [OgreSubMesh.h:239, exported]
int SubMeshBinding::getVertexAnimationType(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        Ogre::VertexAnimationType result = self->getVertexAnimationType();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::getVertexAnimationType: %s", error.c_str());
}

// Ogre::SubMesh::getVertexAnimationIncludesNormals() const -> bool  [OgreSubMesh.h:242, inline]
int SubMeshBinding::getVertexAnimationIncludesNormals(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getVertexAnimationIncludesNormals();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::getVertexAnimationIncludesNormals: %s", error.c_str());
}

// Ogre::SubMesh::generateExtremes(size_t count) -> void  [OgreSubMesh.h:249, exported]
int SubMeshBinding::generateExtremes(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t count = (size_t)luaL_checkinteger(L, 2);
        self->generateExtremes(count);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::generateExtremes: %s", error.c_str());
}

// Ogre::SubMesh::isBuildEdgesEnabled() const -> bool  [OgreSubMesh.h:253, inline]
int SubMeshBinding::isBuildEdgesEnabled(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isBuildEdgesEnabled();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::isBuildEdgesEnabled: %s", error.c_str());
}

// Ogre::SubMesh::setBuildEdgesEnabled(bool b) -> void  [OgreSubMesh.h:254, exported]
int SubMeshBinding::setBuildEdgesEnabled(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool b = lua_toboolean(L, 2) != 0;
        self->setBuildEdgesEnabled(b);
        return 0;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::setBuildEdgesEnabled: %s", error.c_str());
}

// Ogre::SubMesh::clone(const Ogre::String & newName, Ogre::Mesh * parentMesh = 0) -> Ogre::SubMesh *  [OgreSubMesh.h:262, exported]
int SubMeshBinding::clone(lua_State* L)
{
    Ogre::SubMesh* self = SubMeshBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    std::string error;
    try
    {
        Ogre::String newName = luaL_checkstring(L, 2);
        if (argc >= 2)
        {
            Ogre::Mesh* parentMesh = lua_isnoneornil(L, 3) ? nullptr : checkObject<Ogre::Mesh>(L, 3, MeshBinding::getMetatableName());
            Ogre::SubMesh* result = self->clone(newName, parentMesh);
            pushObject<Ogre::SubMesh>(L, result, SubMeshBinding::getMetatableName());
            return 1;
        }
        Ogre::SubMesh* result = self->clone(newName);
        pushObject<Ogre::SubMesh>(L, result, SubMeshBinding::getMetatableName());
        return 1;
    }
    catch (const Ogre::Exception& e)
    {
        error = e.getFullDescription();
    }
    return luaL_error(L, "Ogre::SubMesh::clone: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 152: void _getRenderOperation(...) - internal API (underscore prefix)
  line 166: void addBoneAssignment(...) - returns unbound Ogre type Ogre::VertexBoneAssignment (tier 3)
  line 183: Ogre::SubMesh::BoneAssignmentIterator getBoneAssignmentIterator(...) - Ogre iterator type
  line 187: const Ogre::SubMesh::VertexBoneAssignmentList & getBoneAssignments(...) - unsupported return type (Ogre::SubMesh::VertexBoneAssignmentList)
  line 191: void _compileBoneAssignments(...) - internal API (underscore prefix)
  line 197: Ogre::SubMesh::AliasTextureIterator getAliasTextureIterator(...) - Ogre iterator type
*/

/*
Skipped properties needing manual binding:
  line 84: vertexData (Ogre::VertexData *) - returns unbound Ogre type Ogre::VertexData (tier 3)
  line 87: indexData (Ogre::IndexData *) - returns unbound Ogre type Ogre::IndexData (tier 3)
  line 109: blendIndexToBoneIndexMap (Ogre::SubMesh::IndexMap) - returns unbound Ogre type Ogre::SubMesh::IndexMap (tier 3)
  line 112: mLodFaceList (Ogre::SubMesh::LODFaceList) - unsupported type
  line 133: extremityPoints (Ogre::vector<Ogre::Vector3>::type) - unsupported type
*/

// Registration

int SubMeshBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.SubMesh", (void*)getInstance(L, 1));
}

void SubMeshBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", SubMeshBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "setMaterialName", SubMeshBinding::setMaterialName },
        { "getMaterialName", SubMeshBinding::getMaterialName },
        { "isMatInitialised", SubMeshBinding::isMatInitialised },
        { "clearBoneAssignments", SubMeshBinding::clearBoneAssignments },
        { "addTextureAlias", SubMeshBinding::addTextureAlias },
        { "removeTextureAlias", SubMeshBinding::removeTextureAlias },
        { "removeAllTextureAliases", SubMeshBinding::removeAllTextureAliases },
        { "hasTextureAliases", SubMeshBinding::hasTextureAliases },
        { "getTextureAliasCount", SubMeshBinding::getTextureAliasCount },
        { "updateMaterialUsingTextureAliases", SubMeshBinding::updateMaterialUsingTextureAliases },
        { "getVertexAnimationType", SubMeshBinding::getVertexAnimationType },
        { "getVertexAnimationIncludesNormals", SubMeshBinding::getVertexAnimationIncludesNormals },
        { "generateExtremes", SubMeshBinding::generateExtremes },
        { "isBuildEdgesEnabled", SubMeshBinding::isBuildEdgesEnabled },
        { "setBuildEdgesEnabled", SubMeshBinding::setBuildEdgesEnabled },
        { "clone", SubMeshBinding::clone },
        { 0, 0 }
    };

    registerClass(
        L,
        SubMeshBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, SubMeshBinding::getMetatableName());
    lua_newtable(L);
    registerGetter(L, "useSharedVertices", SubMesh_get_useSharedVertices);
    registerGetter(L, "operationType", SubMesh_get_operationType);
    registerGetter(L, "parent", SubMesh_get_parent);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    registerSetter(L, "useSharedVertices", SubMesh_set_useSharedVertices);
    registerSetter(L, "operationType", SubMesh_set_operationType);
    registerSetter(L, "parent", SubMesh_set_parent);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
