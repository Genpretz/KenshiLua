// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --all
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include "Bindings/Ogre/OgreEnumBinding.h"
#include "Lua/BindingHelpers.h"

#include <ogre/OgreAnimation.h>
#include <ogre/OgreAxisAlignedBox.h>
#include <ogre/OgreBlendMode.h>
#include <ogre/OgreCommon.h>
#include <ogre/OgreFrustum.h>
#include <ogre/OgreInstanceManager.h>
#include <ogre/OgreLight.h>
#include <ogre/OgreLog.h>
#include <ogre/OgreNode.h>
#include <ogre/OgrePixelFormat.h>
#include <ogre/OgrePlane.h>
#include <ogre/OgreRenderOperation.h>
#include <ogre/OgreRenderQueue.h>
#include <ogre/OgreRenderTarget.h>
#include <ogre/OgreResource.h>
#include <ogre/OgreSceneManager.h>
#include <ogre/OgreTexture.h>

namespace KenshiLua
{
    // OgreAnimation.h

    void registerOgreAnimationInterpolationMode(lua_State* L)
    {
        lua_createtable(L, 0, 2);

        setEnum(L, "IM_LINEAR", Ogre::Animation::IM_LINEAR);
        setEnum(L, "IM_SPLINE", Ogre::Animation::IM_SPLINE);

        setNestedClassTable(L, "Ogre.Animation", "InterpolationMode");
        lua_pop(L, 1);
    }

    void registerOgreAnimationRotationInterpolationMode(lua_State* L)
    {
        lua_createtable(L, 0, 2);

        setEnum(L, "RIM_LINEAR", Ogre::Animation::RIM_LINEAR);
        setEnum(L, "RIM_SPHERICAL", Ogre::Animation::RIM_SPHERICAL);

        setNestedClassTable(L, "Ogre.Animation", "RotationInterpolationMode");
        lua_pop(L, 1);
    }

    // OgreAxisAlignedBox.h

    void registerOgreAxisAlignedBoxExtent(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "EXTENT_NULL", Ogre::AxisAlignedBox::EXTENT_NULL);
        setEnum(L, "EXTENT_FINITE", Ogre::AxisAlignedBox::EXTENT_FINITE);
        setEnum(L, "EXTENT_INFINITE", Ogre::AxisAlignedBox::EXTENT_INFINITE);

