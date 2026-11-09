// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Pose
// Source: ogre/OgrePose.h class Ogre::Pose
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgrePose.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/PoseBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::Pose* PoseBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::Pose>(L, idx, PoseBinding::getMetatableName());
}

/*
Skipped methods needing manual binding:
  line 65: const Ogre::String & getName(...) - not in allow list
  line 67: Ogre::ushort getTarget(...) - not in allow list
  line 81: bool getIncludesNormals(...) - not in allow list
  line 87: void addVertex(...) - not in allow list
  line 93: void addVertex(...) - not in allow list
  line 96: void removeVertex(...) - not in allow list
  line 99: void clearVertices(...) - not in allow list
  line 102: Ogre::Pose::ConstVertexOffsetIterator getVertexOffsetIterator(...) - not in allow list
  line 104: Ogre::Pose::VertexOffsetIterator getVertexOffsetIterator(...) - not in allow list
  line 106: const Ogre::Pose::VertexOffsetMap & getVertexOffsets(...) - not in allow list
  line 109: Ogre::Pose::ConstNormalsIterator getNormalsIterator(...) - not in allow list
  line 111: Ogre::Pose::NormalsIterator getNormalsIterator(...) - not in allow list
  line 113: const Ogre::Pose::NormalsMap & getNormals(...) - not in allow list
  line 116: const Ogre::HardwareVertexBufferSharedPtr & _getHardwareVertexBuffer(...) - internal API (underscore prefix)
  line 121: Ogre::Pose * clone(...) - not in allow list
*/

// Registration

int PoseBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.Pose", (void*)getInstance(L, 1));
}

void PoseBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", PoseBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { 0, 0 }
    };

    registerClass(
        L,
        PoseBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, PoseBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
