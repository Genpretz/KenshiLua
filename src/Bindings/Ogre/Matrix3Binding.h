#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Matrix3
// Source: ogre/OgreMatrix3.h class Ogre::Matrix3
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMatrix3.h>

struct lua_State;

namespace KenshiLua
{
class Matrix3Binding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Matrix3"; }
    static void registerBinding(lua_State* L);
    static Ogre::Matrix3* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int swap(lua_State* L);
    static int GetColumn(lua_State* L);
    static int SetColumn(lua_State* L);
    static int FromAxes(lua_State* L);
    static int operator_eq(lua_State* L);
    static int operator_add(lua_State* L);
    static int operator_sub(lua_State* L);
    static int operator_mul(lua_State* L);
    static int operator_unm(lua_State* L);
    static int Transpose(lua_State* L);
    static int Inverse(lua_State* L);
    static int Determinant(lua_State* L);
    static int SingularValueDecomposition(lua_State* L);
    static int SingularValueComposition(lua_State* L);
    static int Orthonormalize(lua_State* L);
    static int QDUDecomposition(lua_State* L);
    static int SpectralNorm(lua_State* L);
    static int ToAngleAxis(lua_State* L);
    static int FromAngleAxis(lua_State* L);
    static int ToEulerAnglesXYZ(lua_State* L);
    static int ToEulerAnglesXZY(lua_State* L);
    static int ToEulerAnglesYXZ(lua_State* L);
    static int ToEulerAnglesYZX(lua_State* L);
    static int ToEulerAnglesZXY(lua_State* L);
    static int ToEulerAnglesZYX(lua_State* L);
    static int FromEulerAnglesXYZ(lua_State* L);
    static int FromEulerAnglesXZY(lua_State* L);
    static int FromEulerAnglesYXZ(lua_State* L);
    static int FromEulerAnglesYZX(lua_State* L);
    static int FromEulerAnglesZXY(lua_State* L);
    static int FromEulerAnglesZYX(lua_State* L);
    static int hasScale(lua_State* L);
    static int TensorProduct(lua_State* L);
    static int construct(lua_State* L);
};
} // namespace KenshiLua
