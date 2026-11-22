#include "pch.h"
#include "Bindings/MyGUI/MyGUIEnumBinding.h"
#include "Lua/BindingHelpers.h"

#include <MyGUI.h>
#include <lua.hpp>

namespace KenshiLua
{
    // MyGUI_Align.h
    void registerMyGUIAlign(lua_State* L)
    {
        lua_createtable(L, 0, 11);

        setEnum(L, "HCenter", MyGUI::Align::HCenter);
        setEnum(L, "VCenter", MyGUI::Align::VCenter);
        setEnum(L, "Center", MyGUI::Align::Center);
        setEnum(L, "Left", MyGUI::Align::Left);
        setEnum(L, "Right", MyGUI::Align::Right);
        setEnum(L, "HStretch", MyGUI::Align::HStretch);
        setEnum(L, "Top", MyGUI::Align::Top);
        setEnum(L, "Bottom", MyGUI::Align::Bottom);
        setEnum(L, "VStretch", MyGUI::Align::VStretch);
        setEnum(L, "Stretch", MyGUI::Align::Stretch);
        setEnum(L, "Default", MyGUI::Align::Default);

        setNestedClassTable(L, "MyGUI", "Align");
        lua_pop(L, 1);
    }

    // MyGUI_WidgetStyle.h

    void registerMyGUIWidgetStyle(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "Child", MyGUI::WidgetStyle::Child);
        setEnum(L, "Overlapped", MyGUI::WidgetStyle::Overlapped);
        setEnum(L, "Popup", MyGUI::WidgetStyle::Popup);

