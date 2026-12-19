/**
 * @file g3d_ICalculateWorldCallback.h
 * @brief Interface of the callback that is invoked while the world matrices of a skeleton are
 * calculated.
 */

#pragma once

#include <cstdint>

#include <nn/g3d/g3d_WorldMtxManip.h>

namespace nn::g3d {

/// Callback that is invoked while the world matrices of a skeleton are calculated.
class ICalculateWorldCallback {
public:
    struct CallbackArg {
        /// The index of the bone the world calculation continues with. The callback can change
        /// it to let the calculation continue with another bone.
        uint32_t* mBoneIndex;  // 0x00
        /// The index of the bone the callback is invoked for. When it is not a valid bone index,
        /// the callback is not invoked while the bones are calculated. The callback can change it
        /// to select the bone of a later invocation.
        uint32_t mTargetBoneIndex;  // 0x08
    };
    static_assert(sizeof(CallbackArg) == 0x10, "CallbackArg size mismatch");

    virtual ~ICalculateWorldCallback() = 0;
    virtual void Exec(CallbackArg& arg, WorldMtxManip& manip) = 0;
};

}  // namespace nn::g3d
