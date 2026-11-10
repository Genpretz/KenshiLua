#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Math
// Source: ogre/OgreMath.h class Ogre::Math
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreMath.h>

struct lua_State;

namespace KenshiLua
{
class MathBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Math"; }
    static void registerBinding(lua_State* L);
    static Ogre::Math* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int IAbs(lua_State* L);
    static int ICeil(lua_State* L);
    static int IFloor(lua_State* L);
    static int ISign(lua_State* L);
    static int Abs(lua_State* L);
    static int ACos(lua_State* L);
    static int ASin(lua_State* L);
    static int ATan(lua_State* L);
    static int ATan2(lua_State* L);
    static int Ceil(lua_State* L);
    static int isNaN(lua_State* L);
    static int Cos(lua_State* L);
    static int Exp(lua_State* L);
    static int Floor(lua_State* L);
    static int Log(lua_State* L);
    static int Log2(lua_State* L);
    static int LogN(lua_State* L);
    static int Pow(lua_State* L);
    static int Sign(lua_State* L);
    static int saturate(lua_State* L);
    static int Sin(lua_State* L);
    static int Sqr(lua_State* L);
    static int Sqrt(lua_State* L);
    static int InvSqrt(lua_State* L);
    static int UnitRandom(lua_State* L);
    static int RangeRandom(lua_State* L);
    static int SymmetricRandom(lua_State* L);
    static int Tan(lua_State* L);
    static int DegreesToRadians(lua_State* L);
    static int RadiansToDegrees(lua_State* L);
    static int setAngleUnit(lua_State* L);
    static int getAngleUnit(lua_State* L);
    static int AngleUnitsToRadians(lua_State* L);
    static int RadiansToAngleUnits(lua_State* L);
    static int AngleUnitsToDegrees(lua_State* L);
    static int DegreesToAngleUnits(lua_State* L);
    static int pointInTri2D(lua_State* L);
    static int pointInTri3D(lua_State* L);
    static int intersects(lua_State* L);
    static int RealEqual(lua_State* L);
    static int calculateTangentSpaceVector(lua_State* L);
    static int buildReflectionMatrix(lua_State* L);
    static int calculateFaceNormal(lua_State* L);
    static int calculateBasicFaceNormal(lua_State* L);
    static int calculateFaceNormalWithoutNormalize(lua_State* L);
    static int calculateBasicFaceNormalWithoutNormalize(lua_State* L);
    static int gaussianDistribution(lua_State* L);
    static int makeViewMatrix(lua_State* L);
    static int boundingRadiusFromAABB(lua_State* L);
};
} // namespace KenshiLua
