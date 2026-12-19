/**
 * @file g3d_ResVertex.h
 * @brief Vertex resource of a model shape.
 */

#pragma once

#include <cstdint>

#include <nn/gfx/gfx_Buffer.h>
#include <nn/gfx/gfx_BufferInfo.h>
#include <nn/gfx/gfx_Enum.h>

namespace nn::util {
class ResDic;
}

namespace nn::g3d {

/// Partial model of a g3d vertex resource. Only the members the decompiled code reads are named.
class ResVertex {
public:
    /// One vertex attribute declared by the vertex resource.
    struct Attribute {
        uint8_t _00[0x8];                  // 0x00
        nn::gfx::AttributeFormat mFormat;  // 0x08
        uint16_t mOffset;                  // 0x0c
        uint8_t mBufferIndex;              // 0x0e
    };
    static_assert(sizeof(Attribute) == 0x10, "nn::g3d::ResVertex::Attribute size mismatch");

    /// One vertex buffer of the vertex resource.
    struct VertexBuffer {
        uint32_t mStride;  // 0x00
        uint8_t _04[0xc];  // 0x04
    };
    static_assert(sizeof(VertexBuffer) == 0x10, "nn::g3d::ResVertex::VertexBuffer size mismatch");

    uint8_t _00[0x10];  // 0x00
    /// The vertex attributes of the vertex resource.
    const Attribute* mAttributes;  // 0x10
    /// The names of the vertex attributes.
    nn::util::ResDic* mAttributeDic;  // 0x18
    uint8_t _20[0x10];                // 0x20
    /// The graphics buffers the vertex resource was set up with.
    nn::gfx::detail::BufferImpl<nn::gfx::DefaultApi>* const* mBuffers;  // 0x30
    /// The buffer descriptions the graphics buffers are created from.
    nn::gfx::BufferInfo* mBufferInfos;  // 0x38
    /// The vertex buffers of the vertex resource.
    const VertexBuffer* mVertexBuffers;  // 0x40
    uint8_t _48[0x10];                   // 0x48
    /// The number of vertices in the vertex resource.
    int32_t mVertexCount;  // 0x58
};

}  // namespace nn::g3d
