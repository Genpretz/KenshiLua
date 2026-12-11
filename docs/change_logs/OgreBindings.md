# Ogre Bindings: What Changed

This change log covers the release after 0.3.13-alpha. The current API is documented in the [Ogre Reference](../OgreReference.md).

## Summary

Ogre is the 3D engine Kenshi draws its world with: scene nodes, entities, cameras, lights, materials, meshes and the maths behind them. KenshiLua now has Lua bindings for 68 Ogre classes, and they work the way Ogre itself works in C++, so Ogre's own documentation applies to Lua scripts.

Before, a Kenshi function that reached the 3D scene, such as `Item:getEntity()` or `Renderer:getCamera()`, returned an opaque handle: the object's address in memory. A script could test it for `nil`, compare it, use it as a table key or pass it back to another Kenshi function, but not call anything on it. A few mods handed it to Ogre's own functions through LuaJIT's FFI.

How this reaches existing scripts:

- **Kenshi functions that returned a handle** now return Ogre objects, in every mod. Most uses of the handle still work; the cases that change are in [Ogre objects from Kenshi functions](#ogre-objects-from-kenshi-functions). The log cannot warn about them, because the call looks the same as before.
- **Positions, rotations and colours** are still plain tables, but they now have Ogre's functions and operators. A few things behave differently on them in every mod. See [Positions, rotations and colours](#positions-rotations-and-colours).
- **Old ways of passing arguments** still work in every mod until KenshiLua 1.0, with a warning that names the replacement.

What to do: check a mod for the cases in [Ogre objects from Kenshi functions](#ogre-objects-from-kenshi-functions) and [Positions, rotations and colours](#positions-rotations-and-colours).

## Ogre objects from Kenshi functions

The Kenshi functions [listed below](#which-kenshi-functions-changed) return Ogre objects with Ogre's functions: `node:getPosition()`, `entity:getMesh()`, `camera:getDirection()`. Everything a script did with the handles still works, except these cases.

**Handing one to FFI.** The value is now a Lua object that holds the address, not the address itself, so `ffi.cast("void*", node)` gives the wrong address: Ogre reads and writes the wrong memory, which can crash the game. Call the function the binding provides instead, such as `node:numChildren()`. If the mod still needs the address, read it with `ffi.cast("void**", node)[0]`.

**Using one as a table key.** Each call returns a new Lua value for the object. Two calls for the same object give values that are equal with `==`, but they are different table keys:

```lua
local seen = {}
seen[renderer:getCamera()] = true
print(seen[renderer:getCamera()])   -- with the handles: true; with the objects: nil
```

Key the table by something that identifies the object instead, such as `node:getName()` or `node:getId()` for scene nodes, entities and other movable objects.

**Printing one.** `tostring(object)` shows the Ogre class, such as `Ogre.SceneNode`, instead of `userdata: 0x...`.

**Bounding boxes.** `Character:getAABB()`, `RootObject:getAABB()` and the NavMesh `bounds` fields return an `Ogre.Aabb` with functions (`getMinimum()`, `getMaximum()`, `contains(...)`). It is a copy taken when the function is called, so it does not follow the character as it moves; call the getter again for a fresh box. The handle pointed at the live box.

**Farm materials and meshes.** `FarmBuilding.material` and `FarmBuilding::FarmBatch.geometry` returned `nil` when empty. They now always return an `Ogre.MaterialPtr` or `Ogre.MeshPtr`, as in C++, so a `nil` test is always false:

```lua
if farm.material then ... end                 -- with the handles: skipped when empty; with the objects: always runs
if not farm.material:isNull() then ... end    -- with the objects
```

### Which Kenshi functions changed

These 80 members returned a handle before and now return an Ogre object:

| Class | Members |
| --- | --- |
| `AnimationClassBase::AnimationLayer` | `body` |
| `AnimationClassBase::SingleAnimation` | `mainState` |
| `AppearanceBase` | `body`, `bodyLoader`, `getSceneNode`, `getSkeleton`, `getBody` |
| `Building` | `rootNode`, `getRootNode` |
| `CameraClass` | `rotationMarker`, `center`, `camera`, `node`, `getCenterNode`, `getCameraNode` |
| `Character` | `getAABB`, `_NV_getAABB` |
| `CharacterEditWindow` | `editorRootNode`, `characterPositionNode`, `characterRotationNode`, `workspace`, `platform` |
| `FarmBuilding` | `material`, `plantEntity` |
| `FarmBuilding::FarmBatch` | `geometry` |
| `FarmBuilding::PlantSource` | `mesh` |
| `FogEditor` | `editCage`, `editNode` |
| `FoliageSystem::EntData` | `entity1`, `entity2`, `createEntity1`, `createEntity2`, `selectBiomeEntity` |
| `GameWorld` | `ogreLogger` |
| `Item` | `physicalEntity`, `loadingEntity`, `getEntity`, `_NV_getEntity` |
| `LevelEditor` | `roadMarker`, `roadMakerMO` |
| `NavMesh::BuildingInfo`, `NavMesh::NavMeshMessage`, `NavMeshGenerator::Task` | `bounds` |
| `ParticlePool::ParticleData` | `node` |
| `PhysicalEntity` | `ent` |
| `PhysicsCollection::LightEnt` | `light` |
| `Platoon` | `locatorModel` |
| `PreviewBuilding` | `parentNode` |
| `PreviewBuilding::Footprint` | `ent` |
| `RagdollAnimation` | `skeleton`, `entity` |
| `RagdollAnimation::RagdollAnimationTrack` | `bone` |
| `RenderToTextureotron` | `camera`, `sceneManager` |
| `Renderer` | `camera`, `scene`, `root`, `viewport`, `window`, `workspace`, `createLight`, `createDebugBox`, `getSceneManager`, `getRenderSystem`, `getRootSceneNode`, `getCamera`, `getViewport`, `getRoot`, `getWorkspace` |
| `ResourceLoader` | `sceneManager` |
| `ResourceLoader::ResourceLoadRequestMesh` | `entity` |
| `ResourceLoader::ResourceLoadRequestTexture` | `textureUnitState` |
| `RootObject` | `getAABB`, `_NV_getAABB` |
| `Terrain` | `mCamera` |
| `Terrain::BloodQueue` | `texture` |
| `TownBase` | `entityMarker` |
| `TransformWindow` | `node`, `parentNode` |
| `UtilityT` | `marker` |

## Positions, rotations and colours

Kenshi functions return positions, directions, rotations and colours as Lua tables with named fields: `{x = 1, y = 2, z = 3}` for a position. They still do, in every mod, and every function that accepts one still accepts a plain table a script builds. What is new is that the returned tables have Ogre's functions and operators:

```lua
local a, b = character:getPosition(), other:getPosition()
local distance = a:distance(b)
local midpoint = (a + b) / 2
```

This applies to `Ogre.Vector2`, `Ogre.Vector3`, `Ogre.Vector4`, `Ogre.Quaternion` and `Ogre.ColourValue`. These things behave differently on the returned tables, in every mod:

| What | Before | Now |
| --- | --- | --- |
| `a == b` | True only when `a` and `b` are the same table | True when the numbers match |
| `v[1]`, `v[2]`, `v[3]` | `nil`, unless the script stored something there | The components: `x`, `y`, `z`. For a quaternion `[1]` is `w`, as in Ogre |
| `v[4]` on a `Vector3`, `v[0]`, or any other number outside the components | `nil`, or a value the script stored | Raises an error, for reading and for writing |
| `tostring(v)` | `table: 0x...` | The numbers, such as `Ogre.Vector3(1, 2, 3)` |
| `getmetatable(v)` | `nil` | The Ogre type's metatable. A script can still replace it with `setmetatable` |

Fields with names still work as before: a script can read and set `v.x`, and store its own named fields, such as `v.label = "home"`.

Tables a script builds itself, such as `{x = 0, y = 0, z = 0}`, have none of the new functions or operators, and `==` between one and a returned table is false. To give such a table Ogre's functions, pass it through the type: `Ogre.Vector3({x = 0, y = 0, z = 0})` or `Ogre.Vector3(0, 0, 0)`.

## New

- **Ogre classes**: 68 of them, from scene nodes, entities, cameras and lights to materials, meshes, textures, skeletons and animations. The [Ogre Reference](../OgreReference.md) lists every function. A mod reaches the scene through the Kenshi functions above. Ogre's resource managers, such as `Ogre.MaterialManager.getSingleton()`, and the maths types, such as `Ogre.Vector3(1, 2, 3)` and `Ogre.Radian(0.5)`, work in every mod.
- **Kenshi functions that were missing**: about 45 Kenshi members were left out before because they take or return an Ogre type. They are available now, such as `Building` part materials and `Terrain` camera access. The [Bindings Reference](../BindingsReference.md) lists them.
- **Errors**: when Ogre reports a problem, such as a mesh that does not exist, the call raises an ordinary Lua error with Ogre's description.

## Old forms that still work

These keep working until KenshiLua 1.0, and log a warning when they are used:

- **Passing a handle**: every Kenshi function that took a handle before still takes one, including the NavMesh `bounds` fields and `FarmBatch:meshLoaded`. The warning ends in "pass the typed Ogre object instead". Functions that are new in this release take only the Ogre objects.
- **The blood splat angle as a number**: `KingOfRenderThread:addTerrainBloodSplat` takes its angle as an `Ogre.Radian` or `Ogre.Degree`, as in C++: `Ogre.Radian(1.5)`. A plain number, or a number written as text, is still read as radians, in every mod.

To find what a mod still uses, run it and search the KenshiLua log for "pass the typed Ogre object instead" and `addTerrainBloodSplat`.

**What comes next.** KenshiLua 1.0 removes the old argument forms. A mod that uses the Ogre objects needs no change at that point.
