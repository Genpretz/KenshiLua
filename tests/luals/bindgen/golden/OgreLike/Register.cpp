// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library OgreLike --all
// Model: tools/bindings/models/OgreLike.json
#include "pch.h"
#include "Bindings/OgreLike/OgreLikeBindings.h"
#include "Bindings/OgreLike/FxEnumBinding.h"
#include "Bindings/OgreLike/AngleBinding.h"
#include "Bindings/OgreLike/NodeBinding.h"
#include "Bindings/OgreLike/SceneNodeBinding.h"
#include "Bindings/OgreLike/ThingBinding.h"
#include "Bindings/OgreLike/TurnBinding.h"
#include "Bindings/OgreLike/Vector3fBinding.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{
void registerManual_OgreLike(lua_State* L);
void registerManual_SceneNode(lua_State* L);

static void registerInheritance(lua_State* L)
{
    setMetatableParent(L, SceneNodeBinding::getMetatableName(), NodeBinding::getMetatableName());
}

void FxBindings::registerAll(lua_State* L)
{
    AngleBinding::registerBinding(L);
    NodeBinding::registerBinding(L);
    SceneNodeBinding::registerBinding(L);
    registerManual_SceneNode(L);
    ThingBinding::registerBinding(L);
    TurnBinding::registerBinding(L);
    Vector3fBinding::registerBinding(L);
    registerOgreLikeEnumBindings(L);
    registerInheritance(L);
    registerManual_OgreLike(L);
}
} // namespace KenshiLua
