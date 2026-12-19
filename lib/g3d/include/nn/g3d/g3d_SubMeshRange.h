/**
 * @file g3d_SubMeshRange.h
 * @brief Range of sub meshes of one mesh.
 */

#pragma once

#include <cstdint>

namespace nn::g3d {

/// A contiguous range of sub meshes of one mesh.
class SubMeshRange {
public:
    uint16_t mSubMeshIndex;  // 0x00
    uint16_t mSubMeshCount;  // 0x02
    uint16_t mLod;           // 0x04
};
static_assert(sizeof(SubMeshRange) == 0x6, "nn::g3d::SubMeshRange size mismatch");

}  // namespace nn::g3d
