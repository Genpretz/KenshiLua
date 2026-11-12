// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class ILayer
// Source: MyGUI_ILayer.h class MyGUI::ILayer
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_ILayer.h>
#include "Bindings/MyGUI/ILayerBinding.h"
#include "Bindings/MyGUI/IntPointBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::ILayer* ILayerBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<MyGUI::ILayer>(L, idx, ILayerBinding::getMetatableName());
}

// Methods

// MyGUI::ILayer::getTypeName() const -> const std::string &  [MyGUI_ILayer.h:24, inline]
int ILayerBinding::getTypeName(lua_State* L)
{
    MyGUI::ILayer* self = ILayerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const std::string& result = self->getTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ILayer::getTypeName: %s", error.c_str());
}

// MyGUI::ILayer::getName() const -> const std::string &  [MyGUI_ILayer.h:30, inline]
int ILayerBinding::getName(lua_State* L)
{
    MyGUI::ILayer* self = ILayerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const std::string& result = self->getName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ILayer::getName: %s", error.c_str());
}

// MyGUI::ILayer::getLayerNodeCount() const -> size_t  [MyGUI_ILayer.h:49, virtual]
int ILayerBinding::getLayerNodeCount(lua_State* L)
{
    MyGUI::ILayer* self = ILayerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        size_t result = self->getLayerNodeCount();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ILayer::getLayerNodeCount: %s", error.c_str());
}

// MyGUI::ILayer::getPosition(int _left, int _top) const -> MyGUI::IntPoint  [MyGUI_ILayer.h:57, virtual]
int ILayerBinding::getPosition(lua_State* L)
{
    MyGUI::ILayer* self = ILayerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int _left = (int)luaL_checkinteger(L, 2);
        int _top = (int)luaL_checkinteger(L, 3);
        MyGUI::types::TPoint<int> result = self->getPosition(_left, _top);
        pushValue<MyGUI::types::TPoint<int> >(L, result, IntPointBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ILayer::getPosition: %s", error.c_str());
}

// MyGUI::ILayer::getSize() const -> const MyGUI::IntSize &  [MyGUI_ILayer.h:60, virtual]
int ILayerBinding::getSize(lua_State* L)
{
    MyGUI::ILayer* self = ILayerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const MyGUI::types::TSize<int>& result = self->getSize();
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ILayer::getSize: %s", error.c_str());
}

// Statics and constructors

// MyGUI::ILayer::getClassTypeName() -> const std::string &  [MyGUI_ILayer.h:24, inline]
int ILayerBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::ILayer::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::ILayer::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 18: Type * castType(...) - template method
  line 18: const Type * castType(...) - template method
  line 18: bool isType(...) - unsupported arg type (std::type_info)
  line 18: bool isType(...) - template method
  line 21: bool isType(...) - unsupported arg type (std::type_info)
  line 21: bool isType(...) - template method
  line 24: bool isType(...) - unsupported arg type (std::type_info)
  line 24: bool isType(...) - template method
  line 27: void serialization(...) - returns unbound MyGUI type xml::ElementPtr (tier 3)
  line 28: void deserialization(...) - returns unbound MyGUI type xml::ElementPtr (tier 3)
  line 35: void setName(...) - renames a layer the game finds by name
  line 40: MyGUI::ILayerNode * createChildItemNode(...) - returns unbound MyGUI type MyGUI::ILayerNode (tier 3)
  line 41: void destroyChildItemNode(...) - returns unbound MyGUI type MyGUI::ILayerNode (tier 3)
  line 44: void upChildItemNode(...) - returns unbound MyGUI type MyGUI::ILayerNode (tier 3)
  line 47: MyGUI::EnumeratorILayerNode getEnumerator(...) - returns unbound MyGUI type MyGUI::EnumeratorILayerNode (tier 3)
  line 51: MyGUI::ILayerNode * getLayerNodeAt(...) - returns unbound MyGUI type MyGUI::ILayerNode (tier 3)
  line 54: MyGUI::ILayerItem * getLayerItemByPoint(...) - returns unbound MyGUI type MyGUI::ILayerItem (tier 3)
  line 63: void renderToTarget(...) - returns unbound MyGUI type MyGUI::IRenderTarget (tier 3)
  line 65: void resizeView(...) - the game calls it when the window resizes
*/

// Registration

int ILayerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.ILayer", (void*)getInstance(L, 1));
}

void ILayerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", ILayerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", ILayerBinding::getTypeName },
        { "getName", ILayerBinding::getName },
        { "getLayerNodeCount", ILayerBinding::getLayerNodeCount },
        { "getPosition", ILayerBinding::getPosition },
        { "getSize", ILayerBinding::getSize },
        { 0, 0 }
    };

    registerClass(
        L,
        ILayerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, ILayerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.ILayer");
    registerStaticMethod(L, "getClassTypeName", ILayerBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
