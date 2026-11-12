// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library MyGUI --class Canvas
// Source: MyGUI_Canvas.h class MyGUI::Canvas
// Model: tools/bindings/models/MyGUI.json
#include "pch.h"
#include <MyGUI_Canvas.h>
#include "Bindings/MyGUI/CanvasBinding.h"
#include "Bindings/MyGUI/IntCoordBinding.h"
#include "Bindings/MyGUI/IntSizeBinding.h"
#include "Bindings/MyGUI/WidgetBinding.h"
#include "Bindings/MyGUI/MyGuiTypes.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

MyGUI::Canvas* CanvasBinding::getInstance(lua_State* L, int idx)
{
    return MyGUIBindings::checkWidget<MyGUI::Canvas>(L, idx);
}

// Methods

// MyGUI::Canvas::getTypeName() const -> const std::string &  [MyGUI_Canvas.h:25, inline]
int CanvasBinding::getTypeName(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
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
    return luaL_error(L, "MyGUI::Canvas::getTypeName: %s", error.c_str());
}

// MyGUI::Canvas::createTexture(MyGUI::Canvas::TextureResizeMode _resizeMode, MyGUI::TextureUsage _usage = getDefaultTextureUsage(), MyGUI::PixelFormat _format = getDefaultTextureFormat()) -> void  [MyGUI_Canvas.h:93, exported]
static int Canvas_createTexture_0(lua_State* L, MyGUI::Canvas* self, int argc)
{
    std::string error;
    try
    {
        MyGUI::Canvas::TextureResizeMode _resizeMode = (MyGUI::Canvas::TextureResizeMode)luaL_checkinteger(L, 2);
        if (argc >= 2)
        {
            MyGUI::TextureUsage _usage = MyGUI::TextureUsage((MyGUI::TextureUsage::Enum)luaL_checkinteger(L, 3));
            self->createTexture(_resizeMode, _usage);
            return 0;
        }
        self->createTexture(_resizeMode);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::createTexture: %s", error.c_str());
}

// MyGUI::Canvas::createTexture(const MyGUI::IntSize & _size, MyGUI::Canvas::TextureResizeMode _resizeMode, MyGUI::TextureUsage _usage = getDefaultTextureUsage(), MyGUI::PixelFormat _format = getDefaultTextureFormat()) -> void  [MyGUI_Canvas.h:99, exported]
static int Canvas_createTexture_1(lua_State* L, MyGUI::Canvas* self, int argc)
{
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _size = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        MyGUI::Canvas::TextureResizeMode _resizeMode = (MyGUI::Canvas::TextureResizeMode)luaL_checkinteger(L, 3);
        if (argc >= 3)
        {
            MyGUI::TextureUsage _usage = MyGUI::TextureUsage((MyGUI::TextureUsage::Enum)luaL_checkinteger(L, 4));
            if (argc >= 4)
            {
                MyGUI::PixelFormat _format = MyGUI::PixelFormat((MyGUI::PixelFormat::Enum)luaL_checkinteger(L, 5));
                self->createTexture(_size, _resizeMode, _usage, _format);
                return 0;
            }
            self->createTexture(_size, _resizeMode, _usage);
            return 0;
        }
        self->createTexture(_size, _resizeMode);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::createTexture: %s", error.c_str());
}

// MyGUI::Canvas::createTexture(int _width, int _height, MyGUI::Canvas::TextureResizeMode _resizeMode, MyGUI::TextureUsage _usage = getDefaultTextureUsage(), MyGUI::PixelFormat _format = getDefaultTextureFormat()) -> void  [MyGUI_Canvas.h:96, exported]
static int Canvas_createTexture_2(lua_State* L, MyGUI::Canvas* self, int argc)
{
    std::string error;
    try
    {
        int _width = (int)luaL_checkinteger(L, 2);
        int _height = (int)luaL_checkinteger(L, 3);
        MyGUI::Canvas::TextureResizeMode _resizeMode = (MyGUI::Canvas::TextureResizeMode)luaL_checkinteger(L, 4);
        MyGUI::TextureUsage _usage = MyGUI::TextureUsage((MyGUI::TextureUsage::Enum)luaL_checkinteger(L, 5));
        if (argc >= 5)
        {
            MyGUI::PixelFormat _format = MyGUI::PixelFormat((MyGUI::PixelFormat::Enum)luaL_checkinteger(L, 6));
            self->createTexture(_width, _height, _resizeMode, _usage, _format);
            return 0;
        }
        self->createTexture(_width, _height, _resizeMode, _usage);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::createTexture: %s", error.c_str());
}

// Overloads: createTexture(TextureResizeMode _resizeMode, [TextureUsage _usage], [PixelFormat _format]), createTexture(IntSize _size, TextureResizeMode _resizeMode, [TextureUsage _usage], [PixelFormat _format]) and createTexture(integer _width, integer _height, TextureResizeMode _resizeMode, [TextureUsage _usage], [PixelFormat _format]).
int CanvasBinding::createTexture(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && lua_type(L, 2) == LUA_TNUMBER) return Canvas_createTexture_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Canvas_createTexture_0(L, self, argc);
    if (argc == 2 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TNUMBER) return Canvas_createTexture_1(L, self, argc);
    if (argc == 3 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER) return Canvas_createTexture_1(L, self, argc);
    if (argc == 4 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Canvas_createTexture_1(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Canvas_createTexture_2(L, self, argc);
    if (argc == 5 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER && lua_type(L, 6) == LUA_TNUMBER) return Canvas_createTexture_2(L, self, argc);
    return luaL_error(L, "MyGUI::Canvas::createTexture: no matching overload; expected createTexture(TextureResizeMode _resizeMode, [TextureUsage _usage], [PixelFormat _format]) or createTexture(IntSize _size, TextureResizeMode _resizeMode, [TextureUsage _usage], [PixelFormat _format]) or createTexture(integer _width, integer _height, TextureResizeMode _resizeMode, [TextureUsage _usage], [PixelFormat _format])");
}

// MyGUI::Canvas::destroyTexture() -> void  [MyGUI_Canvas.h:102, exported]
int CanvasBinding::destroyTexture(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->destroyTexture();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::destroyTexture: %s", error.c_str());
}

// MyGUI::Canvas::updateTexture() -> void  [MyGUI_Canvas.h:105, exported]
int CanvasBinding::updateTexture(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->updateTexture();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::updateTexture: %s", error.c_str());
}

// MyGUI::Canvas::unlock() -> void  [MyGUI_Canvas.h:111, exported]
int CanvasBinding::unlock(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        self->unlock();
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::unlock: %s", error.c_str());
}

// MyGUI::Canvas::isLocked() const -> bool  [MyGUI_Canvas.h:114, exported]
int CanvasBinding::isLocked(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isLocked();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::isLocked: %s", error.c_str());
}

// MyGUI::Canvas::getTextureRealWidth() const -> int  [MyGUI_Canvas.h:117, exported]
int CanvasBinding::getTextureRealWidth(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getTextureRealWidth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::getTextureRealWidth: %s", error.c_str());
}

// MyGUI::Canvas::getTextureRealHeight() const -> int  [MyGUI_Canvas.h:120, exported]
int CanvasBinding::getTextureRealHeight(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getTextureRealHeight();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::getTextureRealHeight: %s", error.c_str());
}

// MyGUI::Canvas::getTextureRealSize() const -> MyGUI::IntSize  [MyGUI_Canvas.h:123, exported]
int CanvasBinding::getTextureRealSize(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> result = self->getTextureRealSize();
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::getTextureRealSize: %s", error.c_str());
}

// MyGUI::Canvas::getTextureSrcWidth() const -> int  [MyGUI_Canvas.h:126, exported]
int CanvasBinding::getTextureSrcWidth(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getTextureSrcWidth();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::getTextureSrcWidth: %s", error.c_str());
}

// MyGUI::Canvas::getTextureSrcHeight() const -> int  [MyGUI_Canvas.h:129, exported]
int CanvasBinding::getTextureSrcHeight(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        int result = self->getTextureSrcHeight();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::getTextureSrcHeight: %s", error.c_str());
}

// MyGUI::Canvas::getTextureSrcSize() const -> MyGUI::IntSize  [MyGUI_Canvas.h:132, exported]
int CanvasBinding::getTextureSrcSize(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::types::TSize<int> result = self->getTextureSrcSize();
        pushValue<MyGUI::types::TSize<int> >(L, result, IntSizeBinding::getMetatableName());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::getTextureSrcSize: %s", error.c_str());
}

// MyGUI::Canvas::getTextureFormat() const -> MyGUI::PixelFormat  [MyGUI_Canvas.h:135, exported]
int CanvasBinding::getTextureFormat(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::PixelFormat result = self->getTextureFormat();
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::getTextureFormat: %s", error.c_str());
}

// MyGUI::Canvas::getTextureName() const -> const std::string &  [MyGUI_Canvas.h:138, exported]
int CanvasBinding::getTextureName(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        const std::string& result = self->getTextureName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::getTextureName: %s", error.c_str());
}

// MyGUI::Canvas::setSize(const MyGUI::IntSize & _value) -> void  [MyGUI_Canvas.h:141, exported]
static int Canvas_setSize_0(lua_State* L, MyGUI::Canvas* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TSize<int> _value = *checkObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName());
        self->setSize(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::setSize: %s", error.c_str());
}

// MyGUI::Canvas::setSize(int _width, int _height) -> void  [MyGUI_Canvas.h:146, exported]
static int Canvas_setSize_1(lua_State* L, MyGUI::Canvas* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _width = (int)luaL_checkinteger(L, 2);
        int _height = (int)luaL_checkinteger(L, 3);
        self->setSize(_width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::setSize: %s", error.c_str());
}

// Overloads: setSize(IntSize _value) and setSize(integer _width, integer _height).
int CanvasBinding::setSize(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TSize<int> >(L, 2, IntSizeBinding::getMetatableName()) != nullptr) return Canvas_setSize_0(L, self, argc);
    if (argc == 2 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER) return Canvas_setSize_1(L, self, argc);
    return luaL_error(L, "MyGUI::Canvas::setSize: no matching overload; expected setSize(IntSize _value) or setSize(integer _width, integer _height)");
}

// MyGUI::Canvas::setCoord(const MyGUI::IntCoord & _value) -> void  [MyGUI_Canvas.h:143, exported]
static int Canvas_setCoord_0(lua_State* L, MyGUI::Canvas* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        MyGUI::types::TCoord<int> _value = *checkObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName());
        self->setCoord(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::setCoord: %s", error.c_str());
}

// MyGUI::Canvas::setCoord(int _left, int _top, int _width, int _height) -> void  [MyGUI_Canvas.h:148, exported]
static int Canvas_setCoord_1(lua_State* L, MyGUI::Canvas* self, int argc)
{
    (void)argc;
    std::string error;
    try
    {
        int _left = (int)luaL_checkinteger(L, 2);
        int _top = (int)luaL_checkinteger(L, 3);
        int _width = (int)luaL_checkinteger(L, 4);
        int _height = (int)luaL_checkinteger(L, 5);
        self->setCoord(_left, _top, _width, _height);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::setCoord: %s", error.c_str());
}

// Overloads: setCoord(IntCoord _value) and setCoord(integer _left, integer _top, integer _width, integer _height).
int CanvasBinding::setCoord(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    int argc = lua_gettop(L) - 1;
    if (argc == 1 && testObject<MyGUI::types::TCoord<int> >(L, 2, IntCoordBinding::getMetatableName()) != nullptr) return Canvas_setCoord_0(L, self, argc);
    if (argc == 4 && lua_type(L, 2) == LUA_TNUMBER && lua_type(L, 3) == LUA_TNUMBER && lua_type(L, 4) == LUA_TNUMBER && lua_type(L, 5) == LUA_TNUMBER) return Canvas_setCoord_1(L, self, argc);
    return luaL_error(L, "MyGUI::Canvas::setCoord: no matching overload; expected setCoord(IntCoord _value) or setCoord(integer _left, integer _top, integer _width, integer _height)");
}

// MyGUI::Canvas::getResizeMode() const -> MyGUI::Canvas::TextureResizeMode  [MyGUI_Canvas.h:151, exported]
int CanvasBinding::getResizeMode(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Canvas::TextureResizeMode result = self->getResizeMode();
        lua_pushinteger(L, (lua_Integer)result);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::getResizeMode: %s", error.c_str());
}

// MyGUI::Canvas::setResizeMode(MyGUI::Canvas::TextureResizeMode _value) -> void  [MyGUI_Canvas.h:154, exported]
int CanvasBinding::setResizeMode(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        MyGUI::Canvas::TextureResizeMode _value = (MyGUI::Canvas::TextureResizeMode)luaL_checkinteger(L, 2);
        self->setResizeMode(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::setResizeMode: %s", error.c_str());
}

// MyGUI::Canvas::isTextureSrcSize() const -> bool  [MyGUI_Canvas.h:157, exported]
int CanvasBinding::isTextureSrcSize(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isTextureSrcSize();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::isTextureSrcSize: %s", error.c_str());
}

// MyGUI::Canvas::isTextureCreated() const -> bool  [MyGUI_Canvas.h:160, exported]
int CanvasBinding::isTextureCreated(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isTextureCreated();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::isTextureCreated: %s", error.c_str());
}

// MyGUI::Canvas::isTextureManaged() const -> bool  [MyGUI_Canvas.h:163, exported]
int CanvasBinding::isTextureManaged(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool result = self->isTextureManaged();
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::isTextureManaged: %s", error.c_str());
}

// MyGUI::Canvas::setTextureManaged(bool _value) -> void  [MyGUI_Canvas.h:169, exported]
int CanvasBinding::setTextureManaged(lua_State* L)
{
    MyGUI::Canvas* self = CanvasBinding::getInstance(L, 1);
    std::string error;
    try
    {
        bool _value = lua_toboolean(L, 2) != 0;
        self->setTextureManaged(_value);
        return 0;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::setTextureManaged: %s", error.c_str());
}

// Statics and constructors

// MyGUI::Canvas::getClassTypeName() -> const std::string &  [MyGUI_Canvas.h:25, inline]
int CanvasBinding::getClassTypeName(lua_State* L)
{
    std::string error;
    try
    {
        const std::string& result = MyGUI::Canvas::getClassTypeName();
        lua_pushlstring(L, result.c_str(), result.size());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::getClassTypeName: %s", error.c_str());
}

// MyGUI::Canvas::getDefaultTextureUsage() -> MyGUI::TextureUsage  [MyGUI_Canvas.h:172, exported]
int CanvasBinding::getDefaultTextureUsage(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::TextureUsage result = MyGUI::Canvas::getDefaultTextureUsage();
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::getDefaultTextureUsage: %s", error.c_str());
}

// MyGUI::Canvas::getDefaultTextureFormat() -> MyGUI::PixelFormat  [MyGUI_Canvas.h:175, exported]
int CanvasBinding::getDefaultTextureFormat(lua_State* L)
{
    std::string error;
    try
    {
        MyGUI::PixelFormat result = MyGUI::Canvas::getDefaultTextureFormat();
        lua_pushinteger(L, (lua_Integer)(result).getValue());
        return 1;
    }
    catch (const MyGUI::Exception& e)
    {
        error = e.what();
    }
    return luaL_error(L, "MyGUI::Canvas::getDefaultTextureFormat: %s", error.c_str());
}

/*
Skipped methods needing manual binding:
  line 24: void textureInvalidate(...) - returns unbound MyGUI type MyGUI::ITexture (tier 3)
  line 25: bool isType(...) - unsupported arg type (std::type_info)
  line 25: bool isType(...) - template method
  line 108: void * lock(...) - raw pointer argument or return
  line 166: MyGUI::ITexture * getTexture(...) - returns unbound MyGUI type MyGUI::ITexture (tier 3)
  line 93: void createTexture(...) - ambiguous overload: createTexture(TextureResizeMode _resizeMode, TextureUsage _usage, PixelFormat _format) vs createTexture(integer _width, integer _height, TextureResizeMode _resizeMode)
  line 96: void createTexture(...) - ambiguous overload: createTexture(TextureResizeMode _resizeMode, TextureUsage _usage, PixelFormat _format) vs createTexture(integer _width, integer _height, TextureResizeMode _resizeMode)
*/

/*
Skipped properties needing manual binding:
  line 182: eventPreTextureChanges (MyGUI::Canvas::EventHandle_CanvasPtr) - event (manual on/off)
  line 189: requestUpdateCanvas (MyGUI::Canvas::EventHandle_CanvasPtrEvent) - event (manual on/off)
*/

// Registration

int CanvasBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "MyGUI.Canvas", (void*)getInstance(L, 1));
}

void CanvasBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", CanvasBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "getTypeName", CanvasBinding::getTypeName },
        { "createTexture", CanvasBinding::createTexture },
        { "destroyTexture", CanvasBinding::destroyTexture },
        { "updateTexture", CanvasBinding::updateTexture },
        { "unlock", CanvasBinding::unlock },
        { "isLocked", CanvasBinding::isLocked },
        { "getTextureRealWidth", CanvasBinding::getTextureRealWidth },
        { "getTextureRealHeight", CanvasBinding::getTextureRealHeight },
        { "getTextureRealSize", CanvasBinding::getTextureRealSize },
        { "getTextureSrcWidth", CanvasBinding::getTextureSrcWidth },
        { "getTextureSrcHeight", CanvasBinding::getTextureSrcHeight },
        { "getTextureSrcSize", CanvasBinding::getTextureSrcSize },
        { "getTextureFormat", CanvasBinding::getTextureFormat },
        { "getTextureName", CanvasBinding::getTextureName },
        { "setSize", CanvasBinding::setSize },
        { "setCoord", CanvasBinding::setCoord },
        { "getResizeMode", CanvasBinding::getResizeMode },
        { "setResizeMode", CanvasBinding::setResizeMode },
        { "isTextureSrcSize", CanvasBinding::isTextureSrcSize },
        { "isTextureCreated", CanvasBinding::isTextureCreated },
        { "isTextureManaged", CanvasBinding::isTextureManaged },
        { "setTextureManaged", CanvasBinding::setTextureManaged },
        { 0, 0 }
    };

    registerClass(
        L,
        CanvasBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, CanvasBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");

    // Inheritance (MyGUI.Canvas -> MyGUI.Widget) is wired in Register.cpp
    // setMetatableParent(L, CanvasBinding::getMetatableName(), WidgetBinding::getMetatableName());
    lua_pop(L, 1);

    pushGlobalTablePath(L, "MyGUI.Canvas");
    registerStaticMethod(L, "getClassTypeName", CanvasBinding::getClassTypeName);
    registerStaticMethod(L, "getDefaultTextureUsage", CanvasBinding::getDefaultTextureUsage);
    registerStaticMethod(L, "getDefaultTextureFormat", CanvasBinding::getDefaultTextureFormat);
    lua_pop(L, 1);
}

} // namespace KenshiLua
