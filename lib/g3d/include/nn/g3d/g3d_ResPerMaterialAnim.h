/**
 * @file g3d_ResPerMaterialAnim.h
 * @brief Animation data of a single material of a material animation resource.
 */

#pragma once

#include <cstdint>

namespace nn::g3d {

class ResAnimCurve;

/// Partial model of the animation data of a single material of a g3d material animation resource.
/// Only the fields used by the game are declared; the remaining ones are unnamed.
class ResPerMaterialAnim {
public:
    /// The animation of one texture slot of the material. The slot shows the texture pattern the
    /// curve evaluates to, or a constant pattern when it is not animated.
    struct TexturePatternAnim {
        uint8_t _00[0x8];  // 0x00
        /// The index of the curve that evaluates to the texture pattern index, or 0xffff if the
        /// texture slot is not animated.
        uint16_t mCurveIndex;  // 0x08
        /// The index of the constant texture pattern, used when mCurveIndex is 0xffff.
        uint16_t mConstantIndex;  // 0x0a
        uint8_t _0c[0x4];         // 0x0c
    };
    static_assert(sizeof(TexturePatternAnim) == 0x10,
                  "nn::g3d::ResPerMaterialAnim::TexturePatternAnim size mismatch");

    /// A constant texture pattern index of the material.
    struct TexturePatternConstant {
        uint8_t _00[0x4];       // 0x00
        int32_t mPatternIndex;  // 0x04
    };
    static_assert(sizeof(TexturePatternConstant) == 0x8,
                  "nn::g3d::ResPerMaterialAnim::TexturePatternConstant size mismatch");

    uint8_t _00[0x10];  // 0x00
    /// The texture pattern animations of the material.
    TexturePatternAnim* mTexturePatternAnims;  // 0x10
    /// The curves the animations of the material evaluate.
    ResAnimCurve* mCurves;  // 0x18
    /// The constant texture patterns of the material.
    TexturePatternConstant* mTexturePatternConstants;  // 0x20
    uint8_t _28[0xc];                                  // 0x28
    uint16_t mTextureCount;                            // 0x34
    uint8_t _36[0xa];                                  // 0x36
};
static_assert(sizeof(ResPerMaterialAnim) == 0x40, "nn::g3d::ResPerMaterialAnim size mismatch");

}  // namespace nn::g3d
