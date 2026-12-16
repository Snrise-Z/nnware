/**
 * @brief Resource file for skeletal animations.
 */

#pragma once

namespace nn::g3d {

class ResSkeletalAnim {
public:
    void Reset();

    /// Resets the animation's curves and returns the curve that stores the blend weight.
    void* ResetCurve();
};

}  // namespace nn::g3d
