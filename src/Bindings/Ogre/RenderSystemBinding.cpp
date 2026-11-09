// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --class RenderSystem
// Source: ogre/OgreRenderSystem.h class Ogre::RenderSystem
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include <ogre/OgrePrerequisites.h>
#include <ogre/OgreIteratorWrappers.h>
#include <ogre/OgreRenderSystem.h>
#include <ogre/OgreException.h>
#include "Bindings/Ogre/RenderSystemBinding.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{

Ogre::RenderSystem* RenderSystemBinding::getInstance(lua_State* L, int idx)
{
    return checkObject<Ogre::RenderSystem>(L, idx, RenderSystemBinding::getMetatableName());
}

/*
Skipped methods needing manual binding:
  line 110: const Ogre::String & getName(...) - not in allow list
  line 114: const Ogre::String & getFriendlyName(...) - not in allow list
  line 137: Ogre::ConfigOptionMap & getConfigOptions(...) - not in allow list
  line 158: void setConfigOption(...) - not in allow list
  line 162: Ogre::HardwareOcclusionQuery * createHardwareOcclusionQuery(...) - not in allow list
  line 166: void destroyHardwareOcclusionQuery(...) - not in allow list
  line 172: Ogre::String validateConfigOptions(...) - not in allow list
  line 188: Ogre::RenderWindow * _initialise(...) - internal API (underscore prefix)
  line 195: bool isStaticBufferLockable(...) - not in allow list
  line 198: Ogre::RenderSystemCapabilities * createRenderSystemCapabilities(...) - not in allow list
  line 207: Ogre::RenderSystemCapabilities * getMutableCapabilities(...) - not in allow list
  line 215: void useCustomRenderSystemCapabilities(...) - not in allow list
  line 219: void reinitialise(...) - not in allow list
  line 223: void shutdown(...) - not in allow list
  line 228: void setAmbientLight(...) - not in allow list
  line 232: void setShadingType(...) - not in allow list
  line 239: void setLightingEnabled(...) - not in allow list
  line 247: void setWBufferEnabled(...) - not in allow list
  line 251: bool getWBufferEnabled(...) - not in allow list
  line 546: Ogre::RenderWindow * _createRenderWindow(...) - internal API (underscore prefix)
  line 564: bool _createRenderWindows(...) - internal API (underscore prefix)
  line 572: Ogre::MultiRenderTarget * createMultiRenderTarget(...) - not in allow list
  line 575: void destroyRenderWindow(...) - not in allow list
  line 577: void destroyRenderTexture(...) - not in allow list
  line 579: void destroyRenderTarget(...) - not in allow list
  line 583: void attachRenderTarget(...) - not in allow list
  line 587: Ogre::RenderTarget * getRenderTarget(...) - not in allow list
  line 593: Ogre::RenderTarget * detachRenderTarget(...) - not in allow list
  line 599: Ogre::RenderSystem::RenderTargetIterator getRenderTargetIterator(...) - not in allow list
  line 604: Ogre::String getErrorDescription(...) - not in allow list
  line 608: Ogre::HardwareVertexBufferSharedPtr getGlobalInstanceVertexBuffer(...) - not in allow list
  line 611: void setGlobalInstanceVertexBuffer(...) - not in allow list
  line 614: Ogre::VertexDeclaration * getGlobalInstanceVertexBufferVertexDeclaration(...) - not in allow list
  line 617: void setGlobalInstanceVertexBufferVertexDeclaration(...) - not in allow list
  line 620: size_t getGlobalNumberOfInstances(...) - not in allow list
  line 623: void setGlobalNumberOfInstances(...) - not in allow list
  line 627: void setFixedPipelineEnabled(...) - not in allow list
  line 631: bool getFixedPipelineEnabled(...) - not in allow list
  line 638: void setDepthBufferFor(...) - not in allow list
  line 650: void _useLights(...) - internal API (underscore prefix)
  line 653: bool areFixedFunctionLightsInViewSpace(...) - not in allow list
  line 655: void _setWorldMatrix(...) - internal API (underscore prefix)
  line 657: void _setWorldMatrices(...) - internal API (underscore prefix)
  line 659: void _setViewMatrix(...) - internal API (underscore prefix)
  line 661: void _setProjectionMatrix(...) - internal API (underscore prefix)
  line 667: void _setTextureUnitSettings(...) - internal API (underscore prefix)
  line 669: void _setBindingType(...) - internal API (underscore prefix)
  line 671: void _disableTextureUnit(...) - internal API (underscore prefix)
  line 673: void _disableTextureUnitsFrom(...) - internal API (underscore prefix)
  line 707: void _setSurfaceParams(...) - internal API (underscore prefix)
  line 717: void _setPointSpritesEnabled(...) - internal API (underscore prefix)
  line 729: void _setPointParameters(...) - internal API (underscore prefix)
  line 745: void _setTexture(...) - internal API (underscore prefix)
  line 760: void _setTexture(...) - internal API (underscore prefix)
  line 772: void _setVertexTexture(...) - internal API (underscore prefix)
  line 773: void _setGeometryTexture(...) - internal API (underscore prefix)
  line 774: void _setComputeTexture(...) - internal API (underscore prefix)
  line 775: void _setTessellationHullTexture(...) - internal API (underscore prefix)
  line 776: void _setTessellationDomainTexture(...) - internal API (underscore prefix)
  line 787: void _setTextureCoordSet(...) - internal API (underscore prefix)
  line 796: void _setTextureCoordCalculation(...) - internal API (underscore prefix)
  line 805: void _setTextureBlendMode(...) - internal API (underscore prefix)
  line 813: void _setTextureUnitFiltering(...) - internal API (underscore prefix)
  line 821: void _setTextureUnitFiltering(...) - internal API (underscore prefix)
  line 827: void _setTextureUnitCompareEnabled(...) - internal API (underscore prefix)
  line 834: void _setTextureUnitCompareFunction(...) - internal API (underscore prefix)
  line 838: void _setTextureLayerAnisotropy(...) - internal API (underscore prefix)
  line 841: void _setTextureAddressingMode(...) - internal API (underscore prefix)
  line 844: void _setTextureBorderColour(...) - internal API (underscore prefix)
  line 854: void _setTextureMipmapBias(...) - internal API (underscore prefix)
  line 860: void _setTextureMatrix(...) - internal API (underscore prefix)
  line 872: void _setSceneBlending(...) - internal API (underscore prefix)
  line 886: void _setSeparateSceneBlending(...) - internal API (underscore prefix)
  line 895: void _setAlphaRejectSettings(...) - internal API (underscore prefix)
  line 900: void _setTextureProjectionRelativeTo(...) - internal API (underscore prefix)
  line 909: DepthBuffer * _createDepthBufferFor(...) - internal API (underscore prefix)
  line 918: void _cleanupDepthBuffers(...) - internal API (underscore prefix)
  line 924: void _beginFrame(...) - internal API (underscore prefix)
  line 934: Ogre::RenderSystem::RenderSystemContext * _pauseFrame(...) - internal API (underscore prefix)
  line 941: void _resumeFrame(...) - internal API (underscore prefix)
  line 946: void _endFrame(...) - internal API (underscore prefix)
  line 954: void _setViewport(...) - internal API (underscore prefix)
  line 956: Ogre::Viewport * _getViewport(...) - internal API (underscore prefix)
  line 969: void _setCullingMode(...) - internal API (underscore prefix)
  line 971: Ogre::CullingMode _getCullingMode(...) - internal API (underscore prefix)
  line 986: void _setDepthBufferParams(...) - internal API (underscore prefix)
  line 992: void _setDepthBufferCheckEnabled(...) - internal API (underscore prefix)
  line 997: void _setDepthBufferWriteEnabled(...) - internal API (underscore prefix)
  line 1005: void _setDepthBufferFunction(...) - internal API (underscore prefix)
  line 1013: void _setColourBufferWriteEnabled(...) - internal API (underscore prefix)
  line 1036: void _setDepthBias(...) - internal API (underscore prefix)
  line 1048: void _setFog(...) - internal API (underscore prefix)
  line 1052: void _beginGeometryCount(...) - internal API (underscore prefix)
  line 1054: unsigned int _getFaceCount(...) - internal API (underscore prefix)
  line 1056: unsigned int _getBatchCount(...) - internal API (underscore prefix)
  line 1058: unsigned int _getVertexCount(...) - internal API (underscore prefix)
  line 1068: void convertColourValue(...) - not in allow list
  line 1072: Ogre::VertexElementType getColourVertexElementType(...) - not in allow list
  line 1080: void _convertProjectionMatrix(...) - internal API (underscore prefix)
  line 1089: void _makeProjectionMatrix(...) - internal API (underscore prefix)
  line 1098: void _makeProjectionMatrix(...) - internal API (underscore prefix)
  line 1106: void _makeOrthoMatrix(...) - internal API (underscore prefix)
  line 1125: void _applyObliqueDepthProjection(...) - internal API (underscore prefix)
  line 1129: void _setPolygonMode(...) - internal API (underscore prefix)
  line 1150: void setStencilCheckEnabled(...) - not in allow list
  line 1206: void setStencilBufferParams(...) - not in allow list
  line 1217: void setVertexDeclaration(...) - not in allow list
  line 1219: void setVertexBufferBinding(...) - not in allow list
  line 1231: void setNormaliseNormals(...) - not in allow list
  line 1245: void _render(...) - internal API (underscore prefix)
  line 1247: void _renderUsingReadBackAsTexture(...) - internal API (underscore prefix)
  line 1250: const Ogre::RenderSystemCapabilities * getCapabilities(...) - not in allow list
  line 1255: const Ogre::DriverVersion & getDriverVersion(...) - not in allow list
  line 1266: const Ogre::String & _getDefaultViewportMaterialScheme(...) - internal API (underscore prefix)
  line 1272: void bindGpuProgram(...) - not in allow list
  line 1279: void bindGpuProgramParameters(...) - not in allow list
  line 1284: void bindGpuProgramPassIterationParameters(...) - not in allow list
  line 1289: void unbindGpuProgram(...) - not in allow list
  line 1292: bool isGpuProgramBound(...) - not in allow list
  line 1299: Ogre::uint16 getNativeShadingLanguageVersion(...) - not in allow list
  line 1303: void setClipPlanes(...) - not in allow list
  line 1306: void addClipPlane(...) - not in allow list
  line 1308: void addClipPlane(...) - not in allow list
  line 1312: void resetClipPlanes(...) - not in allow list
  line 1315: void _initRenderTargets(...) - internal API (underscore prefix)
  line 1319: void setInvertVertexWinding(...) - not in allow list
  line 1324: bool getInvertVertexWinding(...) - not in allow list
  line 1337: void setScissorTest(...) - not in allow list
  line 1347: void clearFrameBuffer(...) - not in allow list
  line 1359: Ogre::Real getHorizontalTexelOffset(...) - not in allow list
  line 1369: Ogre::Real getVerticalTexelOffset(...) - not in allow list
  line 1379: Ogre::Real getMinimumDepthInputValue(...) - not in allow list
  line 1388: Ogre::Real getMaximumDepthInputValue(...) - not in allow list
  line 1394: void setCurrentPassIterationCount(...) - not in allow list
  line 1405: void setDeriveDepthBias(...) - not in allow list
  line 1417: void _setRenderTarget(...) - internal API (underscore prefix)
  line 1450: void addListener(...) - not in allow list
  line 1453: void removeListener(...) - not in allow list
  line 1459: const Ogre::StringVector & getRenderSystemEvents(...) - not in allow list
  line 1477: void preExtraThreadsStarted(...) - not in allow list
  line 1483: void postExtraThreadsStarted(...) - not in allow list
  line 1497: void registerThread(...) - not in allow list
  line 1502: void unregisterThread(...) - not in allow list
  line 1508: unsigned int getDisplayMonitorCount(...) - not in allow list
  line 1513: void beginProfileEvent(...) - not in allow list
  line 1518: void endProfileEvent(...) - not in allow list
  line 1524: void markProfileEvent(...) - not in allow list
  line 1528: bool hasAnisotropicMipMapFilter(...) - not in allow list
  line 1535: void getCustomAttribute(...) - not in allow list
  line 1545: bool setDrawBuffer(...) - not in allow list
*/

// Registration

int RenderSystemBinding::tostring(lua_State* L)
{
    return genericTostringPtr(L, "Ogre.RenderSystem", (void*)getInstance(L, 1));
}

void RenderSystemBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       noopGc },
        { "__tostring", RenderSystemBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { 0, 0 }
    };

    registerClass(
        L,
        RenderSystemBinding::getMetatableName(),
        meta,
        methods,
        genericPropertyIndex,
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, RenderSystemBinding::getMetatableName());
    lua_newtable(L);
    lua_setfield(L, -2, "__getters");

    lua_newtable(L);
    lua_setfield(L, -2, "__setters");
    lua_pop(L, 1);
}

} // namespace KenshiLua