        setNestedClassTable(L, "MyGUI", "WidgetStyle");
        lua_pop(L, 1);
    }

    // MyGUI_FlowDirection.h

    void registerMyGUIFlowDirection(lua_State* L)
    {
        lua_createtable(L, 0, 4);

        setEnum(L, "LeftToRight", MyGUI::FlowDirection::LeftToRight);
        setEnum(L, "RightToLeft", MyGUI::FlowDirection::RightToLeft);
        setEnum(L, "TopToBottom", MyGUI::FlowDirection::TopToBottom);
        setEnum(L, "BottomToTop", MyGUI::FlowDirection::BottomToTop);

        setNestedClassTable(L, "MyGUI", "FlowDirection");
        lua_pop(L, 1);
    }

    // MyGUI_MenuItemType.h

    void registerMyGUIMenuItemType(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "Normal", MyGUI::MenuItemType::Normal);
        setEnum(L, "Popup", MyGUI::MenuItemType::Popup);
        setEnum(L, "Separator", MyGUI::MenuItemType::Separator);

        setNestedClassTable(L, "MyGUI", "MenuItemType");
        lua_pop(L, 1);
    }

    // MyGUI_MouseButton.h

    void registerMyGUIMouseButton(lua_State* L)
    {
        lua_createtable(L, 0, 12);

        setEnum(L, "Left", MyGUI::MouseButton::Left);
        setEnum(L, "Right", MyGUI::MouseButton::Right);
        setEnum(L, "Middle", MyGUI::MouseButton::Middle);
        setEnum(L, "Button0", MyGUI::MouseButton::Button0);
        setEnum(L, "Button1", MyGUI::MouseButton::Button1);
        setEnum(L, "Button2", MyGUI::MouseButton::Button2);
        setEnum(L, "Button3", MyGUI::MouseButton::Button3);
        setEnum(L, "Button4", MyGUI::MouseButton::Button4);
        setEnum(L, "Button5", MyGUI::MouseButton::Button5);
        setEnum(L, "Button6", MyGUI::MouseButton::Button6);
        setEnum(L, "Button7", MyGUI::MouseButton::Button7);
        setEnum(L, "None", MyGUI::MouseButton::None);

        setNestedClassTable(L, "MyGUI", "MouseButton");
        lua_pop(L, 1);
    }

    // MyGUI_KeyCode.h

    void registerMyGUIKeyCode(lua_State* L)
    {
        lua_createtable(L, 0, 146);

        setEnum(L, "None", MyGUI::KeyCode::None);
        setEnum(L, "Escape", MyGUI::KeyCode::Escape);
        setEnum(L, "One", MyGUI::KeyCode::One);
        setEnum(L, "Two", MyGUI::KeyCode::Two);
        setEnum(L, "Three", MyGUI::KeyCode::Three);
        setEnum(L, "Four", MyGUI::KeyCode::Four);
        setEnum(L, "Five", MyGUI::KeyCode::Five);
        setEnum(L, "Six", MyGUI::KeyCode::Six);
        setEnum(L, "Seven", MyGUI::KeyCode::Seven);
        setEnum(L, "Eight", MyGUI::KeyCode::Eight);
        setEnum(L, "Nine", MyGUI::KeyCode::Nine);
        setEnum(L, "Zero", MyGUI::KeyCode::Zero);
        setEnum(L, "Minus", MyGUI::KeyCode::Minus);
        setEnum(L, "Equals", MyGUI::KeyCode::Equals);
        setEnum(L, "Backspace", MyGUI::KeyCode::Backspace);
        setEnum(L, "Tab", MyGUI::KeyCode::Tab);
        setEnum(L, "Q", MyGUI::KeyCode::Q);
        setEnum(L, "W", MyGUI::KeyCode::W);
        setEnum(L, "E", MyGUI::KeyCode::E);
        setEnum(L, "R", MyGUI::KeyCode::R);
        setEnum(L, "T", MyGUI::KeyCode::T);
        setEnum(L, "Y", MyGUI::KeyCode::Y);
        setEnum(L, "U", MyGUI::KeyCode::U);
        setEnum(L, "I", MyGUI::KeyCode::I);
        setEnum(L, "O", MyGUI::KeyCode::O);
        setEnum(L, "P", MyGUI::KeyCode::P);
        setEnum(L, "LeftBracket", MyGUI::KeyCode::LeftBracket);
        setEnum(L, "RightBracket", MyGUI::KeyCode::RightBracket);
        setEnum(L, "Return", MyGUI::KeyCode::Return);
        setEnum(L, "LeftControl", MyGUI::KeyCode::LeftControl);
        setEnum(L, "A", MyGUI::KeyCode::A);
        setEnum(L, "S", MyGUI::KeyCode::S);
        setEnum(L, "D", MyGUI::KeyCode::D);
        setEnum(L, "F", MyGUI::KeyCode::F);
        setEnum(L, "G", MyGUI::KeyCode::G);
        setEnum(L, "H", MyGUI::KeyCode::H);
        setEnum(L, "J", MyGUI::KeyCode::J);
        setEnum(L, "K", MyGUI::KeyCode::K);
        setEnum(L, "L", MyGUI::KeyCode::L);
        setEnum(L, "Semicolon", MyGUI::KeyCode::Semicolon);
        setEnum(L, "Apostrophe", MyGUI::KeyCode::Apostrophe);
        setEnum(L, "Grave", MyGUI::KeyCode::Grave);
        setEnum(L, "LeftShift", MyGUI::KeyCode::LeftShift);
        setEnum(L, "Backslash", MyGUI::KeyCode::Backslash);
        setEnum(L, "Z", MyGUI::KeyCode::Z);
        setEnum(L, "X", MyGUI::KeyCode::X);
        setEnum(L, "C", MyGUI::KeyCode::C);
        setEnum(L, "V", MyGUI::KeyCode::V);
        setEnum(L, "B", MyGUI::KeyCode::B);
        setEnum(L, "N", MyGUI::KeyCode::N);
        setEnum(L, "M", MyGUI::KeyCode::M);
        setEnum(L, "Comma", MyGUI::KeyCode::Comma);
        setEnum(L, "Period", MyGUI::KeyCode::Period);
        setEnum(L, "Slash", MyGUI::KeyCode::Slash);
        setEnum(L, "RightShift", MyGUI::KeyCode::RightShift);
        setEnum(L, "Multiply", MyGUI::KeyCode::Multiply);
        setEnum(L, "LeftAlt", MyGUI::KeyCode::LeftAlt);
        setEnum(L, "Space", MyGUI::KeyCode::Space);
        setEnum(L, "Capital", MyGUI::KeyCode::Capital);
        setEnum(L, "F1", MyGUI::KeyCode::F1);
        setEnum(L, "F2", MyGUI::KeyCode::F2);
        setEnum(L, "F3", MyGUI::KeyCode::F3);
        setEnum(L, "F4", MyGUI::KeyCode::F4);
        setEnum(L, "F5", MyGUI::KeyCode::F5);
        setEnum(L, "F6", MyGUI::KeyCode::F6);
        setEnum(L, "F7", MyGUI::KeyCode::F7);
        setEnum(L, "F8", MyGUI::KeyCode::F8);
        setEnum(L, "F9", MyGUI::KeyCode::F9);
        setEnum(L, "F10", MyGUI::KeyCode::F10);
        setEnum(L, "NumLock", MyGUI::KeyCode::NumLock);
        setEnum(L, "ScrollLock", MyGUI::KeyCode::ScrollLock);
        setEnum(L, "Numpad7", MyGUI::KeyCode::Numpad7);
        setEnum(L, "Numpad8", MyGUI::KeyCode::Numpad8);
        setEnum(L, "Numpad9", MyGUI::KeyCode::Numpad9);
        setEnum(L, "Subtract", MyGUI::KeyCode::Subtract);
        setEnum(L, "Numpad4", MyGUI::KeyCode::Numpad4);
        setEnum(L, "Numpad5", MyGUI::KeyCode::Numpad5);
        setEnum(L, "Numpad6", MyGUI::KeyCode::Numpad6);
        setEnum(L, "Add", MyGUI::KeyCode::Add);
        setEnum(L, "Numpad1", MyGUI::KeyCode::Numpad1);
        setEnum(L, "Numpad2", MyGUI::KeyCode::Numpad2);
        setEnum(L, "Numpad3", MyGUI::KeyCode::Numpad3);
        setEnum(L, "Numpad0", MyGUI::KeyCode::Numpad0);
        setEnum(L, "Decimal", MyGUI::KeyCode::Decimal);
        setEnum(L, "OEM_102", MyGUI::KeyCode::OEM_102);
        setEnum(L, "F11", MyGUI::KeyCode::F11);
        setEnum(L, "F12", MyGUI::KeyCode::F12);
        setEnum(L, "F13", MyGUI::KeyCode::F13);
        setEnum(L, "F14", MyGUI::KeyCode::F14);
        setEnum(L, "F15", MyGUI::KeyCode::F15);
        setEnum(L, "Kana", MyGUI::KeyCode::Kana);
        setEnum(L, "ABNT_C1", MyGUI::KeyCode::ABNT_C1);
        setEnum(L, "Convert", MyGUI::KeyCode::Convert);
        setEnum(L, "NoConvert", MyGUI::KeyCode::NoConvert);
        setEnum(L, "Yen", MyGUI::KeyCode::Yen);
        setEnum(L, "ABNT_C2", MyGUI::KeyCode::ABNT_C2);
        setEnum(L, "NumpadEquals", MyGUI::KeyCode::NumpadEquals);
        setEnum(L, "PrevTrack", MyGUI::KeyCode::PrevTrack);
        setEnum(L, "At", MyGUI::KeyCode::At);
        setEnum(L, "Colon", MyGUI::KeyCode::Colon);
        setEnum(L, "Underline", MyGUI::KeyCode::Underline);
        setEnum(L, "Kanji", MyGUI::KeyCode::Kanji);
        setEnum(L, "Stop", MyGUI::KeyCode::Stop);
        setEnum(L, "AX", MyGUI::KeyCode::AX);
        setEnum(L, "Unlabeled", MyGUI::KeyCode::Unlabeled);
        setEnum(L, "NextTrack", MyGUI::KeyCode::NextTrack);
        setEnum(L, "NumpadEnter", MyGUI::KeyCode::NumpadEnter);
        setEnum(L, "RightControl", MyGUI::KeyCode::RightControl);
        setEnum(L, "Mute", MyGUI::KeyCode::Mute);
        setEnum(L, "Calculator", MyGUI::KeyCode::Calculator);
        setEnum(L, "PlayPause", MyGUI::KeyCode::PlayPause);
        setEnum(L, "MediaStop", MyGUI::KeyCode::MediaStop);
        setEnum(L, "VolumeDown", MyGUI::KeyCode::VolumeDown);
        setEnum(L, "VolumeUp", MyGUI::KeyCode::VolumeUp);
        setEnum(L, "WebHome", MyGUI::KeyCode::WebHome);
        setEnum(L, "NumpadComma", MyGUI::KeyCode::NumpadComma);
        setEnum(L, "Divide", MyGUI::KeyCode::Divide);
        setEnum(L, "SysRq", MyGUI::KeyCode::SysRq);
        setEnum(L, "RightAlt", MyGUI::KeyCode::RightAlt);
        setEnum(L, "Pause", MyGUI::KeyCode::Pause);
        setEnum(L, "Home", MyGUI::KeyCode::Home);
        setEnum(L, "ArrowUp", MyGUI::KeyCode::ArrowUp);
        setEnum(L, "PageUp", MyGUI::KeyCode::PageUp);
        setEnum(L, "ArrowLeft", MyGUI::KeyCode::ArrowLeft);
        setEnum(L, "ArrowRight", MyGUI::KeyCode::ArrowRight);
        setEnum(L, "End", MyGUI::KeyCode::End);
        setEnum(L, "ArrowDown", MyGUI::KeyCode::ArrowDown);
        setEnum(L, "PageDown", MyGUI::KeyCode::PageDown);
        setEnum(L, "Insert", MyGUI::KeyCode::Insert);
        setEnum(L, "Delete", MyGUI::KeyCode::Delete);
        setEnum(L, "LeftWindows", MyGUI::KeyCode::LeftWindows);
        setEnum(L, "RightWindow", MyGUI::KeyCode::RightWindow);
        setEnum(L, "RightWindows", MyGUI::KeyCode::RightWindows);
        setEnum(L, "AppMenu", MyGUI::KeyCode::AppMenu);
        setEnum(L, "Power", MyGUI::KeyCode::Power);
        setEnum(L, "Sleep", MyGUI::KeyCode::Sleep);
        setEnum(L, "Wake", MyGUI::KeyCode::Wake);
        setEnum(L, "WebSearch", MyGUI::KeyCode::WebSearch);
        setEnum(L, "WebFavorites", MyGUI::KeyCode::WebFavorites);
        setEnum(L, "WebRefresh", MyGUI::KeyCode::WebRefresh);
        setEnum(L, "WebStop", MyGUI::KeyCode::WebStop);
        setEnum(L, "WebForward", MyGUI::KeyCode::WebForward);
        setEnum(L, "WebBack", MyGUI::KeyCode::WebBack);
        setEnum(L, "MyComputer", MyGUI::KeyCode::MyComputer);
        setEnum(L, "Mail", MyGUI::KeyCode::Mail);
        setEnum(L, "MediaSelect", MyGUI::KeyCode::MediaSelect);

        setNestedClassTable(L, "MyGUI", "KeyCode");
        lua_pop(L, 1);
    }

    // MyGUI_ResizingPolicy.h

    void registerMyGUIResizingPolicy(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "Auto", MyGUI::ResizingPolicy::Auto);
        setEnum(L, "Fixed", MyGUI::ResizingPolicy::Fixed);
        setEnum(L, "Fill", MyGUI::ResizingPolicy::Fill);

        setNestedClassTable(L, "MyGUI", "ResizingPolicy");
        lua_pop(L, 1);
    }

    // MyGUI_DDItemInfo.h

    void registerMyGUIDDItemState(lua_State* L)
    {
        lua_createtable(L, 0, 6);

        setEnum(L, "None", MyGUI::DDItemState::None);
        setEnum(L, "Start", MyGUI::DDItemState::Start);
        setEnum(L, "End", MyGUI::DDItemState::End);
        setEnum(L, "Miss", MyGUI::DDItemState::Miss);
        setEnum(L, "Accept", MyGUI::DDItemState::Accept);
        setEnum(L, "Refuse", MyGUI::DDItemState::Refuse);

        setNestedClassTable(L, "MyGUI", "DDItemState");
        lua_pop(L, 1);
    }

    // MyGUI_LogLevel.h

    void registerMyGUILogLevel(lua_State* L)
    {
        lua_createtable(L, 0, 4);

        setEnum(L, "Info", MyGUI::LogLevel::Info);
        setEnum(L, "Warning", MyGUI::LogLevel::Warning);
        setEnum(L, "Error", MyGUI::LogLevel::Error);
        setEnum(L, "Critical", MyGUI::LogLevel::Critical);

        setNestedClassTable(L, "MyGUI", "LogLevel");
        lua_pop(L, 1);
    }

    // MyGUI_RenderFormat.h

    void registerMyGUIPixelFormat(lua_State* L)
    {
        lua_createtable(L, 0, 5);

        setEnum(L, "Unknow", MyGUI::PixelFormat::Unknow);
        setEnum(L, "L8", MyGUI::PixelFormat::L8);
        setEnum(L, "L8A8", MyGUI::PixelFormat::L8A8);
        setEnum(L, "R8G8B8", MyGUI::PixelFormat::R8G8B8);
        setEnum(L, "R8G8B8A8", MyGUI::PixelFormat::R8G8B8A8);

        setNestedClassTable(L, "MyGUI", "PixelFormat");
        lua_pop(L, 1);
    }

    void registerMyGUITextureUsage(lua_State* L)
    {
        lua_createtable(L, 0, 7);

        setEnum(L, "Default", MyGUI::TextureUsage::Default);
        setEnum(L, "Static", MyGUI::TextureUsage::Static);
        setEnum(L, "Dynamic", MyGUI::TextureUsage::Dynamic);
        setEnum(L, "Stream", MyGUI::TextureUsage::Stream);
        setEnum(L, "Read", MyGUI::TextureUsage::Read);
        setEnum(L, "Write", MyGUI::TextureUsage::Write);
        setEnum(L, "RenderTarget", MyGUI::TextureUsage::RenderTarget);

        setNestedClassTable(L, "MyGUI", "TextureUsage");
        lua_pop(L, 1);
    }

    void registerMyGUIVertexColourType(lua_State* L)
    {
        lua_createtable(L, 0, 2);

        setEnum(L, "ColourARGB", MyGUI::VertexColourType::ColourARGB);
        setEnum(L, "ColourABGR", MyGUI::VertexColourType::ColourABGR);

        setNestedClassTable(L, "MyGUI", "VertexColourType");
        lua_pop(L, 1);
    }

    // MyGUI_Canvas.h

    void registerMyGUICanvasTextureResizeMode(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "TRM_PT_CONST_SIZE", MyGUI::Canvas::TRM_PT_CONST_SIZE);
        setEnum(L, "TRM_PT_VIEW_REQUESTED", MyGUI::Canvas::TRM_PT_VIEW_REQUESTED);
        setEnum(L, "TRM_PT_VIEW_ALL", MyGUI::Canvas::TRM_PT_VIEW_ALL);

        setNestedClassTable(L, "MyGUI.Canvas", "TextureResizeMode");
        lua_pop(L, 1);
    }

    void registerMyGUIEnumBindings(lua_State* L)
    {
        registerMyGUIAlign(L);
        registerMyGUIWidgetStyle(L);
        registerMyGUIFlowDirection(L);
        registerMyGUIMenuItemType(L);
        registerMyGUIMouseButton(L);
        registerMyGUIKeyCode(L);
        registerMyGUIResizingPolicy(L);
        registerMyGUIDDItemState(L);
        registerMyGUILogLevel(L);
        registerMyGUIPixelFormat(L);
        registerMyGUITextureUsage(L);
        registerMyGUIVertexColourType(L);
        registerMyGUICanvasTextureResizeMode(L);
    }
}

