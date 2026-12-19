/**
 * @file g3d_SkeletonData.h
 * @brief Skeleton data block of this SDK version.
 */

#pragma once

#include <cstdint>

namespace nn::util {
struct FloatColumnMajor4x3;
}

namespace nn::g3d {

/// Partial view of a g3d skeleton resource's data block, as laid out by this version of the SDK.
/// nn::g3d::ResSkeletonData (@ref g3d_ResSkeleton.h) declares the fields in a different order, so
/// the skeleton resource is read through this view where only the matrix tables are needed.
struct SkeletonData {
    uint8_t _00[0x20];  // 0x00
    /// The bone that each of the skeleton's matrices belongs to.
    const int16_t* mMtxToBoneTable;  // 0x20
    /// The inverse bind matrices of the skeleton's smooth matrices.
    const nn::util::FloatColumnMajor4x3* mInvModelMtxArray;  // 0x28
    uint8_t _30[0xc];                                        // 0x30
    uint16_t mBoneCount;                                     // 0x3c
    /// The number of matrices that are skinned by the vertices of the model.
    uint16_t mSmoothMtxCount;  // 0x3e
    /// The number of matrices that are bound to a single bone.
    uint16_t mRigidMtxCount;  // 0x40
    uint8_t _42[0x6];         // 0x42
};
static_assert(sizeof(SkeletonData) == 0x48, "nn::g3d::SkeletonData size mismatch");

}  // namespace nn::g3d
