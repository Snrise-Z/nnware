/**
 * @file g3d_ResAnimCurve.h
 * @brief Animation curve of an animation resource.
 */

#pragma once

#include <cstdint>

namespace nn::g3d {

class AnimFrameCache;

/// Partial model of a g3d animation curve. Only what is needed to walk the curve array is
/// declared; the remaining fields are unnamed.
class ResAnimCurve {
public:
    /// Evaluates the curve at the given frame and returns the result as an integer.
    int32_t EvaluateInt(float frame, AnimFrameCache* frameCache) const;

    /// The frames of the keys of the curve.
    const float* mFrameArray;  // 0x00
    uint8_t _08[0x8];          // 0x08
    /// The flags that describe how the curve interpolates between its keys.
    uint16_t mFlags;  // 0x10
    /// The number of keys of the curve.
    uint16_t mKeyCount;  // 0x12
    uint8_t _14[0x4];    // 0x14
    /// The frame range the curve is defined over.
    float mStartFrame;  // 0x18
    float mEndFrame;    // 0x1c
    uint8_t _20[0x4];   // 0x20
    /// The value that is added to every evaluation of the curve.
    int32_t mBaseValue;  // 0x24
    uint8_t _28[0x8];    // 0x28
};
static_assert(sizeof(ResAnimCurve) == 0x30, "nn::g3d::ResAnimCurve size mismatch");

}  // namespace nn::g3d
