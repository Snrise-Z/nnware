/**
 * @file g3d_Sphere.h
 * @brief Bounding sphere.
 */

#pragma once

#include <cstdint>

#include <nn/util/util_MathTypes.h>

namespace nn::g3d {

/// A bounding sphere of a model. The center fills a four-float vector and all four of its updates
/// take part in the sphere math; the trailing bytes after the radius pad the object to 0x20.
class Sphere {
public:
    /// Replaces this sphere with the smallest sphere that contains both given spheres.
    void Merge(const Sphere& sphere1, const Sphere& sphere2);

    nn::util::Float4 mPosition;  // 0x00
    float mRadius;               // 0x10
    uint8_t _14[0xc];            // 0x14
};
static_assert(sizeof(Sphere) == 0x20, "Sphere size mismatch");

}  // namespace nn::g3d
