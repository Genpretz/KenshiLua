#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Node
// Source: ogre/OgreNode.h class Ogre::Node
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreNode.h>

struct lua_State;

namespace KenshiLua
{
class NodeBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Node"; }
    static void registerBinding(lua_State* L);
    static Ogre::Node* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int setName(lua_State* L);
    static int getName(lua_State* L);
    static int getParent(lua_State* L);
    static int isStatic(lua_State* L);
    static int setStatic(lua_State* L);
    static int getDepthLevel(lua_State* L);
    static int getOrientation(lua_State* L);
    static int setOrientation(lua_State* L);
    static int resetOrientation(lua_State* L);
    static int setPosition(lua_State* L);
    static int getPosition(lua_State* L);
    static int setScale(lua_State* L);
    static int getScale(lua_State* L);
    static int setInheritOrientation(lua_State* L);
    static int getInheritOrientation(lua_State* L);
    static int setInheritScale(lua_State* L);
    static int getInheritScale(lua_State* L);
    static int scale(lua_State* L);
    static int translate(lua_State* L);
    static int roll(lua_State* L);
    static int pitch(lua_State* L);
    static int yaw(lua_State* L);
    static int rotate(lua_State* L);
    static int getLocalAxes(lua_State* L);
    static int createChild(lua_State* L);
    static int addChild(lua_State* L);
    static int numChildren(lua_State* L);
    static int getChild(lua_State* L);
    static int removeChild(lua_State* L);
    static int removeAllChildren(lua_State* L);
    static int convertWorldToLocalPosition(lua_State* L);
    static int convertLocalToWorldPosition(lua_State* L);
    static int convertWorldToLocalOrientation(lua_State* L);
    static int convertLocalToWorldOrientation(lua_State* L);
    static int getSquaredViewDepth(lua_State* L);
    static int getId(lua_State* L);
};
} // namespace KenshiLua
