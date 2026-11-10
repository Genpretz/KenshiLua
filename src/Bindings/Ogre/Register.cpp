// GENERATED FILE - do not edit. Regenerate with: python tools/bindings/generate.py emit --library Ogre --all
// Model: tools/bindings/models/Ogre.json
#include "pch.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Bindings/Ogre/OgreEnumBinding.h"
#include "Bindings/Ogre/AabbBinding.h"
#include "Bindings/Ogre/AnimationBinding.h"
#include "Bindings/Ogre/AnimationStateBinding.h"
#include "Bindings/Ogre/AnimationStateSetBinding.h"
#include "Bindings/Ogre/AxisAlignedBoxBinding.h"
#include "Bindings/Ogre/CameraBinding.h"
#include "Bindings/Ogre/ColourValueBinding.h"
#include "Bindings/Ogre/CompositorWorkspaceBinding.h"
#include "Bindings/Ogre/DegreeBinding.h"
#include "Bindings/Ogre/EntityBinding.h"
#include "Bindings/Ogre/FrustumBinding.h"
#include "Bindings/Ogre/IdStringBinding.h"
#include "Bindings/Ogre/ImageBinding.h"
#include "Bindings/Ogre/InstanceManagerBinding.h"
#include "Bindings/Ogre/InstancedEntityBinding.h"
#include "Bindings/Ogre/LightBinding.h"
#include "Bindings/Ogre/LodStrategyBinding.h"
#include "Bindings/Ogre/LogBinding.h"
#include "Bindings/Ogre/LogManagerBinding.h"
#include "Bindings/Ogre/ManualObjectBinding.h"
#include "Bindings/Ogre/ManualObject_ManualObjectSectionBinding.h"
#include "Bindings/Ogre/MaterialBinding.h"
#include "Bindings/Ogre/MaterialManagerBinding.h"
#include "Bindings/Ogre/MaterialPtrBinding.h"
#include "Bindings/Ogre/MathBinding.h"
#include "Bindings/Ogre/Matrix3Binding.h"
#include "Bindings/Ogre/Matrix4Binding.h"
#include "Bindings/Ogre/MeshBinding.h"
#include "Bindings/Ogre/MeshManagerBinding.h"
#include "Bindings/Ogre/MeshPtrBinding.h"
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/NodeBinding.h"
#include "Bindings/Ogre/ObjectMemoryManagerBinding.h"
#include "Bindings/Ogre/OldBoneBinding.h"
#include "Bindings/Ogre/OldNodeBinding.h"
#include "Bindings/Ogre/OldSkeletonInstanceBinding.h"
#include "Bindings/Ogre/PlaneBinding.h"
#include "Bindings/Ogre/PlaneBoundedVolumeBinding.h"
#include "Bindings/Ogre/PoseBinding.h"
#include "Bindings/Ogre/QuaternionBinding.h"
#include "Bindings/Ogre/RadianBinding.h"
#include "Bindings/Ogre/RayBinding.h"
#include "Bindings/Ogre/RenderQueueBinding.h"
#include "Bindings/Ogre/RenderSystemBinding.h"
#include "Bindings/Ogre/RenderTargetBinding.h"
#include "Bindings/Ogre/RenderTarget_FrameStatsBinding.h"
#include "Bindings/Ogre/RenderWindowBinding.h"
#include "Bindings/Ogre/ResourceBinding.h"
#include "Bindings/Ogre/ResourceGroupManagerBinding.h"
#include "Bindings/Ogre/ResourceManagerBinding.h"
#include "Bindings/Ogre/ResourcePtrBinding.h"
#include "Bindings/Ogre/RootBinding.h"
#include "Bindings/Ogre/SceneManagerBinding.h"
#include "Bindings/Ogre/SceneNodeBinding.h"
#include "Bindings/Ogre/SkeletonBinding.h"
#include "Bindings/Ogre/SkeletonPtrBinding.h"
#include "Bindings/Ogre/SphereBinding.h"
#include "Bindings/Ogre/SubEntityBinding.h"
#include "Bindings/Ogre/SubMeshBinding.h"
#include "Bindings/Ogre/TextureBinding.h"
#include "Bindings/Ogre/TextureManagerBinding.h"
#include "Bindings/Ogre/TexturePtrBinding.h"
#include "Bindings/Ogre/TextureUnitStateBinding.h"
#include "Bindings/Ogre/TimerBinding.h"
#include "Bindings/Ogre/Vector2Binding.h"
#include "Bindings/Ogre/Vector3Binding.h"
#include "Bindings/Ogre/Vector4Binding.h"
#include "Bindings/Ogre/ViewportBinding.h"
#include "Lua/BindingHelpers.h"

