/**
 * @file g3d_SkeletonObj.h
 * @brief Skeleton object of a model.
 */

#pragma once

#include <cstddef>
#include <cstdint>

#include <nn/g3d/g3d_ResSkeleton.h>
#include <nn/gfx/detail/gfx_Buffer-api.nvn.8.h>
#include <nn/gfx/gfx_Common.h>
#include <nn/nn_BitTypes.h>
#include <nn/util/util_MathTypes.h>

namespace nn::g3d {

class ICalculateWorldCallback;

/// The runtime skeleton of a model. The object is laid out inside the model object's buffer by
/// ModelObj::Initialize().
class SkeletonObj {
public:
    /// Runtime flags of the skeleton object. The flags are a copy of the skeleton resource's flags
    /// with the flags below mixed in.
    enum Flag {
        /// Set while the bounds of the shapes are calculated from the world matrices of the
        /// skeleton.
        Flag_ShapeBoundUpdated = 1 << 3,
    };

    const ResSkeleton* GetRes() const { return m_Res; }

    /// The world matrix of every bone of the skeleton.
    nn::util::neon::MatrixRowMajor4x4fType* GetWorldMtxArray() const { return m_WorldMtxArray; }

    bool IsShapeBoundUpdated() const { return (m_Flag & Flag_ShapeBoundUpdated) != 0; }
    void SetShapeBoundUpdated(bool state) {
        if (state)
            m_Flag |= Flag_ShapeBoundUpdated;
        else
            m_Flag &= ~Flag_ShapeBoundUpdated;
    }

    /// Calculates the world matrices of the given LOD level.
    void CalculateSkeleton(int lodLevel);

    const ResSkeleton* m_Res;  // 0x00
    /// The flags of the skeleton resource, together with the flags the skeleton object sets; see
    /// Flag.
    nn::Bit16 m_Flag;  // 0x08
    /// The number of block buffers the skeleton allocates, one per LOD level.
    uint8_t mBufferNum;  // 0x0a
    uint8_t _0b;         // 0x0b
    /// The bones of the skeleton resource.
    const ResBone* mResBoneArray;  // 0x10
    /// The per-bone data the skeleton calculates the world matrices with.
    void* mBoneCalcDataArray;  // 0x18
    /// The world matrix of every bone of the skeleton, as stored in the skeleton's block buffer.
    nn::util::neon::MatrixRowMajor4x4fType* m_WorldMtxArray;  // 0x20
    void* _28;                                                // 0x28
    void* _30;                                                // 0x30
    void* _38;                                                // 0x38
    /// The block buffers of the LOD levels.
    nn::gfx::detail::BufferImpl<nn::gfx::ApiVariationNvn8>* mBlockBuffer;  // 0x40
    /// The size in bytes of the data of one block buffer.
    uint64_t mBlockBufferSize;  // 0x48
    /// The number of bones of the skeleton.
    uint16_t mBoneNum;  // 0x50
    /// The index of the bone whose world matrix the calculate world callback is invoked for, or
    /// ResBone::InvalidBoneIndex when no bone is selected.
    uint16_t mBoneVisibilityAnimIndex;  // 0x52
    uint32_t _54;                       // 0x54
    /// The callback that is invoked while the world matrices of the skeleton are calculated.
    ICalculateWorldCallback* mCalcWorldCallback;  // 0x58
    void* _60;                                    // 0x60
    void* _68;                                    // 0x68
    void* _70;                                    // 0x70
    /// The buffer the object was initialized with.
    void* mBuffer;  // 0x78
};
static_assert(offsetof(SkeletonObj, m_Flag) == 0x08, "nn::g3d::SkeletonObj flag offset mismatch");
static_assert(offsetof(SkeletonObj, m_WorldMtxArray) == 0x20,
              "nn::g3d::SkeletonObj world matrix offset mismatch");
static_assert(sizeof(SkeletonObj) == 0x80, "nn::g3d::SkeletonObj size mismatch");

}  // namespace nn::g3d
