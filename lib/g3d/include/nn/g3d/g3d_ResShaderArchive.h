/**
 * @file g3d_ResShaderArchive.h
 * @brief Shading model dictionary embedded in a model resource.
 */

#pragma once

#include <cstdint>

#include <nn/gfx/gfx_Types.h>
#include <nn/util/util_BinTypes.h>

namespace nn::g3d {

class ResShadingModel;

/// Shading model dictionary embedded in a model resource (.bfres).
///
/// This is a partial declaration: only the members used by the game are exposed here.
class ResShaderArchive {
public:
    /// Returns the shading model with the given name, or null if it does not exist.
    void* FindShadingModel(const char* name);

    /// Prepares the archive for the given graphics device.
    void Setup(nn::gfx::Device* device, void* arg, uint64_t size);
    /// Releases the graphics resources of the archive.
    void Cleanup(nn::gfx::Device* device);

    nn::util::BinPtrToString mName;   // 0x00
    uint8_t _08[0x08];                // 0x08
    ResShadingModel* mShadingModels;  // 0x10
    uint8_t _18[0x20];                // 0x18
    uint16_t mShadingModelNum;        // 0x38
    uint16_t mFlags;                  // 0x3a
    uint8_t _3c[0x4];                 // 0x3c
};

}  // namespace nn::g3d
