/**
 * @file g3d_ResShapeData.h
 * @brief Data block of a shape resource.
 */

#pragma once

#include <cstdint>

namespace nn::g3d {

class ResVertex;

/// Partial model of a g3d shape resource's data block. Only the member the decompiled code reads
/// is named here.
struct ResShapeData {
    uint8_t _00[0x18];  // 0x00
    /// The vertex resource the shape draws its meshes with.
    const ResVertex* mResVertex;  // 0x18
};

}  // namespace nn::g3d
