/**
 * @brief Resource render info for materials.
 */

#pragma once

#include <cstdint>

#include <nn/util/util_BinTypes.h>

namespace nn::g3d {

/// A render info entry of a material. A shape selects an entry by name and reads the
/// value strings to choose the render state of its shader.
class ResRenderInfo {
public:
    ResRenderInfo(const ResRenderInfo&) = delete;
    auto operator=(const ResRenderInfo&) = delete;

    uint8_t _0[0x8];  // 0x00
    /// The values of the entry.
    nn::util::BinTPtr<nn::util::BinPtrToString> pValues;  // 0x08
    /// The number of values.
    uint16_t valueCount;  // 0x10
    /// The type of the values.
    uint8_t type;      // 0x12
    uint8_t _13[0x5];  // 0x13
};
static_assert(sizeof(ResRenderInfo) == 0x18, "nn::g3d::ResRenderInfo size mismatch");

}  // namespace nn::g3d
