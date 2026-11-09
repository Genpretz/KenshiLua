#include "pch.h"
#include "Bindings/MyGUI/GuiBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Bindings/MyGUI/EnumeratorWidgetPtrSnapshotBinding.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

int GuiBinding::getInstance(lua_State* L)
{
    if (MyGUI::Gui::getInstancePtr())
    {
        return pushObject<MyGUI::Gui>(L, MyGUI::Gui::getInstancePtr(), getMetatableName());
    }
    lua_pushnil(L);
    return 1;
}

int GuiBinding::createWidget(lua_State* L)
{
    int idx = lua_isuserdata(L, 1) ? 2 : 1;
    const char* type = luaL_checkstring(L, idx);
    auto p = MyGUIBindings::parseWidgetParams(L, idx + 1, "Default");
    MyGUIBindings::validateWidgetSkin(type, p.skin);

    if (!MyGUI::Gui::getInstancePtr())
    {
        return luaL_error(L, "MyGUI is not initialized");
    }

    MyGUI::Widget* w = nullptr;
    if (p.parent)
    {
        w = p.parent->createWidgetT(
            type, p.skin, p.left, p.top, p.width, p.height, p.align, p.name
        );
    }
    else
    {
        w = MyGUI::Gui::getInstance().createWidgetT(
            type, p.skin, p.left, p.top, p.width, p.height, p.align, p.layer, p.name
        );
    }

    if (w)
    {
        MyGUIBindings::trackLuaCreatedWidget(L, w, p.parent);
        return MyGUIBindings::pushWidget(L, w);
    }
    lua_pushnil(L);
    return 1;
}

int GuiBinding::createWidgetReal(lua_State* L)
{
    int idx = lua_isuserdata(L, 1) ? 2 : 1;
    const char* type = luaL_checkstring(L, idx);
    auto p = MyGUIBindings::parseWidgetParams(L, idx + 1, "Default", true);
    MyGUIBindings::validateWidgetSkin(type, p.skin);

    if (!MyGUI::Gui::getInstancePtr())
    {
        return luaL_error(L, "MyGUI is not initialized");
    }

    MyGUI::Widget* w = nullptr;
    if (p.parent)
    {
        w = p.parent->createWidgetRealT(
            type, p.skin, p.relLeft, p.relTop, p.relWidth, p.relHeight, p.align, p.name
        );
    }
    else
    {
        w = MyGUI::Gui::getInstance().createWidgetRealT(
            type, p.skin, p.relLeft, p.relTop, p.relWidth, p.relHeight, p.align, p.layer, p.name
        );
    }

    if (w)
    {
        MyGUIBindings::trackLuaCreatedWidget(L, w, p.parent);
        return MyGUIBindings::pushWidget(L, w);
    }
    lua_pushnil(L);
    return 1;
}

int GuiBinding::findWidget(lua_State* L)
{
    int idx = lua_isuserdata(L, 1) ? 2 : 1;
    const char* name = luaL_checkstring(L, idx);
    if (MyGUI::Gui::getInstancePtr())
    {
        MyGUI::Widget* w = MyGUI::Gui::getInstance().findWidget<MyGUI::Widget>(name, false);
        if (w) return MyGUIBindings::pushWidget(L, w);
    }
    lua_pushnil(L);
    return 1;
}

int GuiBinding::findWidgetT(lua_State* L)
{
    return findWidget(L);
}

int GuiBinding::getEnumerator(lua_State* L)
{
    MyGUI::Gui* gui = checkObject<MyGUI::Gui>(L, 1, getMetatableName());
    return MyGUIBindings::pushWidgetEnumerator(L, gui->getEnumerator());
}

int GuiBinding::destroyWidget(lua_State* L)
{
    int idx = (lua_isuserdata(L, 1) && !testObject<MyGUI::Widget>(L, 1, WidgetBinding::getMetatableName())) ? 2 : 1;
    MyGUI::Widget* w = WidgetBinding::getWidget(L, idx);
    if (w)
    {
        MyGUIBindings::cleanupWidgetRecursive(w);
        try
        {
            if (MyGUI::Gui::getInstancePtr())
            {
                MyGUI::Gui::getInstance().destroyWidget(w);
            }
        }
        catch (...)
        {
        }
    }
    return 0;
}

int GuiBinding::destroyWidgets(lua_State* L)
{
    int idx = (lua_isuserdata(L, 1) && !lua_istable(L, 1)) ? 2 : 1;
    if (lua_istable(L, idx))
    {
        int len = (int)lua_objlen(L, idx);
        for (int i = 1; i <= len; ++i)
        {
            lua_rawgeti(L, idx, i);
            MyGUI::Widget* w = MyGUIBindings::toWidget(L, -1);
            if (w)
            {
                MyGUIBindings::cleanupWidgetRecursive(w);
                try
                {
                    if (MyGUI::Gui::getInstancePtr())
                    {
                        MyGUI::Gui::getInstance().destroyWidget(w);
                    }
                }
                catch (...)
                {
                }
            }
            lua_pop(L, 1);
        }
    }
    return 0;
}

int GuiBinding::hidePointer(lua_State* L)
{
    if (MyGUI::PointerManager::getInstancePtr())
    {
        MyGUI::PointerManager::getInstance().setVisible(false);
    }
    return 0;
}

int GuiBinding::showPointer(lua_State* L)
{
    if (MyGUI::PointerManager::getInstancePtr())
    {
        MyGUI::PointerManager::getInstance().setVisible(true);
    }
    return 0;
}

int GuiBinding::isPointerVisible(lua_State* L)
{
    if (MyGUI::PointerManager::getInstancePtr())
    {
        lua_pushboolean(L, MyGUI::PointerManager::getInstance().isVisible() ? 1 : 0);
        return 1;
    }
    lua_pushboolean(L, 0);
    return 1;
}

static int Gui_tostring(lua_State* L)
{
    void** ud = (void**)lua_touserdata(L, 1);
    return genericTostringPtr(L, "MyGUI.Gui", ud ? *ud : nullptr);
}

void GuiBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__tostring", Gui_tostring },
        { "__gc", noopGc },
        { 0, 0 }
    };
    static const luaL_Reg methods[] = {
        { "getInstance",      getInstance },
        { "createWidget",     createWidget },
        { "createWidgetReal", createWidgetReal },
        { "findWidget",       findWidget },
        { "findWidgetT",      findWidgetT },
        { "getEnumerator",    getEnumerator },
        { "destroyWidget",    destroyWidget },
        { "destroyWidgets",   destroyWidgets },
        { "hidePointer",      hidePointer },
        { "showPointer",      showPointer },
        { "isPointerVisible", isPointerVisible },
        { 0, 0 }
    };
    registerClass(L, getMetatableName(), meta, methods, genericPropertyIndex, genericPropertyNewIndex);

    // Register global class table for static methods
    lua_newtable(L);
    registerStaticMethod(L, "getInstance", getInstance);
    setNestedClassTable(L, "MyGUI", "Gui");
    lua_pop(L, 1);
}

} // namespace KenshiLua