namespace KenshiLua
{
void registerManual_Ogre(lua_State* L);

static void registerInheritance(lua_State* L)
{
    setMetatableParent(L, CameraBinding::getMetatableName(), FrustumBinding::getMetatableName());
    setMetatableParent(L, EntityBinding::getMetatableName(), MovableObjectBinding::getMetatableName());
    setMetatableParent(L, FrustumBinding::getMetatableName(), MovableObjectBinding::getMetatableName());
    setMetatableParent(L, InstancedEntityBinding::getMetatableName(), MovableObjectBinding::getMetatableName());
    setMetatableParent(L, LightBinding::getMetatableName(), MovableObjectBinding::getMetatableName());
    setMetatableParent(L, ManualObjectBinding::getMetatableName(), MovableObjectBinding::getMetatableName());
    setMetatableParent(L, MaterialBinding::getMetatableName(), ResourceBinding::getMetatableName());
    setMetatableParent(L, MaterialManagerBinding::getMetatableName(), ResourceManagerBinding::getMetatableName());
    setMetatableParent(L, MeshBinding::getMetatableName(), ResourceBinding::getMetatableName());
    setMetatableParent(L, MeshManagerBinding::getMetatableName(), ResourceManagerBinding::getMetatableName());
    setMetatableParent(L, OldBoneBinding::getMetatableName(), OldNodeBinding::getMetatableName());
    setMetatableParent(L, OldSkeletonInstanceBinding::getMetatableName(), SkeletonBinding::getMetatableName());
    setMetatableParent(L, RenderWindowBinding::getMetatableName(), RenderTargetBinding::getMetatableName());
    setMetatableParent(L, SceneNodeBinding::getMetatableName(), NodeBinding::getMetatableName());
    setMetatableParent(L, SkeletonBinding::getMetatableName(), ResourceBinding::getMetatableName());
    setMetatableParent(L, TextureBinding::getMetatableName(), ResourceBinding::getMetatableName());
    setMetatableParent(L, TextureManagerBinding::getMetatableName(), ResourceManagerBinding::getMetatableName());
}

void OgreBindings::registerAll(lua_State* L)
{
    AabbBinding::registerBinding(L);
    AnimationBinding::registerBinding(L);
    AnimationStateBinding::registerBinding(L);
    AnimationStateSetBinding::registerBinding(L);
    AxisAlignedBoxBinding::registerBinding(L);
    CameraBinding::registerBinding(L);
    ColourValueBinding::registerBinding(L);
    CompositorWorkspaceBinding::registerBinding(L);
    DegreeBinding::registerBinding(L);
    EntityBinding::registerBinding(L);
    FrustumBinding::registerBinding(L);
    IdStringBinding::registerBinding(L);
    ImageBinding::registerBinding(L);
    InstanceManagerBinding::registerBinding(L);
    InstancedEntityBinding::registerBinding(L);
    LightBinding::registerBinding(L);
    LodStrategyBinding::registerBinding(L);
    LogBinding::registerBinding(L);
    LogManagerBinding::registerBinding(L);
    ManualObjectBinding::registerBinding(L);
    ManualObject_ManualObjectSectionBinding::registerBinding(L);
    MaterialBinding::registerBinding(L);
    MaterialManagerBinding::registerBinding(L);
    MaterialPtrBinding::registerBinding(L);
    MathBinding::registerBinding(L);
    Matrix3Binding::registerBinding(L);
    Matrix4Binding::registerBinding(L);
    MeshBinding::registerBinding(L);
    MeshManagerBinding::registerBinding(L);
    MeshPtrBinding::registerBinding(L);
    MovableObjectBinding::registerBinding(L);
    NodeBinding::registerBinding(L);
    ObjectMemoryManagerBinding::registerBinding(L);
    OldBoneBinding::registerBinding(L);
    OldNodeBinding::registerBinding(L);
    OldSkeletonInstanceBinding::registerBinding(L);
    PlaneBinding::registerBinding(L);
    PlaneBoundedVolumeBinding::registerBinding(L);
    PoseBinding::registerBinding(L);
    QuaternionBinding::registerBinding(L);
    RadianBinding::registerBinding(L);
    RayBinding::registerBinding(L);
    RenderQueueBinding::registerBinding(L);
    RenderSystemBinding::registerBinding(L);
    RenderTargetBinding::registerBinding(L);
    RenderTarget_FrameStatsBinding::registerBinding(L);
    RenderWindowBinding::registerBinding(L);
    ResourceBinding::registerBinding(L);
    ResourceGroupManagerBinding::registerBinding(L);
    ResourceManagerBinding::registerBinding(L);
    ResourcePtrBinding::registerBinding(L);
    RootBinding::registerBinding(L);
    SceneManagerBinding::registerBinding(L);
    SceneNodeBinding::registerBinding(L);
    SkeletonBinding::registerBinding(L);
    SkeletonPtrBinding::registerBinding(L);
    SphereBinding::registerBinding(L);
    SubEntityBinding::registerBinding(L);
    SubMeshBinding::registerBinding(L);
    TextureBinding::registerBinding(L);
    TextureManagerBinding::registerBinding(L);
    TexturePtrBinding::registerBinding(L);
    TextureUnitStateBinding::registerBinding(L);
    TimerBinding::registerBinding(L);
    Vector2Binding::registerBinding(L);
    Vector3Binding::registerBinding(L);
    Vector4Binding::registerBinding(L);
    ViewportBinding::registerBinding(L);
    registerOgreEnumBindings(L);
    registerInheritance(L);
    registerManual_Ogre(L);
}
} // namespace KenshiLua
