/**
 * @file vfx_Shader.h
 * @brief VFX shader implementation.
 */

#pragma once

#include <cstdint>

#include <nn/gfx/gfx_Types.h>
#include <nn/vfx/detail/vfx_TextureSamplerSlot.h>
#include <nn/vfx/vfx_Types.h>

namespace nn {
namespace vfx {
namespace detail {

/// A shader of the VFX library and the slots of its sampler and constant buffer parameters.
class Shader {
public:
    /// The number of custom shader texture types the shader keeps a sampler slot for.
    static constexpr int32_t cCustomShaderTextureTypeCount = 28;

    /// Binds the custom shader constant buffer with the given index to the command buffer. Returns
    /// whether at least one of the shader stages has a slot for the constant buffer.
    bool BindCustomShaderUniformBlock(gfx::CommandBuffer* command_buffer,
                                      CustomShaderConstantBufferIndex index,
                                      gfx::GpuAddress* gpu_address, unsigned long size);

    /// Returns the sampler slot the given custom shader texture type is sampled through. The
    /// library fills the slots of every type when it builds the shader; the game reads them when it
    /// binds a custom shader texture.
    TextureSamplerSlot& GetTextureSamplerSlot(CustomShaderTextureType type) {
        return mTextureSamplerSlots[type];
    }
    const TextureSamplerSlot& GetTextureSamplerSlot(CustomShaderTextureType type) const {
        return mTextureSamplerSlots[type];
    }

private:
    /// Whether the shader is initialized.
    bool mValid;       // 0x00
    uint8_t _01[0x7];  // 0x01
    /// The gfx shader the sampler and constant buffer slots are looked up in.
    gfx::TShader<gfx::ApiVariationNvn8>* mShader;  // 0x08
    uint8_t _10[0x4];                              // 0x10
    /// The sampler slots of the custom shader texture types, indexed by CustomShaderTextureType.
    TextureSamplerSlot mTextureSamplerSlots[cCustomShaderTextureTypeCount];  // 0x14
    /// The sampler slots of the textures the system samples; the constant buffer slots follow.
    TextureSamplerSlot mSystemTextureSamplerSlots[6];  // 0xf4
};

}  // namespace detail
}  // namespace vfx
}  // namespace nn
