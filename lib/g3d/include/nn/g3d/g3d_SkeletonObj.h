#pragma once

#include <cstddef>
#include <cstdint>

#include <nn/g3d/g3d_ResSkeleton.h>
#include <nn/nn_BitTypes.h>
#include <nn/util/util_MathTypes.h>

namespace nn::g3d {

// TODO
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
    /// The flags of the skeleton; see Flag.
    nn::Bit16 m_Flag;   // 0x08
    uint8_t _0a[0x16];  // 0x0a
    /// The world matrix of every bone of the skeleton, as stored in the skeleton's block buffer.
    nn::util::neon::MatrixRowMajor4x4fType* m_WorldMtxArray;  // 0x20
    // TODO: the rest of the members
};
static_assert(offsetof(SkeletonObj, m_Flag) == 0x08, "nn::g3d::SkeletonObj flag offset mismatch");
static_assert(offsetof(SkeletonObj, m_WorldMtxArray) == 0x20,
              "nn::g3d::SkeletonObj world matrix offset mismatch");
static_assert(sizeof(SkeletonObj) == 0x28, "nn::g3d::SkeletonObj size mismatch");

}  // namespace nn::g3d
