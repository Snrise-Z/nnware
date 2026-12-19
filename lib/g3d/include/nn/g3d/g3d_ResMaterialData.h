/**
 * @file g3d_ResMaterialData.h
 * @brief Data block of a material resource.
 */

#pragma once

#include <cstdint>

#include <nn/g3d/g3d_ResMaterialShaderKey.h>
#include <nn/gfx/detail/gfx_Sampler-api.nvn.8.h>
#include <nn/gfx/detail/gfx_Texture-api.nvn.8.h>
#include <nn/gfx/gfx_SamplerInfo.h>
#include <nn/util/util_BinTypes.h>

namespace nn::g3d {

/// Partial model of a g3d material resource's data block. The block is 0xb8 bytes; the material
/// object stores a back reference to its application extension at 0x88. Only the texture slot
/// tables and the extension pointer are declared, the remaining fields are unnamed.
struct ResMaterialData {
    uint8_t _00[0x28];  // 0x00
    /// The shading model and static shader option the material selects.
    ResMaterialShaderKey* mShaderKey;  // 0x28
    /// The texture views of the material's texture slots.
    const nn::gfx::detail::TextureViewImpl<nn::gfx::ApiVariationNvn8>** mTextureViewArray;  // 0x30
    /// The length-prefixed names of the material's texture slots.
    nn::util::BinString** mTextureNameArray;  // 0x38
    /// The samplers of the material's texture slots.
    nn::gfx::detail::SamplerImpl<nn::gfx::ApiVariationNvn8>* mSamplerArray;  // 0x40
    /// The sampler descriptors the samplers of the texture slots are built from.
    nn::gfx::SamplerInfo* mSamplerInfoArray;  // 0x48
    uint8_t _50[0x38];                        // 0x50
    /// The application extension attached to this material.
    void* mEx;  // 0x88
    /// The NVN sampler ids registered for the material's texture slots.
    uint64_t* mSamplerIdArray;  // 0x90
    /// The descriptor slots of the bound textures.
    uint64_t* mDescriptorArray;  // 0x98
    uint8_t _a0[0x8];            // 0xa0
    /// The number of sampler descriptors of the material.
    uint8_t mSamplerCount;  // 0xa8
    /// The number of texture slots.
    uint8_t mTextureCount;  // 0xa9
    uint8_t _aa[0xe];       // 0xaa
};
static_assert(sizeof(ResMaterialData) == 0xb8, "nn::g3d::ResMaterialData size mismatch");

}  // namespace nn::g3d
