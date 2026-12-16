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

private:
    uint8_t _0[0x8];                                      // 0x00
    nn::util::BinTPtr<nn::util::BinPtrToString> pValues;  // 0x08
    uint16_t valueCount;                                  // 0x10
    uint8_t type;                                         // 0x12
    uint8_t _13[0x5];                                     // 0x13
};

}  // namespace nn::g3d
