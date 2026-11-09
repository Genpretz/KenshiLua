// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class RenderQueue
// Source: ogre/OgreRenderQueue.h class Ogre::RenderQueue
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreRenderQueue.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/RenderQueueBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::RenderQueue* RenderQueueBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::RenderQueue>(L, idx, RenderQueueBinding::getMetatableName());
}

/*
Skipped methods needing manual binding:
  line 151: void clear(...) - not in allow list
  line 158: Ogre::RenderQueueGroup * getQueueGroup(...) - not in allow list
  line 182: void addRenderable(...) - not in allow list
  line 201: void addRenderable(...) - not in allow list
  line 215: void addRenderable(...) - not in allow list
  line 220: Ogre::uint8 getDefaultQueueGroup(...) - not in allow list
  line 226: void setDefaultRenderablePriority(...) - not in allow list
  line 231: Ogre::ushort getDefaultRenderablePriority(...) - not in allow list
  line 237: void setDefaultQueueGroup(...) - not in allow list
  line 240: Ogre::RenderQueue::QueueGroupIterator _getQueueGroupIterator(...) - internal API (underscore prefix)
  line 241: Ogre::RenderQueue::ConstQueueGroupIterator _getQueueGroupIterator(...) - internal API (underscore prefix)
  line 247: void setSplitNoShadowPasses(...) - not in allow list
  line 253: bool getSplitNoShadowPasses(...) - not in allow list
  line 260: void setRenderableListener(...) - not in allow list
  line 263: Ogre::RenderQueue::RenderableListener * getRenderableListener(...) - not in allow list
  line 268: void merge(...) - not in allow list
*/

// Registration

int RenderQueueBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.RenderQueue", (void*)getInstance(L, 1));
}

void RenderQueueBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", RenderQueueBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { 0, 0 }
    };

    registerClass(
        L,
        RenderQueueBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, RenderQueueBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
