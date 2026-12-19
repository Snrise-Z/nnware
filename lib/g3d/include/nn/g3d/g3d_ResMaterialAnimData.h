/**
 * @file g3d_ResMaterialAnimData.h
 * @brief Data block of a material animation resource.
 */

#pragma once

#include <cstdint>

#include <nn/g3d/g3d_ResPerMaterialAnim.h>
#include <nn/gfx/detail/gfx_Texture-api.nvn.8.h>
#include <nn/util/util_BinTypes.h>

namespace nn::g3d {

/// Partial model of a g3d material animation resource's data block. Only the fields used by the
/// game are declared; the name is stored as a two-byte-length-prefixed string.
struct ResMaterialAnimData {
    uint8_t _0[0x10];                // 0x00
    nn::util::BinPtrToString mName;  // 0x10
    uint8_t _18[0x18];               // 0x18
    /// The per-material animations of the resource.
    ResPerMaterialAnim* mPerMaterialAnims;  // 0x30
    /// The texture views of the animation's texture slots.
    const nn::gfx::detail::TextureViewImpl<nn::gfx::ApiVariationNvn8>** mTextureViewArray;  // 0x38
    /// The length-prefixed names of the animation's texture slots.
    nn::util::BinString** mTextureNameArray;  // 0x40
    uint8_t _48[0x10];                        // 0x48
    /// The descriptor slots of the bound textures.
    uint64_t* mDescriptorArray;  // 0x58
    uint8_t mFlags;              // 0x60
    uint8_t _61[0x3];            // 0x61
    uint16_t mMaterialCount;     // 0x64
    uint16_t mFrameCount;        // 0x66
    uint8_t _68[0x8];            // 0x68
    uint16_t mShapeCount;        // 0x70
    uint16_t mNodeCount;         // 0x72
    uint8_t _74[0x2];            // 0x74
    /// The number of texture slots.
    uint16_t mTextureCount;  // 0x76
};
static_assert(sizeof(ResMaterialAnimData) == 0x78, "nn::g3d::ResMaterialAnimData size mismatch");

}  // namespace nn::g3d
