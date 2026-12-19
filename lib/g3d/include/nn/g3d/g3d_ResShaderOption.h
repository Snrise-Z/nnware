/**
 * @file g3d_ResShaderOption.h
 * @brief Shader option of a shading model.
 */

#pragma once

#include <cstdint>

namespace nn::util {
class ResDic;
}

namespace nn::g3d {

/// Partial model of a shader option of a shading model. Only the names of its choices are exposed
/// here; the bits the option occupies in the shader keys are not modelled yet.
class ResShaderOption {
public:
    /// Returns the index of the choice with the given name, or -1 if there is none.
    int32_t FindChoiceIndex(const char* name) const;

    uint8_t _00[0x08];  // 0x00
    /// The names of the choices of the option.
    nn::util::ResDic* mChoiceDic;  // 0x08
    uint8_t _10[0x18];             // 0x10
};
static_assert(sizeof(ResShaderOption) == 0x28, "nn::g3d::ResShaderOption size mismatch");

}  // namespace nn::g3d
