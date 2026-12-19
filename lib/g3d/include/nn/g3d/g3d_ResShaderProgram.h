/**
 * @file g3d_ResShaderProgram.h
 * @brief Shader program resource of a shading model.
 */

#pragma once

#include <cstdint>

#include <nn/gfx/gfx_ResShader.h>
#include <nn/gfx/gfx_Types.h>

namespace nn::g3d {

/// Partial model of a g3d shader program resource. Only the interface used by the decompiled code
/// is declared: the sampler and uniform block location tables are stored at 0x00 and 0x08, the
/// underlying gfx shader variation at 0x10 and the attribute mask of the vertex shader at 0x20.
class ResShaderProgram {
public:
    /// The vertex attributes of the shading model that the vertex shader of the program reads.
    uint32_t getAttributeMask() const { return mAttributeMask; }

    /// The shader locations of one sampler or uniform block: the vertex, geometry and fragment
    /// stages followed by a word that is unused here.
    struct Location {
        int32_t mLocation[3];
        int32_t mReserved;
    };

    const nn::gfx::ShaderInfo* GetShaderInfo() const {
        return mResShaderVariation->GetResShaderProgram(nn::gfx::ShaderCodeType_Binary)
            ->GetShaderInfo();
    }

    /// Binds the shader stages of the program to @a command_buffer.
    void Load(nn::gfx::CommandBuffer* command_buffer) const;

    const Location* mSamplerLocations;       // 0x00
    const Location* mUniformBlockLocations;  // 0x08

private:
    const nn::gfx::ResShaderVariation* mResShaderVariation;  // 0x10
    uint8_t _18[0x8];                                        // 0x18
    uint32_t mAttributeMask;                                 // 0x20
    uint8_t _24[0x0c];                                       // 0x24
};

}  // namespace nn::g3d
