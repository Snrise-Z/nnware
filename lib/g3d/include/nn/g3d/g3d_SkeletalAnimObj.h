/**
 * @file g3d_SkeletalAnimObj.h
 * @brief Skeletal animation object of a model.
 */

#pragma once

#include <cstddef>
#include <cstdint>

#include <nn/g3d/detail/g3d_BufferInfo.h>
#include <nn/g3d/g3d_AnimFrameCtrl.h>
#include <nn/g3d/g3d_ModelAnimObj.h>

namespace nn::g3d {

class ModelObj;
class ResModel;
class ResSkeleton;
class ResSkeletalAnim;

/// Partial model of a g3d skeletal animation object. Only the members used by the game are
/// declared.
class SkeletalAnimObj : public ModelAnimObj {
public:
    SkeletalAnimObj() = default;

    /// Data required to set up a skeletal animation object. CalculateMemorySize() computes the
    /// size of the internal buffers; the caller then provides a buffer of that size to
    /// Initialize().
    struct InitializeArgument {
        InitializeArgument();

        void CalculateMemorySize();

        /// A frame cache buffer is allocated by CalculateMemorySize() when both mEnableFrameCache
        /// and mUseFrameCache are set, and a per-bone buffer when mEnableBoneBuffer is set.
        int32_t mModelBoneCount;          // 0x00
        int32_t mBoneCount;               // 0x04
        int32_t mFrameCount;              // 0x08
        uint8_t mEnableFrameCache;        // 0x0c
        uint8_t mUseFrameCache;           // 0x0d
        uint8_t mEnableBoneBuffer;        // 0x0e
        uint8_t _0f;                      // 0x0f
        uint64_t mMemorySize;             // 0x10
        const ResSkeletalAnim* mResAnim;  // 0x18
        detail::BufferInfo mBuffers[4];   // 0x20
    };
    static_assert(sizeof(InitializeArgument) == 0xa0,
                  "nn::g3d::SkeletalAnimObj::InitializeArgument size mismatch");

    /// Builder configured by the caller before the animation object is initialized.
    struct Builder : InitializeArgument {};

    bool Initialize(const InitializeArgument& arg, void* buffer, size_t bufferSize);
    void SetResource(const ResSkeletalAnim* res);

    void ClearResult() override;
    void Calculate() override;
    void Bind(const ResModel* resModel) override;
    void Bind(const ModelObj* modelObj) override;
    void BindFast(const ResModel* resModel) override;
    void ApplyTo(ModelObj* modelObj) const override;

    /// Sets the bind flag of one bone and of every bone below it in the skeleton.
    void SetBindFlag(const ResSkeleton* resSkeleton, int boneIndex, AnimObj::BindFlag bindFlag);

    const ResSkeletalAnim* mResAnim = nullptr;  // 0x68
    uint8_t _70[0x10];                          // 0x70
    void* mMatrixPalette = nullptr;             // 0x80
};
static_assert(sizeof(SkeletalAnimObj) == 0x88, "nn::g3d::SkeletalAnimObj size mismatch");

inline SkeletalAnimObj::InitializeArgument::InitializeArgument()
    : mMemorySize(0), mResAnim(nullptr) {}

}  // namespace nn::g3d
