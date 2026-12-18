/**
 * @file g3d_ResShaderParam.h
 * @brief Shader parameter of a material resource.
 */

#pragma once

#include <cstdint>

namespace nn::g3d {

/// Describes one shader parameter of a material. The runtime material object copies the parameter
/// values into a buffer and patches every parameter that shares its value with another one.
class ResShaderParam {
public:
    void* mConvertCallback;  // 0x00
    uint8_t _08[0x8];        // 0x08
    uint8_t mType;           // 0x10
    uint8_t mDataOffset;     // 0x11
    uint16_t mOffset;        // 0x12
    uint8_t _14[0x6];        // 0x14
    uint16_t mSourceIndex;   // 0x1a
    uint8_t _1c[0x4];        // 0x1c
};
static_assert(sizeof(ResShaderParam) == 0x20, "ResShaderParam size mismatch");

}  // namespace nn::g3d