        setNestedClassTable(L, "Ogre.AxisAlignedBox", "Extent");
        lua_pop(L, 1);
    }

    void registerOgreAxisAlignedBoxCornerEnum(lua_State* L)
    {
        lua_createtable(L, 0, 8);

        setEnum(L, "FAR_LEFT_BOTTOM", Ogre::AxisAlignedBox::FAR_LEFT_BOTTOM);
        setEnum(L, "FAR_LEFT_TOP", Ogre::AxisAlignedBox::FAR_LEFT_TOP);
        setEnum(L, "FAR_RIGHT_TOP", Ogre::AxisAlignedBox::FAR_RIGHT_TOP);
        setEnum(L, "FAR_RIGHT_BOTTOM", Ogre::AxisAlignedBox::FAR_RIGHT_BOTTOM);
        setEnum(L, "NEAR_RIGHT_BOTTOM", Ogre::AxisAlignedBox::NEAR_RIGHT_BOTTOM);
        setEnum(L, "NEAR_LEFT_BOTTOM", Ogre::AxisAlignedBox::NEAR_LEFT_BOTTOM);
        setEnum(L, "NEAR_LEFT_TOP", Ogre::AxisAlignedBox::NEAR_LEFT_TOP);
        setEnum(L, "NEAR_RIGHT_TOP", Ogre::AxisAlignedBox::NEAR_RIGHT_TOP);

        setNestedClassTable(L, "Ogre.AxisAlignedBox", "CornerEnum");
        lua_pop(L, 1);
    }

    // OgreBlendMode.h

    void registerOgreSceneBlendType(lua_State* L)
    {
        lua_createtable(L, 0, 5);

        setEnum(L, "SBT_TRANSPARENT_ALPHA", Ogre::SBT_TRANSPARENT_ALPHA);
        setEnum(L, "SBT_TRANSPARENT_COLOUR", Ogre::SBT_TRANSPARENT_COLOUR);
        setEnum(L, "SBT_ADD", Ogre::SBT_ADD);
        setEnum(L, "SBT_MODULATE", Ogre::SBT_MODULATE);
        setEnum(L, "SBT_REPLACE", Ogre::SBT_REPLACE);

        setNestedClassTable(L, "Ogre", "SceneBlendType");
        lua_pop(L, 1);
    }

    void registerOgreSceneBlendFactor(lua_State* L)
    {
        lua_createtable(L, 0, 10);

        setEnum(L, "SBF_ONE", Ogre::SBF_ONE);
        setEnum(L, "SBF_ZERO", Ogre::SBF_ZERO);
        setEnum(L, "SBF_DEST_COLOUR", Ogre::SBF_DEST_COLOUR);
        setEnum(L, "SBF_SOURCE_COLOUR", Ogre::SBF_SOURCE_COLOUR);
        setEnum(L, "SBF_ONE_MINUS_DEST_COLOUR", Ogre::SBF_ONE_MINUS_DEST_COLOUR);
        setEnum(L, "SBF_ONE_MINUS_SOURCE_COLOUR", Ogre::SBF_ONE_MINUS_SOURCE_COLOUR);
        setEnum(L, "SBF_DEST_ALPHA", Ogre::SBF_DEST_ALPHA);
        setEnum(L, "SBF_SOURCE_ALPHA", Ogre::SBF_SOURCE_ALPHA);
        setEnum(L, "SBF_ONE_MINUS_DEST_ALPHA", Ogre::SBF_ONE_MINUS_DEST_ALPHA);
        setEnum(L, "SBF_ONE_MINUS_SOURCE_ALPHA", Ogre::SBF_ONE_MINUS_SOURCE_ALPHA);

        setNestedClassTable(L, "Ogre", "SceneBlendFactor");
        lua_pop(L, 1);
    }

    void registerOgreSceneBlendOperation(lua_State* L)
    {
        lua_createtable(L, 0, 5);

        setEnum(L, "SBO_ADD", Ogre::SBO_ADD);
        setEnum(L, "SBO_SUBTRACT", Ogre::SBO_SUBTRACT);
        setEnum(L, "SBO_REVERSE_SUBTRACT", Ogre::SBO_REVERSE_SUBTRACT);
        setEnum(L, "SBO_MIN", Ogre::SBO_MIN);
        setEnum(L, "SBO_MAX", Ogre::SBO_MAX);

        setNestedClassTable(L, "Ogre", "SceneBlendOperation");
        lua_pop(L, 1);
    }

    // OgreCommon.h

    void registerOgreCompareFunction(lua_State* L)
    {
        lua_createtable(L, 0, 8);

        setEnum(L, "CMPF_ALWAYS_FAIL", Ogre::CMPF_ALWAYS_FAIL);
        setEnum(L, "CMPF_ALWAYS_PASS", Ogre::CMPF_ALWAYS_PASS);
        setEnum(L, "CMPF_LESS", Ogre::CMPF_LESS);
        setEnum(L, "CMPF_LESS_EQUAL", Ogre::CMPF_LESS_EQUAL);
        setEnum(L, "CMPF_EQUAL", Ogre::CMPF_EQUAL);
        setEnum(L, "CMPF_NOT_EQUAL", Ogre::CMPF_NOT_EQUAL);
        setEnum(L, "CMPF_GREATER_EQUAL", Ogre::CMPF_GREATER_EQUAL);
        setEnum(L, "CMPF_GREATER", Ogre::CMPF_GREATER);

        setNestedClassTable(L, "Ogre", "CompareFunction");
        lua_pop(L, 1);
    }

    void registerOgreTextureFilterOptions(lua_State* L)
    {
        lua_createtable(L, 0, 4);

        setEnum(L, "TFO_NONE", Ogre::TFO_NONE);
        setEnum(L, "TFO_BILINEAR", Ogre::TFO_BILINEAR);
        setEnum(L, "TFO_TRILINEAR", Ogre::TFO_TRILINEAR);
        setEnum(L, "TFO_ANISOTROPIC", Ogre::TFO_ANISOTROPIC);

        setNestedClassTable(L, "Ogre", "TextureFilterOptions");
        lua_pop(L, 1);
    }

    void registerOgreFilterType(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "FT_MIN", Ogre::FT_MIN);
        setEnum(L, "FT_MAG", Ogre::FT_MAG);
        setEnum(L, "FT_MIP", Ogre::FT_MIP);

        setNestedClassTable(L, "Ogre", "FilterType");
        lua_pop(L, 1);
    }

    void registerOgreFilterOptions(lua_State* L)
    {
        lua_createtable(L, 0, 4);

        setEnum(L, "FO_NONE", Ogre::FO_NONE);
        setEnum(L, "FO_POINT", Ogre::FO_POINT);
        setEnum(L, "FO_LINEAR", Ogre::FO_LINEAR);
        setEnum(L, "FO_ANISOTROPIC", Ogre::FO_ANISOTROPIC);

        setNestedClassTable(L, "Ogre", "FilterOptions");
        lua_pop(L, 1);
    }

    void registerOgreShadeOptions(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "SO_FLAT", Ogre::SO_FLAT);
        setEnum(L, "SO_GOURAUD", Ogre::SO_GOURAUD);
        setEnum(L, "SO_PHONG", Ogre::SO_PHONG);

        setNestedClassTable(L, "Ogre", "ShadeOptions");
        lua_pop(L, 1);
    }

    void registerOgreFogMode(lua_State* L)
    {
        lua_createtable(L, 0, 4);

        setEnum(L, "FOG_NONE", Ogre::FOG_NONE);
        setEnum(L, "FOG_EXP", Ogre::FOG_EXP);
        setEnum(L, "FOG_EXP2", Ogre::FOG_EXP2);
        setEnum(L, "FOG_LINEAR", Ogre::FOG_LINEAR);

        setNestedClassTable(L, "Ogre", "FogMode");
        lua_pop(L, 1);
    }

    void registerOgreCullingMode(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "CULL_NONE", Ogre::CULL_NONE);
        setEnum(L, "CULL_CLOCKWISE", Ogre::CULL_CLOCKWISE);
        setEnum(L, "CULL_ANTICLOCKWISE", Ogre::CULL_ANTICLOCKWISE);

        setNestedClassTable(L, "Ogre", "CullingMode");
        lua_pop(L, 1);
    }

    void registerOgreManualCullingMode(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "MANUAL_CULL_NONE", Ogre::MANUAL_CULL_NONE);
        setEnum(L, "MANUAL_CULL_BACK", Ogre::MANUAL_CULL_BACK);
        setEnum(L, "MANUAL_CULL_FRONT", Ogre::MANUAL_CULL_FRONT);

        setNestedClassTable(L, "Ogre", "ManualCullingMode");
        lua_pop(L, 1);
    }

    void registerOgrePolygonMode(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "PM_POINTS", Ogre::PM_POINTS);
        setEnum(L, "PM_WIREFRAME", Ogre::PM_WIREFRAME);
        setEnum(L, "PM_SOLID", Ogre::PM_SOLID);

        setNestedClassTable(L, "Ogre", "PolygonMode");
        lua_pop(L, 1);
    }

    void registerOgreFrameBufferType(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "FBT_COLOUR", Ogre::FBT_COLOUR);
        setEnum(L, "FBT_DEPTH", Ogre::FBT_DEPTH);
        setEnum(L, "FBT_STENCIL", Ogre::FBT_STENCIL);

        setNestedClassTable(L, "Ogre", "FrameBufferType");
        lua_pop(L, 1);
    }

    void registerOgreInstanceManagerFlags(lua_State* L)
    {
        lua_createtable(L, 0, 7);

        setEnum(L, "IM_USE16BIT", Ogre::IM_USE16BIT);
        setEnum(L, "IM_VTFBESTFIT", Ogre::IM_VTFBESTFIT);
        setEnum(L, "IM_VTFBONEMATRIXLOOKUP", Ogre::IM_VTFBONEMATRIXLOOKUP);
        setEnum(L, "IM_USEBONEDUALQUATERNIONS", Ogre::IM_USEBONEDUALQUATERNIONS);
        setEnum(L, "IM_USEONEWEIGHT", Ogre::IM_USEONEWEIGHT);
        setEnum(L, "IM_FORCEONEWEIGHT", Ogre::IM_FORCEONEWEIGHT);
        setEnum(L, "IM_USEALL", Ogre::IM_USEALL);

        setNestedClassTable(L, "Ogre", "InstanceManagerFlags");
        lua_pop(L, 1);
    }

    void registerOgreSceneMemoryMgrTypes(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "SCENE_DYNAMIC", Ogre::SCENE_DYNAMIC);
        setEnum(L, "SCENE_STATIC", Ogre::SCENE_STATIC);
        setEnum(L, "NUM_SCENE_MEMORY_MANAGER_TYPES", Ogre::NUM_SCENE_MEMORY_MANAGER_TYPES);

        setNestedClassTable(L, "Ogre", "SceneMemoryMgrTypes");
        lua_pop(L, 1);
    }

    // OgreFrustum.h

    void registerOgreOrientationMode(lua_State* L)
    {
        lua_createtable(L, 0, 7);

        setEnum(L, "OR_DEGREE_0", Ogre::OR_DEGREE_0);
        setEnum(L, "OR_DEGREE_90", Ogre::OR_DEGREE_90);
        setEnum(L, "OR_DEGREE_180", Ogre::OR_DEGREE_180);
        setEnum(L, "OR_DEGREE_270", Ogre::OR_DEGREE_270);
        setEnum(L, "OR_PORTRAIT", Ogre::OR_PORTRAIT);
        setEnum(L, "OR_LANDSCAPERIGHT", Ogre::OR_LANDSCAPERIGHT);
        setEnum(L, "OR_LANDSCAPELEFT", Ogre::OR_LANDSCAPELEFT);

        setNestedClassTable(L, "Ogre", "OrientationMode");
        lua_pop(L, 1);
    }

    void registerOgreProjectionType(lua_State* L)
    {
        lua_createtable(L, 0, 2);

        setEnum(L, "PT_ORTHOGRAPHIC", Ogre::PT_ORTHOGRAPHIC);
        setEnum(L, "PT_PERSPECTIVE", Ogre::PT_PERSPECTIVE);

        setNestedClassTable(L, "Ogre", "ProjectionType");
        lua_pop(L, 1);
    }

    void registerOgreFrustumPlane(lua_State* L)
    {
        lua_createtable(L, 0, 6);

        setEnum(L, "FRUSTUM_PLANE_NEAR", Ogre::FRUSTUM_PLANE_NEAR);
        setEnum(L, "FRUSTUM_PLANE_FAR", Ogre::FRUSTUM_PLANE_FAR);
        setEnum(L, "FRUSTUM_PLANE_LEFT", Ogre::FRUSTUM_PLANE_LEFT);
        setEnum(L, "FRUSTUM_PLANE_RIGHT", Ogre::FRUSTUM_PLANE_RIGHT);
        setEnum(L, "FRUSTUM_PLANE_TOP", Ogre::FRUSTUM_PLANE_TOP);
        setEnum(L, "FRUSTUM_PLANE_BOTTOM", Ogre::FRUSTUM_PLANE_BOTTOM);

        setNestedClassTable(L, "Ogre", "FrustumPlane");
        lua_pop(L, 1);
    }

    // OgreInstanceManager.h

    void registerOgreInstanceManagerInstancingTechnique(lua_State* L)
    {
        lua_createtable(L, 0, 5);

        setEnum(L, "ShaderBased", Ogre::InstanceManager::ShaderBased);
        setEnum(L, "TextureVTF", Ogre::InstanceManager::TextureVTF);
        setEnum(L, "HWInstancingBasic", Ogre::InstanceManager::HWInstancingBasic);
        setEnum(L, "HWInstancingVTF", Ogre::InstanceManager::HWInstancingVTF);
        setEnum(L, "InstancingTechniquesCount", Ogre::InstanceManager::InstancingTechniquesCount);

        setNestedClassTable(L, "Ogre.InstanceManager", "InstancingTechnique");
        lua_pop(L, 1);
    }

    void registerOgreInstanceManagerBatchSettingId(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "CAST_SHADOWS", Ogre::InstanceManager::CAST_SHADOWS);
        setEnum(L, "SHOW_BOUNDINGBOX", Ogre::InstanceManager::SHOW_BOUNDINGBOX);
        setEnum(L, "NUM_SETTINGS", Ogre::InstanceManager::NUM_SETTINGS);

        setNestedClassTable(L, "Ogre.InstanceManager", "BatchSettingId");
        lua_pop(L, 1);
    }

    // OgreLight.h

    void registerOgreLightLightTypes(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "LT_POINT", Ogre::Light::LT_POINT);
        setEnum(L, "LT_DIRECTIONAL", Ogre::Light::LT_DIRECTIONAL);
        setEnum(L, "LT_SPOTLIGHT", Ogre::Light::LT_SPOTLIGHT);

        setNestedClassTable(L, "Ogre.Light", "LightTypes");
        lua_pop(L, 1);
    }

    // OgreLog.h

    void registerOgreLoggingLevel(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "LL_LOW", Ogre::LL_LOW);
        setEnum(L, "LL_NORMAL", Ogre::LL_NORMAL);
        setEnum(L, "LL_BOREME", Ogre::LL_BOREME);

        setNestedClassTable(L, "Ogre", "LoggingLevel");
        lua_pop(L, 1);
    }

    void registerOgreLogMessageLevel(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "LML_TRIVIAL", Ogre::LML_TRIVIAL);
        setEnum(L, "LML_NORMAL", Ogre::LML_NORMAL);
        setEnum(L, "LML_CRITICAL", Ogre::LML_CRITICAL);

        setNestedClassTable(L, "Ogre", "LogMessageLevel");
        lua_pop(L, 1);
    }

    // OgreNode.h

    void registerOgreNodeTransformSpace(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "TS_LOCAL", Ogre::Node::TS_LOCAL);
        setEnum(L, "TS_PARENT", Ogre::Node::TS_PARENT);
        setEnum(L, "TS_WORLD", Ogre::Node::TS_WORLD);

        setNestedClassTable(L, "Ogre.Node", "TransformSpace");
        lua_pop(L, 1);
    }

    // OgrePixelFormat.h

    void registerOgrePixelFormat(lua_State* L)
    {
        lua_createtable(L, 0, 103);

        setEnum(L, "PF_UNKNOWN", Ogre::PF_UNKNOWN);
        setEnum(L, "PF_L8", Ogre::PF_L8);
        setEnum(L, "PF_BYTE_L", Ogre::PF_BYTE_L);
        setEnum(L, "PF_L16", Ogre::PF_L16);
        setEnum(L, "PF_SHORT_L", Ogre::PF_SHORT_L);
        setEnum(L, "PF_A8", Ogre::PF_A8);
        setEnum(L, "PF_BYTE_A", Ogre::PF_BYTE_A);
        setEnum(L, "PF_A4L4", Ogre::PF_A4L4);
        setEnum(L, "PF_BYTE_LA", Ogre::PF_BYTE_LA);
        setEnum(L, "PF_R5G6B5", Ogre::PF_R5G6B5);
        setEnum(L, "PF_B5G6R5", Ogre::PF_B5G6R5);
        setEnum(L, "PF_R3G3B2", Ogre::PF_R3G3B2);
        setEnum(L, "PF_A4R4G4B4", Ogre::PF_A4R4G4B4);
        setEnum(L, "PF_A1R5G5B5", Ogre::PF_A1R5G5B5);
        setEnum(L, "PF_R8G8B8", Ogre::PF_R8G8B8);
        setEnum(L, "PF_B8G8R8", Ogre::PF_B8G8R8);
        setEnum(L, "PF_A8R8G8B8", Ogre::PF_A8R8G8B8);
        setEnum(L, "PF_A8B8G8R8", Ogre::PF_A8B8G8R8);
        setEnum(L, "PF_B8G8R8A8", Ogre::PF_B8G8R8A8);
        setEnum(L, "PF_R8G8B8A8", Ogre::PF_R8G8B8A8);
        setEnum(L, "PF_X8R8G8B8", Ogre::PF_X8R8G8B8);
        setEnum(L, "PF_X8B8G8R8", Ogre::PF_X8B8G8R8);
        setEnum(L, "PF_BYTE_RGB", Ogre::PF_BYTE_RGB);
        setEnum(L, "PF_BYTE_BGR", Ogre::PF_BYTE_BGR);
        setEnum(L, "PF_BYTE_BGRA", Ogre::PF_BYTE_BGRA);
        setEnum(L, "PF_BYTE_RGBA", Ogre::PF_BYTE_RGBA);
        setEnum(L, "PF_A2R10G10B10", Ogre::PF_A2R10G10B10);
        setEnum(L, "PF_A2B10G10R10", Ogre::PF_A2B10G10R10);
        setEnum(L, "PF_DXT1", Ogre::PF_DXT1);
        setEnum(L, "PF_DXT2", Ogre::PF_DXT2);
        setEnum(L, "PF_DXT3", Ogre::PF_DXT3);
        setEnum(L, "PF_DXT4", Ogre::PF_DXT4);
        setEnum(L, "PF_DXT5", Ogre::PF_DXT5);
        setEnum(L, "PF_FLOAT16_R", Ogre::PF_FLOAT16_R);
        setEnum(L, "PF_FLOAT16_RGB", Ogre::PF_FLOAT16_RGB);
        setEnum(L, "PF_FLOAT16_RGBA", Ogre::PF_FLOAT16_RGBA);
        setEnum(L, "PF_FLOAT32_R", Ogre::PF_FLOAT32_R);
        setEnum(L, "PF_FLOAT32_RGB", Ogre::PF_FLOAT32_RGB);
        setEnum(L, "PF_FLOAT32_RGBA", Ogre::PF_FLOAT32_RGBA);
        setEnum(L, "PF_FLOAT16_GR", Ogre::PF_FLOAT16_GR);
        setEnum(L, "PF_FLOAT32_GR", Ogre::PF_FLOAT32_GR);
        setEnum(L, "PF_DEPTH", Ogre::PF_DEPTH);
        setEnum(L, "PF_SHORT_RGBA", Ogre::PF_SHORT_RGBA);
        setEnum(L, "PF_SHORT_GR", Ogre::PF_SHORT_GR);
        setEnum(L, "PF_SHORT_RGB", Ogre::PF_SHORT_RGB);
        setEnum(L, "PF_PVRTC_RGB2", Ogre::PF_PVRTC_RGB2);
        setEnum(L, "PF_PVRTC_RGBA2", Ogre::PF_PVRTC_RGBA2);
        setEnum(L, "PF_PVRTC_RGB4", Ogre::PF_PVRTC_RGB4);
        setEnum(L, "PF_PVRTC_RGBA4", Ogre::PF_PVRTC_RGBA4);
        setEnum(L, "PF_PVRTC2_2BPP", Ogre::PF_PVRTC2_2BPP);
        setEnum(L, "PF_PVRTC2_4BPP", Ogre::PF_PVRTC2_4BPP);
        setEnum(L, "PF_R11G11B10_FLOAT", Ogre::PF_R11G11B10_FLOAT);
        setEnum(L, "PF_R8_UINT", Ogre::PF_R8_UINT);
        setEnum(L, "PF_R8G8_UINT", Ogre::PF_R8G8_UINT);
        setEnum(L, "PF_R8G8B8_UINT", Ogre::PF_R8G8B8_UINT);
        setEnum(L, "PF_R8G8B8A8_UINT", Ogre::PF_R8G8B8A8_UINT);
        setEnum(L, "PF_R16_UINT", Ogre::PF_R16_UINT);
        setEnum(L, "PF_R16G16_UINT", Ogre::PF_R16G16_UINT);
        setEnum(L, "PF_R16G16B16_UINT", Ogre::PF_R16G16B16_UINT);
        setEnum(L, "PF_R16G16B16A16_UINT", Ogre::PF_R16G16B16A16_UINT);
        setEnum(L, "PF_R32_UINT", Ogre::PF_R32_UINT);
        setEnum(L, "PF_R32G32_UINT", Ogre::PF_R32G32_UINT);
        setEnum(L, "PF_R32G32B32_UINT", Ogre::PF_R32G32B32_UINT);
        setEnum(L, "PF_R32G32B32A32_UINT", Ogre::PF_R32G32B32A32_UINT);
        setEnum(L, "PF_R8_SINT", Ogre::PF_R8_SINT);
        setEnum(L, "PF_R8G8_SINT", Ogre::PF_R8G8_SINT);
        setEnum(L, "PF_R8G8B8_SINT", Ogre::PF_R8G8B8_SINT);
        setEnum(L, "PF_R8G8B8A8_SINT", Ogre::PF_R8G8B8A8_SINT);
        setEnum(L, "PF_R16_SINT", Ogre::PF_R16_SINT);
        setEnum(L, "PF_R16G16_SINT", Ogre::PF_R16G16_SINT);
        setEnum(L, "PF_R16G16B16_SINT", Ogre::PF_R16G16B16_SINT);
        setEnum(L, "PF_R16G16B16A16_SINT", Ogre::PF_R16G16B16A16_SINT);
        setEnum(L, "PF_R32_SINT", Ogre::PF_R32_SINT);
        setEnum(L, "PF_R32G32_SINT", Ogre::PF_R32G32_SINT);
        setEnum(L, "PF_R32G32B32_SINT", Ogre::PF_R32G32B32_SINT);
        setEnum(L, "PF_R32G32B32A32_SINT", Ogre::PF_R32G32B32A32_SINT);
        setEnum(L, "PF_R9G9B9E5_SHAREDEXP", Ogre::PF_R9G9B9E5_SHAREDEXP);
        setEnum(L, "PF_BC4_UNORM", Ogre::PF_BC4_UNORM);
        setEnum(L, "PF_BC4_SNORM", Ogre::PF_BC4_SNORM);
        setEnum(L, "PF_BC5_UNORM", Ogre::PF_BC5_UNORM);
        setEnum(L, "PF_BC5_SNORM", Ogre::PF_BC5_SNORM);
        setEnum(L, "PF_BC6H_UF16", Ogre::PF_BC6H_UF16);
        setEnum(L, "PF_BC6H_SF16", Ogre::PF_BC6H_SF16);
        setEnum(L, "PF_BC7_UNORM", Ogre::PF_BC7_UNORM);
        setEnum(L, "PF_BC7_UNORM_SRGB", Ogre::PF_BC7_UNORM_SRGB);
        setEnum(L, "PF_R8", Ogre::PF_R8);
        setEnum(L, "PF_RG8", Ogre::PF_RG8);
        setEnum(L, "PF_R8_SNORM", Ogre::PF_R8_SNORM);
        setEnum(L, "PF_R8G8_SNORM", Ogre::PF_R8G8_SNORM);
        setEnum(L, "PF_R8G8B8_SNORM", Ogre::PF_R8G8B8_SNORM);
        setEnum(L, "PF_R8G8B8A8_SNORM", Ogre::PF_R8G8B8A8_SNORM);
        setEnum(L, "PF_R16_SNORM", Ogre::PF_R16_SNORM);
        setEnum(L, "PF_R16G16_SNORM", Ogre::PF_R16G16_SNORM);
        setEnum(L, "PF_R16G16B16_SNORM", Ogre::PF_R16G16B16_SNORM);
        setEnum(L, "PF_R16G16B16A16_SNORM", Ogre::PF_R16G16B16A16_SNORM);
        setEnum(L, "PF_ETC1_RGB8", Ogre::PF_ETC1_RGB8);
        setEnum(L, "PF_ETC2_RGB8", Ogre::PF_ETC2_RGB8);
        setEnum(L, "PF_ETC2_RGBA8", Ogre::PF_ETC2_RGBA8);
        setEnum(L, "PF_ETC2_RGB8A1", Ogre::PF_ETC2_RGB8A1);
        setEnum(L, "PF_ATC_RGB", Ogre::PF_ATC_RGB);
        setEnum(L, "PF_ATC_RGBA_EXPLICIT_ALPHA", Ogre::PF_ATC_RGBA_EXPLICIT_ALPHA);
        setEnum(L, "PF_ATC_RGBA_INTERPOLATED_ALPHA", Ogre::PF_ATC_RGBA_INTERPOLATED_ALPHA);
        setEnum(L, "PF_COUNT", Ogre::PF_COUNT);

        setNestedClassTable(L, "Ogre", "PixelFormat");
        lua_pop(L, 1);
    }

    // OgrePlane.h

    void registerOgrePlaneSide(lua_State* L)
    {
        lua_createtable(L, 0, 4);

        setEnum(L, "NO_SIDE", Ogre::Plane::NO_SIDE);
        setEnum(L, "POSITIVE_SIDE", Ogre::Plane::POSITIVE_SIDE);
        setEnum(L, "NEGATIVE_SIDE", Ogre::Plane::NEGATIVE_SIDE);
        setEnum(L, "BOTH_SIDE", Ogre::Plane::BOTH_SIDE);

        setNestedClassTable(L, "Ogre.Plane", "Side");
        lua_pop(L, 1);
    }

    // OgreRenderOperation.h

    void registerOgreRenderOperationOperationType(lua_State* L)
    {
        lua_createtable(L, 0, 38);

        setEnum(L, "OT_POINT_LIST", Ogre::RenderOperation::OT_POINT_LIST);
        setEnum(L, "OT_LINE_LIST", Ogre::RenderOperation::OT_LINE_LIST);
        setEnum(L, "OT_LINE_STRIP", Ogre::RenderOperation::OT_LINE_STRIP);
        setEnum(L, "OT_TRIANGLE_LIST", Ogre::RenderOperation::OT_TRIANGLE_LIST);
        setEnum(L, "OT_TRIANGLE_STRIP", Ogre::RenderOperation::OT_TRIANGLE_STRIP);
        setEnum(L, "OT_TRIANGLE_FAN", Ogre::RenderOperation::OT_TRIANGLE_FAN);
        setEnum(L, "OT_PATCH_1_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_1_CONTROL_POINT);
        setEnum(L, "OT_PATCH_2_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_2_CONTROL_POINT);
        setEnum(L, "OT_PATCH_3_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_3_CONTROL_POINT);
        setEnum(L, "OT_PATCH_4_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_4_CONTROL_POINT);
        setEnum(L, "OT_PATCH_5_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_5_CONTROL_POINT);
        setEnum(L, "OT_PATCH_6_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_6_CONTROL_POINT);
        setEnum(L, "OT_PATCH_7_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_7_CONTROL_POINT);
        setEnum(L, "OT_PATCH_8_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_8_CONTROL_POINT);
        setEnum(L, "OT_PATCH_9_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_9_CONTROL_POINT);
        setEnum(L, "OT_PATCH_10_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_10_CONTROL_POINT);
        setEnum(L, "OT_PATCH_11_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_11_CONTROL_POINT);
        setEnum(L, "OT_PATCH_12_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_12_CONTROL_POINT);
        setEnum(L, "OT_PATCH_13_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_13_CONTROL_POINT);
        setEnum(L, "OT_PATCH_14_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_14_CONTROL_POINT);
        setEnum(L, "OT_PATCH_15_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_15_CONTROL_POINT);
        setEnum(L, "OT_PATCH_16_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_16_CONTROL_POINT);
        setEnum(L, "OT_PATCH_17_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_17_CONTROL_POINT);
        setEnum(L, "OT_PATCH_18_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_18_CONTROL_POINT);
        setEnum(L, "OT_PATCH_19_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_19_CONTROL_POINT);
        setEnum(L, "OT_PATCH_20_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_20_CONTROL_POINT);
        setEnum(L, "OT_PATCH_21_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_21_CONTROL_POINT);
        setEnum(L, "OT_PATCH_22_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_22_CONTROL_POINT);
        setEnum(L, "OT_PATCH_23_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_23_CONTROL_POINT);
        setEnum(L, "OT_PATCH_24_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_24_CONTROL_POINT);
        setEnum(L, "OT_PATCH_25_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_25_CONTROL_POINT);
        setEnum(L, "OT_PATCH_26_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_26_CONTROL_POINT);
        setEnum(L, "OT_PATCH_27_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_27_CONTROL_POINT);
        setEnum(L, "OT_PATCH_28_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_28_CONTROL_POINT);
        setEnum(L, "OT_PATCH_29_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_29_CONTROL_POINT);
        setEnum(L, "OT_PATCH_30_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_30_CONTROL_POINT);
        setEnum(L, "OT_PATCH_31_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_31_CONTROL_POINT);
        setEnum(L, "OT_PATCH_32_CONTROL_POINT", Ogre::RenderOperation::OT_PATCH_32_CONTROL_POINT);

        setNestedClassTable(L, "Ogre.RenderOperation", "OperationType");
        lua_pop(L, 1);
    }

    // OgreRenderQueue.h

    void registerOgreRenderQueueGroupID(lua_State* L)
    {
        lua_createtable(L, 0, 16);

        setEnum(L, "RENDER_QUEUE_BACKGROUND", Ogre::RENDER_QUEUE_BACKGROUND);
        setEnum(L, "RENDER_QUEUE_SKIES_EARLY", Ogre::RENDER_QUEUE_SKIES_EARLY);
        setEnum(L, "RENDER_QUEUE_1", Ogre::RENDER_QUEUE_1);
        setEnum(L, "RENDER_QUEUE_2", Ogre::RENDER_QUEUE_2);
        setEnum(L, "RENDER_QUEUE_WORLD_GEOMETRY_1", Ogre::RENDER_QUEUE_WORLD_GEOMETRY_1);
        setEnum(L, "RENDER_QUEUE_3", Ogre::RENDER_QUEUE_3);
        setEnum(L, "RENDER_QUEUE_4", Ogre::RENDER_QUEUE_4);
        setEnum(L, "RENDER_QUEUE_MAIN", Ogre::RENDER_QUEUE_MAIN);
        setEnum(L, "RENDER_QUEUE_6", Ogre::RENDER_QUEUE_6);
        setEnum(L, "RENDER_QUEUE_7", Ogre::RENDER_QUEUE_7);
        setEnum(L, "RENDER_QUEUE_WORLD_GEOMETRY_2", Ogre::RENDER_QUEUE_WORLD_GEOMETRY_2);
        setEnum(L, "RENDER_QUEUE_8", Ogre::RENDER_QUEUE_8);
        setEnum(L, "RENDER_QUEUE_9", Ogre::RENDER_QUEUE_9);
        setEnum(L, "RENDER_QUEUE_SKIES_LATE", Ogre::RENDER_QUEUE_SKIES_LATE);
        setEnum(L, "RENDER_QUEUE_OVERLAY", Ogre::RENDER_QUEUE_OVERLAY);
        setEnum(L, "RENDER_QUEUE_MAX", Ogre::RENDER_QUEUE_MAX);

        setNestedClassTable(L, "Ogre", "RenderQueueGroupID");
        lua_pop(L, 1);
    }

    // OgreRenderTarget.h

    void registerOgreRenderTargetStatFlags(lua_State* L)
    {
        lua_createtable(L, 0, 7);

        setEnum(L, "SF_NONE", Ogre::RenderTarget::SF_NONE);
        setEnum(L, "SF_FPS", Ogre::RenderTarget::SF_FPS);
        setEnum(L, "SF_AVG_FPS", Ogre::RenderTarget::SF_AVG_FPS);
        setEnum(L, "SF_BEST_FPS", Ogre::RenderTarget::SF_BEST_FPS);
        setEnum(L, "SF_WORST_FPS", Ogre::RenderTarget::SF_WORST_FPS);
        setEnum(L, "SF_TRIANGLE_COUNT", Ogre::RenderTarget::SF_TRIANGLE_COUNT);
        setEnum(L, "SF_ALL", Ogre::RenderTarget::SF_ALL);

        setNestedClassTable(L, "Ogre.RenderTarget", "StatFlags");
        lua_pop(L, 1);
    }

    void registerOgreRenderTargetFrameBuffer(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "FB_FRONT", Ogre::RenderTarget::FB_FRONT);
        setEnum(L, "FB_BACK", Ogre::RenderTarget::FB_BACK);
        setEnum(L, "FB_AUTO", Ogre::RenderTarget::FB_AUTO);

        setNestedClassTable(L, "Ogre.RenderTarget", "FrameBuffer");
        lua_pop(L, 1);
    }

    // OgreResource.h

    void registerOgreResourceLoadingState(lua_State* L)
    {
        lua_createtable(L, 0, 6);

        setEnum(L, "LOADSTATE_UNLOADED", Ogre::Resource::LOADSTATE_UNLOADED);
        setEnum(L, "LOADSTATE_LOADING", Ogre::Resource::LOADSTATE_LOADING);
        setEnum(L, "LOADSTATE_LOADED", Ogre::Resource::LOADSTATE_LOADED);
        setEnum(L, "LOADSTATE_UNLOADING", Ogre::Resource::LOADSTATE_UNLOADING);
        setEnum(L, "LOADSTATE_PREPARED", Ogre::Resource::LOADSTATE_PREPARED);
        setEnum(L, "LOADSTATE_PREPARING", Ogre::Resource::LOADSTATE_PREPARING);

        setNestedClassTable(L, "Ogre.Resource", "LoadingState");
        lua_pop(L, 1);
    }

    // OgreSceneManager.h

    void registerOgreSceneManagerPrefabType(lua_State* L)
    {
        lua_createtable(L, 0, 3);

        setEnum(L, "PT_PLANE", Ogre::SceneManager::PT_PLANE);
        setEnum(L, "PT_CUBE", Ogre::SceneManager::PT_CUBE);
        setEnum(L, "PT_SPHERE", Ogre::SceneManager::PT_SPHERE);

        setNestedClassTable(L, "Ogre.SceneManager", "PrefabType");
        lua_pop(L, 1);
    }

    // OgreTexture.h

    void registerOgreTextureUsage(lua_State* L)
    {
        lua_createtable(L, 0, 9);

        setEnum(L, "TU_STATIC", Ogre::TU_STATIC);
        setEnum(L, "TU_DYNAMIC", Ogre::TU_DYNAMIC);
        setEnum(L, "TU_WRITE_ONLY", Ogre::TU_WRITE_ONLY);
        setEnum(L, "TU_STATIC_WRITE_ONLY", Ogre::TU_STATIC_WRITE_ONLY);
        setEnum(L, "TU_DYNAMIC_WRITE_ONLY", Ogre::TU_DYNAMIC_WRITE_ONLY);
        setEnum(L, "TU_DYNAMIC_WRITE_ONLY_DISCARDABLE", Ogre::TU_DYNAMIC_WRITE_ONLY_DISCARDABLE);
        setEnum(L, "TU_AUTOMIPMAP", Ogre::TU_AUTOMIPMAP);
        setEnum(L, "TU_RENDERTARGET", Ogre::TU_RENDERTARGET);
        setEnum(L, "TU_DEFAULT", Ogre::TU_DEFAULT);

        setNestedClassTable(L, "Ogre", "TextureUsage");
        lua_pop(L, 1);
    }

    void registerOgreTextureType(lua_State* L)
    {
        lua_createtable(L, 0, 6);

        setEnum(L, "TEX_TYPE_1D", Ogre::TEX_TYPE_1D);
        setEnum(L, "TEX_TYPE_2D", Ogre::TEX_TYPE_2D);
        setEnum(L, "TEX_TYPE_3D", Ogre::TEX_TYPE_3D);
        setEnum(L, "TEX_TYPE_CUBE_MAP", Ogre::TEX_TYPE_CUBE_MAP);
        setEnum(L, "TEX_TYPE_2D_ARRAY", Ogre::TEX_TYPE_2D_ARRAY);
        setEnum(L, "TEX_TYPE_2D_RECT", Ogre::TEX_TYPE_2D_RECT);

        setNestedClassTable(L, "Ogre", "TextureType");
        lua_pop(L, 1);
    }

    void registerOgreTextureMipmap(lua_State* L)
    {
        lua_createtable(L, 0, 2);

        setEnum(L, "MIP_UNLIMITED", Ogre::MIP_UNLIMITED);
        setEnum(L, "MIP_DEFAULT", Ogre::MIP_DEFAULT);

        setNestedClassTable(L, "Ogre", "TextureMipmap");
        lua_pop(L, 1);
    }

    void registerOgreEnumBindings(lua_State* L)
    {
        registerOgreAnimationInterpolationMode(L);
        registerOgreAnimationRotationInterpolationMode(L);
        registerOgreAxisAlignedBoxExtent(L);
        registerOgreAxisAlignedBoxCornerEnum(L);
        registerOgreSceneBlendType(L);
        registerOgreSceneBlendFactor(L);
        registerOgreSceneBlendOperation(L);
        registerOgreCompareFunction(L);
        registerOgreTextureFilterOptions(L);
        registerOgreFilterType(L);
        registerOgreFilterOptions(L);
        registerOgreShadeOptions(L);
        registerOgreFogMode(L);
        registerOgreCullingMode(L);
        registerOgreManualCullingMode(L);
        registerOgrePolygonMode(L);
        registerOgreFrameBufferType(L);
        registerOgreInstanceManagerFlags(L);
        registerOgreSceneMemoryMgrTypes(L);
        registerOgreOrientationMode(L);
        registerOgreProjectionType(L);
        registerOgreFrustumPlane(L);
        registerOgreInstanceManagerInstancingTechnique(L);
        registerOgreInstanceManagerBatchSettingId(L);
        registerOgreLightLightTypes(L);
        registerOgreLoggingLevel(L);
        registerOgreLogMessageLevel(L);
        registerOgreNodeTransformSpace(L);
        registerOgrePixelFormat(L);
        registerOgrePlaneSide(L);
        registerOgreRenderOperationOperationType(L);
        registerOgreRenderQueueGroupID(L);
        registerOgreRenderTargetStatFlags(L);
        registerOgreRenderTargetFrameBuffer(L);
        registerOgreResourceLoadingState(L);
        registerOgreSceneManagerPrefabType(L);
        registerOgreTextureUsage(L);
        registerOgreTextureType(L);
        registerOgreTextureMipmap(L);
    }
}
