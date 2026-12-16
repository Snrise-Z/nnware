/**
 * @brief Resource mesh of a model shape.
 */

#pragma once

#include <cstdint>

#include <nn/gfx/detail/gfx_Buffer-api.nvn.8.h>
#include <nn/gfx/gfx_CommandBuffer.h>
#include <nn/gfx/gfx_Common.h>
#include <nn/gfx/gfx_Enum.h>
#include <nn/util/util_BinTypes.h>

namespace nn::g3d {

class ResMesh {
public:
    /// A contiguous range of indices in the mesh's index buffer.
    struct SubMesh {
        uint32_t indexOffset;  // 0x00: byte offset into the index buffer
        uint32_t indexCount;   // 0x04
    };

    /// Draws the range of sub meshes with the given command buffer.
    void DrawSubMesh(nn::gfx::TCommandBuffer<nn::gfx::ApiVariationNvn8>* commandBuffer,
                     int32_t subMeshIndex, int32_t subMeshCount, int32_t instanceCount) const;

    nn::util::BinTPtr<SubMesh> pSubMeshArray;                              // 0x00
    uint8_t _08[0x08];                                                     // 0x08
    nn::gfx::detail::BufferImpl<nn::gfx::ApiVariationNvn8>* pIndexBuffer;  // 0x10
    uint8_t _18[0x08];                                                     // 0x18
    uint32_t _20;                                                          // 0x20
    nn::gfx::PrimitiveTopology primitiveTopology;                          // 0x24
    nn::gfx::IndexFormat indexFormat;                                      // 0x28
    uint8_t _2c[0x04];                                                     // 0x2c
    int32_t baseVertex;                                                    // 0x30
    uint16_t subMeshCount;                                                 // 0x34
    uint8_t _36[0x02];                                                     // 0x36
};
static_assert(sizeof(ResMesh) == 0x38, "nn::g3d::ResMesh size mismatch");

}  // namespace nn::g3d
