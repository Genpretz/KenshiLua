# generate_mygui_reference.py

"""Generate a dedicated markdown reference for MyGUI Lua bindings.

This script scans `src/Bindings/MyGUI/*.cpp` and `src/Bindings/MyGUI/*.h` to extract:
- Global `MyGUI` table functions (creation helpers, layouts, pointers, clipboards)
- Core types (IntPoint, IntSize, IntCoord, IntRect, FloatPoint, FloatSize, FloatCoord, FloatRect, Colour)
- Base Widget class and its complete property/method set
- All specialized Widget classes with inheritance hierarchy
- Manager singletons (Gui, InputManager, PointerManager, ClipboardManager, LayoutManager, LayerManager, RenderManager, SkinManager)
- Event callbacks system with event names and handler signatures
- Global Enums (Align, WidgetStyle, FlowDirection, MenuItemType, MouseButton, KeyCode, ResizingPolicy)

Output: `docs/MyGUIReference.md`
"""

import os
import json
import re
import pathlib

PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
MYGUI_DIR = PROJECT_ROOT / "src" / "Bindings" / "MyGUI"
MYGUI_ENUM_BINDING = MYGUI_DIR / "MyGUIEnumBinding.cpp"
BASE_LAYOUT_BINDING = PROJECT_ROOT / "src" / "Bindings" / "Kenshi" / "Gui" / "BaseLayoutBinding.cpp"
DOCS_DIR = PROJECT_ROOT / "docs"
DOCS_DIR.mkdir(parents=True, exist_ok=True)

def strip_cpp_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.DOTALL)
    text = re.sub(r"//.*", "", text)
    return text

def find_function_body(content: str, marker: str) -> str:
    idx = 0
    while True:
        idx = content.find(marker, idx)
        if idx == -1:
            return ""
        end_idx = idx + len(marker)
        if end_idx < len(content) and (content[end_idx].isalnum() or content[end_idx] == '_'):
            idx = end_idx
            continue
        if idx > 0 and (content[idx-1].isalnum() or content[idx-1] == '_'):
            idx = end_idx
            continue
        break
        
    brace_start = content.find('{', idx)
    if brace_start == -1:
        return ""
    brace_count = 1
    i = brace_start + 1
    while i < len(content) and brace_count > 0:
        if content[i] == '{':
            brace_count += 1
        elif content[i] == '}':
            brace_count -= 1
        i += 1
    return content[brace_start:i]

def extract_args_from_body(body: str, is_static: bool = False):
    if not body:
        return []
    indices = {}
    base_idx = 1 if is_static else 2
    
    for m in re.finditer(r"\bread(Vector2|Vector3|Vector4|Quaternion|IntPoint|IntSize|IntCoord|IntRect|FloatPoint|FloatSize|FloatCoord|FloatRect|Colour|Align)\s*\(\s*L\s*,\s*(\d+)\s*,\s*([\w_]+)\)", body):
        type_name = m.group(1)
        idx = int(m.group(2))
        var = m.group(3)
        if idx >= base_idx:
            indices[idx] = {"name": var, "type": type_name}
            
    for m in re.finditer(r"\b([\w_]+)\s*=\s*[^;]*?\b(?:lua[lL]?_check(\w+)|lua[lL]?_opt(\w+)|lua[lL]?_to(\w+)|checkObject\s*<\s*([\w:*&\s<>]+)\s*>|read(\w+))\b[^;]*?\(\s*L\s*,\s*(\d+)", body):
        var = m.group(1)
        check_type = m.group(2) or m.group(3) or m.group(4)
        check_obj_type = m.group(5)
        read_type = m.group(6)
        idx = int(m.group(7))
        
        if idx >= base_idx and idx not in indices:
            if check_obj_type:
                t = check_obj_type.strip().replace("MyGUI::", "")
            elif read_type:
                t = read_type
            elif check_type:
                t = check_type.lower()
                if t in ("integer", "number", "string", "boolean"):
                    t = t
                else:
                    t = check_type
            else:
                t = "any"
            indices[idx] = {"name": var, "type": t}

    for m in re.finditer(r"\b(?:lua[lL]?_check(\w+)|lua[lL]?_opt(\w+)|lua[lL]?_to(\w+)|checkObject\s*<\s*([\w:*&\s<>]+)\s*>|read(\w+))\b[^;]*?\(\s*L\s*,\s*(\d+)", body):
        check_type = m.group(1) or m.group(2) or m.group(3)
        check_obj_type = m.group(4)
        read_type = m.group(5)
        idx = int(m.group(6))
        
        if idx >= base_idx and idx not in indices:
            if check_obj_type:
                t = check_obj_type.strip().replace("MyGUI::", "")
            elif read_type:
                t = read_type
            elif check_type:
                t = check_type.lower()
            else:
                t = "any"
            indices[idx] = {"name": f"arg{idx - base_idx + 1}", "type": t}
            
    sorted_args = []
    for idx in sorted(indices.keys()):
        sorted_args.append(indices[idx])
        
    return sorted_args

def extract_return_type_from_body(body: str) -> str:
    if not body:
        return "void"
    if "return MyGUIBindings::pushWidget(L," in body or "return pushWidget(L," in body:
        return "Widget"
    m = re.search(r"return\s+pushObject(?:T)?\s*<\s*([\w:*&\s<>]+)\s*>\s*\(", body)
    if m:
        return m.group(1).strip().replace("MyGUI::", "")
    m = re.search(r"return\s+pushValue\s*<\s*([\w:*&\s<>]+)\s*>\s*\(", body)
    if m:
        return m.group(1).strip().replace("MyGUI::", "")
    if re.search(r"lua_pushstring\s*\(", body):
        return "string"
    if re.search(r"lua_pushinteger\s*\(", body) or re.search(r"lua_pushnumber\s*\(", body):
        ret_m = re.search(r"return\s+(\d+);", body)
        count = int(ret_m.group(1)) if ret_m else 1
        if count == 1:
            return "number" if "lua_pushnumber" in body else "integer"
        elif count == 2:
            return "integer, integer"
        elif count == 4:
            return "integer, integer, integer, integer"
    if re.search(r"lua_pushboolean\s*\(", body):
        return "boolean"
    if re.search(r"return\s+0;", body):
        return "void"
    return "void"

def make_anchor(name: str) -> str:
    slug = name.lower().replace(" ", "-")
    slug = re.sub(r'[^a-z0-9\-_:]', '', slug)
    return slug

def escape_table_cell(text: str) -> str:
    if not text:
        return ""
    cleaned = re.sub(r'[\r\n]+', ' ', str(text)).strip()
    return re.sub(r'(?<!\\)\|', r'\|', cleaned)

