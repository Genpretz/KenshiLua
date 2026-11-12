// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class DDContainer
// Source: MyGUI_DDContainer.h class MyGUI::DDContainer
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_DDContainer.h>
#include "Bindings/MyGUI/DDContainerBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::DDContainer* DDContainerBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::DDContainer>(L, idx);
}

// Methods

// MyGUI::DDContainer::getTypeName() const -> const std::string &  [MyGUI_DDContainer.h:30, inline]
int DDContainerBinding::getTypeName(lua_State* L)
{
    MyGUI::DDContainer* self = DDContainerBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::DDContainer::getTypeName: %s", error.c_str());
}

// MyGUI::DDContainer::setNeedDragDrop(bool _value) -> void  [MyGUI_DDContainer.h:38, exported]
int DDContainerBinding::setNeedDragDrop(lua_State* L)
{
    MyGUI::DDContainer* self = DDContainerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setNeedDragDrop(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::DDContainer::setNeedDragDrop: %s", error.c_str());
}

// MyGUI::DDContainer::getNeedDragDrop() const -> bool  [MyGUI_DDContainer.h:40, exported]
int DDContainerBinding::getNeedDragDrop(lua_State* L)
{
    MyGUI::DDContainer* self = DDContainerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->getNeedDragDrop();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::DDContainer::getNeedDragDrop: %s", error.c_str());
}

// MyGUI::DDContainer::resetDrag() -> void  [MyGUI_DDContainer.h:42, exported]
int DDContainerBinding::resetDrag(lua_State* L)
{
    MyGUI::DDContainer* self = DDContainerBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->resetDrag();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::DDContainer::resetDrag: %s", error.c_str());
}

// Statics and constructors

// MyGUI::DDContainer::getClassTypeName() -> const std::string &  [MyGUI_DDContainer.h:30, inline]
int DDContainerBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::DDContainer::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::DDContainer::getClassTypeName: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 30: bool isType(...) - unsupported arg type (std::type_info)
  line 30: bool isType(...) - template method
  line 87: void _setContainerItemInfo(...) - internal API (underscore prefix)
*/

/*
Skipped properties needing manual binding:
  line 51: eventStartDrag (MyGUI::EventHandle_DDContainerPtrCDDItemInfoRefBoolRef) - event (manual on/off)
  line 59: eventRequestDrop (MyGUI::EventHandle_DDContainerPtrCDDItemInfoRefBoolRef) - event (manual on/off)
  line 67: eventDropResult (MyGUI::EventHandle_DDContainerPtrCDDItemInfoRefBool) - event (manual on/off)
  line 74: eventChangeDDState (MyGUI::EventHandle_EventHandle_DDContainerPtrDDItemState) - event (manual on/off)
  line 82: requestDragWidgetInfo (MyGUI::EventHandle_EventHandle_DDContainerPtrWidgetPtrRefIntCoordRef) - event (manual on/off)
  line 93: _eventInvalideContainer (delegates::CMultiDelegate1<MyGUI::DDContainer *>) - internal API (underscore prefix)
  line 101: eventUpdateDropState (delegates::CMultiDelegate3<MyGUI::DDContainer *, MyGUI::Widget *, const MyGUI::DDWidgetState &>) - event (manual on/off)
*/

// Registration

int DDContainerBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.DDContainer", (void*)getInstance(L, 1));
}

void DDContainerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", DDContainerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", DDContainerBinding::getTypeName },
        { "setNeedDragDrop", DDContainerBinding::setNeedDragDrop },
        { "getNeedDragDrop", DDContainerBinding::getNeedDragDrop },
        { "resetDrag", DDContainerBinding::resetDrag },
        { 0, 0 }
    };

    registerClass(
        L,
        DDContainerBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, DDContainerBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.DDContainer -> MyGUI.Widget) is wired in Register.cpp
    // setMetatableParent(L, DDContainerBinding::getMetatableName(), WidgetBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.DDContainer");
    registerStaticMethod(L, "getClassTypeName", DDContainerBinding::getClassTypeName);
    lua_pop(L, 1);
}

} // namespace KenshiLua
