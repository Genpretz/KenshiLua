#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class AxisAlignedBox
// Source: ogre/OgreAxisAlignedBox.h class Ogre::AxisAlignedBox
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreAxisAlignedBox.h>

struct lua_State;

namespace KenshiLua
{
class AxisAlignedBoxBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.AxisAlignedBox"; }
    static void registerBinding(lua_State* L);
    static Ogre::AxisAlignedBox* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int getMinimum(lua_State* L);
    static int getMaximum(lua_State* L);
    static int setMinimum(lua_State* L);
    static int setMinimumX(lua_State* L);
    static int setMinimumY(lua_State* L);
    static int setMinimumZ(lua_State* L);
    static int setMaximum(lua_State* L);
    static int setMaximumX(lua_State* L);
    static int setMaximumY(lua_State* L);
    static int setMaximumZ(lua_State* L);
    static int setExtents(lua_State* L);
    static int getCorner(lua_State* L);
    static int merge(lua_State* L);
    static int transform(lua_State* L);
    static int transformAffine(lua_State* L);
    static int setNull(lua_State* L);
    static int isNull(lua_State* L);
    static int isFinite(lua_State* L);
    static int setInfinite(lua_State* L);
    static int isInfinite(lua_State* L);
    static int intersects(lua_State* L);
    static int intersection(lua_State* L);
    static int volume(lua_State* L);
    static int scale(lua_State* L);
    static int getCenter(lua_State* L);
    static int getSize(lua_State* L);
    static int getHalfSize(lua_State* L);
    static int contains(lua_State* L);
    static int squaredDistance(lua_State* L);
    static int distance(lua_State* L);
    static int operator_eq(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
