/**
 * @file g3d_AnimFrameCache.h
 * @brief Cache of the frame a curve was last evaluated at.
 */

#pragma once

#include <cstdint>
#include <limits>

namespace nn::g3d {

class AnimFrameCache;

}

namespace nn::g3d {

/// Caches the key frame a curve was last evaluated at so that consecutive evaluations at nearby
/// frames can reuse the lookup instead of searching the keys again.
class AnimFrameCache {
public:
    /// A fresh cache is empty: its lower bound is positive infinity, which is greater than any
    /// frame that can be evaluated, so the first evaluation always searches the keys.
    AnimFrameCache() : mLowerFrame(std::numeric_limits<float>::infinity()) {}

    float mLowerFrame;  // 0x00
    float mUpperFrame;  // 0x04
    int32_t mKeyIndex;  // 0x08
};
static_assert(sizeof(AnimFrameCache) == 0xc, "AnimFrameCache size mismatch");

}  // namespace nn::g3d
