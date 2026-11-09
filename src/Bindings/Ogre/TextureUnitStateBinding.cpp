// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class TextureUnitState
// Source: ogre/OgreTextureUnitState.h class Ogre::TextureUnitState
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreTextureUnitState.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/TextureUnitStateBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::TextureUnitState* TextureUnitStateBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::TextureUnitState>(L, idx, TextureUnitStateBinding::getMetatableName());
}

/*
Skipped methods needing manual binding:
  line 182: Ogre::TextureUnitState & operator_assign(...) - not in allow list
  line 204: const Ogre::String & getTextureName(...) - not in allow list
  line 211: void setTextureName(...) - not in allow list
  line 218: void setTexture(...) - not in allow list
  line 266: void setCubicTextureName(...) - not in allow list
  line 312: void setCubicTextureName(...) - not in allow list
  line 358: void setCubicTexture(...) - not in allow list
  line 381: void setAnimatedTextureName(...) - not in allow list
  line 404: void setAnimatedTextureName(...) - not in allow list
  line 408: std::pair<size_t, size_t> getTextureDimensions(...) - not in allow list
  line 417: void setCurrentFrame(...) - not in allow list
  line 423: unsigned int getCurrentFrame(...) - not in allow list
  line 430: const Ogre::String & getFrameTextureName(...) - not in allow list
  line 441: void setFrameTextureName(...) - not in allow list
  line 449: void addFrameTextureName(...) - not in allow list
  line 458: void deleteFrameTextureName(...) - not in allow list
  line 463: unsigned int getNumFrames(...) - not in allow list
  line 505: void setBindingType(...) - not in allow list
  line 509: Ogre::TextureUnitState::BindingType getBindingType(...) - not in allow list
  line 516: void setContentType(...) - not in allow list
  line 518: Ogre::TextureUnitState::ContentType getContentType(...) - not in allow list
  line 526: bool isCubic(...) - not in allow list
  line 532: bool is3D(...) - not in allow list
  line 538: Ogre::TextureType getTextureType(...) - not in allow list
  line 542: void setDesiredFormat(...) - not in allow list
  line 546: Ogre::PixelFormat getDesiredFormat(...) - not in allow list
  line 550: void setNumMipmaps(...) - not in allow list
  line 554: int getNumMipmaps(...) - not in allow list
  line 558: void setIsAlpha(...) - not in allow list
  line 562: bool getIsAlpha(...) - not in allow list
  line 565: Ogre::Real getGamma(...) - not in allow list
  line 567: void setGamma(...) - not in allow list
  line 570: void setHardwareGammaEnabled(...) - not in allow list
  line 572: bool isHardwareGammaEnabled(...) - not in allow list
  line 578: unsigned int getTextureCoordSet(...) - not in allow list
  line 587: void setTextureCoordSet(...) - not in allow list
  line 604: void setTextureTransform(...) - not in allow list
  line 613: const Ogre::Matrix4 & getTextureTransform(...) - not in allow list
  line 629: void setTextureScroll(...) - not in allow list
  line 635: void setTextureUScroll(...) - not in allow list
  line 637: Ogre::Real getTextureUScroll(...) - not in allow list
  line 643: void setTextureVScroll(...) - not in allow list
  line 645: Ogre::Real getTextureVScroll(...) - not in allow list
  line 651: void setTextureUScale(...) - not in allow list
  line 653: Ogre::Real getTextureUScale(...) - not in allow list
  line 659: void setTextureVScale(...) - not in allow list
  line 661: Ogre::Real getTextureVScale(...) - not in allow list
  line 676: void setTextureScale(...) - not in allow list
  line 687: void setTextureRotate(...) - not in allow list
  line 689: const Ogre::Radian & getTextureRotate(...) - not in allow list
  line 696: const Ogre::TextureUnitState::UVWAddressingMode & getTextureAddressingMode(...) - not in allow list
  line 711: void setTextureAddressingMode(...) - not in allow list
  line 719: void setTextureAddressingMode(...) - not in allow list
  line 728: void setTextureAddressingMode(...) - not in allow list
  line 737: void setTextureBorderColour(...) - not in allow list
  line 744: const Ogre::ColourValue & getTextureBorderColour(...) - not in allow list
  line 810: void setColourOperationEx(...) - not in allow list
  line 838: void setColourOperation(...) - not in allow list
  line 859: void setColourOpMultipassFallback(...) - not in allow list
  line 863: const Ogre::LayerBlendModeEx & getColourBlendMode(...) - not in allow list
  line 867: const Ogre::LayerBlendModeEx & getAlphaBlendMode(...) - not in allow list
  line 871: Ogre::SceneBlendFactor getColourBlendFallbackSrc(...) - not in allow list
  line 875: Ogre::SceneBlendFactor getColourBlendFallbackDest(...) - not in allow list
  line 902: void setAlphaOperation(...) - not in allow list
  line 920: void addEffect(...) - not in allow list
  line 948: void setEnvironmentMap(...) - not in allow list
  line 960: void setScrollAnimation(...) - not in allow list
  line 970: void setRotateAnimation(...) - not in allow list
  line 991: void setTransformAnimation(...) - not in allow list
  line 1015: void setProjectiveTexturing(...) - not in allow list
  line 1019: void removeAllEffects(...) - not in allow list
  line 1026: void removeEffect(...) - not in allow list
  line 1033: bool isBlank(...) - not in allow list
  line 1037: void setBlank(...) - not in allow list
  line 1041: bool isTextureLoadFailing(...) - not in allow list
  line 1045: void retryTextureLoad(...) - not in allow list
  line 1048: const Ogre::TextureUnitState::EffectMap & getEffects(...) - not in allow list
  line 1050: Ogre::Real getAnimationDuration(...) - not in allow list
  line 1062: void setTextureFiltering(...) - not in allow list
  line 1069: void setTextureFiltering(...) - not in allow list
  line 1081: void setTextureFiltering(...) - not in allow list
  line 1083: Ogre::FilterOptions getTextureFiltering(...) - not in allow list
  line 1085: bool isDefaultFiltering(...) - not in allow list
  line 1087: void setTextureCompareEnabled(...) - not in allow list
  line 1088: bool getTextureCompareEnabled(...) - not in allow list
  line 1090: void setTextureCompareFunction(...) - not in allow list
  line 1091: Ogre::CompareFunction getTextureCompareFunction(...) - not in allow list
  line 1100: void setTextureAnisotropy(...) - not in allow list
  line 1102: unsigned int getTextureAnisotropy(...) - not in allow list
  line 1117: void setTextureMipmapBias(...) - not in allow list
  line 1121: float getTextureMipmapBias(...) - not in allow list
  line 1131: void setCompositorReference(...) - not in allow list
  line 1134: Ogre::IdString getReferencedTextureName(...) - not in allow list
  line 1136: size_t getReferencedMRTIndex(...) - not in allow list
  line 1139: Ogre::Pass * getParent(...) - not in allow list
  line 1142: void _prepare(...) - internal API (underscore prefix)
  line 1144: void _unprepare(...) - internal API (underscore prefix)
  line 1146: void _load(...) - internal API (underscore prefix)
  line 1148: void _unload(...) - internal API (underscore prefix)
  line 1150: bool hasViewRelativeTextureCoordinateGeneration(...) - not in allow list
  line 1153: bool isLoaded(...) - not in allow list
  line 1155: void _notifyNeedsRecompile(...) - internal API (underscore prefix)
  line 1162: void setName(...) - not in allow list
  line 1164: const Ogre::String & getName(...) - not in allow list
  line 1170: void setTextureNameAlias(...) - not in allow list
  line 1173: const Ogre::String & getTextureNameAlias(...) - not in allow list
  line 1189: bool applyTextureAliases(...) - not in allow list
  line 1192: void _notifyParent(...) - internal API (underscore prefix)
  line 1195: const Ogre::TexturePtr & _getTexturePtr(...) - internal API (underscore prefix)
  line 1197: const Ogre::TexturePtr & _getTexturePtr(...) - internal API (underscore prefix)
  line 1200: void _setTexturePtr(...) - internal API (underscore prefix)
  line 1202: void _setTexturePtr(...) - internal API (underscore prefix)
  line 1204: size_t calculateSize(...) - not in allow list
  line 1209: Ogre::Controller<Ogre::Real> * _getAnimController(...) - internal API (underscore prefix)
*/

// Registration

int TextureUnitStateBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.TextureUnitState", (void*)getInstance(L, 1));
}

void TextureUnitStateBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", TextureUnitStateBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { 0, 0 }
    };

    registerClass(
        L,
        TextureUnitStateBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, TextureUnitStateBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
