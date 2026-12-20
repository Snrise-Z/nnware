/**
 * @file g3d_WorldMtxManip.h
 * @brief World matrix and per-bone data of the bone that is currently calculated.
 */

#pragma once

#include <cstdint>

#include <nn/util/util_MathTypes.h>

namespace nn::g3d {

/// The world matrix and the per-bone data of the bone that is currently calculated. The calculate
/// world callback may change the data of the bone.
class WorldMtxManip {
public:
    /// The world matrix of the bone that is currently calculated.
    nn::util::neon::MatrixRowMajor4x3fType* mMatrix;  // 0x00
    /// The local scale of the bone that is currently calculated.
    nn::util::Float3* mScale;  // 0x08
    /// The flags of the bone that is currently calculated.
    uint32_t* mFlags;  // 0x10
};
static_assert(sizeof(WorldMtxManip) == 0x18, "WorldMtxManip size mismatch");

}  // namespace nn::g3d
