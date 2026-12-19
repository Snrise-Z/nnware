/**
 * @file vfx_Shader.h
 * @brief VFX shader implementation.
 */

#pragma once

#include <nn/gfx/gfx_Types.h>
#include <nn/vfx/vfx_Types.h>

namespace nn {
namespace vfx {
namespace detail {

/// A shader of the VFX library and the slots of its sampler and constant buffer parameters.
class Shader {
public:
    /// Binds the custom shader constant buffer with the given index to the command buffer. Returns
    /// whether at least one of the shader stages has a slot for the constant buffer.
    bool BindCustomShaderUniformBlock(gfx::CommandBuffer* command_buffer,
                                      CustomShaderConstantBufferIndex index,
                                      gfx::GpuAddress* gpu_address, unsigned long size);
};

}  // namespace detail
}  // namespace vfx
}  // namespace nn
