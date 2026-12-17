/**
 * @file g3d_Aabb.h
 * @brief Axis-aligned bounding box.
 */

#pragma once

#include <nn/g3d/g3d_Bounding.h>
#include <nn/util/util_MathTypes.h>

namespace nn::g3d {

/// An axis-aligned bounding box, stored as its minimum and maximum corners.
class Aabb {
public:
    /// Transforms the given bounding volume by mtx and stores the resulting box here.
    void Transform(const Bounding& bounding, const nn::util::neon::MatrixRowMajor4x3fType& mtx);

    nn::util::Float4 mMin;  // 0x00
    nn::util::Float4 mMax;  // 0x10
};
static_assert(sizeof(Aabb) == 0x20, "Aabb size mismatch");

}  // namespace nn::g3d
