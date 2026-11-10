#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Matrix4
// Source: ogre/OgreMatrix4.h class Ogre::Matrix4
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMatrix4.h>

struct lua_State;

namespace KenshiLua
{
class Matrix4Binding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Matrix4"; }
    static void registerBinding(lua_State* L);
    static Ogre::Matrix4* getInstance(lua_State* L, int idx);
    static bool read(lua_State* L, int idx, Ogre::Matrix4& out);

    static int tostring(lua_State* L);

    static int swap(lua_State* L);
    static int concatenate(lua_State* L);
    static int operator_mul(lua_State* L);
    static int operator_add(lua_State* L);
    static int operator_sub(lua_State* L);
    static int operator_eq(lua_State* L);
    static int transpose(lua_State* L);
    static int setTrans(lua_State* L);
    static int getTrans(lua_State* L);
    static int makeTrans(lua_State* L);
    static int setScale(lua_State* L);
    static int extract3x3Matrix(lua_State* L);
    static int hasScale(lua_State* L);
    static int hasNegativeScale(lua_State* L);
    static int extractQuaternion(lua_State* L);
    static int adjoint(lua_State* L);
    static int determinant(lua_State* L);
    static int inverse(lua_State* L);
    static int makeTransform(lua_State* L);
    static int makeInverseTransform(lua_State* L);
    static int decomposition(lua_State* L);
    static int isAffine(lua_State* L);
    static int inverseAffine(lua_State* L);
    static int concatenateAffine(lua_State* L);
    static int transformAffine(lua_State* L);
    static int static_getTrans(lua_State* L);
    static int getScale(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
