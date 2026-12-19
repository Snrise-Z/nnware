/**
 * @file g3d_ShaderSelector.h
 * @brief Selector that looks up the shader program of a shading model.
 */

#pragma once

#include <cstdint>

#include <nn/gfx/gfx_Types.h>

namespace nn::g3d {

class ResShaderProgram;
class ShadingModelObj;

/// Partial model of the selector that looks up the shader program of a shading model from a set of
/// variation names and values. Only the interface used by the game is declared here.
class ShaderSelector {
public:
    /// Clears the dynamic shader key of the selector.
    void ClearDynamicKey();
    /// Sets the choice of the dynamic shader option with the given index in the dynamic key.
    void WriteDynamicKey(int32_t optionIndex, int32_t choiceIndex);
    /// Resolves the shader program that matches the current dynamic key.
    void UpdateVariation(nn::gfx::Device* device);

    /// The shading model object the shader program is looked up for.
    const ShadingModelObj* mShadingModelObj;  // 0x00
    /// The word arrays of the dynamic keys the choices of the dynamic options are written into.
    uint32_t* mDynamicKey[2];  // 0x08
    uint8_t _18[0x20 - 0x18];  // 0x18
    /// The shader program that matches the dynamic key, or null if there is none.
    const ResShaderProgram* mResult;  // 0x20
    uint8_t _28[0x30 - 0x28];         // 0x28
};
static_assert(sizeof(ShaderSelector) == 0x30, "nn::g3d::ShaderSelector size mismatch");

}  // namespace nn::g3d
