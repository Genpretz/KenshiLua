---@param mesh MeshLoadData
---@param particle ParticlePool_ParticleData
---@param data GameData
---@param ptr lightuserdata
---@param node Ogre.SceneNode
local function check(mesh, particle, data, ptr, node)
 mesh.skeletonName, mesh.materialName, mesh.renderQueue = "s", "m", 1
 particle.particle, particle.effectData, particle.node = ptr, data, node
 assert(mesh.renderQueue == 1 and particle.effectData == data)
end
return check
