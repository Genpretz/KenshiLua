// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --all
// Model: tools/bindings/models/OgreLike.json
#include "pch.h"
#include "Bindings/OgreLike/FxEnumBinding.h"
#include "Lua/BindingHelpers.h"

#include <fx/Fx.h>

namespace KenshiLua
{
    // Fx.h

    void registerOgreLikeNodeTransformSpace(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "TS_LOCAL", Fx::Node::TS_LOCAL);
        setEnum(L, "TS_PARENT", Fx::Node::TS_PARENT);
        setEnum(L, "TS_WORLD", Fx::Node::TS_WORLD);

        setNestedClassTable(L, "Fx.Node", "TransformSpace");
        lua_pop(L, 1);
    }

    void registerOgreLikeRenderQueueGroup(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "RENDER_QUEUE_BACKGROUND", Fx::RENDER_QUEUE_BACKGROUND);
        setEnum(L, "RENDER_QUEUE_MAIN", Fx::RENDER_QUEUE_MAIN);
        setEnum(L, "RENDER_QUEUE_OVERLAY", Fx::RENDER_QUEUE_OVERLAY);

        setNestedClassTable(L, "Fx", "RenderQueueGroup");
        lua_pop(L, 1);
    }

    void registerOgreLikeEnumBindings(lua_State* L)
    {
        registerOgreLikeNodeTransformSpace(L);
        registerOgreLikeRenderQueueGroup(L);
    }
}
