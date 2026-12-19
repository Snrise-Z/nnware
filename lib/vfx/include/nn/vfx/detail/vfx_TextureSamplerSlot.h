/**
 * @file vfx_TextureSamplerSlot.h
 * @brief Sampler slot of a custom shader texture.
 */

#pragma once

#include <cstdint>

namespace nn {
namespace vfx {
namespace detail {

/// The slots a shader samples a custom shader texture through, one per shader stage; -1 means the
/// stage does not sample the texture.
struct TextureSamplerSlot {
    int32_t mPixelSlot;   // 0x00
    int32_t mVertexSlot;  // 0x04
};

}  // namespace detail
}  // namespace vfx
}  // namespace nn
