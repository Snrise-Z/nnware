/**
 * @file g3d_ICalculateBlendWeightCallback.h
 * @brief Interface for computing the blend weights of a partial animation.
 */

#pragma once

#include <cstdint>

namespace nn::g3d {

class ICalculateBlendWeightCallback;

}

namespace nn::g3d {

/// Computes the blend weights of the bones of a partial skeletal animation.
class ICalculateBlendWeightCallback {
public:
    /// Blend state of the bone that is currently being calculated.
    struct CallbackArg {
        int32_t mBoneIndex;  // 0x00
        float mWeight;       // 0x04
    };
    static_assert(sizeof(CallbackArg) == 0x8, "CallbackArg size mismatch");

    virtual ~ICalculateBlendWeightCallback() = 0;
    /// Computes the blend weight of the bone that @a arg describes.
    virtual void Exec(CallbackArg& arg) = 0;
};

}  // namespace nn::g3d
