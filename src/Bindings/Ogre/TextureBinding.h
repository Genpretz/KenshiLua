#pragma once
// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class Texture
// Source: ogre/OgreTexture.h class Ogre::Texture
// Model: tools/bindings/models/Ogre.json
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreTexture.h>

struct lua_State;

namespace KenshiLua
{
class TextureBinding
{
public:
    static const char* getMetatableName() { return "KenshiLua.Ogre.Texture"; }
    static void registerBinding(lua_State* L);
    static Ogre::Texture* getInstance(lua_State* L, int idx);

    static int tostring(lua_State* L);

    static int setTextureType(lua_State* L);
    static int getTextureType(lua_State* L);
    static int getNumMipmaps(lua_State* L);
    static int setNumMipmaps(lua_State* L);
    static int getMipmapsHardwareGenerated(lua_State* L);
    static int getGamma(lua_State* L);
    static int setGamma(lua_State* L);
    static int setHardwareGammaEnabled(lua_State* L);
    static int isHardwareGammaEnabled(lua_State* L);
    static int setFSAA(lua_State* L);
    static int getFSAA(lua_State* L);
    static int getFSAAHint(lua_State* L);
    static int getHeight(lua_State* L);
    static int getWidth(lua_State* L);
    static int getDepth(lua_State* L);
    static int getSrcHeight(lua_State* L);
    static int getSrcWidth(lua_State* L);
    static int getSrcDepth(lua_State* L);
    static int setHeight(lua_State* L);
    static int setWidth(lua_State* L);
    static int setDepth(lua_State* L);
    static int getUsage(lua_State* L);
    static int setUsage(lua_State* L);
    static int createInternalResources(lua_State* L);
    static int freeInternalResources(lua_State* L);
    static int copyToTexture(lua_State* L);
    static int loadImage(lua_State* L);
    static int getFormat(lua_State* L);
    static int getDesiredFormat(lua_State* L);
    static int getSrcFormat(lua_State* L);
    static int setFormat(lua_State* L);
    static int hasAlpha(lua_State* L);
    static int setDesiredIntegerBitDepth(lua_State* L);
    static int getDesiredIntegerBitDepth(lua_State* L);
    static int setDesiredFloatBitDepth(lua_State* L);
    static int getDesiredFloatBitDepth(lua_State* L);
    static int setDesiredBitDepths(lua_State* L);
    static int setTreatLuminanceAsAlpha(lua_State* L);
    static int getTreatLuminanceAsAlpha(lua_State* L);
    static int getNumFaces(lua_State* L);
    static int convertToImage(lua_State* L);
    static int createShaderAccessPoint(lua_State* L);
};
} // namespace KenshiLua