# Manual dictionary of well-documented properties for MyGUI classes
KNOWN_PROPERTIES = {
    "Widget": [
        ("caption", "string", "RW", "w.caption = 'Title'"),
        ("visible", "boolean", "RW", "w.visible = true"),
        ("enabled", "boolean", "RW", "w.enabled = false"),
        ("alpha", "number", "RW", "w.alpha = 0.85"),
        ("align", "Align", "RW", "w.align = MyGUI.Align.Center"),
        ("position", "IntPoint", "RW", "w.position = MyGUI.IntPoint(100, 50)"),
        ("size", "IntSize", "RW", "w.size = MyGUI.IntSize(200, 100)"),
        ("coord", "IntCoord", "RW", "w.coord = MyGUI.IntCoord(10, 10, 300, 200)"),
        ("pointer", "string", "RW", "w.pointer = 'hand'"),
        ("depth", "integer", "RW", "w.depth = 10"),
        ("needKeyFocus", "boolean", "RW", "w.needKeyFocus = true"),
        ("needMouseFocus", "boolean", "RW", "w.needMouseFocus = true"),
        ("inheritsAlpha", "boolean", "RW", "w.inheritsAlpha = true"),
        ("inheritsPick", "boolean", "RW", "w.inheritsPick = false"),
        ("maskPick", "boolean", "RW", "w.maskPick = false"),
        ("widgetStyle", "WidgetStyle", "RW", "w.widgetStyle = MyGUI.WidgetStyle.Popup"),
        ("name", "string", "R", "local name = w.name"),
        ("type", "string", "R", "local typeName = w.type"),
        ("layerName", "string", "R", "local layer = w.layerName"),
        ("parent", "Widget", "R", "local parent = w.parent"),
        ("rootWidget", "Widget", "R", "local root = w.rootWidget"),
        ("childCount", "integer", "R", "local count = w.childCount"),
    ],
    "Button": [
        ("stateSelected", "boolean", "RW", "btn.stateSelected = true"),
        ("selected", "boolean", "RW", "btn.selected = true"),
    ],
    "TextBox": [
        ("caption", "string", "RW", "tb.caption = 'Hello World'"),
        ("text", "string", "RW", "tb.text = 'Hello World'"),
        ("textShadow", "boolean", "RW", "tb.textShadow = true"),
        ("textShadowColour", "Colour", "RW", "tb.textShadowColour = MyGUI.Colour(0, 0, 0, 1)"),
        ("textColour", "Colour", "RW", "tb.textColour = MyGUI.Colour(1, 1, 1, 1)"),
    ],
    "EditBox": [
        ("overflowToTheLeft", "boolean", "RW", "eb.overflowToTheLeft = false"),
        ("maxTextLength", "integer", "RW", "eb.maxTextLength = 128"),
        ("readOnly", "boolean", "RW", "eb.readOnly = true"),
        ("multiLine", "boolean", "RW", "eb.multiLine = true"),
        ("password", "boolean", "RW", "eb.password = false"),
        ("wordWrap", "boolean", "RW", "eb.wordWrap = true"),
        ("cursorPosition", "integer", "RW", "eb.cursorPosition = 0"),
    ],
    "Window": [
        ("autoAlpha", "boolean", "RW", "win.autoAlpha = true"),
        ("minSize", "IntSize", "RW", "win.minSize = MyGUI.IntSize(100, 100)"),
        ("maxSize", "IntSize", "RW", "win.maxSize = MyGUI.IntSize(800, 600)"),
    ],
    "ListBox": [
        ("itemCount", "integer", "R", "local count = lb.itemCount"),
        ("indexSelected", "integer", "RW", "lb.indexSelected = 0"),
    ],
    "ComboBox": [
        ("itemCount", "integer", "R", "local count = cb.itemCount"),
        ("indexSelected", "integer", "RW", "cb.indexSelected = 0"),
        ("comboModeDrop", "boolean", "RW", "cb.comboModeDrop = true"),
    ],
    "MultiListBox": [
        ("columnCount", "integer", "R", "local cols = mlb.columnCount"),
        ("itemCount", "integer", "R", "local items = mlb.itemCount"),
        ("indexSelected", "integer", "RW", "mlb.indexSelected = 0"),
    ],
    "ScrollBar": [
        ("scrollRange", "integer", "RW", "sb.scrollRange = 100"),
        ("scrollPosition", "integer", "RW", "sb.scrollPosition = 25"),
        ("scrollPage", "integer", "RW", "sb.scrollPage = 10"),
        ("viewPage", "integer", "RW", "sb.viewPage = 20"),
    ],
    "ProgressBar": [
        ("progressRange", "integer", "RW", "pb.progressRange = 100"),
        ("progressPosition", "integer", "RW", "pb.progressPosition = 50"),
        ("progressAutoTrack", "boolean", "RW", "pb.progressAutoTrack = true"),
        ("flowDirection", "FlowDirection", "RW", "pb.flowDirection = MyGUI.FlowDirection.LeftToRight"),
    ],
    "TabControl": [
        ("itemCount", "integer", "R", "local count = tc.itemCount"),
        ("indexSelected", "integer", "RW", "tc.indexSelected = 0"),
        ("buttonAutoWidth", "boolean", "RW", "tc.buttonAutoWidth = true"),
    ],
    "MenuItem": [
        ("itemId", "string", "RW", "mi.itemId = 'FILE_OPEN'"),
        ("itemType", "MenuItemType", "RW", "mi.itemType = MyGUI.MenuItemType.Normal"),
        ("itemIndex", "integer", "R", "local idx = mi.itemIndex"),
    ],
}

