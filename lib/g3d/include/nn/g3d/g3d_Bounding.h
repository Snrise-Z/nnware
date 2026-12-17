/**
 * @file g3d_Bounding.h
 * @brief Bounding volume.
 */

#pragma once

#include <nn/util/util_MathTypes.h>

namespace nn::g3d {

/// A bounding volume of a model, described by its center and the half-size of the box around that
/// center.
class Bounding {
public:
    nn::util::Float3 mCenter;  // 0x00
    nn::util::Float3 mExtent;  // 0x0c
};
static_assert(sizeof(Bounding) == 0x18, "Bounding size mismatch");

}  // namespace nn::g3d