GLOBAL_SIGNATURE_OVERRIDES = {
    "createWidget": ([{"name": "type", "type": "string"}, {"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "align", "type": "Align"}, {"name": "layer", "type": "string"}, {"name": "name", "type": "string"}], "Widget"),
    "createWidgetReal": ([{"name": "type", "type": "string"}, {"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "align", "type": "Align"}, {"name": "layer", "type": "string"}, {"name": "name", "type": "string"}], "Widget"),
    "createButton": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "Button"),
    "createButtonReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "Button"),
    "createWindow": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "layer", "type": "string"}], "Window"),
    "createWindowReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "layer", "type": "string"}], "Window"),
    "createTextBox": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "TextBox"),
    "createTextBoxReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "TextBox"),
    "createEditBox": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "EditBox"),
    "createEditBoxReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "EditBox"),
    "createListBox": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "ListBox"),
    "createListBoxReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "ListBox"),
    "createComboBox": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "ComboBox"),
    "createComboBoxReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "ComboBox"),
    "createTabControl": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "TabControl"),
    "createTabControlReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "TabControl"),
    "createMultiListBox": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "MultiListBox"),
    "createMultiListBoxReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "MultiListBox"),
    "createScrollBar": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "ScrollBar"),
    "createScrollBarReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "ScrollBar"),
    "createScrollView": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "ScrollView"),
    "createScrollViewReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "ScrollView"),
    "createProgressBar": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "ProgressBar"),
    "createProgressBarReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "ProgressBar"),
    "createImageBox": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "ImageBox"),
    "createImageBoxReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "ImageBox"),
    "createItemBox": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "ItemBox"),
    "createItemBoxReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "ItemBox"),
    "createDDContainer": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "DDContainer"),
    "createDDContainerReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "DDContainer"),
    "createCanvas": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "Canvas"),
    "createCanvasReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "Canvas"),
    "createMenuBar": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "MenuBar"),
    "createMenuBarReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "MenuBar"),
    "createPopupMenu": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "PopupMenu"),
    "createPopupMenuReal": ([{"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "name", "type": "string"}, {"name": "parentOrLayer", "type": "string or Widget"}], "PopupMenu"),
    "findWidget": ([{"name": "name", "type": "string"}], "Widget"),
    "findWidgetT": ([{"name": "name", "type": "string"}], "Widget"),
    "destroyWidget": ([{"name": "widget", "type": "Widget"}], "void"),
    "destroyWidgets": ([{"name": "prefix", "type": "string"}], "void"),
    "hidePointer": ([], "void"),
    "showPointer": ([], "void"),
    "isPointerVisible": ([], "boolean"),
    "setPointer": ([{"name": "pointerName", "type": "string"}], "void"),
    "clearPointer": ([], "void"),
    "getMousePosition": ([], "integer, integer"),
    "loadLayout": ([{"name": "filename", "type": "string"}, {"name": "prefix", "type": "string"}], "table"),
    "unloadLayout": ([{"name": "layoutWidgets", "type": "table"}], "void"),
    "getViewSize": ([], "integer, integer"),
    "getViewWidth": ([], "integer"),
    "getViewHeight": ([], "integer"),
    "setClipboardText": ([{"name": "text", "type": "string"}, {"name": "type", "type": "string"}], "void"),
    "getClipboardText": ([{"name": "type", "type": "string"}], "string"),
    "isSkinExist": ([{"name": "skinName", "type": "string"}], "boolean"),
    "getDefaultSkin": ([{"name": "widgetType", "type": "string"}], "string"),
    "setDefaultSkin": ([{"name": "widgetType", "type": "string"}, {"name": "skinName", "type": "string"}], "void"),
    "upLayerItem": ([{"name": "widget", "type": "Widget"}], "void"),
    "bringToFront": ([{"name": "widget", "type": "Widget"}], "void"),
}

CLASS_METHOD_OVERRIDES = {
    "SkinManager.isExist": ([{"name": "skinName", "type": "string"}], "boolean"),
    "SkinManager.getDefaultSkin": ([], "string"),
    "SkinManager.setDefaultSkin": ([{"name": "skinName", "type": "string"}], "void"),
    "LayoutManager.loadLayout": ([{"name": "filename", "type": "string"}, {"name": "prefix", "type": "string"}, {"name": "parent", "type": "Widget"}], "table"),
    "LayoutManager.unloadLayout": ([{"name": "layoutWidgets", "type": "table"}], "void"),
    "PointerManager.setPointer": ([{"name": "name", "type": "string"}], "void"),
    "PointerManager.setVisible": ([{"name": "visible", "type": "boolean"}], "void"),
    "PointerManager.isVisible": ([], "boolean"),
    "PointerManager.getVisible": ([], "boolean"),
    "PointerManager.getDefaultPointer": ([], "string"),
    "PointerManager.setDefaultPointer": ([{"name": "name", "type": "string"}], "void"),
    "PointerManager.getLayerName": ([], "string"),
    "PointerManager.setLayerName": ([{"name": "name", "type": "string"}], "void"),
    "ClipboardManager.setClipboardText": ([{"name": "text", "type": "string"}, {"name": "type", "type": "string"}], "void"),
    "ClipboardManager.getClipboardText": ([{"name": "type", "type": "string"}], "string"),
    "ClipboardManager.clearClipboard": ([{"name": "type", "type": "string"}], "void"),
    "InputManager.setKeyFocusWidget": ([{"name": "widget", "type": "Widget"}], "void"),
    "InputManager.setMouseFocusWidget": ([{"name": "widget", "type": "Widget"}], "void"),
    "InputManager.addWidgetModal": ([{"name": "widget", "type": "Widget"}], "void"),
    "InputManager.removeWidgetModal": ([{"name": "widget", "type": "Widget"}], "void"),
    "InputManager.isModalAny": ([], "boolean"),
    "Widget.setProperty": ([{"name": "key", "type": "string"}, {"name": "value", "type": "string"}], "void"),
    "Widget.destroy": ([], "void"),
    "Widget.on": ([{"name": "eventType", "type": "string"}, {"name": "handler", "type": "function"}], "integer"),
    "Widget.off": ([{"name": "idOrEvent", "type": "any"}], "boolean"),
    "Widget.getEnumerator": ([], "EnumeratorWidgetPtrSnapshot"),
    "Gui.getEnumerator": ([], "EnumeratorWidgetPtrSnapshot"),
    "LayerManager.attachToLayerNode": ([{"name": "name", "type": "string"}, {"name": "widget", "type": "Widget"}], "void"),
    "LayerManager.detachFromLayer": ([{"name": "widget", "type": "Widget"}], "void"),
    "LayerManager.upLayerItem": ([{"name": "widget", "type": "Widget"}], "void"),
    "LayerManager.isExist": ([{"name": "name", "type": "string"}], "boolean"),
    "LayerManager.getByName": ([{"name": "name", "type": "string"}, {"name": "throw", "type": "boolean?"}], "ILayer"),
    "LayerManager.getLayerCount": ([], "integer"),
    "LayerManager.getLayer": ([{"name": "index", "type": "integer"}], "ILayer"),
    "LayerManager.getWidgetFromPoint": ([{"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}], "Widget"),
    "LayerManager.getCategoryName": ([], "string"),
    "ILayer.getName": ([], "string"),
    "ILayer.getLayerNodeCount": ([], "integer"),
    "ILayer.getSize": ([], "IntSize"),
    "ILayer.getPosition": ([{"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}], "IntPoint"),
    "EnumeratorWidgetPtrSnapshot.next": ([], "boolean"),
    "EnumeratorWidgetPtrSnapshot.current": ([], "Widget"),
    "EnumeratorLayerSnapshot.next": ([], "boolean"),
    "EnumeratorLayerSnapshot.current": ([], "ILayer"),
    "LayerManager.getEnumerator": ([], "EnumeratorLayerSnapshot"),
    "Widget.upLayerItem": ([], "void"),
    "Widget.bringToFront": ([], "void"),
    "Widget.createWidget": ([{"name": "type", "type": "string"}, {"name": "skin", "type": "string"}, {"name": "left", "type": "integer"}, {"name": "top", "type": "integer"}, {"name": "width", "type": "integer"}, {"name": "height", "type": "integer"}, {"name": "align", "type": "Align"}, {"name": "name", "type": "string"}], "Widget"),
    "Widget.createWidgetReal": ([{"name": "type", "type": "string"}, {"name": "skin", "type": "string"}, {"name": "left", "type": "number"}, {"name": "top", "type": "number"}, {"name": "width", "type": "number"}, {"name": "height", "type": "number"}, {"name": "align", "type": "Align"}, {"name": "name", "type": "string"}], "Widget"),
}

IGNORED_METHODS = {
    "Widget.register",
    "Widget.unregister",
    "Widget.registerCallback",
}

def parse_global_methods(mygui_cpp_path: pathlib.Path):
    content = mygui_cpp_path.read_text(encoding='utf-8', errors='ignore')
    m = re.search(r"static const luaL_Reg globalMethods\[\]\s*=\s*\{(.*?)\};", content, re.DOTALL)
    methods = []
    if m:
        for line in m.group(1).splitlines():
            line = re.sub(r"//.*", "", line).strip()
            if line and line != "{ 0, 0 }" and not line.startswith('{ 0,'):
                mat = re.match(r"\{\s*\"([^\"]+)\"\s*,\s*([\w:]+)\s*\}", line.rstrip(','))
                if mat:
                    l_name, func = mat.group(1), mat.group(2)
                    if l_name in GLOBAL_SIGNATURE_OVERRIDES:
                        args, ret = GLOBAL_SIGNATURE_OVERRIDES[l_name]
                    else:
                        b = find_function_body(content, func)
                        args = extract_args_from_body(b, is_static=True)
                        ret = extract_return_type_from_body(b)
                    methods.append((l_name, args, ret))
    return methods

def parse_global_enums(enum_cpp_path: pathlib.Path):
    """Read the enum tables that setEnum fills and setNestedClassTable publishes under MyGUI."""
    content = strip_cpp_comments(enum_cpp_path.read_text(encoding='utf-8', errors='ignore'))
    enums = {}
    current_vals = []

    for m in re.finditer(
        r'setEnum\s*\(\s*L\s*,\s*"([^"]+)"\s*,\s*([^;]+?)\s*\)\s*;'
        r'|setNestedClassTable\s*\(\s*L\s*,\s*"MyGUI"\s*,\s*"([^"]+)"\s*\)\s*;',
        content,
    ):
        if m.group(3):
            if current_vals:
                enums[m.group(3)] = current_vals
            current_vals = []
        else:
            current_vals.append((m.group(1), m.group(2)))

    return enums

def generated_class_entry(metatable: str):
    """Inventory entry of a generated MyGUI class; its signatures come from provenance lines."""
    inventory_path = PROJECT_ROOT / "luals" / "generated" / "binding_inventory.json"
    inventory = json.loads(inventory_path.read_text(encoding="utf-8"))
    return next((c for c in inventory["classes"] if c.get("metatable") == metatable), None)


def enum_struct_functions():
    """Functions of the generated enum structs (MyGUI.Align.isLeft), by enum table name."""
    inventory_path = PROJECT_ROOT / "luals" / "generated" / "binding_inventory.json"
    inventory = json.loads(inventory_path.read_text(encoding="utf-8"))
    tables = {}
    for entry in inventory["classes"]:
        if entry.get("kind") != "global_table" or not entry.get("generated"):
            continue
        functions = []
        for method in entry.get("methods", []):
            member = generated_member(method)
            if not method.get("static"):
                member["args"] = [{"name": "value", "type": entry["lua_type"]}] + member["args"]
            functions.append(member)
        tables[entry["lua_type"]] = functions
    return tables


def generated_member(method, signature=None):
    signature = signature if signature is not None else (method.get("signature") or {})
    args = [
        {"name": param["name"] + ("?" if param.get("optional") else ""), "type": escape_table_cell(param["type"])}
        for param in signature.get("params", [])
    ]
    returns = signature.get("return_values") or signature.get("returns") or []
    return {"lua_name": method["name"], "args": args, "ret_type": escape_table_cell(", ".join(returns)) or "void"}


def generated_members(method):
    """One documented row per C++ overload of a generated member."""
    signature = method.get("signature") or {}
    overloads = signature.get("overloads") or []
    if len(overloads) < 2:
        return [generated_member(method)]
    return [generated_member(method, overload) for overload in overloads]


def parse_generated_class_file(cpp_path: pathlib.Path, content: str):
    """A class the generator emits (OgreBindingsPlan.md step 5): document it from the inventory."""
    stem = cpp_path.stem
    class_name = stem.replace("Binding", "")
    h_file = cpp_path.with_suffix('.h')
    h_content = h_file.read_text(encoding='utf-8', errors='ignore') if h_file.is_file() else ""
    meta_m = re.search(r'getMetatableName\(\)\s*\{?\s*return\s*\"([^\"]+)\"', h_content + '\n' + content)
    metatable = meta_m.group(1) if meta_m else f"KenshiLua.MyGUI.{class_name}"
    # The file stem can differ from the Lua name (MyGUIResourceManagerBinding).
    class_name = metatable.rsplit(".", 1)[-1]
    entry = generated_class_entry(metatable) or {}
    parent = entry.get("parent_metatable") or ""
    methods, static_methods = [], []
    for method in entry.get("methods", []):
        (static_methods if method.get("static") else methods).extend(generated_members(method))
    fields = [
        {"lua_name": prop["name"], "type": escape_table_cell(prop.get("type", "any")),
         "rw": "RW" if prop.get("access") == "readwrite" else "R", "example": f"value.{prop['name']}"}
        for prop in entry.get("properties", [])
    ]
    constructors = [
        [{"name": param["name"] + ("?" if param.get("optional") else ""), "type": escape_table_cell(param["type"])}
         for param in params]
        for params in entry.get("constructors", [])
    ] if entry.get("has_constructor") else []
    return {
        "class_name": class_name,
        "metatable": metatable,
        "header": f"src/Bindings/MyGUI/{stem}.h",
        "parent_class": parent.rsplit(".", 1)[-1] if parent else None,
        "fields": fields,
        "constants": [
            {"name": constant["name"], "type": escape_table_cell(constant.get("type", "any"))}
            for constant in entry.get("constants", [])
        ],
        "constructors": constructors,
        "methods": methods,
        "static_methods": static_methods,
    }


def parse_mygui_class_file(cpp_path: pathlib.Path):
    content = cpp_path.read_text(encoding='utf-8', errors='ignore')
    if "GENERATED FILE - do not edit" in content[:400]:
        return parse_generated_class_file(cpp_path, content)
    stem = cpp_path.stem
    class_name = stem.replace("Binding", "")
    
    # Check header
    header_path = f"src/Bindings/MyGUI/{stem}.h"
    h_file = cpp_path.with_suffix('.h')
    h_content = h_file.read_text(encoding='utf-8', errors='ignore') if h_file.is_file() else ""
    
    meta_m = re.search(r'getMetatableName\(\)\s*\{?\s*return\s*\"([^\"]+)\"', h_content + '\n' + content)
    metatable = meta_m.group(1) if meta_m else f"KenshiLua.MyGUI.{class_name}"
    
    parent_m = re.search(r'setMetatableParent\s*\(\s*L\s*,\s*[^,]+,\s*(\w+Binding)::getMetatableName', content)
    parent_class = parent_m.group(1).replace("Binding", "") if parent_m else None
    
    methods = []
    static_methods = []
    
    # Extract methods array
    m = re.search(r"static const luaL_Reg methods\[\]\s*=\s*\{(.*?)\};", content, re.DOTALL)
    if m:
        for line in m.group(1).splitlines():
            line = re.sub(r"//.*", "", line).strip()
            if line and line != "{ 0, 0 }" and not line.startswith('{ 0,'):
                mat = re.match(r"\{\s*\"([^\"]+)\"\s*,\s*([\w:]+)\s*\}", line.rstrip(','))
                if mat:
                    l_name, func = mat.group(1), mat.group(2)
                    override_key = f"{class_name}.{l_name}"
                    if override_key in IGNORED_METHODS:
                        continue
                    func_short = func.split('::')[-1]
                    is_stat = l_name in ("getInstance", "new", "parse")
                    if override_key in CLASS_METHOD_OVERRIDES:
                        args, ret = CLASS_METHOD_OVERRIDES[override_key]
                    else:
                        b = find_function_body(content, func)
                        if not b:
                            b = find_function_body(content, stem + "::" + func_short)
                        if not b:
                            b = find_function_body(content, func_short)
                            
                        args = extract_args_from_body(b, is_static=is_stat)
                        ret = extract_return_type_from_body(b)
                    
                    if is_stat:
                        static_methods.append({
                            "lua_name": l_name,
                            "args": args,
                            "ret_type": ret
                        })
                    else:
                        methods.append({
                            "lua_name": l_name,
                            "args": args,
                            "ret_type": ret
                        })
                        
    fields = KNOWN_PROPERTIES.get(class_name, [])
    field_list = []
    for f in fields:
        field_list.append({
            "lua_name": f[0],
            "type": f[1],
            "rw": f[2],
            "example": f[3]
        })
        
    return {
        "class_name": class_name,
        "metatable": metatable,
        "header": header_path,
        "parent_class": parent_class,
        "fields": field_list,
        "methods": methods,
        "static_methods": static_methods
    }

VALUE_TYPE_NAMES = ["IntPoint", "IntSize", "IntCoord", "IntRect", "FloatPoint", "FloatSize", "FloatCoord", "FloatRect", "Colour"]


def parse_value_types():
    """The generated value types (MyGUI types::TPoint<int> and the others), in the order MyGUI declares them."""
    type_classes = []
    for name in VALUE_TYPE_NAMES:
        cpp = MYGUI_DIR / f"{name}Binding.cpp"
        type_classes.append(parse_generated_class_file(cpp, cpp.read_text(encoding="utf-8", errors="ignore")))
    return type_classes

EVENT_CALLBACKS = [
    {
        "event": "eventMouseButtonClick",
        "widgets": "Button, MenuItem, Widget",
        "signature": "function(sender: Widget)",
        "description": "Triggered when the user clicks on the widget with the mouse."
    },
    {
        "event": "eventEditTextChange",
        "widgets": "EditBox, ComboBox",
        "signature": "function(sender: EditBox)",
        "description": "Triggered when the text content of an edit box is modified by the user or programmatically."
    },
    {
        "event": "eventWindowButtonPressed",
        "widgets": "Window",
        "signature": "function(sender: Window, buttonName: string)",
        "description": "Triggered when a window control button (e.g. close, minimize, maximize) is clicked."
    },
    {
        "event": "eventMouseButtonPressed",
        "widgets": "Widget",
        "signature": "function(sender: Widget, left: integer, top: integer, button: MouseButton)",
        "description": "Triggered when a mouse button is pressed down over the widget."
    },
    {
        "event": "eventMouseButtonReleased",
        "widgets": "Widget",
        "signature": "function(sender: Widget, left: integer, top: integer, button: MouseButton)",
        "description": "Triggered when a mouse button is released over the widget."
    },
    {
        "event": "eventMouseSetFocus",
        "widgets": "Widget",
        "signature": "function(sender: Widget, oldWidget: Widget)",
        "description": "Triggered when the mouse cursor enters the bounds of the widget."
    },
    {
        "event": "eventMouseLostFocus",
        "widgets": "Widget",
        "signature": "function(sender: Widget, newWidget: Widget)",
        "description": "Triggered when the mouse cursor leaves the bounds of the widget."
    },
    {
        "event": "eventMouseMove",
        "widgets": "Widget",
        "signature": "function(sender: Widget, left: integer, top: integer)",
        "description": "Triggered continuously as the mouse moves across the widget surface."
    },
    {
        "event": "eventMouseWheel",
        "widgets": "Widget",
        "signature": "function(sender: Widget, relValue: integer)",
        "description": "Triggered when the mouse scroll wheel is rotated while hovering over the widget."
    },
    {
        "event": "eventKeyButtonPressed",
        "widgets": "Widget",
        "signature": "function(sender: Widget, keyCode: KeyCode, charCode: integer)",
        "description": "Triggered when a keyboard key is pressed while the widget holds key focus."
    },
    {
        "event": "eventKeyButtonReleased",
        "widgets": "Widget",
        "signature": "function(sender: Widget, keyCode: KeyCode)",
        "description": "Triggered when a keyboard key is released while the widget holds key focus."
    },
    {
        "event": "eventComboAccept",
        "widgets": "ComboBox",
        "signature": "function(sender: ComboBox, index: integer)",
        "description": "Triggered when an item in the combo box drop list is confirmed/accepted."
    },
    {
        "event": "eventComboChangePosition",
        "widgets": "ComboBox",
        "signature": "function(sender: ComboBox, index: integer)",
        "description": "Triggered when the highlighted selection position changes in the combo box."
    },
    {
        "event": "eventListSelectAccept",
        "widgets": "ListBox",
        "signature": "function(sender: ListBox, index: integer)",
        "description": "Triggered when an item in the list box is double-clicked or confirmed with Enter."
    },
    {
        "event": "eventListChangePosition",
        "widgets": "ListBox",
        "signature": "function(sender: ListBox, index: integer)",
        "description": "Triggered when the selected item index changes in the list box."
    },
    {
        "event": "eventWindowChangeCoord",
        "widgets": "Window",
        "signature": "function(sender: Window)",
        "description": "Triggered when a window is moved or resized by the user."
    },
    {
        "event": "eventScrollChangePosition",
        "widgets": "ScrollBar",
        "signature": "function(sender: ScrollBar, position: integer)",
        "description": "Triggered when the scroll bar slider position changes."
    },
    {
        "event": "eventTabChangeSelect",
        "widgets": "TabControl",
        "signature": "function(sender: TabControl, index: integer)",
        "description": "Triggered when the active tab sheet is changed in a tab control."
    },
    {
        "event": "eventMenuAccept",
        "widgets": "MenuControl, MenuBar, PopupMenu",
        "signature": "function(sender: MenuControl, item: MenuItem)",
        "description": "Triggered when an item in a menu bar or popup menu is activated/clicked."
    }
]

def append_plain_class(lines, c, var):
    """Render a non-widget, non-manager class: header and its instance methods."""
    lines.append(f"### {c['class_name']}")
    lines.append(f"**Metatable:** `{c['metatable']}`  ")
    lines.append(f"**Header:** `{c['header']}`")
    lines.append("")

    if c['methods']:
        lines.append("#### Methods")
        lines.append("| Lua Name | Arguments | Return Type | Example |")
        lines.append("|---|---|---|---|")
        for meth in c['methods']:
            args_str = ", ".join([f"{a['name']}: {a['type']}" for a in meth['args']])
            call_args = ", ".join([a['name'].rstrip('?') for a in meth['args']])
            example = f"`{var}:{meth['lua_name']}({call_args})`"
            lines.append(f"| `{meth['lua_name']}` | `{args_str}` | `{meth['ret_type']}` | {example} |")
        lines.append("")

def parse_base_layout_class():
    """Parse wraps::BaseLayout using the shared binding-reference parser."""
    import generate_bindings_reference

    parsed = generate_bindings_reference.parse_binding_file(BASE_LAYOUT_BINDING)
    entry = next(item for item in parsed if item[0] == "BaseLayout")
    _, fields, methods, header, _, _, metatable, _ = entry

    field_list = []
    for field in fields:
        lua_name = field["lua_name"]
        field_type = field["type"].replace("MyGUI::", "")
        example = f"layout.{lua_name} = <value>" if field["rw"] == "RW" else f"local value = layout.{lua_name}"
        field_list.append({
            "lua_name": lua_name,
            "type": field_type,
            "rw": field["rw"],
            "example": example,
        })

    method_list = []
    for method in methods:
        method_copy = dict(method)
        method_copy["ret_type"] = method_copy["ret_type"].replace("MyGUI::", "")
        method_copy["args"] = [dict(arg) for arg in method_copy["args"]]
        for arg in method_copy["args"]:
            arg["type"] = arg["type"].replace("MyGUI::", "")
            if method_copy["lua_name"] == "assignWidget" and arg["name"] in (
                "doThrow",
                "createFakeWidgets",
            ):
                arg["type"] = "boolean (optional, default true)"
            if method_copy["lua_name"] == "initialise":
                if arg["name"] == "parent":
                    arg["type"] = "Widget? (optional, default nil)"
                elif arg["name"] in ("doThrow", "createFakeWidgets"):
                    arg["type"] = "boolean (optional, default true)"
            if method_copy["lua_name"] == "_createFakeWidgetT" and arg["name"] == "parent":
                arg["type"] = "Widget?"
        method_list.append(method_copy)

    return {
        "class_name": "BaseLayout",
        "metatable": metatable,
        "header": header,
        "parent_class": None,
        "fields": field_list,
        "methods": method_list,
        "static_methods": [],
    }

def generate_mygui_markdown(global_methods, global_enums, type_classes, layout_classes, widget_classes, manager_classes, enumerator_classes, layer_classes):
    lines = [
        "# MyGUI Reference",
        "",
        "> This document is automatically generated by `tools/docs/generate_mygui_reference.py`. Do not edit directly.",
        "",
        "## Overview",
        "",
        "The **MyGUI** subsystem in KenshiLua provides a comprehensive set of UI bindings for creating and managing game user interfaces. It offers:",
        "- **Global Factory & Utility Functions**: Convenient `MyGUI.createButton(...)`, `MyGUI.createWindow(...)`, etc.",
        "- **Pixel & Relative Coordinates**: Precise integer pixel positioning or resolution-independent relative positioning (`0.0` to `1.0`).",
        "- **Rich Object-Oriented Widgets**: Full support for buttons, textboxes, editboxes, windows, scrollbars, listboxes, comboboxes, tab controls, menus, and canvases.",
        "- **Metatable Inheritance**: Child widgets inherit all base properties and methods from `MyGUI.Widget` (e.g. `setCaption`, `setPosition`, `setVisible`, `destroy`, `on`, `off`).",
        "- **Lifecycle Safety**: All widgets instantiated from Lua are tracked automatically and cleaned up upon script reload or shutdown.",
        "- **Event Callbacks**: Unified event registration via `widget:on(eventType, handler)` and `widget:off(idOrEvent)` supporting clicks, text edits, drag/scroll, keys, and focus changes.",
        "",
        "### Calling Conventions",
        "",
        "Classes are moving one at a time to bindings generated from MyGUI's C++ headers. A generated class follows the C++ API, with these rules:",
        "- **Arguments a call fills**: as in C++, pass the object and the call fills it.",
        "- **Pair results**: a C++ `std::pair` result is a table with `first` and `second` fields, as in C++.",
        "- **Number, boolean and enum arguments a call fills** (differs from C++): Lua cannot change a number in place, so such an argument is left out in Lua. Its value is returned after the call's own result, in C++ order.",
        "- **Arrays**: a member that passes an array through a pointer is not bound, because its declaration does not give the array's length; the [Unbound Reference](UnboundReference.md) lists it.",
        "- **Enum structs** (differs from C++): MyGUI wraps many enums in a struct (`Align`, `MouseButton`, `KeyCode`, `WidgetStyle`, ...). In Lua such a value is the integer of its enum, so `MyGUI.Align.Center` is passed where C++ passes `MyGUI::Align::Center`, a result compares with `==`, and flags combine with `bit.bor`. The struct's member functions sit on its table and take the value first: C++ `align.isLeft()` is `MyGUI.Align.isLeft(align)` in Lua. Its comparison and `|` operators are not bound, because Lua's own operators and `bit` cover them. The [Global Enums](#global-enums) section lists each table's functions.",
        "- **Widget lists** (differs from C++): a `std::vector` of widgets (`VectorWidgetPtr`) passed or returned by value is a 1-based Lua array, so `LayoutManager:loadLayout` returns an array and `unloadLayout` takes one.",
        "- **Item data**: MyGUI's `Any` item data has no Lua form. A member whose last arguments are item data with a default is bound without them, as a C++ call may stop before a defaulted argument (`listBox:addItem(name)`); `setItemDataAt` and `getItemDataAt` are not bound.",
        "- **Overloads Lua cannot tell apart**: when two C++ overloads take the same Lua values at one argument count, that count raises an error naming the forms and the other counts still work. Enums are integers in Lua, so `Canvas:createTexture(width, height, mode)` collides with `createTexture(mode, usage, format)`; pass `MyGUI.IntSize(width, height)` or add the usage.",
        "- **Widget results**: a widget a call returns has the metatable of its actual class, whatever class C++ declares, so a `MenuControl` result can be a `MyGUI.PopupMenu`.",
        "",
        "```text",
        "+-----------------------+   MyGUI.create* / loadLayout   +-------------------------------+",
        "| Lua Script            | -----------------------------> | MyGUI Engine & Script Tracker |",
        "+-----------------------+                                | (Records owning script)       |",
        "           |                                             +-------------------------------+",
        "           | widget:on(eventType, handler)                               |",
        "           v                                              Script reload  | or stop",
        "+-----------------------+                                                v",
        "| MyGUI Event Delegate  |                                +-------------------------------+",
        "+-----------------------+                                | Automatic Cleanup             |",
        "           |                                             | Destroys owned widgets &      |",
        "           | User input / UI event                       | detaches registered callbacks |",
        "           v                                             +-------------------------------+",
        "+-----------------------+",
        "| Lua Callback Handler  |",
        "+-----------------------+",
        "```",
        "",
        "For KenshiLib game engine class bindings, see the [Bindings Reference](BindingsReference.md).",
        "",
        "## When to create widgets",
        "",
        "Do not create widgets in the body of a `scripts/init/` script. Those scripts run while the game is still starting, before it has loaded its fonts. Text in a widget created there has no font, and the game crashes when the main menu opens.",
        "",
        "Register a handler in the init script and create the widgets once the main menu or a loaded game exists. KenshiLua creates its own windows the same way, on the first frame the main menu exists.",
        "",
        "```lua",
        "local function createUi()",
        "    local window = MyGUI.createWindow(\"Kenshi_WindowCX\", 100, 100, 300, 200, \"MyModWindow\", \"Window\")",
        "    window:setCaption(\"My mod\")",
        "end",
        "",
        "local function gameUiReady()",
        "    local world = getGameWorld()",
        "    return TitleScreen.getSingleton() ~= nil or (world ~= nil and world.initialized == true)",
        "end",
        "",
        "local handler",
        "handler = Events.on(\"MyGUI::Gui::eventFrameStart\", function()",
        "    if not gameUiReady() then",
        "        return",
        "    end",
        "    Events.off(handler)",
        "    createUi()",
        "end)",
        "```",
        "",
        "The handler runs at the start of every frame until the check passes, then removes itself. When the script is run again later, from the Script Manager or a reload at the main menu or in a loaded game, the check passes on the next frame.",
        "",
        "Widgets created later, in response to something the player does, do not need this wait.",
        "",
        "---",
        "",
        "## Table of Contents",
        "",
        "- [When to create widgets](#when-to-create-widgets)",
        "- [Global API (`MyGUI.*`)](#global-api-mygui)",
        "- [Core Types](#core-types)"
    ]

    for t in type_classes:
        lines.append(f"  - [`{t['class_name']}`](#{make_anchor(t['class_name'])})")

    lines.append("- [Layout Wrappers](#layout-wrappers)")
    for layout in layout_classes:
        lines.append(f"  - [`{layout['class_name']}`](#{make_anchor(layout['class_name'])})")

    lines.append("- [Base Widget Class](#base-widget-class)")
    lines.append("  - [`Widget`](#widget)")

    lines.append("- [Widget Classes](#widget-classes)")
    for w in sorted(widget_classes, key=lambda x: x['class_name']):
        if w['class_name'] != "Widget":
            lines.append(f"  - [`{w['class_name']}`](#{make_anchor(w['class_name'])})")

    lines.append("- [Managers (Singletons)](#managers-singletons)")
    for m in sorted(manager_classes, key=lambda x: x['class_name']):
        lines.append(f"  - [`{m['class_name']}`](#{make_anchor(m['class_name'])})")

    lines.append("- [Enumerators](#enumerators)")
    for c in sorted(enumerator_classes, key=lambda x: x['class_name']):
        lines.append(f"  - [`{c['class_name']}`](#{make_anchor(c['class_name'])})")

    lines.append("- [Layers](#layers)")
    for c in sorted(layer_classes, key=lambda x: x['class_name']):
        lines.append(f"  - [`{c['class_name']}`](#{make_anchor(c['class_name'])})")

    lines.append("- [Event Callbacks Reference](#event-callbacks-reference)")
    lines.append("- [Global Enums](#global-enums)")
    for e in sorted(global_enums.keys()):
        lines.append(f"  - [`MyGUI.{e}`](#{make_anchor('mygui' + e)})")

    lines.append("")
    lines.append("---")
    lines.append("")

    # Section 1: Global API
    lines.append("## Global API (`MyGUI.*`)")
    lines.append("")
    lines.append("These helper functions are available directly on the global `MyGUI` table.")
    lines.append("")
    lines.append("### Functions")
    lines.append("| Function | Parameters | Return Type | Description / Example |")
    lines.append("|---|---|---|---|")
    
    for name, args, ret in global_methods:
        args_str = ", ".join([f"{a['name']}: {a['type']}" for a in args])
        call_args = ", ".join([a['name'] for a in args])
        example = f"`MyGUI.{name}({call_args})`"
        fname = escape_table_cell(name)
        fargs = escape_table_cell(args_str)
        fret = escape_table_cell(ret)
        lines.append(f"| `{fname}` | `{fargs}` | `{fret}` | {example} |")
    lines.append("")

    # Section 2: Core Types
    lines.append("## Core Types")
    lines.append("")
    lines.append("Value structs used throughout MyGUI for coordinates, dimensions, bounds, and colors.")
    lines.append("")

    for t in type_classes:
        cname = t['class_name']
        lines.append(f"### {cname}")
        lines.append(f"**Metatable:** `{t['metatable']}`  ")
        lines.append(f"**Header:** `{t['header']}`")
        lines.append("")

        if t['fields']:
            lines.append("#### Properties")
            lines.append("| Property | Type | R/W | Example |")
            lines.append("|---|---|---|---|")
            for f in t['fields']:
                lines.append(f"| `{f['lua_name']}` | `{f['type']}` | {f['rw']} | `{f['example']}` |")
            lines.append("")

        if t.get('constants'):
            lines.append("#### Constants")
            lines.append("Each read returns a fresh copy, so a script cannot change the constant.")
            lines.append("")
            lines.append("| Constant | Type | Example |")
            lines.append("|---|---|---|")
            for constant in t['constants']:
                lines.append(f"| `{constant['name']}` | `{constant['type']}` | `MyGUI.{cname}.{constant['name']}` |")
            lines.append("")

        if t.get('constructors'):
            lines.append("#### Constructors")
            lines.append("| Arguments | Example |")
            lines.append("|---|---|")
            for params in t['constructors']:
                args_str = ", ".join(f"{a['name']}: {a['type']}" for a in params)
                call_args = ", ".join(a['name'].rstrip('?') for a in params)
                lines.append(f"| `{args_str}` | `MyGUI.{cname}({call_args})` |")
            lines.append("")

        if t.get('methods'):
            lines.append("#### Methods")
            lines.append("| Lua Name | Arguments | Return Type | Example |")
            lines.append("|---|---|---|---|")
            for m in t['methods']:
                args_str = ", ".join(f"{a['name']}: {a['type']}" for a in m['args'])
                call_args = ", ".join(a['name'].rstrip('?') for a in m['args'])
                lines.append(f"| `{m['lua_name']}` | `{args_str}` | `{m['ret_type']}` | `value:{m['lua_name']}({call_args})` |")
            lines.append("")

        if t['static_methods']:
            lines.append("#### Static Methods")
            lines.append("| Method | Arguments | Return Type | Example |")
            lines.append("|---|---|---|---|")
            for m in t['static_methods']:
                args_str = ", ".join([f"{a['name']}: {a['type']}" for a in m['args']])
                call_args = ", ".join([a['name'].rstrip('?') for a in m['args']])
                example = f"`MyGUI.{cname}.{m['lua_name']}({call_args})`"
                lines.append(f"| `{m['lua_name']}` | `{args_str}` | `{m['ret_type']}` | {example} |")
            lines.append("")

    # Section 3: MyGUI layout wrappers
    lines.append("## Layout Wrappers")
    lines.append("")
    lines.append("MyGUI layout helper classes used as base classes by Kenshi interface bindings.")
    lines.append("")

    for layout in layout_classes:
        lines.append(f"### {layout['class_name']}")
        lines.append(f"**Metatable:** `{layout['metatable']}`")
        lines.append(f"**Header:** `{layout['header']}`")
        lines.append("")
        lines.append("> [!WARNING]")
        lines.append("> BaseLayout objects are borrowed from the engine. `initialise` mutates the layout's engine-owned widget hierarchy, so existing widget references may become invalid. `shutdown` is intentionally not exposed because the SDK implementation can leave `mMainWidget` dangling.")
        lines.append("")

        if layout['fields']:
            lines.append("#### Properties")
            lines.append("| Property | Type | R/W | Example |")
            lines.append("|---|---|---|---|")
            for field in layout['fields']:
                lines.append(f"| `{field['lua_name']}` | `{field['type']}` | {field['rw']} | `{field['example']}` |")
            lines.append("")

        if layout['methods']:
            lines.append("#### Methods")
            lines.append("| Lua Name | Arguments | Return Type | Example |")
            lines.append("|---|---|---|---|")
            for method in layout['methods']:
                args_str = ", ".join(
                    f"{arg['name']}: {arg['type']}" for arg in method['args']
                )
                call_args = ", ".join(arg['name'] for arg in method['args'])
                example = f"`layout:{method['lua_name']}({call_args})`"
                lines.append(
                    f"| `{method['lua_name']}` | `{args_str}` | "
                    f"`{method['ret_type']}` | {example} |"
                )
            lines.append("")

    # Section 4: Base Widget Class
    lines.append("## Base Widget Class")
    lines.append("")
    widget_class = next(w for w in widget_classes if w['class_name'] == "Widget")
    lines.append(f"### {widget_class['class_name']}")
    lines.append(f"**Metatable:** `{widget_class['metatable']}`  ")
    lines.append(f"**Header:** `{widget_class['header']}`")
    lines.append("")
    lines.append("> [!NOTE]")
    lines.append("> All widget classes (Button, EditBox, Window, etc.) inherit all properties and methods from `MyGUI.Widget`.")
    lines.append("")

    if widget_class['fields']:
        lines.append("#### Properties")
        lines.append("| Property | Type | R/W | Example |")
        lines.append("|---|---|---|---|")
        for f in widget_class['fields']:
            lines.append(f"| `{f['lua_name']}` | `{f['type']}` | {f['rw']} | `{f['example']}` |")
        lines.append("")

    if widget_class['methods']:
        lines.append("#### Methods")
        lines.append("| Lua Name | Arguments | Return Type | Example |")
        lines.append("|---|---|---|---|")
        for m in widget_class['methods']:
            args_str = ", ".join([f"{a['name']}: {a['type']}" for a in m['args']])
            call_args = ", ".join([a['name'] for a in m['args']])
            example = f"`w:{m['lua_name']}({call_args})`"
            lines.append(f"| `{m['lua_name']}` | `{args_str}` | `{m['ret_type']}` | {example} |")
        lines.append("")

    # Section 5: Widget Classes
    lines.append("## Widget Classes")
    lines.append("")

    for w in sorted(widget_classes, key=lambda x: x['class_name']):
        if w['class_name'] == "Widget":
            continue
        cname = w['class_name']
        pname = w['parent_class']
        lines.append(f"### {cname}")
        lines.append(f"**Metatable:** `{w['metatable']}`  ")
        lines.append(f"**Header:** `{w['header']}`  ")
        if pname:
            lines.append(f"**Parent Class:** [`MyGUI.{pname}`](#{make_anchor(pname)}) *(inherits all methods and properties)*")
        lines.append("")

        if w['fields']:
            lines.append("#### Specific Properties")
            lines.append("| Property | Type | R/W | Example |")
            lines.append("|---|---|---|---|")
            for f in w['fields']:
                lines.append(f"| `{f['lua_name']}` | `{f['type']}` | {f['rw']} | `{f['example']}` |")
            lines.append("")

        if w['methods']:
            lines.append("#### Specific Methods")
            lines.append("| Lua Name | Arguments | Return Type | Example |")
            lines.append("|---|---|---|---|")
            for m in w['methods']:
                args_str = ", ".join([f"{a['name']}: {a['type']}" for a in m['args']])
                call_args = ", ".join([a['name'] for a in m['args']])
                example = f"`obj:{m['lua_name']}({call_args})`"
                lines.append(f"| `{m['lua_name']}` | `{args_str}` | `{m['ret_type']}` | {example} |")
            lines.append("")

    # Section 6: Managers
    lines.append("## Managers (Singletons)")
    lines.append("")
    lines.append("Managers provide global control over input, cursor pointer, skins, layout templates, layers, clipboard, and rendering.")
    lines.append("")

    for m in sorted(manager_classes, key=lambda x: x['class_name']):
        cname = m['class_name']
        lines.append(f"### {cname}")
        lines.append(f"**Metatable:** `{m['metatable']}`  ")
        lines.append(f"**Header:** `{m['header']}`")
        lines.append("")

        if m['static_methods']:
            lines.append("#### Static Methods")
            lines.append("| Method | Arguments | Return Type | Example |")
            lines.append("|---|---|---|---|")
            for sm in m['static_methods']:
                args_str = ", ".join([f"{a['name']}: {a['type']}" for a in sm['args']])
                call_args = ", ".join([a['name'] for a in sm['args']])
                example = f"`MyGUI.{cname}.{sm['lua_name']}({call_args})`"
                lines.append(f"| `{sm['lua_name']}` | `{args_str}` | `{sm['ret_type']}` | {example} |")
            lines.append("")

        if m['methods']:
            lines.append("#### Methods")
            lines.append("| Lua Name | Arguments | Return Type | Example |")
            lines.append("|---|---|---|---|")
            for meth in m['methods']:
                args_str = ", ".join([f"{a['name']}: {a['type']}" for a in meth['args']])
                call_args = ", ".join([a['name'].rstrip('?') for a in meth['args']])
                example = f"`mgr:{meth['lua_name']}({call_args})`"
                lines.append(f"| `{meth['lua_name']}` | `{args_str}` | `{meth['ret_type']}` | {example} |")
            lines.append("")

    # Section 7: Enumerators
    lines.append("## Enumerators")
    lines.append("")
    lines.append("`getEnumerator()` returns an enumerator over a copy of the items it lists, taken when `getEnumerator()` was called, so items created later are not included. As in MyGUI, the first `next()` moves to the first item, `next()` returns `false` once no items remain, and `current()` raises an error after that.")
    lines.append("")
    lines.append("- `Gui:getEnumerator()` lists the root widgets, and `widget:getEnumerator()` lists a widget's children. Creating or destroying widgets while walking either is safe: a copied widget destroyed since then reads back as `nil`.")
    lines.append("")
    lines.append("```lua")
    lines.append("local e = MyGUI.Gui.getInstance():getEnumerator()")
    lines.append("while e:next() do")
    lines.append("    local w = e:current()")
    lines.append("    if w then print(w:getName()) end")
    lines.append("end")
    lines.append("```")
    lines.append("")
    lines.append("- `LayerManager:getEnumerator()` lists the layers in drawing order. MyGUI reports no layer destruction, so a layer destroyed after the copy was taken is not detected, and calling it can crash the game. MyGUI only replaces layers when it reloads its layer configuration, so walk the layers when you need them instead of keeping the enumerator or its layers.")
    lines.append("")
    lines.append("```lua")
    lines.append("local e = MyGUI.LayerManager.getInstance():getEnumerator()")
    lines.append("while e:next() do")
    lines.append("    print(e:current():getName())")
    lines.append("end")
    lines.append("```")
    lines.append("")

    for c in sorted(enumerator_classes, key=lambda x: x['class_name']):
        append_plain_class(lines, c, "e")

    # Section 8: Layers
    lines.append("## Layers")
    lines.append("")
    lines.append("`LayerManager:getLayer(index)`, `LayerManager:getByName(name)`, and the [layer enumerator](#enumerators) return the layers MyGUI draws widgets on. Layers are borrowed from the `LayerManager`; look them up when you need them rather than keeping them, since a layer MyGUI has replaced is not detected.")
    lines.append("")

    for c in sorted(layer_classes, key=lambda x: x['class_name']):
        append_plain_class(lines, c, "layer")

    # Section 9: Event Callbacks
    lines.append("## Event Callbacks Reference")
    lines.append("")
    lines.append("Event callbacks are attached to widgets using `widget:on(eventType, callbackFunction)` (returns a callback ID). Callbacks can be detached using `widget:off(callbackId)` or `widget:off(eventType)`.")
    lines.append("")
    lines.append("### Usage Example")
    lines.append("```lua")
    lines.append("local win = MyGUI.createWindow(\"Kenshi_WindowCX\", 100, 100, 300, 200, \"ExampleWindow\", \"Window\")")
    lines.append("win:upLayerItem()")
    lines.append("local btn = win:createWidget(\"Button\", \"Kenshi_Button1\", 20, 20, 120, 30, 0, \"MyButton\")")
    lines.append("btn:setCaption(\"Click Me\")")
    lines.append("local callbackId = btn:on(\"eventMouseButtonClick\", function(sender)")
    lines.append("    print(\"Button clicked:\", sender.caption)")
    lines.append("end)")
    lines.append("")
    lines.append("-- Detaching when done")
    lines.append("btn:off(callbackId)")
    lines.append("```")
    lines.append("")
    lines.append("### Supported Event Types")
    lines.append("| Event Name | Target Widgets | Handler Signature | Description |")
    lines.append("|---|---|---|---|")

    for ev in EVENT_CALLBACKS:
        lines.append(f"| **`{ev['event']}`** | `{ev['widgets']}` | `{ev['signature']}` | {ev['description']} |")
    lines.append("")

    # Section 10: Enums
    lines.append("## Global Enums")
    lines.append("")

    struct_functions = enum_struct_functions()
    for ename in sorted(global_enums.keys()):
        lines.append(f"### MyGUI.{ename}")
        lines.append("| Enum Field | Underlying Value |")
        lines.append("|---|---|")
        for fname, val in global_enums[ename]:
            lines.append(f"| `MyGUI.{ename}.{fname}` | `{val}` |")
        lines.append("")
        functions = struct_functions.get("MyGUI." + ename)
        if functions:
            lines.append(f"`MyGUI::{ename}` is an enum struct; its functions take the value first:")
            lines.append("")
            lines.append("| Function | Arguments | Return Type | Example |")
            lines.append("|---|---|---|---|")
            for f in functions:
                args_str = ", ".join(f"{a['name']}: {a['type']}" for a in f['args'])
                call_args = ", ".join(a['name'].rstrip('?') for a in f['args'])
                lines.append(f"| `{f['lua_name']}` | `{args_str}` | `{f['ret_type']}` | `MyGUI.{ename}.{f['lua_name']}({call_args})` |")
            lines.append("")

    return "\n".join(lines)

def build_reference():
    """Build the MyGUI reference text without modifying the committed output."""
    mygui_cpp_path = MYGUI_DIR / "MyGUIBinding.cpp"

    global_methods = parse_global_methods(mygui_cpp_path)
    global_enums = parse_global_enums(MYGUI_ENUM_BINDING)
    type_classes = parse_value_types()
    layout_classes = [parse_base_layout_class()]
    
    widget_classes = []
    manager_classes = []
    enumerator_classes = []
    layer_classes = []

    manager_names = {"Gui", "InputManager", "PointerManager", "ClipboardManager", "LayoutManager", "LayerManager", "RenderManager",
                     "ResourceManager", "SkinManager"}
    layer_names = {"ILayer"}
    enumerator_names = {"EnumeratorWidgetPtrSnapshot", "EnumeratorLayerSnapshot"}

    for cpp in sorted(MYGUI_DIR.glob("*Binding.cpp")):
        if cpp.name in ("MyGUIBinding.cpp", MYGUI_ENUM_BINDING.name):
            continue
        if cpp.stem[:-len("Binding")] in VALUE_TYPE_NAMES:
            continue
        if "// structure: no metatable (enum struct" in cpp.read_text(encoding="utf-8", errors="ignore"):
            continue
        c_info = parse_mygui_class_file(cpp)
        if c_info['class_name'] in manager_names:
            manager_classes.append(c_info)
        elif c_info['class_name'] in enumerator_names:
            enumerator_classes.append(c_info)
        elif c_info['class_name'] in layer_names:
            layer_classes.append(c_info)
        else:
            widget_classes.append(c_info)

    return generate_mygui_markdown(global_methods, global_enums, type_classes, layout_classes, widget_classes, manager_classes, enumerator_classes, layer_classes)

def main():
    md = build_reference()
    out_path = DOCS_DIR / "MyGUIReference.md"
    out_path.write_text(md, encoding='utf-8')
    print(f"Generated {out_path} ({len(md)} bytes)")

if __name__ == "__main__":
    main()
